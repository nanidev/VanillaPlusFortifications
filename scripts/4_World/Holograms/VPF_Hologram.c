modded class Hologram
{
	protected const float VPF_WALL_REACH = 2.6;
	protected const float VPF_WALL_DEADZONE = 0.05;
	protected const float VPF_FAN_REACH = 3.6;
	protected const float VPF_OPENING_REACH = 1.8;
	protected const float VPF_SAME_PLANE_DIST = 0.3;

	protected bool m_VPF_HasValidFrame = false;
	protected bool m_VPF_SwingCached = false;
	protected bool m_VPF_SwingBlocked = false;
	protected vector m_VPF_SwingPos;
	protected float m_VPF_SwingYaw;
	protected float m_VPF_SwingTime;
	protected bool m_VPF_IsWallPlacement = false;
	protected bool m_VPF_AimedThroughOpening = false;
	protected bool m_VPF_PlacedThroughOpening = false;
	protected bool m_VPF_HasLastPlacement = false;
	protected vector m_VPF_LastPosition;
	protected vector m_VPF_WallOrientation;

	// The wall the ghost is snapped to. Hits on other surfaces (jamb/reveal faces, neighbouring walls) must persist before the ghost switches to them.
	protected const int VPF_LOCK_EXPIRE_MS = 600;
	protected const int VPF_SWITCH_DELAY_MS = 300;
	protected const float VPF_SAME_WALL_DOT = 0.9;
	protected bool m_VPF_HasLock = false;
	protected vector m_VPF_LockNormal;
	protected int m_VPF_LockSeenTime = 0;
	protected vector m_VPF_PendingNormal;
	protected int m_VPF_PendingSince = 0;

	protected VPF_KitBase GetVPFWallKit()
	{
		VPF_KitBase kit = VPF_KitBase.Cast(m_Parent);
		if (kit && kit.RequiresWallOrFrame())
			return kit;

		return null;
	}

	// Every VPF kit shows a ghost of the exact model it will deploy
	override string ProjectionBasedOnParent()
	{
		VPF_KitBase kit = VPF_KitBase.Cast(m_Parent);
		if (kit)
		{
			string ghostClass = kit.GetPlacementGhostClass();
			if (ghostClass != "")
				return ghostClass;
		}

		if (VPF_SpikeTrap.Cast(m_Parent))
			return "VPF_SpikeTrapGhost";

		return super.ProjectionBasedOnParent();
	}

	// SetOrientation resets the model scale, so the ghost is rescaled after every orientation update
	override void SetProjectionOrientation(vector orientation)
	{
		super.SetProjectionOrientation(orientation);

		VPF_KitBase kit = VPF_KitBase.Cast(m_Parent);
		VPF_SpikeTrap trap = VPF_SpikeTrap.Cast(m_Parent);
		if ((kit || trap) && m_Projection)
		{
			vector scale;
			if (kit)
				scale = kit.GetPlacementGhostScale();
			else
				scale = trap.GetPlacementGhostScale();

			vector mat[4];
			m_Projection.GetTransform(mat);
			mat[0] = mat[0].Normalized() * scale[0];
			mat[1] = mat[1].Normalized() * scale[1];
			mat[2] = mat[2].Normalized() * scale[2];
			m_Projection.SetTransform(mat);
		}
	}

	// The vanilla tint is a 50% grey that the lighting darkens further. VPF ghosts use a white texture with an emissive material, so "deployable" reads as clean white (red when blocked) from every angle.
	override void RefreshVisual()
	{
		if ((!VPF_KitBase.Cast(m_Parent) && !VPF_SpikeTrap.Cast(m_Parent)) || !m_Projection)
		{
			super.RefreshVisual();
			return;
		}

		string textureName = "#(argb,8,8,3)color(1,1,1,0.9,ca)";
		string materialName = GetGame().ConfigGetTextOut(string.Format("CfgVehicles %1 hologramMaterial", m_Projection.GetType()));
		string materialDir = GetGame().ConfigGetTextOut(string.Format("CfgVehicles %1 hologramMaterialPath", m_Projection.GetType()));
		string materialPath = string.Format("%1\\%2%3", materialDir, materialName, CorrectMaterialPathName());

		for (int i = 0; i < m_SelectionsToRefresh.Count(); i++)
		{
			int selectionIndex = GetHiddenSelection(m_SelectionsToRefresh.Get(i));
			m_Projection.SetObjectTexture(selectionIndex, textureName);
			m_Projection.SetObjectMaterial(selectionIndex, materialPath);
		}
	}

	// The mouse wheel turns the ghost in 15 degree steps (MissionGameplay). Shift refines that to 5 degrees, Ctrl to 1 degree.
	override void AddProjectionRotation(float addition)
	{
		super.AddProjectionRotation(VPF_ScaleRotationStep(addition));
	}

	override void SubtractProjectionRotation(float subtraction)
	{
		super.SubtractProjectionRotation(VPF_ScaleRotationStep(subtraction));
	}

	protected float VPF_ScaleRotationStep(float step)
	{
		if (!VPF_KitBase.Cast(m_Parent) && !VPF_SpikeTrap.Cast(m_Parent))
			return step;

		if (KeyState(KeyCode.KC_LCONTROL) || KeyState(KeyCode.KC_RCONTROL))
			return step / 15.0;

		if (KeyState(KeyCode.KC_LSHIFT) || KeyState(KeyCode.KC_RSHIFT))
			return step / 3.0;

		return step;
	}

	// Client-only: pins the ghost flat against the wall/jamb/window frame the player is aiming at
	override void SetProjectionPosition(vector position)
	{
		VPF_KitBase kit = GetVPFWallKit();
		if (!kit || !m_Player || GetGame().IsDedicatedServer())
		{
			m_VPF_IsWallPlacement = false;
			super.SetProjectionPosition(position);
			return;
		}

		vector camPos = GetGame().GetCurrentCameraPosition();
		vector camDir = GetGame().GetCurrentCameraDirection();
		vector wallPos;
		vector wallNormal;
		vector newPos;
		vector newOri;

		m_VPF_IsWallPlacement = true;

		bool wallFound = VPF_FindWall(camPos, camDir, wallPos, wallNormal);
		bool wallHeld = false;

		if (wallFound)
		{
			if (!VPF_ResolveWallLock(wallNormal))
			{
				// A different surface is being aimed at, but not for long enough yet: stay where we are
				wallFound = false;
				wallHeld = m_VPF_HasLastPlacement;
			}
			else
			{
				wallNormal = m_VPF_LockNormal;
			}
		}

		if (wallHeld)
		{
			newPos = m_VPF_LastPosition;
			newOri = m_VPF_WallOrientation;
			m_VPF_HasValidFrame = true;
		}
		else if (wallFound)
		{
			float feetY = m_Player.GetPosition()[1];
			newPos = wallPos + (wallNormal * kit.GetPlacementWallOffset());
			newPos[1] = kit.GetPlacementBaseY(wallPos[1], feetY);
			newOri = Vector(Math.Atan2(-wallNormal[0], -wallNormal[2]) * Math.RAD2DEG, 0, 0);
			m_VPF_HasValidFrame = true;

			// Ignore sub-5cm aim wobble so the ghost does not jitter against the wall
			if (m_VPF_HasLastPlacement && vector.Distance(newPos, m_VPF_LastPosition) < VPF_WALL_DEADZONE)
			{
				newPos = m_VPF_LastPosition;
				newOri = m_VPF_WallOrientation;
			}

			m_VPF_LastPosition = newPos;
			m_VPF_HasLastPlacement = true;
			m_VPF_PlacedThroughOpening = m_VPF_AimedThroughOpening;
		}
		else
		{
			// No wall in reach: hover in front of the player so the (red) ghost never vanishes
			newPos = camPos + (camDir * 1.4);
			newPos[1] = m_Player.GetPosition()[1];
			// Keep the last snapped yaw so the ghost does not spin around with the camera
			newOri = m_VPF_WallOrientation;
			if (!m_VPF_HasLock)
				newOri = Vector(Math.Atan2(camDir[0], camDir[2]) * Math.RAD2DEG, 0, 0);

			m_VPF_HasValidFrame = false;
			m_VPF_HasLastPlacement = false;
		}

		m_VPF_WallOrientation = newOri;
		m_Projection.SetPosition(newPos);

		// A piece aimed across an opening (not onto a wall surface) must rest against the frame at both ends, it cannot hang in the air
		if (m_VPF_HasValidFrame && m_VPF_PlacedThroughOpening && kit.RequiresSupportedSpan() && !VPF_SpanSupported(kit, newPos))
			m_VPF_HasValidFrame = false;
	}

	// Casts along the length of the ghost (its local x axis, which already carries the roll) from its middle, just inside the wall plane: both ends need something solid within reach
	protected bool VPF_SpanSupported(VPF_KitBase kit, vector pos)
	{
		vector mat[4];
		m_Projection.GetTransform(mat);
		vector along = mat[0].Normalized();
		vector intoWall = mat[2].Normalized();

		float halfLength = VPF_Cfg.GetFloat(kit.GetDeployedStructureClass(), "vpfPropLength", 0.8) * 0.5;
		vector start = pos + (Vector(0, 1, 0) * kit.GetPlacementHalfHeight()) + (intoWall * 0.12);

		return VPF_MeasureFree(start, along, halfLength + 0.25) >= 0 && VPF_MeasureFree(start, along * -1, halfLength + 0.25) >= 0;
	}

	protected bool VPF_LockIsFresh()
	{
		return m_VPF_HasLock && (GetGame().GetTime() - m_VPF_LockSeenTime) < VPF_LOCK_EXPIRE_MS;
	}

	// Decides whether a wall hit belongs to the locked wall. Returns false while a different surface has not been aimed at long enough to take over.
	protected bool VPF_ResolveWallLock(vector normal)
	{
		int now = GetGame().GetTime();

		if (!VPF_LockIsFresh())
		{
			m_VPF_HasLock = true;
			m_VPF_LockNormal = normal;
			m_VPF_LockSeenTime = now;
			m_VPF_PendingSince = 0;
			return true;
		}

		if (vector.Dot(normal, m_VPF_LockNormal) > VPF_SAME_WALL_DOT)
		{
			m_VPF_LockSeenTime = now;
			m_VPF_PendingSince = 0;
			return true;
		}

		if (m_VPF_PendingSince == 0 || vector.Dot(normal, m_VPF_PendingNormal) <= VPF_SAME_WALL_DOT)
		{
			m_VPF_PendingNormal = normal;
			m_VPF_PendingSince = now;
		}

		if ((now - m_VPF_PendingSince) >= VPF_SWITCH_DELAY_MS)
		{
			m_VPF_LockNormal = normal;
			m_VPF_LockSeenTime = now;
			m_VPF_PendingSince = 0;
			return true;
		}

		m_VPF_LockSeenTime = now;
		return false;
	}

	// The mouse wheel (15 degree steps, handled by MissionGameplay) turns the ghost around its snapped yaw
	override vector AlignProjectionOnTerrain(float timeslice)
	{
		if (m_VPF_IsWallPlacement)
		{
			vector ori = m_VPF_WallOrientation;

			// Tilting pieces (small planks) keep the wall's yaw and turn in the plane of the wall instead
			VPF_KitBase rollKit = GetVPFWallKit();
			if (rollKit && rollKit.UsesWheelAsRoll())
			{
				float roll = GetProjectionRotation()[0];
				while (roll > 180.0)
					roll -= 360.0;

				while (roll < -180.0)
					roll += 360.0;

				ori[2] = roll;
				return ori;
			}

			float yaw = ori[0] + GetProjectionRotation()[0];

			while (yaw > 180.0)
				yaw -= 360.0;

			while (yaw < -180.0)
				yaw += 360.0;

			ori[0] = yaw;
			return ori;
		}

		// Ground-only pieces stay upright on slopes, only the yaw follows the player
		VPF_KitBase groundKit = VPF_KitBase.Cast(m_Parent);
		if (groundKit && groundKit.RequiresGroundOnly())
		{
			float groundYaw = GetDefaultOrientation()[0] + GetProjectionRotation()[0];

			while (groundYaw > 180.0)
				groundYaw -= 360.0;

			while (groundYaw < -180.0)
				groundYaw += 360.0;

			return SmoothProjectionMovement(Vector(groundYaw, 0, 0), timeslice);
		}

		return super.AlignProjectionOnTerrain(timeslice);
	}

	override void EvaluateCollision(ItemBase action_item = null)
	{
		// The trap ghost is the long fence-kit model squeezed down, whose unscaled collision box would block most spots, so only the position checks apply
		if (VPF_SpikeTrap.Cast(m_Parent))
		{
			SetIsFloating(false);
			SetIsColliding(IsHidden() || IsCollidingPlayer() || IsCollidingGPlot() || IsCollidingZeroPos() || IsUnderwater());
			return;
		}

		VPF_KitBase kit = VPF_KitBase.Cast(m_Parent);
		if (kit)
		{
			// Ground-only pieces are checked against their real footprint. The vanilla checks measure the unscaled model of the ghost (about 4 m wide, flat to within a hand), which rejected most spots.
			if (kit.RequiresGroundOnly())
			{
				VPF_EvaluateGroundKit(kit);
				return;
			}

			// The vanilla terrain check flags the hologram as floating above ground (e.g. in a window or on a floor). That tints it red although CanBePlaced accepts it,
			// so the two paths that replace the vanilla checks also clear it.
			if (kit.RequiresWallOrFrame())
			{
				SetIsFloating(false);

				// The server hologram has no camera, so it trusts the wall check done by the placing client
				if (GetGame().IsDedicatedServer())
					SetIsColliding(false);
				else
					SetIsColliding(!m_VPF_HasValidFrame || VPF_SwingBlockedHere(kit));

				return;
			}

			VPFPlacementConfig cfg = VPFConfig.Get().Placement;
			if (cfg.AllowBuildInsideBuildings && cfg.RelaxCollisionChecksInsideBuildings)
			{
				SetIsFloating(false);
				SetIsColliding(VPF_SwingBlockedHere(kit));
				return;
			}
		}

		super.EvaluateCollision(action_item);
	}

	// Position checks of the vanilla hologram, plus a box test of the real footprint (lifted off the ground so grass and pebbles do not block it) and a limit on the ground height difference along the piece
	protected void VPF_EvaluateGroundKit(VPF_KitBase kit)
	{
		if (GetGame().IsDedicatedServer())
		{
			SetIsColliding(false);
			return;
		}

		if (!m_Player.CanPlaceItem(m_Projection) || IsFloating() || IsHidden() || IsCollidingPlayer() || IsCollidingGPlot() || IsCollidingZeroPos() || IsUnderwater())
		{
			SetIsColliding(true);
			return;
		}

		SetIsColliding(VPF_GroundFootprintBlocked(kit) || VPF_SwingBlockedHere(kit));
	}

	// True when the door swing rule blocks this pose. The result is reused while the pose barely moves, since the query runs every frame
	protected bool VPF_SwingBlockedHere(VPF_KitBase kit)
	{
		if (!m_Projection)
			return false;

		vector pos = m_Projection.GetPosition();
		float yaw = GetProjectionOrientation()[0];
		float now = GetGame().GetTickTime();
		if (m_VPF_SwingCached && vector.Distance(pos, m_VPF_SwingPos) < 0.02 && Math.AbsFloat(yaw - m_VPF_SwingYaw) < 0.5 && now - m_VPF_SwingTime < 0.5)
			return m_VPF_SwingBlocked;

		m_VPF_SwingCached = true;
		m_VPF_SwingPos = pos;
		m_VPF_SwingYaw = yaw;
		m_VPF_SwingTime = now;
		m_VPF_SwingBlocked = kit.PlacementBlockedBySwing(pos, yaw);
		return m_VPF_SwingBlocked;
	}

	protected bool VPF_GroundFootprintBlocked(VPF_KitBase kit)
	{
		vector size;
		float shift;
		kit.GetPlacementFootprint(size, shift);

		vector pos = m_Projection.GetPosition();
		vector ori = GetProjectionOrientation();
		float yaw = ori[0] * Math.DEG2RAD;
		vector alongX = Vector(Math.Cos(yaw), 0, 0.0 - Math.Sin(yaw));
		vector alongZ = Vector(Math.Sin(yaw), 0, Math.Cos(yaw));

		vector center = pos + (alongZ * shift);
		float halfLength = size[0] * 0.5;
		float endA = GetGame().SurfaceY(center[0] - (alongX[0] * halfLength), center[2] - (alongX[2] * halfLength));
		float endB = GetGame().SurfaceY(center[0] + (alongX[0] * halfLength), center[2] + (alongX[2] * halfLength));
		if (Math.AbsFloat(endA - endB) > 0.9)
			return true;

		const float LIFT = 0.35;
		vector boxCenter = center;
		boxCenter[1] = pos[1] + LIFT + (size[1] * 0.5);
		vector edge = Vector(size[0] * 0.95, size[1], size[2] * 0.9);

		array<Object> excluded = new array<Object>;
		array<Object> hit = new array<Object>;
		excluded.Insert(m_Projection);
		excluded.Insert(m_Player);
		return GetGame().IsBoxCollidingGeometry(boxCenter, ori, edge, ObjIntersectFire, ObjIntersectGeom, excluded, hit);
	}

	// Finds the wall plane the player is aiming at. A fan of horizontal rays around the view direction votes for the dominant wall plane
	// (jamb faces and far room walls are outvoted), so aiming anywhere near an opening - close or far - resolves to the same plane.
	// If the crosshair goes through a window or doorway, the aim point is taken on that plane and centered in the opening.
	protected bool VPF_FindWall(vector camPos, vector camDir, out vector wallPos, out vector wallNormal)
	{
		array<vector> hitPositions = new array<vector>;
		array<vector> hitNormals = new array<vector>;
		m_VPF_AimedThroughOpening = false;

		vector aimPos;
		vector aimNormal;
		bool aimHit = VPF_RayWall(camPos, camDir, VPF_WALL_REACH, aimPos, aimNormal);
		if (aimHit)
		{
			hitPositions.Insert(aimPos);
			hitNormals.Insert(aimNormal);
		}

		vector flatDir = Vector(camDir[0], 0, camDir[2]);
		if (flatDir.Length() < 0.1)
		{
			if (!aimHit)
				return false;

			wallPos = aimPos;
			wallNormal = aimNormal;
			return true;
		}

		flatDir.Normalize();

		// Angled rays reach walls far away, parallel rays shifted sideways reach the wall around an opening even when the player stands right in front of it
		vector rightDir = Vector(flatDir[2], 0, -flatDir[0]);
		array<float> fanAngles = {0.0, -15.0, 15.0, -35.0, 35.0};
		array<float> fanOffsets = {-0.9, 0.9, -1.5, 1.5, -2.2, 2.2};
		int fanCount = fanAngles.Count() + fanOffsets.Count();
		for (int p = 0; p < fanCount; p++)
		{
			vector fanOrigin = camPos;
			vector fanDir = flatDir;
			if (p < fanAngles.Count())
			{
				float rad = fanAngles.Get(p) * Math.DEG2RAD;
				float sinA = Math.Sin(rad);
				float cosA = Math.Cos(rad);
				fanDir = Vector((flatDir[0] * cosA) + (flatDir[2] * sinA), 0, (flatDir[2] * cosA) - (flatDir[0] * sinA));
			}
			else
			{
				fanOrigin = camPos + (rightDir * fanOffsets.Get(p - fanAngles.Count()));
			}

			vector fanPos;
			vector fanNormal;
			if (VPF_RayWall(fanOrigin, fanDir, VPF_FAN_REACH, fanPos, fanNormal))
			{
				hitPositions.Insert(fanPos);
				hitNormals.Insert(fanNormal);
			}
		}

		int hitCount = hitPositions.Count();
		if (hitCount == 0)
			return false;

		// Vote for the wall direction that most rays agree on (jamb faces are outvoted). The wall locked on before gets a bonus so the ghost stays put.
		int bestIndex = -1;
		float bestScore = -1.0;
		float bestDist = 1000.0;
		bool lockFresh = VPF_LockIsFresh();

		for (int i = 0; i < hitCount; i++)
		{
			float score = 0;
			for (int j = 0; j < hitCount; j++)
			{
				if (vector.Dot(hitNormals.Get(i), hitNormals.Get(j)) > VPF_SAME_WALL_DOT)
					score += 1.0;
			}

			if (lockFresh && vector.Dot(hitNormals.Get(i), m_VPF_LockNormal) > VPF_SAME_WALL_DOT)
				score += 1.5;

			float dist = vector.Distance(camPos, hitPositions.Get(i));
			if (score > bestScore || (score == bestScore && dist < bestDist))
			{
				bestScore = score;
				bestDist = dist;
				bestIndex = i;
			}
		}

		// Within that direction the nearest plane backed by at least two rays is the wall that has the opening; planes further back are the rooms behind it
		vector voteNormal = hitNormals.Get(bestIndex);
		int planeIndex = -1;
		float planeDist = 1000.0;
		for (int k = 0; k < hitCount; k++)
		{
			if (vector.Dot(hitNormals.Get(k), voteNormal) <= VPF_SAME_WALL_DOT)
				continue;

			int support = 0;
			for (int m = 0; m < hitCount; m++)
			{
				if (vector.Dot(hitNormals.Get(m), voteNormal) > VPF_SAME_WALL_DOT && Math.AbsFloat(vector.Dot(hitPositions.Get(m) - hitPositions.Get(k), voteNormal)) < VPF_SAME_PLANE_DIST)
					support++;
			}

			float candDist = vector.Distance(camPos, hitPositions.Get(k));
			if (support >= 2 && candDist < planeDist)
			{
				planeDist = candDist;
				planeIndex = k;
			}
		}

		if (planeIndex != -1)
			bestIndex = planeIndex;
		vector planePos = hitPositions.Get(bestIndex);
		vector planeNormal = hitNormals.Get(bestIndex);

		// The crosshair lands on the wall itself
		if (aimHit && vector.Dot(aimNormal, planeNormal) > VPF_SAME_WALL_DOT && Math.AbsFloat(vector.Dot(aimPos - planePos, planeNormal)) < VPF_SAME_PLANE_DIST)
		{
			wallPos = aimPos;
			wallNormal = planeNormal;
			return true;
		}

		// The crosshair passes through an opening (or hits something behind it): take the point on the wall plane instead
		float denom = vector.Dot(camDir, planeNormal);
		if (Math.AbsFloat(denom) < 0.1)
			return false;

		float t = vector.Dot(planePos - camPos, planeNormal) / denom;
		if (t < 0.3 || t > VPF_FAN_REACH)
			return false;

		vector planeAim = camPos + (camDir * t);
		if (!VPF_CenterInOpening(planeAim, planeNormal))
			return false;

		wallPos = planeAim;
		wallNormal = planeNormal;
		m_VPF_AimedThroughOpening = true;
		return true;
	}

	// planeAim lies on the wall plane inside an opening. Measures the free space to both jambs (and sill/lintel for window kits) and moves the point to the middle.
	// Returns false when there is no wall on either side, i.e. the aim point is not in an opening at all.
	protected bool VPF_CenterInOpening(inout vector planeAim, vector planeNormal)
	{
		vector side = Vector(-planeNormal[2], 0, planeNormal[0]);
		vector start = planeAim - (planeNormal * 0.12);

		float left = VPF_MeasureFree(start, side * -1, VPF_OPENING_REACH);
		float right = VPF_MeasureFree(start, side, VPF_OPENING_REACH);

		if (left < 0 && right < 0)
			return false;

		VPF_KitBase kit = GetVPFWallKit();
		if (left >= 0 && right >= 0 && (!kit || kit.CentersHorizontallyInOpening()))
			planeAim = planeAim + (side * ((right - left) * 0.5));

		if (kit && kit.CentersVerticallyInOpening())
		{
			vector up = Vector(0, 1, 0);
			float below = VPF_MeasureFree(start, up * -1, VPF_OPENING_REACH);
			float above = VPF_MeasureFree(start, up, VPF_OPENING_REACH);
			if (below >= 0 && above >= 0)
				planeAim[1] = planeAim[1] + ((above - below) * 0.5);
		}

		return true;
	}

	// Distance from start to the first solid thing along dir, or -1 when nothing is within reach
	protected float VPF_MeasureFree(vector start, vector dir, float reach)
	{
		vector hitPos;
		vector hitNormal;
		int contactComponent;
		set<Object> hitObjects = new set<Object>;

		if (!DayZPhysics.RaycastRV(start, start + (dir * reach), hitPos, hitNormal, contactComponent, hitObjects, m_Player, m_Projection, false, false, ObjIntersectFire))
			return -1.0;

		return vector.Distance(start, hitPos);
	}

	// Casts one ray and accepts only near-vertical surfaces of static objects. wallNormal is horizontal and faces the player.
	protected bool VPF_RayWall(vector origin, vector dir, float reach, out vector wallPos, out vector wallNormal)
	{
		vector from = origin + (dir * 0.45);
		vector to = origin + (dir * reach);
		vector hitPos;
		vector hitNormal;
		int contactComponent;
		set<Object> hitObjects = new set<Object>;

		if (!DayZPhysics.RaycastRV(from, to, hitPos, hitNormal, contactComponent, hitObjects, m_Player, m_Projection, false, false, ObjIntersectFire))
			return false;

		if (hitObjects.Count() > 0)
		{
			Object hitObj = hitObjects.Get(0);
			if (hitObj)
			{
				if (Man.Cast(hitObj) || DayZCreature.Cast(hitObj) || Transport.Cast(hitObj))
					return false;

				if (ItemBase.Cast(hitObj) && !BaseBuildingBase.Cast(hitObj))
					return false;
			}
		}

		if (Math.AbsFloat(hitNormal[1]) >= 0.5)
			return false;

		hitNormal[1] = 0;
		if (hitNormal.Length() < 0.1)
			return false;

		hitNormal.Normalize();

		if (vector.Dot(hitNormal, origin - hitPos) < 0)
			hitNormal = hitNormal * -1;

		wallPos = hitPos;
		wallNormal = hitNormal;
		return true;
	}
}
