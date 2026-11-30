// A plank board nailed over any part of a wall or gap (module PlankByPlankBoarding). It reuses the sandbag wall machinery: a tiny prebuilt fence frame
// carries collision, hit points and the dismantle action, and one client-side plank prop draws it. Taking it down returns the kit.
class VPF_PlankBoard : VPF_SandbagWall
{
	// Bounding box of the plank prop (Single_plank.p3d, probed): 1.25 long (x), 0.049 thick (y), 0.2 wide (z), centred on its origin
	protected const float PLANK_LENGTH = 1.25;
	protected const float PLANK_THICK = 0.049;
	protected const float PLANK_WIDTH = 0.2;

	override string GetKitClassName()
	{
		return "VPF_NailedSmallPlankBoardKit";
	}

	override protected void SpawnTakenDownKit(string part_name)
	{
		GetGame().CreateObjectEx(GetKitClassName(), GetPosition(), ECE_PLACE_ON_SURFACE);
	}

	// A nailed plank comes off with a crowbar or any axe as well as the shovel of the sandbag walls
	override bool AllowsToolDismantle(ItemBase tool)
	{
		return tool.IsKindOf("Crowbar") || tool.IsKindOf("Hatchet") || tool.IsKindOf("WoodAxe") || tool.IsKindOf("FirefighterAxe");
	}

	// The wall side of the board (local +z) is the soft side: it cannot be taken down from there, except with a breaching tool when the server allows it
	override bool HasSoftSide()
	{
		return true;
	}

	override int GetDecorationState()
	{
		return 0;
	}

	override bool IsAimOnVisiblePart(vector hitPosition)
	{
		string type = GetType();
		return IsInsideFootprint(hitPosition, VPF_Cfg.GetFloat(type, "vpfPropLength", 0.8) * 0.5, 0.0 - VPF_Cfg.GetFloat(type, "vpfPropThickness", 0.035), 0.0, VPF_Cfg.GetFloat(type, "vpfPropWidth", 0.18));
	}

	override void BuildDecoration(array<Object> props)
	{
		props.Insert(GetGame().CreateObjectEx("VPF_PropPlank", GetPosition(), ECE_LOCAL));
	}

	// The plank lies on the wall side of the collision slab, which extends from the origin toward the builder (local -z). Local x is the length, y the height of the slab.
	override void LayoutDecoration(array<Object> props)
	{
		Object prop = props.Get(0);
		if (!prop)
			return;

		string type = GetType();
		float length = VPF_Cfg.GetFloat(type, "vpfPropLength", 0.8);
		float thick = VPF_Cfg.GetFloat(type, "vpfPropThickness", 0.035);
		float width = VPF_Cfg.GetFloat(type, "vpfPropWidth", 0.18);

		vector mat[4];
		GetTransform(mat);
		vector ax = mat[0].Normalized();
		vector ay = mat[1].Normalized();
		vector az = mat[2].Normalized();

		// The model's long axis runs along the wall, its thin axis along the wall normal and its wide axis up
		vector propMat[4];
		propMat[0] = ax * (length / PLANK_LENGTH);
		propMat[1] = az * (thick / PLANK_THICK);
		propMat[2] = ay * (0.0 - (width / PLANK_WIDTH));
		propMat[3] = mat[3] + (ay * (width * 0.5)) - (az * (thick * 0.5));
		prop.SetTransform(propMat);
	}
}

// The full-plank version, same behaviour at the size of a whole plank
class VPF_PlankBoardLarge : VPF_PlankBoard
{
	override string GetKitClassName()
	{
		return "VPF_NailedPlankBoardKit";
	}
}
