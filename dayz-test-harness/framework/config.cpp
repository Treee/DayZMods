class CfgPatches
{
	class IAT_TestFramework
	{
		units[] = {};
		weapons[] = {};
		requiredAddons[] = { "DZ_Scripts" };
	};
};
class CfgMods
{
	class IAT_TestFramework
	{
		type = "mod";
		dependencies[] = { "Game", "World", "Mission" };
		class defs
		{
			class gameScriptModule
			{
				files[] = { "iat_test_framework/scripts/3_game" };
			};
			class worldScriptModule { files[] = { "iat_test_framework/scripts/4_world" }; };
			class missionScriptModule { files[] = { "iat_test_framework/scripts/5_mission" }; };
		};
	};
};
