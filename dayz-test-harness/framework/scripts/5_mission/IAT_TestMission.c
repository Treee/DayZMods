#ifdef DIAG_DEVELOPER
modded class MissionGameplay
{
	override void OnUpdate(float timeslice)
	{
		if (g_IAT_TestRun)
			g_IAT_TestRun.Tick();
		super.OnUpdate(timeslice);
	}
}
#endif
