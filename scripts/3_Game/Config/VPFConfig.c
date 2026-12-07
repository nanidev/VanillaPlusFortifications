class VPFModulesConfig
{
	bool EnablePrimitiveDoors = true;
	bool EnableReinforcedDoors = true;
	bool EnableWindowBarricades = true;
	bool EnablePlankByPlankBoarding = true;
	bool EnableLowSandbagWall = true;
	bool EnableHighSandbagWall = true;
	bool EnableSpikeTrap = true;
	bool EnableDoorCamoNets = true;
}

// Every prop is a module: add one bool above, one case in VPF_Modules.IsEnabled and return its id from the kit's GetModuleId()
class VPF_Modules
{
	static bool IsEnabled(string moduleId)
	{
		VPFModulesConfig m = VPFConfig.Get().Modules;

		if (moduleId == "PrimitiveDoors")
			return m.EnablePrimitiveDoors;
		if (moduleId == "ReinforcedDoors")
			return m.EnableReinforcedDoors;
		if (moduleId == "WindowBarricades")
			return m.EnableWindowBarricades;
		if (moduleId == "PlankByPlankBoarding")
			return m.EnablePlankByPlankBoarding;
		if (moduleId == "LowSandbagWall")
			return m.EnableLowSandbagWall;
		if (moduleId == "HighSandbagWall")
			return m.EnableHighSandbagWall;
		if (moduleId == "SpikeTrap")
			return m.EnableSpikeTrap;
		if (moduleId == "DoorCamoNets")
			return m.EnableDoorCamoNets;

		return true;
	}
}

class VPFSpikeTrapConfig
{
	bool AffectPlayers = true;
	bool AffectZombies = true;
	bool AffectAnimals = true;
	bool AffectVehicles = true;
	float PlayerHealthDamage = 8;
	float PlayerLegDamage = 12;
	float PlayerShockDamage = 8;
	bool CauseBleeding = true;
	// Chance (0..1) that a hit opens a cut, only used when CauseBleeding is on
	float BleedChance = 0.2;
	float CreatureDamage = 25;
	// Health lost by the trap every time it hurts something (full health is 3000 in config.cpp)
	float WearPerHit = 100;
	float HitCooldownSeconds = 1.5;
}

class VPFPlacementConfig
{
	bool AllowBuildInsideBuildings = true;
	bool RelaxCollisionChecksInsideBuildings = true;
}

class VPFBalanceConfig
{
	// Doors only: true lets players with an axe or crowbar take a door down from its soft (exposed) side. False blocks all work from that side.
	bool AllowExternalDismantle = false;
}

class VPFCraftingConfig
{
	ref array<string> SmallPlankTools = {"HandSaw", "Hacksaw"};
}

class VPFConfigData
{
	int ConfigVersion = 6;
	ref VPFModulesConfig Modules = new VPFModulesConfig();
	ref VPFPlacementConfig Placement = new VPFPlacementConfig();
	ref VPFCraftingConfig Crafting = new VPFCraftingConfig();
	ref VPFSpikeTrapConfig SpikeTrap = new VPFSpikeTrapConfig();
	// Structure health is defined by the DamageSystem in config.cpp, not here
	ref VPFBalanceConfig RaidingAndBalance = new VPFBalanceConfig();
}

class VPFConfig
{
	protected static ref VPFConfigData m_Instance;
	protected static const string CONFIG_DIR = "$profile:VanillaPlusFortifications";
	protected static const string CONFIG_PATH = "$profile:VanillaPlusFortifications/Config.json";

	static VPFConfigData Get()
	{
		if (!m_Instance)
		{
			// Clients run on defaults until the server sends its config, and never touch their own profile
			if (GetGame().IsServer())
				Load();
			else
				m_Instance = new VPFConfigData();
		}
		return m_Instance;
	}

	// A hand edited file can hold null sections or silly numbers; fix them so no script path hits a null or a negative timer
	protected static void Sanitize(VPFConfigData data)
	{
		if (!data.Modules)
			data.Modules = new VPFModulesConfig();
		if (!data.Placement)
			data.Placement = new VPFPlacementConfig();
		if (!data.Crafting)
			data.Crafting = new VPFCraftingConfig();
		if (!data.Crafting.SmallPlankTools)
		{
			Print("[VPF] Crafting.SmallPlankTools is null; restoring default saws.");
			data.Crafting = new VPFCraftingConfig();
		}
		if (!data.SpikeTrap)
			data.SpikeTrap = new VPFSpikeTrapConfig();
		if (!data.RaidingAndBalance)
			data.RaidingAndBalance = new VPFBalanceConfig();

		for (int i = data.Crafting.SmallPlankTools.Count() - 1; i >= 0; i--)
		{
			string tool = data.Crafting.SmallPlankTools[i];
			if (!GetGame().ConfigIsExisting("CfgVehicles " + tool) || !GetGame().IsKindOf(tool, "Inventory_Base") || GetGame().IsKindOf(tool, "WoodenPlank"))
			{
				Print("[VPF] Ignoring invalid Crafting.SmallPlankTools class: " + tool);
				data.Crafting.SmallPlankTools.Remove(i);
			}
		}

		VPFSpikeTrapConfig trap = data.SpikeTrap;
		trap.BleedChance = Math.Clamp(trap.BleedChance, 0, 1);
		trap.HitCooldownSeconds = Math.Max(trap.HitCooldownSeconds, 0);
		trap.PlayerHealthDamage = Math.Max(trap.PlayerHealthDamage, 0);
		trap.PlayerLegDamage = Math.Max(trap.PlayerLegDamage, 0);
		trap.PlayerShockDamage = Math.Max(trap.PlayerShockDamage, 0);
		trap.CreatureDamage = Math.Max(trap.CreatureDamage, 0);
		trap.WearPerHit = Math.Max(trap.WearPerHit, 0);
	}

	static void Load()
	{
		m_Instance = new VPFConfigData();

		if (!FileExist(CONFIG_DIR))
		{
			MakeDirectory(CONFIG_DIR);
		}

		if (FileExist(CONFIG_PATH))
		{
			JsonFileLoader<VPFConfigData>.JsonLoadFile(CONFIG_PATH, m_Instance);
			Sanitize(m_Instance);
			Print("[VPF] Loaded Config.json.");

			// Older files miss the newer options and still hold removed ones, rewrite them so server owners see the current list
			if (m_Instance.ConfigVersion < 6)
			{
				// Version 3 made the spike trap gentler: files that still hold the old default damage get the new defaults
				VPFSpikeTrapConfig trap = m_Instance.SpikeTrap;
				if (m_Instance.ConfigVersion < 3 && trap.PlayerHealthDamage == 25 && trap.PlayerLegDamage == 40 && trap.PlayerShockDamage == 20 && trap.CreatureDamage == 60)
				{
					VPFSpikeTrapConfig defaults = new VPFSpikeTrapConfig();
					trap.PlayerHealthDamage = defaults.PlayerHealthDamage;
					trap.PlayerLegDamage = defaults.PlayerLegDamage;
					trap.PlayerShockDamage = defaults.PlayerShockDamage;
					trap.CreatureDamage = defaults.CreatureDamage;
				}

				m_Instance.ConfigVersion = 6;
				Save();
				Print("[VPF] Upgraded Config.json to version 6.");
			}
		}
		else
		{
			Save();
			Print("[VPF] Created default Config.json at: " + CONFIG_PATH);
		}
	}

	static void Save()
	{
		if (m_Instance)
		{
			JsonFileLoader<VPFConfigData>.JsonSaveFile(CONFIG_PATH, m_Instance);
		}
	}

	static void SetConfig(VPFConfigData data)
	{
		if (data)
		{
			Sanitize(data);
			m_Instance = data;
		}
	}
}
