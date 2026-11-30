// Plank boarding kits (module PlankByPlankBoarding). A kit is a plank with nails already hammered through it; placing it nails the plank over any part of a wall or gap.
// The small kit is a sawn small plank, the big one a full plank. Sizes of the ghost and the placed board come from the structure's config class.
class VPF_PlankBoardKitBase : VPF_KitBase
{
	override string GetModuleId()
	{
		return "PlankByPlankBoarding";
	}

	override bool UsesWheelAsRoll()
	{
		return true;
	}

	override bool CentersHorizontallyInOpening()
	{
		return false;
	}

	override bool RequiresSupportedSpan()
	{
		return true;
	}

	// The plank lands where the crosshair is, its middle at the aimed height
	override float GetPlacementBaseY(float hitY, float feetY)
	{
		return hitY - GetPlacementHalfHeight();
	}

	override vector GetPlacementGhostScale()
	{
		string type = GetDeployedStructureClass();
		return Vector(VPF_Cfg.GetFloat(type, "vpfGhostScaleX", 0.2), VPF_Cfg.GetFloat(type, "vpfGhostScaleY", 0.22), VPF_Cfg.GetFloat(type, "vpfGhostScaleZ", 0.12));
	}
}

class VPF_NailedSmallPlankBoardKit : VPF_PlankBoardKitBase
{
	protected const float VPF_PLANK_SCALE = 0.55;

	override void EEInit()
	{
		super.EEInit();
		VPF_ApplyScale();
	}

	// The engine drops the scale when the item is moved, so it is applied again after each move
	override void OnItemLocationChanged(EntityAI old_owner, EntityAI new_owner)
	{
		super.OnItemLocationChanged(old_owner, new_owner);
		VPF_ApplyScale();
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(VPF_ApplyScale, 200);
	}

	protected void VPF_ApplyScale()
	{
		if (Math.AbsFloat(GetScale() - VPF_PLANK_SCALE) > 0.001)
			SetScale(VPF_PLANK_SCALE);
	}

	override string GetDeployedStructureClass()
	{
		return "VPF_PlankBoard";
	}
}

class VPF_NailedPlankBoardKit : VPF_PlankBoardKitBase
{
	override string GetDeployedStructureClass()
	{
		return "VPF_PlankBoardLarge";
	}
}
