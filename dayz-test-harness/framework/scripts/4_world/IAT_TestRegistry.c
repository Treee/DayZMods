#ifdef DIAG_DEVELOPER
class IAT_TestRegistration
{
	string m_Mod;
	string m_Name;
	string m_Type;

	void IAT_TestRegistration(string mod, string name, string type)
	{
		m_Mod = mod;
		m_Name = name;
		m_Type = type;
	}

	string Identity() { return m_Mod + "/" + m_Name; }
}

// Each loaded mod contributes registrations in a modded constructor.
// Store descriptions, not live entities: their constructors/events start work.
class IAT_TestRegistry
{
	ref array<ref IAT_TestRegistration> m_Cases = {};
	void IAT_TestRegistry() {}

	void Register(string mod, string name, string type)
	{
		m_Cases.Insert(new IAT_TestRegistration(mod, name, type));
	}
}
#endif
