// Standalone sandbag wall. A fence frame carries the collision, build state and hit points; the client draws the vanilla sandbag
// roadblock model over it, scaled to the configured size (vpfProp* values in config.cpp). One script class serves both heights:
// the Low variant is built with only the lower panel, the High variant with both panels.
class VPF_SandbagWall : VPF_StructureBase
{
	protected const float AIM_MARGIN = 0.1;

	protected bool m_VPF_TakenDown = false;

	override bool AllowsBothSides()
	{
		return true;
	}

	// No soft side: the wall can be taken down from anywhere around it
	override bool AllowsAnyPosition()
	{
		return true;
	}

	// Kit only: nothing is built by hand, and the vanilla posts of the frame stay out of sight and out of the way
	override bool CanBuildStructurePart(string partName)
	{
		return false;
	}

	override bool HidesFramePosts()
	{
		return true;
	}

	// The cursor always names the whole piece. Otherwise the prompt would read "Lower Frame" or "Upper Frame" depending on which invisible fence part the ray happens to hit behind the drawn model.
	override bool ShowZonesHealth()
	{
		return false;
	}

	// One take-down action for the whole wall: whatever part the cursor is on, the shovel is offered for the lower panel
	// (taking it down folds the entire wall). The upper panel and the frame post are never offered on their own.
	override bool HasCustomDismantleOrder()
	{
		return true;
	}

	override bool IsDismantleBlocked(string partName)
	{
		return partName != "wall_base_down";
	}

	override string GetDismantlePartAlias(string partName)
	{
		return "wall_base_down";
	}

	override string GetKitClassName()
	{
		if (GetConstruction() && GetConstruction().IsPartConstructed("wall_base_up"))
			return "VPF_SandbagHighKit";

		return "VPF_SandbagLowKit";
	}

	// Taking down any part with a shovel folds the whole wall into a kit again. The kit matches what was standing.
	override void OnPartDismantledServer(notnull Man player, string part_name, int action_id)
	{
		if (m_VPF_TakenDown)
			return;

		m_VPF_TakenDown = true;

		SpawnTakenDownKit(part_name);

		super.OnPartDismantledServer(player, part_name, action_id);

		if (part_name != "base")
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(DestroyConstruction, 200, false);
	}

	// The kit matches what was standing
	protected void SpawnTakenDownKit(string part_name)
	{
		string kitClass = "VPF_SandbagLowKit";
		if (part_name == "wall_base_up" || GetKitClassName() == "VPF_SandbagHighKit")
			kitClass = "VPF_SandbagHighKit";

		GetGame().CreateObjectEx(kitClass, GetPosition(), ECE_PLACE_ON_SURFACE);
	}

	// Losing the upper half leaves a low wall, losing the lower half brings the whole thing down
	override void OnPartDestroyedServer(Man player, string part_name, int action_id, bool destroyed_by_connected_part = false)
	{
		super.OnPartDestroyedServer(player, part_name, action_id, destroyed_by_connected_part);

		if (part_name == "wall_base_down")
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(DestroyConstruction, 200, false);
	}

	override bool WantsDecoration()
	{
		Construction construction = GetConstruction();
		return construction && construction.IsPartConstructed("wall_base_down");
	}

	override int GetDecorationState()
	{
		Construction construction = GetConstruction();
		if (construction && construction.IsPartConstructed("wall_base_up"))
			return 1;

		return 0;
	}

	override void BuildDecoration(array<Object> props)
	{
		props.Insert(GetGame().CreateObjectEx("VPF_PropSandbagLong", GetPosition(), ECE_LOCAL));
	}

	// The take-down prompt belongs to the drawn sandbags: the same box LayoutDecoration fills, with a little slack
	override bool IsAimOnVisiblePart(vector hitPosition)
	{
		string type = GetType();
		float thickness = VPF_Cfg.GetFloat(type, "vpfPropThickness", 0.85);
		float shift = VPF_Cfg.GetFloat(type, "vpfPropShift", 0.0);
		float height = VPF_Cfg.GetFloat(type, "vpfPropHeightLow", 1.05);
		if (GetDecorationState() == 1)
			height = VPF_Cfg.GetFloat(type, "vpfPropHeightHigh", 2.12);

		return IsInsideFootprint(hitPosition, VPF_Cfg.GetFloat(type, "vpfPropLength", 3.5) * 0.5, shift - (thickness * 0.5), shift + (thickness * 0.5), height);
	}

	// Box in the piece's own axes: x along the wall, z across it, y up from the origin
	protected bool IsInsideFootprint(vector hitPosition, float halfLength, float zMin, float zMax, float height)
	{
		vector mat[4];
		GetTransform(mat);
		vector offset = hitPosition - mat[3];
		float x = vector.Dot(offset, mat[0].Normalized());
		float y = vector.Dot(offset, mat[1].Normalized());
		float z = vector.Dot(offset, mat[2].Normalized());

		return Math.AbsFloat(x) <= halfLength + AIM_MARGIN && z >= zMin - AIM_MARGIN && z <= zMax + AIM_MARGIN && y >= -AIM_MARGIN && y <= height + AIM_MARGIN;
	}

	// Fits the model to the configured length, thickness and height whatever its own size is (measured from its bounding box)
	// and stands it on the ground in the middle of the wall. The model's long axis is lined up with the length of the wall.
	override void LayoutDecoration(array<Object> props)
	{
		Object prop = props.Get(0);
		if (!prop)
			return;

		string type = GetType();

		// Bounding box of Roadblock_Bags_Long.p3d, read from the model header
		vector boundsMin = Vector(-0.398, -0.502, -1.683);
		vector boundsMax = Vector(0.365, 1.973, 1.700);

		float sizeX = boundsMax[0] - boundsMin[0];
		float sizeY = boundsMax[1] - boundsMin[1];
		float sizeZ = boundsMax[2] - boundsMin[2];

		float targetLength = VPF_Cfg.GetFloat(type, "vpfPropLength", 3.5);
		float targetThickness = VPF_Cfg.GetFloat(type, "vpfPropThickness", 0.85);
		float targetHeight = VPF_Cfg.GetFloat(type, "vpfPropHeightLow", 1.05);
		if (GetDecorationState() == 1)
			targetHeight = VPF_Cfg.GetFloat(type, "vpfPropHeightHigh", 2.12);

		float shift = VPF_Cfg.GetFloat(type, "vpfPropShift", 0.0);
		float sink = VPF_Cfg.GetFloat(type, "vpfPropSink", 0.03);

		vector mat[4];
		GetTransform(mat);
		vector ax = mat[0].Normalized();
		vector ay = mat[1].Normalized();
		vector az = mat[2].Normalized();

		vector propMat[4];
		float centerX = (boundsMin[0] + boundsMax[0]) * 0.5;
		float centerZ = (boundsMin[2] + boundsMax[2]) * 0.5;

		if (sizeZ >= sizeX)
		{
			// Long axis is the model's Z: turn the model a quarter so Z runs along the wall (X then points to -az to stay right-handed)
			propMat[0] = az * (-1.0 * targetThickness / sizeX);
			propMat[1] = ay * (targetHeight / sizeY);
			propMat[2] = ax * (targetLength / sizeZ);
		}
		else
		{
			propMat[0] = ax * (targetLength / sizeX);
			propMat[1] = ay * (targetHeight / sizeY);
			propMat[2] = az * (targetThickness / sizeZ);
		}

		propMat[3] = mat[3] + (az * shift) - (ay * sink) - (propMat[0] * centerX) - (propMat[1] * boundsMin[1]) - (propMat[2] * centerZ);
		prop.SetTransform(propMat);
	}
}
