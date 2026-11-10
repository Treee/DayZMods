class CfgPatches
{
	class IAT_LifecycleProof
	{
		units[] = {};
		weapons[] = {};
		requiredAddons[] = { "IAT_TestFramework" };
	};
};
class CfgMods
{
	class IAT_LifecycleProof
	{
		type = "mod";
		dependencies[] = { "World", "Mission" };
		class defs
		{
			class worldScriptModule { files[] = { "iat_lifecycle_proof/scripts/4_world" }; };
			class missionScriptModule { files[] = { "iat_lifecycle_proof/scripts/5_mission" }; };
		};
	};
};
