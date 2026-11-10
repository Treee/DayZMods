#ifdef DIAG_DEVELOPER
#ifdef IAT_TestFramework
class IAT_IB_ConfigView
{
	bool m_DebugLogEnabled;
	ref TStringArray m_BlacklistedItems;
}

// Test-owned path redirection through protected fields; production is unchanged.
class IAT_IB_ConfigFixture : IAT_ItemBlacklistConfig
{
	void IAT_IB_ConfigFixture()
	{
		m_RootConfigFolder = "IAT_ItemBlacklistTests";
		m_JsonFile = "Fixture.json";
	}

	string Directory() { return m_DayZFolder + "/" + m_RootConfigFolder; }
	string Path() { return Directory() + "/" + m_JsonFile; }

	bool Release()
	{
		if (FileExist(Path()) && !DeleteFile(Path()))
			return false;
		if (FileExist(Directory()) && !DeleteFile(Directory()))
			return false;
		return !FileExist(Path()) && !FileExist(Directory());
	}

	bool Seed(string json, out string error)
	{
		if (!FileExist(Directory()) && !MakeDirectory(Directory()))
		{
			error = "Could not create test-owned fixture directory";
			return false;
		}
		IAT_ItemBlacklistConfig config;
		if (!JsonFileLoader<IAT_ItemBlacklistConfig>.LoadData(json, config, error))
			return false;
		return JsonFileLoader<IAT_ItemBlacklistConfig>.SaveFile(Path(), config, error);
	}

	static bool Inspect(IAT_ItemBlacklistConfig config, out IAT_IB_ConfigView view, out string error)
	{
		string json;
		if (!JsonFileLoader<IAT_ItemBlacklistConfig>.MakeData(config, json, error))
			return false;
		return JsonFileLoader<IAT_IB_ConfigView>.LoadData(json, view, error);
	}
}
#endif
#endif
