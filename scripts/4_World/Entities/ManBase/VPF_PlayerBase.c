modded class PlayerBase
{
	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (rpc_type == VPFRPC.RPC_VPF_SYNC_CONFIG)
		{
			if (!GetGame().IsDedicatedServer())
			{
				int chunkCount;
				if (ctx.Read(chunkCount) && chunkCount > 0 && chunkCount < 64)
				{
					string json = "";
					bool complete = true;
					for (int i = 0; i < chunkCount; i++)
					{
						string chunk;
						if (!ctx.Read(chunk))
						{
							complete = false;
							break;
						}
						json += chunk;
					}

					if (complete)
					{
						VPFConfigData cfg = new VPFConfigData();
						JsonFileLoader<VPFConfigData>.JsonLoadData(json, cfg);
						VPFConfig.SetConfig(cfg);
					}
				}
			}
			return;
		}

		super.OnRPC(sender, rpc_type, ctx);
	}
}
