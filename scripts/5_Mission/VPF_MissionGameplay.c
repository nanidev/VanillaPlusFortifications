modded class MissionGameplay
{
	override void OnInit()
	{
		VPF_ClientState.s_Closing = false;
		super.OnInit();
	}

	// Replicated structures only carry a uniform scale and EOnFrame never fires on them, so their non-uniform scale is restored here every frame
	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);
		VPF_ClientState.Update();
		VPF_TrapClientState.Update();
	}

	// The engine frees every local entity while the world unloads, so structures must not touch their decoration props after this point
	override void OnMissionFinish()
	{
		VPF_ClientState.s_Closing = true;
		super.OnMissionFinish();
	}
}
