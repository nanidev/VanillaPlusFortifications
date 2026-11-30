modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		VPFConfig.Load();
		Print("[VPF] Vanilla+ Modular Fortifications initialized. Support the author: https://ko-fi.com/nanidev");
	}

	// Sync only after the client is ready, never during InvokeOnConnect (corrupts PlayerBase on client)
	override void OnClientReadyEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReadyEvent(identity, player);

		if (player && identity)
		{
			string jsonStr = JsonFileLoader<VPFConfigData>.JsonMakeData(VPFConfig.Get());
			jsonStr.Replace("\r", "");
			jsonStr.Replace("\n", "");
			jsonStr.Replace("\t", "");
			jsonStr.Replace(" ", "");
			// A single string over about 1000 characters is rejected by the client as corrupted, so the JSON travels in pieces
			int chunkSize = 400;
			int jsonLength = jsonStr.Length();
			int chunkCount = (jsonLength + chunkSize - 1) / chunkSize;
			ScriptRPC rpc = new ScriptRPC();
			rpc.Write(chunkCount);
			for (int i = 0; i < chunkCount; i++)
			{
				int start = i * chunkSize;
				int len = Math.Min(chunkSize, jsonLength - start);
				rpc.Write(jsonStr.Substring(start, len));
			}
			rpc.Send(player, VPFRPC.RPC_VPF_SYNC_CONFIG, true, identity);
		}
	}
}
