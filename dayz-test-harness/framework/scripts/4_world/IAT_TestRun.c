#ifdef DIAG_DEVELOPER
ref IAT_TestRun g_IAT_TestRun;

// One active native entity at a time. Its completion callback follows cleanup;
// destruction must also finish before the queue creates the next scenario.
class IAT_TestRun
{
	protected ref IAT_TestRegistry m_Registry;
	protected TestFramework m_Active;
	protected int m_Index;
	protected int m_Completed;
	protected int m_Passed;
	protected int m_Failed;
	protected int m_Errors;
	protected int m_Assertions;
	protected bool m_WaitingForDeletion;
	protected bool m_Finished;

	void Start()
	{
		m_Registry = new IAT_TestRegistry();
		if (!ValidateRegistry())
		{
			Finish();
			return;
		}
		StartNext();
	}

	protected bool ValidateRegistry()
	{
		array<string> identities = {};
		foreach (IAT_TestRegistration entry : m_Registry.m_Cases)
		{
			string identity = entry.Identity();
			if (entry.m_Mod == "" || entry.m_Name == "" || entry.m_Type == "" || identity.IndexOf("|") >= 0 || identities.Find(identity) >= 0)
			{
				Error("Invalid or duplicate scenario registration: " + identity);
				return false;
			}
			identities.Insert(identity);
			PrintFormat("[IAT_TEST_REGISTER] %1|%2", identity, entry.m_Type);
		}
		if (identities.Count() == 0)
		{
			Error("No registered scenarios in the loaded mods");
			return false;
		}
		return true;
	}

	protected void StartNext()
	{
		if (m_Index == m_Registry.m_Cases.Count())
		{
			Finish();
			return;
		}
		IAT_TestRegistration entry = m_Registry.m_Cases[m_Index];
		PrintFormat("[IAT_TEST_CASE] %1|start", entry.Identity());
		m_Active = TestFramework.Cast(GetGame().CreateObjectEx(entry.m_Type, GetGame().GetPlayer().GetPosition(), ECE_NONE));
		if (!m_Active || !m_Active.IAT_LifecycleEnabled())
		{
			Error("Could not create a participating TestFramework entity: " + entry.m_Type);
			Finish();
			return;
		}
		m_Active.IAT_BindCase(entry.Identity());
		m_Active.IAT_GetCompletion().Insert(OnCompleted);
	}

	void Tick()
	{
		if (m_Finished || !m_WaitingForDeletion || m_Active)
			return;
		m_WaitingForDeletion = false;
		if (m_Errors)
			Finish();
		else
		{
			++m_Index;
			StartNext();
		}
	}

	protected void OnCompleted(TestFramework test, bool failed, bool cleanupFailed, int assertions)
	{
		if (test != m_Active || m_WaitingForDeletion)
		{
			Error("Unexpected or duplicate completion callback");
			Finish();
			return;
		}
		string state = "PASS";
		if (cleanupFailed || assertions == 0 || test.IAT_NativeTestCount() == 0)
		{
			state = "ERROR";
			++m_Errors;
		}
		else if (failed)
		{
			state = "FAIL";
			++m_Failed;
		}
		else
			++m_Passed;
		++m_Completed;
		m_Assertions += assertions;
		PrintFormat("[IAT_TEST_CASE] %1|complete|%2|assertions=%3", m_Registry.m_Cases[m_Index].Identity(), state, assertions);
		m_WaitingForDeletion = true;
	}

	protected void Error(string message)
	{
		++m_Errors;
		Print("[IAT_TEST_ERROR] " + message);
	}

	protected void Finish()
	{
		if (m_Finished)
			return;
		m_Finished = true;
		PrintFormat("[IAT_TEST_SUMMARY] total=%1 completed=%2 passed=%3 failed=%4 errors=%5 assertions=%6", m_Registry.m_Cases.Count(), m_Completed, m_Passed, m_Failed, m_Errors, m_Assertions);
		GetGame().RequestExit(0);
	}
}
#endif
