// Reads per-class tuning values (vpfScale, vpfYawOffset, ...) from config.cpp so every visual variant is data-driven
class VPF_Cfg
{
	static float GetFloat(string className, string param, float defaultValue)
	{
		string path = "CfgVehicles " + className + " " + param;
		if (GetGame().ConfigIsExisting(path))
			return GetGame().ConfigGetFloat(path);

		return defaultValue;
	}

	static int GetInt(string className, string param, int defaultValue)
	{
		string path = "CfgVehicles " + className + " " + param;
		if (GetGame().ConfigIsExisting(path))
			return GetGame().ConfigGetInt(path);

		return defaultValue;
	}
}
