#ifdef DIAG_DEVELOPER
ref IAT_LifecycleProof g_IAT_LifecycleProof;

// Creates only one native test entity at a time; waiting does not block the game.
class IAT_LifecycleProof
{
	int m_Frame;
	protected int m_Index = -1;
	protected int m_Assertions;
	protected int m_Failures;
	protected float m_Elapsed;
	protected bool m_WaitingForDeletion;
	protected bool m_Finished;
	protected TestFramework m_Active;
	protected ref array<string> m_Names = { "First", "Second", "FailedPrepare", "AfterFailedPrepare" };

	string Name() { return m_Names[m_Index]; }
	int PrepareFrames() { return m_Index + 2; }
	int BodyFrames() { return m_Index + 1; }
	int CleanupFrames() { return 5 - m_Index; }
	bool FailsPreparation() { return m_Index == 2; }

	void StartNext()
	{
		m_WaitingForDeletion = false;
		++m_Index;
		if (m_Index == m_Names.Count())
		{
			Finish();
			return;
		}
		m_Active = TestFramework.Cast(GetGame().CreateObjectEx("IAT_LifecycleProbe", GetGame().GetPlayer().GetPosition(), ECE_NONE));
		if (!m_Active)
		{
			Check(false, Name(), "engine created the native test entity");
			Finish();
		}
	}

	void Tick(float dt)
	{
		++m_Frame;
		m_Elapsed += dt;
		if (m_Finished)
			return;
		if (m_Elapsed > 12)
		{
			Check(false, "run", "lifecycle completed before watchdog");
			Finish();
			return;
		}
		if (m_WaitingForDeletion && !m_Active)
			StartNext();
	}

	void Check(bool passed, string caseName, string description)
	{
		++m_Assertions;
		if (!passed)
			++m_Failures;
		PrintFormat("[LIFECYCLE_ASSERT] %1|%2|%3", caseName, passed, description);
	}

	void Completed(string caseName, bool failed, bool cleanupFailed)
	{
		Check(caseName == Name(), caseName, "completed the active scenario");
		Check(failed == FailsPreparation(), caseName, "expected case outcome, including deliberate setup failure");
		Check(!cleanupFailed, caseName, "cleanup succeeded");
		m_WaitingForDeletion = true;
	}

	protected void Finish()
	{
		m_Finished = true;
		PrintFormat("[LIFECYCLE_SUMMARY] assertions=%1 failures=%2 completed=%3", m_Assertions, m_Failures, m_Index);
		GetGame().RequestExit(0);
	}
}
#endif
