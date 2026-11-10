#ifdef DIAG_DEVELOPER
#ifdef IAT_TestFramework
class IAT_IB_DefaultConfigTests : TestFramework
{
	protected ref IAT_IB_ConfigFixture m_Fixture;
	protected bool m_Prepared;

	void IAT_IB_DefaultConfigTests()
	{
		AddInitTest("CreatesDefaultFile");
		AddInitTest("RepeatedLoadsRetainDefaults");
	}

	protected override bool IAT_UsesLifecycle() { return true; }

	protected override TFR IAT_Prepare(float dt)
	{
		if (m_Prepared)
			return TFR.SUCCESS;
		if (!m_Fixture)
			m_Fixture = new IAT_IB_ConfigFixture();
		if (!IAT_Check(m_Fixture.Release(), "Default-file fixture starts absent"))
			return TFR.FAIL;
		m_Prepared = true;
		return TFR.SUCCESS;
	}

	TFResult CreatesDefaultFile()
	{
		bool passed = IAT_Check(!FileExist(m_Fixture.Path()), "Default file is initially missing");
		IAT_ItemBlacklistConfig loaded = m_Fixture.TryGetItemBlacklistConfig();
		if (!IAT_Check(loaded != null, "Production loader returned defaults"))
			return BTFR(false);
		passed = IAT_Check(FileExist(m_Fixture.Path()), "Missing config file was created") && passed;
		passed = IAT_Check(!loaded.IsItemBlacklisted("BandageDressing"), "Default blacklist allows items") && passed;
		return BTFR(passed);
	}

	TFResult RepeatedLoadsRetainDefaults()
	{
		IAT_Prepare(0);
		IAT_Prepare(0);
		bool passed = IAT_Check(FileExist(m_Fixture.Path()), "Repeated preparation preserves the created config");
		IAT_ItemBlacklistConfig loaded = m_Fixture.TryGetItemBlacklistConfig();
		IAT_IB_ConfigView view;
		string error;
		if (!IAT_Check(loaded && IAT_IB_ConfigFixture.Inspect(loaded, view, error), "Reloaded config can be inspected", "valid config", error))
			return BTFR(false);
		passed = IAT_Check(!view.m_DebugLogEnabled, "Default debug logging is disabled") && passed;
		passed = IAT_Check(view.m_BlacklistedItems && view.m_BlacklistedItems.Count() == 0, "Default blacklist is empty") && passed;
		return BTFR(passed);
	}

	protected override TFR IAT_Cleanup(float dt)
	{
		if (!m_Fixture)
			return TFR.SUCCESS;
		bool released = m_Fixture.Release();
		released = m_Fixture.Release() && released;
		if (!IAT_Check(released, "Repeated cleanup removes the default config fixture"))
			return TFR.FAIL;
		return TFR.SUCCESS;
	}
}
#endif
#endif
