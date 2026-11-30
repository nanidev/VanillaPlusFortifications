// Pieces drawn by client props (sandbag walls, plank boards) answer a dismantle request on any part of their fence frame, so the cursor
// has to be on the drawn model for the prompt to appear. Only the prompt is filtered; the server trusts the client for it.
modded class ActionDismantlePart
{
	override protected bool DismantleCondition(PlayerBase player, ActionTarget target, ItemBase item, bool camera_check)
	{
		if (camera_check && !GetGame().IsDedicatedServer() && target)
		{
			VPF_StructureBase structure = VPF_StructureBase.Cast(target.GetObject());
			if (structure && !structure.IsAimOnVisiblePart(target.GetCursorHitPos()))
				return false;
		}

		return super.DismantleCondition(player, target, item, camera_check);
	}
}
