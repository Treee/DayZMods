#ifdef DIAG_DEVELOPER
#ifdef IAT_TestFramework
class IAT_IB_ExistingConfigTests : TestFramework
{
	protected ref IAT_IB_ConfigFixture m_Fixture;
	protected bool m_Prepared;

	void IAT_IB_ExistingConfigTests()
	{
		AddInitTest("LoadsExistingConfiguration");
		AddInitTest("RepeatedSetupPreservesFile");
	}

	protected override bool IAT_UsesLifecycle() { return true; }

	protected override TFR IAT_Prepare(float dt)
	{
		if (m_Prepared)
			return TFR.SUCCESS;
		if (!m_Fixture)
			m_Fixture = new IAT_IB_ConfigFixture();
		string error;
		if (!IAT_Check(m_Fixture.Seed("{\"m_DebugLogEnabled\":true,\"m_BlacklistedItems\":[\"Rag\",\"BandageDressing\"]}", error), "Existing config fixture written", "valid file", error))
			return TFR.FAIL;
		m_Prepared = true;
		return TFR.SUCCESS;
	}

	TFResult LoadsExistingConfiguration()
	{
		IAT_ItemBlacklistConfig loaded = m_Fixture.TryGetItemBlacklistConfig();
		if (!IAT_Check(loaded != null, "Existing config loaded"))
			return BTFR(false);
		bool passed = IAT_Check(loaded.IsItemBlacklisted("Rag") && loaded.IsItemBlacklisted("BandageDressing"), "Stored entries are blacklisted");
		passed = IAT_Check(!loaded.IsItemBlacklisted("Stone"), "Unlisted entry remains allowed") && passed;
		IAT_IB_ConfigView view;
		string error;
		if (!IAT_Check(IAT_IB_ConfigFixture.Inspect(loaded, view, error), "Stored fields can be inspected", "valid config", error))
			return BTFR(false);
		passed = IAT_Check(view.m_DebugLogEnabled, "Stored debug setting is retained") && passed;
		return BTFR(passed);
	}

	TFResult RepeatedSetupPreservesFile()
	{
		string error;
		if (!IAT_Check(m_Fixture.Seed("{\"m_DebugLogEnabled\":false,\"m_BlacklistedItems\":[\"Stone\"]}", error), "Updated fixture written", "valid file", error))
			return BTFR(false);
		IAT_Prepare(0);
		IAT_Prepare(0);
		IAT_ItemBlacklistConfig loaded = m_Fixture.TryGetItemBlacklistConfig();
		if (!IAT_Check(loaded != null, "Updated config reloaded"))
			return BTFR(false);
		bool passed = IAT_Check(loaded.IsItemBlacklisted("Stone") && !loaded.IsItemBlacklisted("Rag"), "Repeated preparation does not reseed the file");
		IAT_IB_ConfigView view;
		if (!IAT_Check(IAT_IB_ConfigFixture.Inspect(loaded, view, error), "Updated fields can be inspected", "valid config", error))
			return BTFR(false);
		passed = IAT_Check(!view.m_DebugLogEnabled, "Updated debug setting is loaded") && passed;
		return BTFR(passed);
	}

	protected override TFR IAT_Cleanup(float dt)
	{
		if (!m_Fixture)
			return TFR.SUCCESS;
		bool released = m_Fixture.Release();
		released = m_Fixture.Release() && released;
		if (!IAT_Check(released, "Repeated cleanup removes the existing config fixture"))
			return TFR.FAIL;
		return TFR.SUCCESS;
	}
}
#endif
#endif
