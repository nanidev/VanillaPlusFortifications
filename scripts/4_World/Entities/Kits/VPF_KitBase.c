class VPF_KitBase : Inventory_Base
{
	override bool CanBePlaced(Man player, vector position)
	{
		if (!VPF_Modules.IsEnabled(GetModuleId()))
			return false;

		PlayerBase pb = PlayerBase.Cast(player);
		if (!GetGame().IsDedicatedServer() && pb && pb.GetHologramLocal() && pb.GetHologramLocal().IsColliding())
			return false;

		// Ground pieces are fully validated by the hologram (vanilla collision checks), the server trusts the placing client
		if (RequiresGroundOnly())
			return true;

		// Wall-mounted kits are validated by the hologram wall raycast, not by vanilla ground checks
		if (RequiresWallOrFrame() || VPFConfig.Get().Placement.AllowBuildInsideBuildings)
			return true;

		return super.CanBePlaced(player, position);
	}

	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);

		if (!GetGame().IsServer())
			return;

		string structureClass = GetDeployedStructureClass();
		if (structureClass != "")
		{
			// Server backstop for the hologram check. The kit is kept so the player can place it elsewhere.
			if (PlacementBlockedBySwing(position, orientation[0]))
			{
				PlayerBase placer = PlayerBase.Cast(player);
				if (placer)
					placer.MessageStatus("Too close to a door: keep the door's swing clear.");
				return;
			}

			// Same creation sequence as the vanilla fence kit. The exact hologram pose is applied afterwards so upper-floor pieces stay where they were aimed.
			Object obj = GetGame().CreateObjectEx(structureClass, position, ECE_PLACE_ON_SURFACE);
			if (obj)
			{
				obj.SetPosition(position);
				obj.SetOrientation(orientation);
				obj.Update();

				// SetOrientation drops the model scale, so apply it again once the final pose is set
				VPF_StructureBase structure = VPF_StructureBase.Cast(obj);
				if (structure)
				{
					structure.ApplyModelScale();

					// Stacked structures (doorway barricade, door) are two half-height frames, one on top of the other
					if (structure.IsStacked())
						structure.SpawnUpperPiece();
				}
			}
		}

		ConsumeAfterPlacement();
	}

	void ConsumeAfterPlacement()
	{
		DeleteSafe();
	}

	// Only the door kit is a door, so only it checks its own swing
	bool PlacesDoor()
	{
		return false;
	}

	bool PlacementBlockedBySwing(vector position, float yaw)
	{
		return VPF_DoorSwing.PlacementBlocked(GetDeployedStructureClass(), PlacesDoor(), position, yaw);
	}

	// Structure this kit deploys
	string GetDeployedStructureClass()
	{
		return "";
	}

	string GetPlacementGhostClass()
	{
		string structureClass = GetDeployedStructureClass();
		if (structureClass == "")
			return "";

		return structureClass + "Ghost";
	}

	vector GetPlacementScale()
	{
		string type = GetDeployedStructureClass();
		return Vector(VPF_Cfg.GetFloat(type, "vpfScaleX", 1.0), VPF_Cfg.GetFloat(type, "vpfScaleY", 1.0), VPF_Cfg.GetFloat(type, "vpfScaleZ", 1.0));
	}

	// The hologram model is a 4.1 x 0.83 m pile of planks, so it is stretched to fill the full 3.8 x 2.5 m panel of the finished structure.
	// A stacked structure is two panels high.
	vector GetPlacementGhostScale()
	{
		vector scale = GetPlacementScale();
		float stack = 1.0;
		if (VPF_Cfg.GetFloat(GetDeployedStructureClass(), "vpfStacked", 0.0) > 0.5)
			stack = 2.0;

		return Vector(scale[0] * 0.92, scale[1] * 3.0 * stack, scale[2]);
	}

	// Distance of the model origin from the wall surface
	float GetPlacementWallOffset()
	{
		return VPF_Cfg.GetFloat(GetDeployedStructureClass(), "vpfWallOffset", 0.05);
	}

	float GetPlacementHalfHeight()
	{
		return VPF_Cfg.GetFloat(GetDeployedStructureClass(), "vpfHalfHeight", 1.0);
	}

	// Height of the bottom edge, sunk slightly into the floor so the model does not float. hitY is where the wall was aimed at, feetY is the player's floor level.
	float GetPlacementBaseY(float hitY, float feetY)
	{
		return feetY - GetPlacementSink();
	}

	float GetPlacementSink()
	{
		return 0.08;
	}

	// True when the aimed point should also be centered between the sill and the lintel of the opening
	bool CentersVerticallyInOpening()
	{
		return false;
	}

	// False for pieces that go exactly where the crosshair points, even across a gap
	bool CentersHorizontallyInOpening()
	{
		return true;
	}

	// True for pieces the mouse wheel tilts in the plane of the wall (a plank can lie flat, stand upright or run diagonally) instead of turning them
	bool UsesWheelAsRoll()
	{
		return false;
	}

	bool RequiresWallOrFrame()
	{
		return true;
	}

	// True for pieces that may not hang in an opening unless both of their ends rest against something solid (planks)
	bool RequiresSupportedSpan()
	{
		return false;
	}

	// Standalone pieces that stand on the ground (sandbag walls): no wall snapping, upright on slopes, collision checked against the real footprint
	bool RequiresGroundOnly()
	{
		return false;
	}

	// Footprint of a ground piece: size (length along its x axis, height of the tested volume, depth) and how far its middle lies along local z from the origin
	void GetPlacementFootprint(out vector size, out float shift)
	{
		size = Vector(1.0, 0.7, 1.0);
		shift = 0.0;
	}

	// Module toggle in Config.json (see VPF_Modules.IsEnabled). Disabled modules can neither be crafted nor placed.
	string GetModuleId()
	{
		return "";
	}

	override bool IsBasebuildingKit()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
}

class VPF_WindowBarricadeKit : VPF_KitBase
{
	override string GetDeployedStructureClass()
	{
		return "VPF_WindowBarricade";
	}

	override string GetModuleId()
	{
		return "WindowBarricades";
	}

	override bool CentersVerticallyInOpening()
	{
		return true;
	}

	// Centered on the crosshair (the window opening), but never below the floor
	override float GetPlacementBaseY(float hitY, float feetY)
	{
		return Math.Max(feetY - GetPlacementSink(), hitY - GetPlacementHalfHeight());
	}
}

class VPF_TallBarricadeKit : VPF_KitBase
{
	override string GetDeployedStructureClass()
	{
		return "VPF_TallBarricade";
	}

	override string GetModuleId()
	{
		return "WindowBarricades";
	}
}

class VPF_DoorKit : VPF_KitBase
{
	override string GetDeployedStructureClass()
	{
		return "VPF_Door";
	}

	override bool PlacesDoor()
	{
		return true;
	}

	override string GetModuleId()
	{
		return "PrimitiveDoors";
	}
}

// Standalone sandbag walls: ground only, never on walls or frames
class VPF_SandbagLowKit : VPF_KitBase
{
	override string GetDeployedStructureClass()
	{
		return "VPF_SandbagWallLow";
	}

	override string GetModuleId()
	{
		return "LowSandbagWall";
	}

	override bool RequiresWallOrFrame()
	{
		return false;
	}

	override bool RequiresGroundOnly()
	{
		return true;
	}

	override void GetPlacementFootprint(out vector size, out float shift)
	{
		string type = GetDeployedStructureClass();
		size = Vector(VPF_Cfg.GetFloat(type, "vpfPropLength", 3.3), 0.7, VPF_Cfg.GetFloat(type, "vpfPropThickness", 0.8));
		shift = VPF_Cfg.GetFloat(type, "vpfPropShift", 0.0);
	}

	override vector GetPlacementGhostScale()
	{
		vector scale = GetPlacementScale();
		return Vector(scale[0] * 0.92, scale[1] * 1.5, VPF_Cfg.GetFloat(GetDeployedStructureClass(), "vpfGhostScaleZ", scale[2]));
	}
}

class VPF_SandbagHighKit : VPF_SandbagLowKit
{
	override string GetDeployedStructureClass()
	{
		return "VPF_SandbagWallHigh";
	}

	override string GetModuleId()
	{
		return "HighSandbagWall";
	}

	override vector GetPlacementGhostScale()
	{
		vector scale = GetPlacementScale();
		return Vector(scale[0] * 0.92, scale[1] * 3.0, VPF_Cfg.GetFloat(GetDeployedStructureClass(), "vpfGhostScaleZ", scale[2]));
	}
}
