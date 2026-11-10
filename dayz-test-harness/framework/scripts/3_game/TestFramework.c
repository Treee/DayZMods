#ifdef DIAG_DEVELOPER
enum IAT_LifecyclePhase
{
	PREPARE,
	INIT_TESTS,
	FRAME_TESTS,
	CLEANUP,
	FINISHED
}

// Opt-in lifecycle around the original TFModule instances and callback dispatch.
// Existing vanilla-derived tests keep their original event behavior by default.
modded class TestFramework
{
	protected IAT_LifecyclePhase m_IAT_Phase;
	protected float m_IAT_StageElapsed;
	protected bool m_IAT_Failed;
	protected bool m_IAT_CleanupFailed;
	protected bool m_IAT_InitReceived;
	protected bool m_IAT_AssertionFailed;
	protected int m_IAT_Assertions;
	protected string m_IAT_CaseId;
	protected ref ScriptInvoker m_IAT_Completion;

	void TestFramework()
	{
		m_OnInitModule.IAT_BindLifecycle(this, true);
		m_OnFrameModule.IAT_BindLifecycle(this, false);
	}

	bool IAT_LifecycleEnabled() { return IAT_UsesLifecycle(); }

	bool IAT_ModuleMayRun(bool initModule)
	{
		if (initModule)
			return m_IAT_Phase == IAT_LifecyclePhase.INIT_TESTS;
		return m_IAT_Phase == IAT_LifecyclePhase.FRAME_TESTS;
	}

	protected bool IAT_UsesLifecycle() { return false; }
	protected TFR IAT_Prepare(float dt) { return TFR.SUCCESS; }
	protected TFR IAT_Cleanup(float dt) { return TFR.SUCCESS; }
	protected void IAT_OnComplete(bool failed, bool cleanupFailed) {}
	protected float IAT_StageTimeout() { return 5; }

	void IAT_BindCase(string identity)
	{
		m_IAT_CaseId = identity;
		IAT_LogPhase();
	}

	ScriptInvoker IAT_GetCompletion()
	{
		if (!m_IAT_Completion)
			m_IAT_Completion = new ScriptInvoker();
		return m_IAT_Completion;
	}

	int IAT_NativeTestCount() { return m_OnInitModule.Count() + m_OnFrameModule.Count(); }

	protected bool IAT_Check(bool passed, string description, string expected = "true", string actual = "")
	{
		++m_IAT_Assertions;
		if (!passed)
		{
			if (m_IAT_Phase == IAT_LifecyclePhase.CLEANUP)
				m_IAT_CleanupFailed = true;
			else
				m_IAT_AssertionFailed = true;
		}
		PrintFormat("[IAT_TEST_ASSERT] %1|%2|%3|expected=%4|actual=%5", m_IAT_CaseId, passed, description, expected, actual);
		return passed;
	}

	void ~TestFramework()
	{
		if (m_IAT_CaseId != "")
			PrintFormat("[IAT_TEST_CASE] %1|destroyed", m_IAT_CaseId);
	}

	protected void IAT_LogPhase()
	{
		if (m_IAT_CaseId != "")
			PrintFormat("[IAT_TEST_PHASE] %1|%2", m_IAT_CaseId, typename.EnumToString(IAT_LifecyclePhase, m_IAT_Phase));
	}

	protected override void EOnInit(IEntity other, int extra)
	{
		// EOn handlers are dispatched to every level; do not call super again.
		// TFModule.Run gates the original handler's early initialization attempt.
		m_IAT_InitReceived = true;
	}

	protected override void EOnFrame(IEntity other, float timeSlice)
	{
		if (!IAT_UsesLifecycle())
			return;
		if (!m_IAT_InitReceived || m_IAT_Phase == IAT_LifecyclePhase.FINISHED)
			return;
		m_IAT_StageElapsed += timeSlice;
		if (m_IAT_StageElapsed > IAT_StageTimeout())
		{
			IAT_Timeout();
			return;
		}
		switch (m_IAT_Phase)
		{
			case IAT_LifecyclePhase.PREPARE: IAT_AdvancePrepare(timeSlice); break;
			case IAT_LifecyclePhase.INIT_TESTS: IAT_RunInit(); break;
			case IAT_LifecyclePhase.FRAME_TESTS: IAT_RunFrames(timeSlice); break;
			case IAT_LifecyclePhase.CLEANUP: IAT_AdvanceCleanup(timeSlice); break;
		}
	}

	protected void IAT_SetPhase(IAT_LifecyclePhase phase)
	{
		m_IAT_Phase = phase;
		m_IAT_StageElapsed = 0;
		IAT_LogPhase();
	}

	protected void IAT_AdvancePrepare(float dt)
	{
		TFR result = IAT_Prepare(dt);
		if (result == TFR.FAIL || m_IAT_AssertionFailed)
		{
			m_IAT_Failed = true;
			IAT_SetPhase(IAT_LifecyclePhase.CLEANUP);
			return;
		}
		if (result == TFR.PENDING)
			return;
		IAT_SetPhase(IAT_LifecyclePhase.INIT_TESTS);
	}

	protected void IAT_RunInit()
	{
		// Normal module dispatch can be deferred; engine EOn events cannot.
		m_OnInitModule.Run(true, 0);
		m_IAT_Failed = m_IAT_AssertionFailed || m_OnInitModule.Failed() > 0 || m_OnInitModule.Pending() > 0;
		if (m_IAT_Failed)
			IAT_SetPhase(IAT_LifecyclePhase.CLEANUP);
		else
			IAT_SetPhase(IAT_LifecyclePhase.FRAME_TESTS);
	}

	protected void IAT_RunFrames(float dt)
	{
		// The original EOnFrame already advanced the native module this frame.
		// Its Run return is gated so that it cannot queue early deletion.
		bool complete = m_OnFrameModule.Pending() == 0;
		m_IAT_Failed = m_IAT_AssertionFailed || m_OnFrameModule.Failed() > 0;
		if (complete || m_IAT_Failed)
			IAT_SetPhase(IAT_LifecyclePhase.CLEANUP);
	}

	protected void IAT_AdvanceCleanup(float dt)
	{
		TFR result = IAT_Cleanup(dt);
		if (result == TFR.PENDING && !m_IAT_CleanupFailed)
			return;
		m_IAT_CleanupFailed = m_IAT_CleanupFailed || result == TFR.FAIL;
		IAT_FinishLifecycle();
	}

	protected void IAT_Timeout()
	{
		PrintFormat("[LIFECYCLE_TIMEOUT] %1 phase=%2", ClassName(), m_IAT_Phase);
		m_IAT_Failed = true;
		if (m_IAT_Phase == IAT_LifecyclePhase.CLEANUP)
		{
			m_IAT_CleanupFailed = true;
			IAT_FinishLifecycle();
		}
		else
			IAT_SetPhase(IAT_LifecyclePhase.CLEANUP);
	}

	protected void IAT_FinishLifecycle()
	{
		IAT_SetPhase(IAT_LifecyclePhase.FINISHED);
		// Keep calculated arguments outside the native variadic Invoke call;
		// an inline boolean expression crashed the 1.30 diagnostic compiler.
		bool failed = m_IAT_Failed || m_IAT_CleanupFailed;
		IAT_OnComplete(failed, m_IAT_CleanupFailed);
		if (m_IAT_Completion)
			m_IAT_Completion.Invoke(this, failed, m_IAT_CleanupFailed, m_IAT_Assertions);
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Call(Delete);
	}
}
#endif
