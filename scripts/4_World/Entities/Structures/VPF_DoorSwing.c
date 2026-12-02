// Clear space around every VPF door. A leaf swings about its hinge through 100 degrees on either face, so no other VPF piece may stand
// in that sector, and no door or piece is placed where it would enter the sector of a door that is already standing.
class VPF_DoorSwing
{
	// Hinge on the door's local x axis, in units of the door scale. Same value as VPF_StructureBase.VPF_HINGE_X
	static const float HINGE_X = -1.94;
	// Half the leaf width measured from the panel centre, in units of the door scale
	static const float LEAF_HALF = 1.75;
	// Opening angle of the leaf, degrees on each face
	static const float SWEEP_DEG = 100.0;
	// Reach of a blocking piece, in units of its own scale (about half the diagonal of the 3.8 x 2.5 m panel)
	static const float BLOCKER_REACH = 2.3;
	// Pieces nearer the wall plane than this (metres) are set into the wall and never enter the sweep
	static const float WALL_PLANE = 0.3;
	// Pieces this close to the door's own column (its stacked half) are not blockers
	static const float SAME_COLUMN = 0.3;
	// Search radius around a door or piece in metres, larger than any sweep plus blocker reach
	static const float SEARCH_RADIUS = 6.0;

	// Height of a piece in metres: one 2.5 m fence panel at its vertical scale, two when it is stacked. The origin is the bottom edge.
	static float HeightOf(string type, vector scale)
	{
		float halves = 1.0;
		if (VPF_Cfg.GetFloat(type, "vpfStacked", 0.0) > 0.5)
			halves = 2.0;

		return 2.5 * scale[1] * halves;
	}

	static vector ScaleOf(string type)
	{
		return Vector(VPF_Cfg.GetFloat(type, "vpfScaleX", 1.0), VPF_Cfg.GetFloat(type, "vpfScaleY", 1.0), VPF_Cfg.GetFloat(type, "vpfScaleZ", 1.0));
	}

	// Distance from a point to the swept sector of a leaf. The point is given as u along the closed leaf and v out of the wall plane (v >= 0).
	static float SectorDistance(float u, float v, float reach)
	{
		if (Math.Atan2(v, u) * Math.RAD2DEG <= SWEEP_DEG)
			return Math.Max(0.0, Math.Sqrt((u * u) + (v * v)) - reach);

		float rad = SWEEP_DEG * Math.DEG2RAD;
		float tipU = Math.Cos(rad) * reach;
		float tipV = Math.Sin(rad) * reach;
		float t = Math.Clamp(((u * tipU) + (v * tipV)) / (reach * reach), 0.0, 1.0);
		float du = u - (t * tipU);
		float dv = v - (t * tipV);
		return Math.Sqrt((du * du) + (dv * dv));
	}

	// True when a piece of blockerType at blockerPos stands in the sweep of a door of doorType whose origin is doorPos and whose yaw is yaw
	static bool BlocksSwing(vector doorPos, float yaw, string doorType, vector blockerPos, string blockerType)
	{
		vector doorScale = ScaleOf(doorType);
		vector blockerScale = ScaleOf(blockerType);

		vector flat = blockerPos - doorPos;
		flat[1] = 0;
		if (flat.Length() < SAME_COLUMN)
			return false;

		if (blockerPos[1] >= doorPos[1] + HeightOf(doorType, doorScale) || blockerPos[1] + HeightOf(blockerType, blockerScale) <= doorPos[1])
			return false;

		// Same yaw convention as the rest of the mod: local x is (cos, 0, -sin), local z is (sin, 0, cos)
		float yawRad = yaw * Math.DEG2RAD;
		vector ax = Vector(Math.Cos(yawRad), 0, 0.0 - Math.Sin(yawRad));
		vector az = Vector(Math.Sin(yawRad), 0, Math.Cos(yawRad));
		vector hinge = doorPos + (ax * HINGE_X * doorScale[0]);
		float reach = (LEAF_HALF - HINGE_X) * doorScale[0];

		vector rel = blockerPos - hinge;
		rel[1] = 0;
		float v = Math.AbsFloat(rel * az);
		if (v < WALL_PLANE)
			return false;

		return SectorDistance(rel * ax, v, reach) <= (BLOCKER_REACH * blockerScale[0]);
	}

	// True when a VPF piece already stands in the sweep of a door of doorType placed at pos with yaw
	static bool DoorSweepBlocked(vector pos, float yaw, string doorType)
	{
		array<Object> found = new array<Object>;
		array<CargoBase> proxies = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(pos, SEARCH_RADIUS, found, proxies);

		foreach (Object obj : found)
		{
			VPF_StructureBase other = VPF_StructureBase.Cast(obj);
			if (other && BlocksSwing(pos, yaw, doorType, other.GetPosition(), other.GetType()))
				return true;
		}

		return false;
	}

	// True when a piece of pieceType placed at pos would stand in the sweep of a door already built nearby
	static bool InDoorSweep(vector pos, string pieceType)
	{
		array<Object> found = new array<Object>;
		array<CargoBase> proxies = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(pos, SEARCH_RADIUS, found, proxies);

		foreach (Object obj : found)
		{
			// The upper half of a door is checked through its lower half, which carries the whole sweep
			VPF_Door door = VPF_Door.Cast(obj);
			if (!door || door.IsStackUpper())
				continue;

			if (BlocksSwing(door.GetPosition(), door.GetOrientation()[0], door.GetType(), pos, pieceType))
				return true;
		}

		return false;
	}

	// Placement rule shared by the hologram and the server: a door must have its own sweep clear, and no piece may stand in a door's sweep
	static bool PlacementBlocked(string pieceType, bool isDoor, vector pos, float yaw)
	{
		if (isDoor && DoorSweepBlocked(pos, yaw, pieceType))
			return true;

		return InDoorSweep(pos, pieceType);
	}
}
