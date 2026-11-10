#ifdef DIAG_DEVELOPER
// Explicitly selected verifier/queue control; absent from ordinary mod runs.
class IAT_AssertionFailureProbe : TestFramework
{
	void IAT_AssertionFailureProbe() { AddInitTest("KnownFailure"); }
	protected override bool IAT_UsesLifecycle() { return true; }
	TFResult KnownFailure() { return BTFR(IAT_Check(false, "Deliberate assertion-failure control", "true", "false")); }
	protected override TFR IAT_Cleanup(float dt)
	{
		IAT_Check(true, "Deliberately failed scenario reached cleanup");
		return TFR.SUCCESS;
	}
}

modded class IAT_TestRegistry
{
	void IAT_TestRegistry()
	{
		string enabled;
		if (GetCLIParam("iatAssertionFailure", enabled))
			m_Cases.InsertAt(new IAT_TestRegistration("IAT_TestFramework", "DeliberateFailure", "IAT_AssertionFailureProbe"), 0);
	}
}
#endif
