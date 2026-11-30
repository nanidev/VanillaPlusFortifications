// A plank sawn into short boards. In config it is a WoodenPlank, so it fits the vanilla plank material slot and keeps the vanilla hand animations.
// Barricades and doors take it as material; with the PlankByPlankBoarding module on it is also an ingredient of the Nailed Small Plank Board kit.
class VPF_SmallPlank : WoodenPlank
{
	protected const float VPF_PLANK_SCALE = 0.55;

	override void EEInit()
	{
		super.EEInit();
		VPF_ApplyScale();
	}

	// The engine drops the scale whenever the item is picked up, put in the hands or dropped, so it is applied again after each move
	override void OnItemLocationChanged(EntityAI old_owner, EntityAI new_owner)
	{
		super.OnItemLocationChanged(old_owner, new_owner);
		VPF_ApplyScale();

		if (GetGame().IsDedicatedServer())
			return;

		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(VPF_ApplyScale);
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(VPF_ApplyScale, 200);
	}

	override void EEDelete(EntityAI parent)
	{
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(VPF_ApplyScale);
		super.EEDelete(parent);
	}

	protected void VPF_ApplyScale()
	{
		if (Math.AbsFloat(GetScale() - VPF_PLANK_SCALE) > 0.001)
			SetScale(VPF_PLANK_SCALE);
	}
}
