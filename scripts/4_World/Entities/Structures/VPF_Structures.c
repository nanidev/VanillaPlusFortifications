// The part collision box is read from unscaled memory points, so it would overlap the walls around a narrow opening.
// Buildings are therefore ignored by the build collision check.
class VPF_Construction : Construction
{
	override bool IgnoreHouseCollisions()
	{
		return true;
	}

	// Some pieces can also be taken down with tools their config parts do not list (plank boards: axes and crowbars)
	override bool CanUseToolToDismantlePart(string part_name, ItemBase tool)
	{
		VPF_StructureBase owner = VPF_StructureBase.Cast(m_Parent);
		if (owner && tool && owner.AllowsToolDismantle(tool))
			return true;

		return super.CanUseToolToDismantlePart(part_name, tool);
	}

	// Pieces with a single take-down action answer for every part the cursor can be on
	override ConstructionPart GetConstructionPartToDismantle(string part_name, ItemBase tool)
	{
		VPF_StructureBase owner = VPF_StructureBase.Cast(m_Parent);
		if (owner)
		{
			string aliasPart = owner.GetDismantlePartAlias(part_name);
			if (aliasPart != string.Empty)
				return super.GetConstructionPartToDismantle(aliasPart, tool);
		}

		return super.GetConstructionPartToDismantle(part_name, tool);
	}

	// Pieces that arrive fully built (sandbag walls) cannot be built part by part
	override bool CanBuildPartEx(string partName, ConstructionPartBuildData data)
	{
		VPF_StructureBase owner = VPF_StructureBase.Cast(m_Parent);
		if (owner && !owner.CanBuildStructurePart(partName))
		{
			data.m_FailureReasonsMask = EConstructionInfoCategories.PART_MISSING_REQUIREMENT;
			return false;
		}

		return super.CanBuildPartEx(partName, data);
	}

	// The vanilla frame posts are not part of some looks (sandbags draw their own), so they are hidden together with their collision
	protected void HideFramePosts()
	{
		VPF_StructureBase owner = VPF_StructureBase.Cast(m_Parent);
		if (owner && owner.HidesFramePosts())
		{
			owner.SetAnimationPhase("base", 1);
			owner.RemoveProxyPhysics("base");
		}
	}

	override void UpdateVisuals()
	{
		super.UpdateVisuals();
		HideFramePosts();
	}

	override void UpdateSpecificPartVisuals(ConstructionPart part)
	{
		super.UpdateSpecificPartVisuals(part);
		HideFramePosts();
	}

	override void UpdatePhysics()
	{
		super.UpdatePhysics();
		HideFramePosts();
	}

	override void UpdateSpecificPartPhysics(ConstructionPart part)
	{
		super.UpdateSpecificPartPhysics(part);
		HideFramePosts();
	}

	// The upper stick panel is built and removed together with the lower one, so it must not block removing it
	override bool HasDependentPart(string part_name)
	{
		// Pieces with their own take-down order (sandbag walls) decide for themselves
		VPF_StructureBase owner = VPF_StructureBase.Cast(m_Parent);
		if (owner && owner.HasCustomDismantleOrder())
			return owner.IsDismantleBlocked(part_name);

		if (owner && part_name == "base" && owner.IsBaseHeldByStack())
			return true;

		foreach (ConstructionPart part : m_BuiltConstructionPartArray)
		{
			if (part.IsUtilityPart())
				continue;

			if (part_name == "wall_base_down" && part.GetPartName() == "wall_base_up")
				continue;

			if (part.GetRequiredParts().Find(part_name) > -1)
				return true;
		}

		return false;
	}
}

class VPF_ClientState
{
	static bool s_Closing = false;

	// Every structure that exists on this client. Entity frame events and call queues are not reliable for these objects,
	// so MissionGameplay.OnUpdate walks this list once per frame.
	protected static ref array<VPF_StructureBase> s_Structures;

	static void Register(VPF_StructureBase structure)
	{
		if (!s_Structures)
			s_Structures = new array<VPF_StructureBase>;

		if (s_Structures.Find(structure) == -1)
			s_Structures.Insert(structure);
	}

	static void Unregister(VPF_StructureBase structure)
	{
		if (!s_Structures)
			return;

		int index = s_Structures.Find(structure);
		if (index != -1)
			s_Structures.Remove(index);
	}

	static void Update()
	{
		if (s_Closing || !s_Structures)
			return;

		for (int i = s_Structures.Count() - 1; i >= 0; i--)
		{
			VPF_StructureBase structure = s_Structures.Get(i);
			if (structure)
				structure.ClientUpdate();
			else
				s_Structures.Remove(i);
		}
	}
}

// All VPF structures are vanilla fences: staged construction, material attachment slots, build and dismantle actions,
// gate animation and lock slots come from the vanilla pipeline. The model is only scaled to fit the opening.
class VPF_StructureBase : Fence
{
	// Hinge point of the vanilla gate panel (model space, unscaled), the speed of the prop swing (the vanilla panel finishes its 100 degrees in about a second, so the props are slightly quicker to avoid lagging behind)
	// and the direction it turns in. Measured on the animated "wall_interact" selection: the free edge of the panel swings toward local +Z,
	// while a positive RotateYaw angle moves it toward -Z, hence the negative sign.
	protected const float VPF_HINGE_X = -1.94;
	protected const float VPF_SWING_SPEED = 110.0;
	protected const float VPF_SWING_SIGN = -1.0;

	protected bool m_SkipKitSpawn = false;
	protected float m_VPF_PropAngle = 0.0;
	protected float m_VPF_DrawnAngle = -1000.0;
	protected float m_VPF_LastTick = 0.0;
	protected int m_VPF_DrawnState = -1;

	// Stacked pieces (see IsStacked): cached position in the stack and the guard that keeps a mirrored gate change from bouncing back
	protected int m_VPF_StackRole = 0;
	protected int m_VPF_StackChecked = -100000;
	protected bool m_VPF_Mirroring = false;

	// Client-only decoration props (see UpdateDecoration)
	protected ref array<Object> m_VPF_Props;
	protected vector m_VPF_PropPos;
	protected vector m_VPF_PropAside;
	protected vector m_VPF_PropDir;

	override void EEInit()
	{
		super.EEInit();
		ApplyConstructionRules();
		ApplyModelScale();

		// Anything that repositions the object later (admin spawn tools, SetOrientation) drops the scale on the server
		GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(ScaleWatchdog, 250, true);

		if (GetGame().IsServer())
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(BuildPrebuiltParts, 1500, false);

		// Every replicated transform update gives clients a uniform scale, so they correct it each frame (see ClientUpdate)
		if (!GetGame().IsDedicatedServer())
			VPF_ClientState.Register(this);
	}

	override void EEDelete(EntityAI parent)
	{
		VPF_ClientState.Unregister(this);
		ClearDecoration();
		super.EEDelete(parent);
	}

	void ~VPF_StructureBase()
	{
		VPF_ClientState.Unregister(this);

		if (GetGame())
		{
			ScriptCallQueue queue = GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY);
			queue.Remove(ScaleWatchdog);
			queue.Remove(BuildPrebuiltParts);
		}
	}

	void ScaleWatchdog()
	{
		ApplyModelScale();
		UpdateDecoration();
	}

	// Called once per frame by MissionGameplay.OnUpdate. The engine replicates only a uniform scale (the RMS of the real one),
	// so after every position or rotation update from the server the model would be drawn at the wrong size until it is corrected here.
	void ClientUpdate()
	{
		ApplyModelScale();
		UpdateDecoration();
	}

	// True for pieces that can be worked on from both faces (doors, sandbag walls). The vanilla fence only lets the builder stand 0.2 to 2.2 m
	// in front of it, which leaves the soft side unreachable and fails on stairs, where the player rarely stands exactly at that spot.
	bool AllowsBothSides()
	{
		return false;
	}

	// True for pieces whose back face is the exposed side (doors). The builder stands at local -z (the hologram points into the wall), so +z is the soft side:
	// nothing can be built or taken down from there, except with a breaching tool when the server allows it (RaidingAndBalance.AllowExternalDismantle).
	bool HasSoftSide()
	{
		return false;
	}

	// True for pieces without a front or back (sandbag walls, nailed boards): any spot within reach of the piece works, from any side or angle
	bool AllowsAnyPosition()
	{
		return false;
	}

	// True for half-height pieces that are always placed two high (doorway barricade, door). The engine scales collision and aiming volume by one uniform factor,
	// so a tall narrow piece gets a far wider volume than it is drawn with; two near-square halves stay close to what is drawn.
	// The pieces are not linked by any stored reference: the neighbour is whatever stands exactly one step above or below.
	bool IsStacked()
	{
		return VPF_Cfg.GetFloat(GetType(), "vpfStacked", 0.0) > 0.5;
	}

	// Height of one half: the 2.5 m fence panel at the configured vertical scale
	float GetStackStep()
	{
		return 2.5 * GetModelScale()[1];
	}

	// The stacked piece one step above (direction 1) or below (direction -1) this one, of the same kind.
	// Searched in 3D with a tolerance wide enough for the engine's placement snapping; the nearest match wins.
	VPF_StructureBase FindStackNeighbor(float direction)
	{
		if (!IsStacked())
			return null;

		vector target = GetPosition() + Vector(0, direction * GetStackStep(), 0);
		array<Object> found = new array<Object>;
		array<CargoBase> proxies = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(target, 0.8, found, proxies);

		VPF_StructureBase best = null;
		float bestDist = 0.0;
		foreach (Object candidate : found)
		{
			VPF_StructureBase other = VPF_StructureBase.Cast(candidate);
			if (!other || other == this || other.GetKitClassName() != GetKitClassName())
				continue;

			vector offset = other.GetPosition() - target;
			if (Math.AbsFloat(offset[1]) > 0.4)
				continue;

			offset[1] = 0;
			float dist = offset.Length();
			if (dist > 0.4)
				continue;

			if (!best || dist < bestDist)
			{
				best = other;
				bestDist = dist;
			}
		}

		return best;
	}

	// 0 = stands alone, 1 = lower half, 2 = upper half. Cached because the decoration asks every frame.
	int GetStackRole()
	{
		int now = GetGame().GetTime();
		if (now - m_VPF_StackChecked > 1500)
		{
			m_VPF_StackChecked = now;
			m_VPF_StackRole = 0;

			if (IsStacked())
			{
				if (FindStackNeighbor(-1))
					m_VPF_StackRole = 2;
				else if (FindStackNeighbor(1))
					m_VPF_StackRole = 1;
			}
		}

		return m_VPF_StackRole;
	}

	// The upper half carries no lock, no kit and no handle: the lower half is the door
	bool IsStackUpper()
	{
		return GetStackRole() == 2;
	}

	// The lower frame cannot be taken apart while the upper one still stands on it
	bool IsBaseHeldByStack()
	{
		VPF_StructureBase upper = FindStackNeighbor(1);
		return upper && upper.HasBase();
	}

	// Creates the upper half exactly one step above this piece
	VPF_StructureBase SpawnUpperPiece()
	{
		vector pos = GetPosition() + Vector(0, GetStackStep(), 0);
		Object obj = GetGame().CreateObjectEx(GetType(), pos, ECE_PLACE_ON_SURFACE);
		if (!obj)
			return null;

		obj.SetPosition(pos);
		obj.SetOrientation(GetOrientation());
		obj.Update();

		VPF_StructureBase upper = VPF_StructureBase.Cast(obj);
		if (upper)
			upper.ApplyModelScale();

		return upper;
	}

	// A stacked pair opens and closes as one: whichever half is operated, the other follows (server side, the clients sync each half on their own)
	protected void MirrorGate(bool open)
	{
		if (m_VPF_Mirroring || !GetGame().IsServer() || !IsStacked())
			return;

		for (int step = -1; step <= 1; step += 2)
		{
			VPF_StructureBase other = FindStackNeighbor(step);
			if (!other || other.IsOpened() == open)
				continue;

			other.m_VPF_Mirroring = true;
			if (open)
				other.OpenFence();
			else
				other.CloseFence();
			other.m_VPF_Mirroring = false;
		}
	}

	// The lower half decides whether the pair can be opened (hinges, lock)
	override bool CanOpenFence()
	{
		VPF_StructureBase lower = FindStackNeighbor(-1);
		if (lower)
			return lower.CanOpenFence();

		return super.CanOpenFence();
	}

	override bool CanCloseFence()
	{
		VPF_StructureBase lower = FindStackNeighbor(-1);
		if (lower)
			return lower.CanCloseFence();

		return super.CanCloseFence();
	}

	override void OpenFence()
	{
		super.OpenFence();
		MirrorGate(true);
	}

	override void CloseFence()
	{
		super.CloseFence();
		MirrorGate(false);
	}

	// One creak per pair: the upper half stays silent
	override protected void SoundGateOpenStart()
	{
		if (!IsStackUpper())
			super.SoundGateOpenStart();
	}

	override protected void SoundGateCloseStart()
	{
		if (!IsStackUpper())
			super.SoundGateCloseStart();
	}

	override protected void SoundGateCloseEnd()
	{
		if (!IsStackUpper())
			super.SoundGateCloseEnd();
	}

	// An unbuilt frame folds back into the kit from the lower half only, and only while the upper half is still an empty frame
	override bool CanFoldBaseBuildingObject()
	{
		if (!super.CanFoldBaseBuildingObject())
			return false;

		if (!IsStacked())
			return true;

		if (FindStackNeighbor(-1))
			return false;

		VPF_StructureBase upper = FindStackNeighbor(1);
		return !upper || (!upper.HasBase() && upper.GetInventory().AttachmentCount() == 0);
	}

	// Folding the lower half into its kit also takes the empty upper frame (the kit holds both). Damage never does: a destroyed half leaves the other standing.
	override ItemBase FoldBaseBuildingObject()
	{
		if (GetGame().IsServer() && IsStacked())
		{
			VPF_StructureBase upper = FindStackNeighbor(1);
			if (upper && !upper.HasBase() && upper.GetInventory().AttachmentCount() == 0)
				GetGame().ObjectDelete(upper);
		}

		return super.FoldBaseBuildingObject();
	}

	protected bool VPF_IsLockSlot(string slotName)
	{
		return slotName == ATTACHMENT_SLOT_COMBINATION_LOCK || slotName == ATTACHMENT_SLOT_CODE_LOCK;
	}

	override bool CanDisplayAttachmentSlot(int slot_id)
	{
		if (!super.CanDisplayAttachmentSlot(slot_id))
			return false;

		return !(IsStackUpper() && VPF_IsLockSlot(InventorySlots.GetSlotName(slot_id)));
	}

	protected bool VPF_IsBreachTool(ItemBase tool)
	{
		return tool.IsKindOf("Crowbar") || tool.IsKindOf("Hatchet") || tool.IsKindOf("WoodAxe") || tool.IsKindOf("FirefighterAxe");
	}

	protected bool VPF_SoftSideBlocked(PlayerBase player)
	{
		if (!HasSoftSide() || VPF_SideOffset(player) <= 0.1)
			return false;

		if (!VPFConfig.Get().RaidingAndBalance.AllowExternalDismantle)
			return true;

		ItemBase tool = player.GetItemInHands();
		return !(tool && AllowsToolDismantle(tool));
	}

	// Flat distance from the player to the nearest point of the piece (a slab along its local x axis, half its scaled length)
	protected float VPF_DistanceToSlab(PlayerBase player)
	{
		vector dir = GetDirection();
		dir[1] = 0;
		dir.Normalize();
		vector right = Vector(dir[2], 0, 0.0 - dir[0]);
		vector rel = player.GetPosition() - GetPosition();
		rel[1] = 0;

		float halfLength = 1.9 * GetModelScale()[0];
		float along = Math.Max(Math.AbsFloat(rel * right) - halfLength, 0.0);
		float across = rel * dir;
		return Math.Sqrt((along * along) + (across * across));
	}

	// Signed distance of the player from the structure along its direction, flat on the ground
	protected float VPF_SideOffset(PlayerBase player)
	{
		vector dir = GetDirection();
		dir[1] = 0;
		dir.Normalize();
		vector rel = player.GetPosition() - GetPosition();
		rel[1] = 0;
		return (rel * dir);
	}

	override bool IsPlayerInside(PlayerBase player, string selection)
	{
		if (AllowsAnyPosition() && player)
			return !VPF_SoftSideBlocked(player) && (VPF_DistanceToSlab(player) <= 3.0);

		if (!AllowsBothSides() || !player)
			return super.IsPlayerInside(player, selection);

		if (VPF_SoftSideBlocked(player))
			return false;

		vector dir = GetDirection();
		dir[1] = 0;
		dir.Normalize();
		vector right = Vector(dir[2], 0, 0.0 - dir[0]);
		vector rel = player.GetPosition() - GetPosition();
		rel[1] = 0;

		float side = Math.AbsFloat(rel * dir);
		float lateral = Math.AbsFloat(rel * right);
		vector box[2];
		GetCollisionBox(box);
		float halfWidth = Math.Max(Math.AbsFloat(box[0][0]), Math.AbsFloat(box[1][0]));
		halfWidth = Math.Max(halfWidth, 1.0) + 0.5;

		return (side >= 0.1 && side <= 2.8 && lateral <= halfWidth);
	}

	// The camera and the player must look at the structure from whichever face the player stands on
	override bool IsFacingPlayer(PlayerBase player, string selection)
	{
		if (AllowsAnyPosition())
			return false;

		if (!AllowsBothSides() || !player)
			return super.IsFacingPlayer(player, selection);

		vector ref_dir = GetDirection();
		ref_dir[1] = 0;
		if (VPF_SideOffset(player) > 0)
			ref_dir = ref_dir * -1;

		return VPF_AngleTooLarge(player.GetDirection(), ref_dir);
	}

	override bool IsFacingCamera(string selection)
	{
		if (AllowsAnyPosition())
			return false;

		if (!AllowsBothSides())
			return super.IsFacingCamera(selection);

		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (!player)
			return super.IsFacingCamera(selection);

		vector ref_dir = GetDirection();
		ref_dir[1] = 0;
		if (VPF_SideOffset(player) > 0)
			ref_dir = ref_dir * -1;

		return VPF_AngleTooLarge(GetGame().GetCurrentCameraDirection(), ref_dir);
	}

	protected bool VPF_AngleTooLarge(vector lookDir, vector refDir)
	{
		lookDir[1] = 0;
		refDir[1] = 0;
		lookDir.Normalize();
		refDir.Normalize();
		if (refDir.Length() == 0)
			return false;

		return (Math.Acos(Math.Clamp(lookDir * refDir, -1.0, 1.0)) >= MAX_ACTION_DETECTION_ANGLE_RAD);
	}

	// Scaled models move their memory points, so the distance is also measured to the structure itself
	override bool HasProperDistance(string selection, PlayerBase player)
	{
		if (AllowsAnyPosition() && player)
			return (VPF_DistanceToSlab(player) <= 3.0);

		if (!AllowsBothSides() || !player)
			return super.HasProperDistance(selection, player);

		if (super.HasProperDistance(selection, player))
			return true;

		return (vector.Distance(GetPosition(), player.GetPosition()) <= 2.8);
	}

	// Client-side decoration: purely visual props placed over the structure and kept in step with its transform
	bool WantsDecoration()
	{
		return false;
	}

	void BuildDecoration(array<Object> props)
	{
	}

	void LayoutDecoration(array<Object> props)
	{
	}

	// Changes whenever the props need a different layout even though the structure did not move (for example an extra panel was built)
	int GetDecorationState()
	{
		return 0;
	}

	// True when a different decoration state needs different props, so they are rebuilt instead of only laid out again
	bool RebuildOnStateChange()
	{
		return false;
	}

	// True when this tool may take the piece down regardless of the dismantle_action_type of its parts
	bool AllowsToolDismantle(ItemBase tool)
	{
		return false;
	}

	// True for pieces that decide themselves which part may be taken down next (see VPF_Construction.HasDependentPart)
	bool HasCustomDismantleOrder()
	{
		return false;
	}

	bool IsDismantleBlocked(string partName)
	{
		return false;
	}

	// Part that answers a dismantle request on any part of the piece (empty: each part is taken down on its own)
	string GetDismantlePartAlias(string partName)
	{
		return "";
	}

	// Pieces drawn by props only offer their take-down prompt while the cursor is on what is drawn, not on the invisible fence geometry around it
	bool IsAimOnVisiblePart(vector hitPosition)
	{
		return true;
	}

	// False for parts that can never be built by hand (they only come from the kit)
	bool CanBuildStructurePart(string partName)
	{
		return true;
	}

	// True for pieces that draw everything themselves, so the vanilla frame posts are hidden
	bool HidesFramePosts()
	{
		return false;
	}

	void UpdateDecoration()
	{
		if (GetGame().IsDedicatedServer())
			return;

		if (!WantsDecoration())
		{
			ClearDecoration();
			return;
		}

		vector mat[4];
		GetTransform(mat);

		vector aside = mat[0].Normalized();
		vector dir = mat[2].Normalized();

		// The props follow the vanilla gate animation: the panel itself is animated by the engine, so they turn about the hinge at the same pace
		float tick = GetGame().GetTickTime();
		float step = Math.Clamp(tick - m_VPF_LastTick, 0.0, 0.25) * VPF_SWING_SPEED;
		m_VPF_LastTick = tick;

		float target = GetAnimationPhase("Wall_Gate_Rotate");
		if (!m_VPF_Props || m_VPF_Props.Count() == 0)
			m_VPF_PropAngle = target;
		else if (target > m_VPF_PropAngle)
			m_VPF_PropAngle = Math.Min(target, m_VPF_PropAngle + step);
		else
			m_VPF_PropAngle = Math.Max(target, m_VPF_PropAngle - step);

		if (m_VPF_Props && m_VPF_Props.Count() > 0 && RebuildOnStateChange() && m_VPF_DrawnState != GetDecorationState())
			ClearDecoration();

		if (m_VPF_Props && m_VPF_Props.Count() > 0)
		{
			if (m_VPF_DrawnState == GetDecorationState() && Math.AbsFloat(m_VPF_PropAngle - m_VPF_DrawnAngle) < 0.05 && vector.Distance(mat[3], m_VPF_PropPos) < 0.001 && vector.Distance(aside, m_VPF_PropAside) < 0.0005 && vector.Distance(dir, m_VPF_PropDir) < 0.0005)
				return;
		}
		else
		{
			m_VPF_Props = new array<Object>;
			BuildDecoration(m_VPF_Props);
		}

		m_VPF_DrawnAngle = m_VPF_PropAngle;
		m_VPF_DrawnState = GetDecorationState();
		m_VPF_PropPos = mat[3];
		m_VPF_PropAside = aside;
		m_VPF_PropDir = dir;
		LayoutDecoration(m_VPF_Props);
	}

	void ClearDecoration()
	{
		if (!m_VPF_Props)
			return;

		if (VPF_ClientState.s_Closing)
		{
			m_VPF_Props = null;
			return;
		}

		foreach (Object prop : m_VPF_Props)
		{
			if (prop)
				GetGame().ObjectDelete(prop);
		}

		m_VPF_Props = null;
	}

	// Deterministic pseudo random value in -1..1 so every client sees the same hand-made irregularities
	protected float DecorRandom(int index, int channel)
	{
		float seed = Math.Sin((index * 12.9898) + (channel * 78.233)) * 43758.5453;
		return ((seed - Math.Floor(seed)) * 2.0) - 1.0;
	}

	// Extra requirements on top of the config part tree
	void ApplyConstructionRules()
	{
		Construction construction = GetConstruction();
		if (!construction)
			return;

		ConstructionPart gate = construction.GetConstructionPart("wall_gate");
		if (!gate)
			return;

		array<string> required = gate.GetRequiredParts();
		array<string> extra = new array<string>;
		GetExtraGateRequirements(extra);
		foreach (string extraPart : extra)
		{
			if (required.Find(extraPart) == -1)
				required.Insert(extraPart);
		}
	}

	// Parts that must be built before the door can be hung
	void GetExtraGateRequirements(array<string> parts)
	{
	}

	// 0 = any plank, 1 = only small planks, 2 = only full planks
	int GetPlankRule()
	{
		return 0;
	}

	// Vanilla Fence refuses everything but a WoodenLog until the frame has a base, but the door frame is built from sticks (shelter slots).
	// Those are accepted here with the generic checks of the inventory item (the vanilla Fence check is skipped).
	protected bool IsFrameStickSlot(int slotId)
	{
		if (HasBase())
			return false;

		return InventorySlots.GetSlotName(slotId).IndexOf("Material_Shelter") == 0;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (IsStackUpper() && VPF_IsLockSlot(InventorySlots.GetSlotName(slotId)))
			return false;

		if (IsFrameStickSlot(slotId))
			return GetInventory().AreChildrenAccessible() && CheckAttachmentReceiveExclusion(attachment, slotId);

		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		int plankRule = GetPlankRule();
		if (plankRule != 0 && slotId == InventorySlots.GetSlotIdFromString("Material_WoodenPlanks"))
		{
			bool isSmall = attachment.IsInherited(VPF_SmallPlank);
			if (plankRule == 1 && !isSmall)
				return false;

			if (plankRule == 2 && isSmall)
				return false;
		}

		return true;
	}

	// Spawned "Built" variants build their parts straight away. Structures loaded from storage already have a base and are left alone.
	void BuildPrebuiltParts()
	{
		if (!GetConstruction() || HasBase())
			return;

		// A spawned admin piece brings its upper half along (the upper one finds the lower one under it and does not spawn another)
		if (IsStacked() && VPF_Cfg.GetFloat(GetType(), "vpfSpawnUpper", 0.0) > 0.5 && !FindStackNeighbor(-1) && !FindStackNeighbor(1))
			SpawnUpperPiece();

		array<string> parts = new array<string>;
		GetGame().ConfigGetTextArray("CfgVehicles " + GetType() + " vpfPrebuilt", parts);
		if (parts.Count() == 0)
			return;

		foreach (string partName : parts)
		{
			ConstructionPart part = GetConstruction().GetConstructionPart(partName);
			if (!part || part.IsBuilt())
				continue;

			if (part.IsBase())
				SetBaseState(true);

			RegisterPartForSync(part.GetId());
			SetPartFromSyncData(part);
		}

		SetGateState(CheckGateState());
		SynchronizeBaseState();
		UpdateNavmesh();
		UpdateVisuals();
		ApplyModelScale();
	}

	// SetOrientation and replicated transform updates reset the scale, so it is re-applied whenever the matrix does not carry it
	void ApplyModelScale()
	{
		vector scale = GetModelScale();
		vector mat[4];
		GetTransform(mat);

		if (Math.AbsFloat(mat[0].Length() - scale[0]) < 0.001 && Math.AbsFloat(mat[1].Length() - scale[1]) < 0.001 && Math.AbsFloat(mat[2].Length() - scale[2]) < 0.001)
			return;

		mat[0] = mat[0].Normalized() * scale[0];
		mat[1] = mat[1].Normalized() * scale[1];
		mat[2] = mat[2].Normalized() * scale[2];
		SetTransform(mat);
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		ApplyModelScale();
	}

	override protected void OnSynchronizedClient()
	{
		super.OnSynchronizedClient();
		ApplyModelScale();
	}

	// Opening and closing use the vanilla gate animation untouched: the object is never moved after it is placed, so the scale
	// the client has for it is not disturbed. The animation rotates the panel about the vertical axis, which is only free of
	// shear when the X and Z scales are equal (see vpfScaleX / vpfScaleZ in config.cpp).

	// Turns a prop matrix about the hinge together with the door panel
	protected void SwingMatrix(vector m[4], vector pivot, float angle)
	{
		m[0] = RotateYaw(m[0], angle);
		m[1] = RotateYaw(m[1], angle);
		m[2] = RotateYaw(m[2], angle);
		m[3] = pivot + RotateYaw(m[3] - pivot, angle);
	}

	protected vector RotateYaw(vector v, float degrees)
	{
		float rad = degrees * Math.DEG2RAD;
		float sinA = Math.Sin(rad);
		float cosA = Math.Cos(rad);
		return Vector((v[0] * cosA) + (v[2] * sinA), v[1], (v[2] * cosA) - (v[0] * sinA));
	}

	override protected ConstructionBasic CreateConstructionComponent()
	{
		m_Construction = new VPF_Construction(this);
		return m_Construction;
	}

	// Non-uniform scale of the 3.8 x 2.5 m fence panel, so it can be fitted to the opening it covers
	vector GetModelScale()
	{
		string type = GetType();
		return Vector(VPF_Cfg.GetFloat(type, "vpfScaleX", 1.0), VPF_Cfg.GetFloat(type, "vpfScaleY", 1.0), VPF_Cfg.GetFloat(type, "vpfScaleZ", 1.0));
	}

	string GetKitClassName()
	{
		return "";
	}

	override string GetConstructionKitType()
	{
		return GetKitClassName();
	}

	// Vanilla drops a kit next to the structure when the base part is built. The kit was already consumed on placement, so skip that.
	override void OnPartBuiltServer(notnull Man player, string part_name, int action_id)
	{
		m_SkipKitSpawn = true;
		super.OnPartBuiltServer(player, part_name, action_id);
		m_SkipKitSpawn = false;
	}


	override ItemBase CreateConstructionKit()
	{
		if (m_SkipKitSpawn)
			return null;

		return super.CreateConstructionKit();
	}
}

class VPF_WindowBarricade : VPF_StructureBase
{
	override int GetPlankRule()
	{
		return 1;
	}

	override string GetKitClassName()
	{
		return "VPF_WindowBarricadeKit";
	}
}

class VPF_TallBarricade : VPF_StructureBase
{
	override int GetPlankRule()
	{
		return 1;
	}

	override string GetKitClassName()
	{
		return "VPF_TallBarricadeKit";
	}
}

// One door with three variants. Which one it is follows from the layers built onto the frame: bare sticks, wood layers or metal layers.
// A door is two of these half-height pieces stacked (vpfStacked): the lower half carries the handle and the lock, the upper half follows it when it opens or closes.
class VPF_Door : VPF_StructureBase
{
	override int GetPlankRule()
	{
		return 1;
	}

	// A door cannot open into a piece that stands in its sweep. The upper half defers to the lower half, which checks the whole pair.
	override bool CanOpenFence()
	{
		if (!super.CanOpenFence())
			return false;

		if (IsStackUpper())
			return true;

		return !VPF_DoorSwing.DoorSweepBlocked(GetPosition(), GetOrientation()[0], GetType());
	}

	// The lower half that owns the handle and the lock when this is the upper half, otherwise null
	protected VPF_StructureBase GetOwningHalf()
	{
		if (!IsStackUpper())
			return null;

		return FindStackNeighbor(-1);
	}

	// The whole door is the interaction target: the upper half's handle is about 2.5 m up, so the distance is measured to the door's base instead
	override bool HasProperDistance(string selection, PlayerBase player)
	{
		if (!player)
			return false;

		VPF_StructureBase owner = GetOwningHalf();
		if (owner)
			return owner.HasProperDistance(selection, player);

		return vector.Distance(GetPosition(), player.GetPosition()) <= 2.8;
	}

	// Aiming at either half is aiming at the door, so the facing and inside checks follow the lower half
	override bool IsFacingPlayer(PlayerBase player, string selection)
	{
		VPF_StructureBase owner = GetOwningHalf();
		if (owner)
			return owner.IsFacingPlayer(player, selection);

		return super.IsFacingPlayer(player, selection);
	}

	override bool IsFacingCamera(string selection)
	{
		VPF_StructureBase owner = GetOwningHalf();
		if (owner)
			return owner.IsFacingCamera(selection);

		return super.IsFacingCamera(selection);
	}

	override bool IsPlayerInside(PlayerBase player, string selection)
	{
		VPF_StructureBase owner = GetOwningHalf();
		if (owner)
			return owner.IsPlayerInside(player, selection);

		return super.IsPlayerInside(player, selection);
	}

	// Stick door, per half panel: 4 sharpened stakes standing upright, 5 short sticks woven across them and a rope lashing where the outer stakes meet each stick
	protected const int VPF_STICK_COUNT = 4;
	protected const int VPF_BAR_COUNT = 5;
	protected const int VPF_KNOT_COUNT = 10;
	// Stick door proportions: stake thickness scale (the stick model is about 3 cm across), the gap under the stakes, and how far the woven sticks sit in front of / behind the stake centre line
	protected const float VPF_STAKE_THICKNESS = 2.5;
	protected const float VPF_STAKE_LIFT = 0.03;
	protected const float VPF_BAR_DEPTH = 0.065;

	// Fixed when the props are built, so a change of the cached stack position cannot shift the prop order before the next rebuild
	protected bool m_DrawsHandles = true;

	// Frame of the door in world space, set at the start of every layout
	protected vector m_LAx;
	protected vector m_LAy;
	protected vector m_LAz;
	protected vector m_LOrigin;
	protected vector m_LPivot;
	protected float m_LSwing;

	override string GetKitClassName()
	{
		return "VPF_DoorKit";
	}

	override bool AllowsBothSides()
	{
		return true;
	}

	override bool HasSoftSide()
	{
		return true;
	}

	override bool AllowsToolDismantle(ItemBase tool)
	{
		return VPF_IsBreachTool(tool);
	}

	// The two stick panels are one unit: lashing sticks onto the lower panel builds the upper one too, and removing the lower removes both.
	// The upper part cannot be built or dismantled by hand (build_action_type = 0 in config.cpp).
	override void OnPartBuiltServer(notnull Man player, string part_name, int action_id)
	{
		super.OnPartBuiltServer(player, part_name, action_id);

		if (part_name != "wall_base_down")
			return;

		Construction construction = GetConstruction();
		if (construction && !construction.IsPartConstructed("wall_base_up"))
			construction.BuildPartServerEx(player, "wall_base_up", action_id);
	}

	override void OnPartDismantledServer(notnull Man player, string part_name, int action_id)
	{
		super.OnPartDismantledServer(player, part_name, action_id);

		if (part_name == "wall_base_down")
		{
			Construction construction = GetConstruction();
			if (construction && construction.IsPartConstructed("wall_base_up"))
				construction.DismantlePartServerEx(player, "wall_base_up", action_id);
		}

		DropNetWithoutPanels();
	}

	// A panel shot to pieces takes the other one with it
	override void OnPartDestroyedServer(Man player, string part_name, int action_id, bool destroyed_by_connected_part = false)
	{
		super.OnPartDestroyedServer(player, part_name, action_id, destroyed_by_connected_part);

		if (part_name == "wall_base_up")
		{
			Construction construction = GetConstruction();
			if (construction && construction.IsPartConstructed("wall_base_down"))
				construction.DestroyPartServer(null, "wall_base_down", AT_DESTROY_PART, true);
		}

		DropNetWithoutPanels();
	}

	// Camo net: allowed on any door that has panels, the vanilla rule would also demand the stick panel (wall_base_up), which wooden and metal doors do not have.
	// Server owners can switch it off with the DoorCamoNets module.
	override bool GateAttachmentConditions(int slotId)
	{
		if (InventorySlots.GetSlotName(slotId) == ATTACHMENT_SLOT_CAMONET)
			return VPF_Modules.IsEnabled("DoorCamoNets") && GetDoorLook() != 0;

		return super.GateAttachmentConditions(slotId);
	}

	// Vanilla would show its own net sheet, which hangs on the back only and clips through the decoration. The nets are drawn by LayoutNets instead.
	override void UpdateAttachmentVisuals(string slot_name, bool is_locked)
	{
		super.UpdateAttachmentVisuals(slot_name, is_locked);

		if (slot_name == ATTACHMENT_SLOT_CAMONET)
			SetAnimationPhase(slot_name, 1);
	}

	// A net hangs on the panels: once the last panel is gone it falls off (vanilla only knows the stick panel)
	protected void DropNetWithoutPanels()
	{
		if (GetDoorLook() == 0)
			HandleDropAttachment(GetCamoNet());
	}

	protected bool HasNetProps()
	{
		return GetDoorLook() != 0 && VPF_Modules.IsEnabled("DoorCamoNets") && GetCamoNet() != null;
	}

	// What the client draws over the door: 1 = lashed sticks, 2 = wooden door, 3 = metal door (metal wins when the two panels differ), 0 = nothing
	protected int GetDoorLook()
	{
		Construction construction = GetConstruction();
		if (!construction)
			return 0;

		if (construction.IsPartConstructed("wall_metal_down") || construction.IsPartConstructed("wall_metal_up"))
			return 3;

		if (construction.IsPartConstructed("wall_wood_down") || construction.IsPartConstructed("wall_wood_up"))
			return 2;

		if (construction.IsPartConstructed("wall_base_down") && construction.IsPartConstructed("wall_base_up"))
			return 1;

		return 0;
	}

	override bool WantsDecoration()
	{
		return GetDoorLook() != 0;
	}

	override int GetDecorationState()
	{
		int state = GetDoorLook();
		if (HasNetProps())
			state += 10;

		if (IsStackUpper())
			state += 20;

		if (LowerLayerBuilt())
			state += 40;

		if (UpperLayerBuilt())
			state += 80;

		return state;
	}

	override bool RebuildOnStateChange()
	{
		return true;
	}

	// Prop order matters, LayoutDecoration reads them back in the same order: the look specific props first, then (lower half only) two pull handles (stick + two rope lashings each, one per face), then the nets
	override void BuildDecoration(array<Object> props)
	{
		vector origin = GetPosition();
		int look = GetDoorLook();
		m_DrawsHandles = !IsStackUpper();

		if (look == 1)
		{
			for (int i = 0; i < VPF_STICK_COUNT; i++)
				props.Insert(GetGame().CreateObjectEx("VPF_PropSharpStick", origin, ECE_LOCAL));

			for (int j = 0; j < VPF_BAR_COUNT; j++)
				props.Insert(GetGame().CreateObjectEx("VPF_PropShortStick", origin, ECE_LOCAL));

			for (int k = 0; k < VPF_KNOT_COUNT; k++)
				props.Insert(GetGame().CreateObjectEx("VPF_PropRope", origin, ECE_LOCAL));
		}
		else if (look == 2)
		{
			for (int m = 0; m < WoodExtraCount(); m++)
				props.Insert(GetGame().CreateObjectEx("VPF_PropMetalSheet", origin, ECE_LOCAL));
		}
		else if (look == 3)
		{
			for (int n = 0; n < MetalExtraCount(); n++)
				props.Insert(GetGame().CreateObjectEx("VPF_PropPlank", origin, ECE_LOCAL));
		}

		if (m_DrawsHandles)
		{
			for (int h = 0; h < 2; h++)
			{
				props.Insert(GetGame().CreateObjectEx("VPF_PropShortStick", origin, ECE_LOCAL));
				props.Insert(GetGame().CreateObjectEx("VPF_PropRope", origin, ECE_LOCAL));
				props.Insert(GetGame().CreateObjectEx("VPF_PropRope", origin, ECE_LOCAL));
			}
		}

		if (HasNetProps())
		{
			for (int w = 0; w < 2; w++)
				props.Insert(GetGame().CreateObjectEx("VPF_PropCamoNet", origin, ECE_LOCAL));
		}
	}

	// The lower layer (wall_*_down) owns the lower strap or batten, the upper layer (wall_*_up) the top one, so a half with only its first layer built does not show the top ones
	protected bool LowerLayerBuilt()
	{
		Construction construction = GetConstruction();
		if (!construction)
			return false;

		return construction.IsPartConstructed("wall_wood_down") || construction.IsPartConstructed("wall_metal_down");
	}

	protected bool UpperLayerBuilt()
	{
		Construction construction = GetConstruction();
		if (!construction)
			return false;

		return construction.IsPartConstructed("wall_wood_up") || construction.IsPartConstructed("wall_metal_up");
	}

	// Wooden straps sit at 0.17, 0.5 and 0.83 of the panel height
	protected bool WoodStrapShown(int i)
	{
		if (i == 2)
			return UpperLayerBuilt();

		return LowerLayerBuilt();
	}

	// Metal battens sit at the bottom (0.09) and the top (0.89) of the panel height
	protected bool MetalBattenShown(int i)
	{
		if (i == 1)
			return UpperLayerBuilt();

		return LowerLayerBuilt();
	}

	// Props per wooden door look: two per strap shown (one per face), plus the handle plate on the lower half
	protected int WoodExtraCount()
	{
		int count = 0;
		for (int i = 0; i < 3; i++)
		{
			if (WoodStrapShown(i))
				count += 2;
		}

		if (m_DrawsHandles)
			count += 2;

		return count;
	}

	// Props per metal door look: two per batten shown (one per face)
	protected int MetalExtraCount()
	{
		int count = 0;
		for (int i = 0; i < 2; i++)
		{
			if (MetalBattenShown(i))
				count += 2;
		}

		return count;
	}

	// Door plane facts (probed on the built wooden and metal doors): the panel is about 6 cm thick and spans z -0.028 .. 0.035, hinge at x = -0.62, free edge at x = +0.56.
	// Props sit on both faces. Prop model facts (probed): sharp stick 0.89 m long along Y starting 0.328 m below its origin, short stick 0.59 m along Z, rope lashing 0.14 x 0.12 x 0.046 m with its back on z = 0,
	// plank 1.25 x 0.049 x 0.2 m centred on its origin, metal sheet 1.34 x 0.047 x 1.25 m with its back on y = 0.
	protected vector DoorPoint(float x, float y, float z)
	{
		return m_LOrigin + (m_LAx * x) + (m_LAy * y) + (m_LAz * z);
	}

	protected void PlaceProp(Object prop, vector axisX, vector axisY, vector axisZ, vector pos)
	{
		if (!prop)
			return;

		vector placed[4];
		placed[0] = axisX;
		placed[1] = axisY;
		placed[2] = axisZ;
		placed[3] = pos;
		SwingMatrix(placed, m_LPivot, m_LSwing);
		prop.SetTransform(placed);
	}

	// A short stick laid between two points of the door plane (its long axis is local Z, the face normal stays the door normal)
	protected void PlaceBar(Object prop, vector from, vector to, float thickness)
	{
		vector span = to - from;
		float spanLength = span.Length();
		if (spanLength < 0.01)
			return;

		vector dir = span.Normalized();
		vector n = m_LAz;
		vector crossND = Vector(n[1] * dir[2] - n[2] * dir[1], n[2] * dir[0] - n[0] * dir[2], n[0] * dir[1] - n[1] * dir[0]);
		PlaceProp(prop, crossND * thickness, m_LAz * thickness, dir * (spanLength / 0.59), (from + to) * 0.5);
	}

	// A rope lashing sitting on a face: side is 1 for the front face and -1 for the back face, the spin makes every knot look different
	protected void PlaceKnot(Object prop, vector pos, float side, float knotScale, int seed)
	{
		float spin = Math.PI * DecorRandom(seed, 21);
		float cosSpin = Math.Cos(spin);
		float sinSpin = Math.Sin(spin);
		vector rightAxis = (m_LAx * cosSpin) + (m_LAy * sinSpin);
		vector upAxis = (m_LAy * cosSpin) - (m_LAx * sinSpin);
		PlaceProp(prop, rightAxis * (knotScale * 0.8), upAxis * (knotScale * 0.8), m_LAz * (knotScale * 0.55 * side), pos);
	}

	// A sheet or plank lying flat on a face: the model's thin axis becomes the door normal, its long axis stays horizontal
	protected void PlaceFlat(Object prop, vector pos, float side, float longLen, float wideLen, float thick, float srcLong, float srcWide, float srcThick)
	{
		PlaceProp(prop, m_LAx * (longLen / srcLong), m_LAz * (side * thick / srcThick), m_LAy * (-side * wideLen / srcWide), pos);
	}

	// The pull handle: a short stick held off the face by two rope lashings, on both faces of the door (lower half only), at hand height
	protected void LayoutHandles(array<Object> props, int first, float panelHeight, float halfWidth, float frontFace, float backFace)
	{
		float handleX = halfWidth - 0.11;
		float handleLow = panelHeight * 0.50;
		float handleHigh = handleLow + 0.5;

		for (int h = 0; h < 2; h++)
		{
			float side = 1.0;
			float face = frontFace;
			if (h == 1)
			{
				side = -1.0;
				face = backFace;
			}

			int baseIndex = first + (h * 3);
			float standOff = face + (side * 0.03);
			PlaceBar(props.Get(baseIndex), DoorPoint(handleX, handleLow - 0.04, standOff), DoorPoint(handleX, handleHigh + 0.04, standOff), 1.3);
			PlaceKnot(props.Get(baseIndex + 1), DoorPoint(handleX, handleLow, face), side, 1.3, h);
			PlaceKnot(props.Get(baseIndex + 2), DoorPoint(handleX, handleHigh, face), side, 1.3, h + 5);
		}
	}

	// Wooden door: three iron strap hinges on the hinge edge and, on the lower half, a plate behind the handle, on both faces
	protected void LayoutStraps(array<Object> props, float panelHeight, float halfWidth)
	{
		float strapX = (-halfWidth) + 0.27;
		int p = 0;
		for (int i = 0; i < 3; i++)
		{
			if (!WoodStrapShown(i))
				continue;

			float strapY = panelHeight * (0.17 + (0.33 * i));
			PlaceFlat(props.Get(p), DoorPoint(strapX, strapY, 0.036), 1.0, 0.54, 0.1, 0.02, 1.34, 1.25, 0.047);
			PlaceFlat(props.Get(p + 1), DoorPoint(strapX, strapY, -0.05), -1.0, 0.54, 0.1, 0.02, 1.34, 1.25, 0.047);
			p += 2;
		}

		if (!m_DrawsHandles)
			return;

		float plateX = halfWidth - 0.11;
		float plateY = (panelHeight * 0.50) + 0.25;
		PlaceFlat(props.Get(p), DoorPoint(plateX, plateY, 0.036), 1.0, 0.16, 0.58, 0.02, 1.34, 1.25, 0.047);
		PlaceFlat(props.Get(p + 1), DoorPoint(plateX, plateY, -0.05), -1.0, 0.16, 0.58, 0.02, 1.34, 1.25, 0.047);
	}

	// Metal door: a wooden batten along the top and the bottom edge on both faces, so the sheets read as nailed to a frame
	protected void LayoutBattens(array<Object> props, float panelHeight, float halfWidth)
	{
		int p = 0;
		for (int i = 0; i < 2; i++)
		{
			if (!MetalBattenShown(i))
				continue;

			float battenY = panelHeight * (0.09 + (0.80 * i));
			PlaceFlat(props.Get(p), DoorPoint(0.0, battenY, 0.036 + 0.004), 1.0, 2.0 * halfWidth, 0.14, 0.025, 1.249, 0.2, 0.049);
			PlaceFlat(props.Get(p + 1), DoorPoint(0.0, battenY, -0.03 - 0.004), -1.0, 2.0 * halfWidth, 0.14, 0.025, 1.249, 0.2, 0.049);
			p += 2;
		}
	}

	override void LayoutDecoration(array<Object> props)
	{
		vector mat[4];
		GetTransform(mat);

		// Sizes come from the configured scale, never from the matrix, because the matrix of a client object can briefly carry the engine's uniform scale
		vector scale = GetModelScale();
		m_LAx = mat[0].Normalized();
		m_LAy = mat[1].Normalized();
		m_LAz = mat[2].Normalized();
		m_LOrigin = mat[3];
		m_LSwing = VPF_SWING_SIGN * m_VPF_PropAngle;
		m_LPivot = mat[3] + (m_LAx * (VPF_HINGE_X * scale[0]));

		float panelHeight = 2.5 * scale[1];
		float halfWidth = 1.75 * scale[0];
		int look = GetDoorLook();
		int next = 0;
		float frontFace = 0.036;
		float backFace = -0.03;

		if (look == 1)
		{
			LayoutSticks(props, panelHeight, halfWidth);
			next = VPF_STICK_COUNT + VPF_BAR_COUNT + VPF_KNOT_COUNT;
			frontFace = 0.11;
			backFace = -0.11;
		}
		else if (look == 2)
		{
			LayoutStraps(props, panelHeight, halfWidth);
			next = WoodExtraCount();
			frontFace = 0.056;
			backFace = -0.05;
		}
		else if (look == 3)
		{
			LayoutBattens(props, panelHeight, halfWidth);
			next = MetalExtraCount();
		}

		if (m_DrawsHandles)
		{
			LayoutHandles(props, next, panelHeight, halfWidth, frontFace, backFace);
			next += 6;
		}

		if (HasNetProps())
			LayoutNets(props, next, panelHeight, halfWidth, frontFace + 0.1, backFace - 0.1);
	}

	// A camo net hung over each face, stretched to the panel. Net model facts (probed): a single flat sheet 3.8 x 2.3 m (x -1.9 .. 1.9, y 0.1 .. 2.4) lying on z = -0.137 of its own frame.
	// The front net is turned half a turn so its visible side faces the builder too.
	protected void LayoutNets(array<Object> props, int first, float panelHeight, float halfWidth, float frontPlane, float backPlane)
	{
		float netScaleX = ((2.0 * halfWidth) - 0.04) / 3.8;
		float netScaleY = (panelHeight - 0.14) / 2.3;
		float netBase = 0.06 - (0.1 * netScaleY);

		float netFlipX = 0.0 - netScaleX;
		float netFlipZ = 0.0 - 1.0;
		PlaceProp(props.Get(first), m_LAx * netScaleX, m_LAy * netScaleY, m_LAz, DoorPoint(0.0, netBase, backPlane + 0.137));
		PlaceProp(props.Get(first + 1), m_LAx * netFlipX, m_LAy * netScaleY, m_LAz * netFlipZ, DoorPoint(0.0, netBase, frontPlane - 0.137));
	}

	// Stick door, per half panel: sharpened stakes stand upright on the middle of the panel thickness, short sticks are woven across them (see below).
	// The stakes are shorter than the panel, so their points and feet stay inside the frame, but thick enough to read as solid timber.
	protected void LayoutSticks(array<Object> props, float panelHeight, float halfWidth)
	{
		vector ax = m_LAx;
		vector ay = m_LAy;
		vector az = m_LAz;
		vector pivot = m_LPivot;
		float swingAngle = m_LSwing;

		float edgeInset = 0.09;
		float spreadWidth = (2.0 * halfWidth) - (2.0 * edgeInset);
		float spacing = spreadWidth / (VPF_STICK_COUNT - 1);

		for (int i = 0; i < VPF_STICK_COUNT; i++)
		{
			Object stick = props.Get(i);
			if (!stick)
				continue;

			float across = (-0.5 * spreadWidth) + (i * spacing);
			float thickness = VPF_STAKE_THICKNESS + (0.12 * DecorRandom(i, 6));
			// Each stake was cut to a slightly different length; the top always ends below the frame edge
			float stakeHeight = panelHeight - VPF_STAKE_LIFT - 0.06 - (0.03 * (0.5 + (0.5 * DecorRandom(i, 1))));
			float length = stakeHeight / 0.89;

			// Random spin around the stake's own long axis so knots and bark face a different way on every stick
			float spin = Math.PI * DecorRandom(i, 12);
			float cosSpin = Math.Cos(spin);
			float sinSpin = Math.Sin(spin);

			vector stickMat[4];
			stickMat[0] = ((ax * cosSpin) + (az * sinSpin)) * thickness;
			stickMat[1] = ay * length;
			stickMat[2] = ((az * cosSpin) - (ax * sinSpin)) * thickness;
			stickMat[3] = m_LOrigin + (ax * across) + (ay * (VPF_STAKE_LIFT + (0.328 * length)));
			SwingMatrix(stickMat, pivot, swingAngle);
			stick.SetTransform(stickMat);
		}

		// Short sticks woven across the stakes: the first lies in front, the next behind, and so on. They span the whole frame width.
		int firstBar = VPF_STICK_COUNT;
		int firstKnot = VPF_STICK_COUNT + VPF_BAR_COUNT;
		float outerX = (0.5 * spreadWidth);
		for (int b = 0; b < VPF_BAR_COUNT; b++)
		{
			float side = 1.0;
			if (b % 2 == 1)
				side = -1.0;

			float barY = panelHeight * (0.10 + (0.20 * b)) + (0.008 * DecorRandom(b, 31));
			float barZ = VPF_BAR_DEPTH * side;
			PlaceBar(props.Get(firstBar + b), DoorPoint(-halfWidth + 0.03, barY, barZ), DoorPoint(halfWidth - 0.03, barY + (0.012 * DecorRandom(b, 32)), barZ), 1.8);

			// A rope lashing where each outer stake meets the stick, on the side the stick lies
			PlaceKnot(props.Get(firstKnot + (b * 2)), DoorPoint(-outerX, barY, barZ + (side * 0.025)), side, 1.3, b);
			PlaceKnot(props.Get(firstKnot + (b * 2) + 1), DoorPoint(outerX, barY, barZ + (side * 0.025)), side, 1.3, b + 7);
		}
	}
}
