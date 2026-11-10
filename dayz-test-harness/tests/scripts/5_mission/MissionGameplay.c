#ifdef DIAG_DEVELOPER
modded class MissionGameplay
{
	override void OnUpdate(float timeslice)
	{
		if (g_IAT_LifecycleProof)
			g_IAT_LifecycleProof.Tick(timeslice);
		super.OnUpdate(timeslice);
	}
}
#endif
