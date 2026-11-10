#ifdef DIAG_DEVELOPER
#ifdef IAT_TestFramework
class IAT_IB_MembershipTests : TestFramework
{
	void IAT_IB_MembershipTests()
	{
		AddInitTest("EmptyBlacklist");
		AddInitTest("IncludesEveryEntry");
		AddInitTest("AbsentNamesStayAllowed");
		AddInitTest("CaseSensitiveNames");
		AddInitTest("ExactNamesOnly");
		AddInitTest("DuplicateEntries");
		AddInitTest("SerializationRoundTrip");
	}

	protected override bool IAT_UsesLifecycle() { return true; }

	protected IAT_ItemBlacklistConfig LoadConfig(string json)
	{
		IAT_ItemBlacklistConfig config;
		string error;
		if (!IAT_Check(JsonFileLoader<IAT_ItemBlacklistConfig>.LoadData(json, config, error), "Configuration JSON loaded", "valid JSON", error))
			return null;
		return config;
	}

	protected bool CheckMembership(IAT_ItemBlacklistConfig config, string itemName, bool expected)
	{
		if (!config)
			return false;
		bool actual = config.IsItemBlacklisted(itemName);
		return IAT_Check(actual == expected, "Blacklist membership: " + itemName, expected.ToString(), actual.ToString());
	}

	TFResult EmptyBlacklist()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_BlacklistedItems\":[]}");
		bool passed = CheckMembership(config, "BandageDressing", false);
		passed = CheckMembership(config, "", false) && passed;
		return BTFR(passed);
	}

	TFResult IncludesEveryEntry()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_BlacklistedItems\":[\"BandageDressing\",\"Rag\",\"Stone\"]}");
		bool passed = CheckMembership(config, "BandageDressing", true);
		passed = CheckMembership(config, "Rag", true) && passed;
		passed = CheckMembership(config, "Stone", true) && passed;
		return BTFR(passed);
	}

	TFResult AbsentNamesStayAllowed()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_BlacklistedItems\":[\"Rag\"]}");
		bool passed = CheckMembership(config, "BandageDressing", false);
		passed = CheckMembership(config, "", false) && passed;
		return BTFR(passed);
	}

	TFResult CaseSensitiveNames()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_BlacklistedItems\":[\"Rag\"]}");
		bool passed = CheckMembership(config, "Rag", true);
		passed = CheckMembership(config, "rag", false) && passed;
		passed = CheckMembership(config, "RAG", false) && passed;
		return BTFR(passed);
	}

	TFResult ExactNamesOnly()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_BlacklistedItems\":[\"Inventory_Base\",\"Rag\"]}");
		bool passed = CheckMembership(config, "Inventory_Base", true);
		passed = CheckMembership(config, "BandageDressing", false) && passed;
		passed = CheckMembership(config, "Rag", true) && passed;
		passed = CheckMembership(config, "Rag_Extra", false) && passed;
		return BTFR(passed);
	}

	TFResult DuplicateEntries()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_BlacklistedItems\":[\"Rag\",\"Rag\"]}");
		bool passed = CheckMembership(config, "Rag", true);
		passed = CheckMembership(config, "Stone", false) && passed;
		return BTFR(passed);
	}

	TFResult SerializationRoundTrip()
	{
		IAT_ItemBlacklistConfig config = LoadConfig("{\"m_DebugLogEnabled\":true,\"m_BlacklistedItems\":[\"Rag\",\"BandageDressing\"]}");
		if (!config)
			return BTFR(false);
		string data, error;
		if (!IAT_Check(JsonFileLoader<IAT_ItemBlacklistConfig>.MakeData(config, data, error), "Configuration serialized", "valid JSON", error))
			return BTFR(false);
		IAT_ItemBlacklistConfig restored = LoadConfig(data);
		bool passed = CheckMembership(restored, "Rag", true);
		passed = CheckMembership(restored, "BandageDressing", true) && passed;
		passed = CheckMembership(restored, "Stone", false) && passed;
		passed = IAT_Check(data.IndexOf("m_RootConfigFolder") == -1 && data.IndexOf("m_JsonFile") == -1, "Fixture paths are not serialized") && passed;
		return BTFR(passed);
	}
}
#endif
#endif
