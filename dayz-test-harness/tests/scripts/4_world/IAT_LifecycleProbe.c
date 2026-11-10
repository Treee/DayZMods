#ifdef DIAG_DEVELOPER
// These expectations remain unchanged when the extension is implemented.
// Init and body are registered through vanilla AddInitTest/AddFrameTest.
class IAT_LifecycleProbe : TestFramework
{
	protected string m_Name;
	protected int m_PrepareCalls;
	protected int m_BodyCalls;
	protected int m_InitCalls;
	protected int m_CleanupCalls;
	protected int m_Created;
	protected int m_Deleted;
	protected bool m_Prepared;
	protected bool m_Cleaned;
	protected bool m_DeleteRequested;
	protected Object m_Item;

	void IAT_LifecycleProbe()
	{
		m_Name = g_IAT_LifecycleProof.Name();
		AddInitTest("VerifyPrepared");
		AddFrameTest("ObserveFrames");
		Emit("constructed");
	}

	void ~IAT_LifecycleProbe() { Emit("destroyed"); }
	protected override bool IAT_UsesLifecycle() { return true; }

	protected void Emit(string eventName, int count = 0)
	{
		PrintFormat("[LIFECYCLE_EVENT] %1|%2|%3|%4", m_Name, eventName, g_IAT_LifecycleProof.m_Frame, count);
	}

	protected override TFR IAT_Prepare(float dt)
	{
		if (m_Prepared)
			return PreparationResult();
		if (!GetGame().GetPlayer())
			return TFR.PENDING;
		if (!m_Item)
		{
			m_Item = GetGame().CreateObjectEx("BandageDressing", GetGame().GetPlayer().GetPosition(), ECE_PLACE_ON_SURFACE);
			++m_Created;
		}
		++m_PrepareCalls;
		Emit("prepare", m_PrepareCalls);
		if (!m_Item)
			return TFR.FAIL;
		if (m_PrepareCalls < g_IAT_LifecycleProof.PrepareFrames())
			return TFR.PENDING;
		m_Prepared = true;
		Emit("prepared", m_Created);
		return PreparationResult();
	}

	protected TFR PreparationResult()
	{
		if (g_IAT_LifecycleProof.FailsPreparation())
			return TFR.FAIL;
		return TFR.SUCCESS;
	}

	TFResult VerifyPrepared()
	{
		++m_InitCalls;
		Emit("init", m_InitCalls);
		bool ready = m_Prepared && m_Item != null;
		g_IAT_LifecycleProof.Check(ready, m_Name, "native init waits for successful preparation");
		Object originalItem = m_Item;
		IAT_Prepare(0);
		IAT_Prepare(0);
		g_IAT_LifecycleProof.Check(m_Created == 1 && m_Item == originalItem, m_Name, "repeated preparation retains one fixture");
		return BTFR(ready);
	}

	TFResult ObserveFrames(float dt)
	{
		++m_BodyCalls;
		Emit("body", m_BodyCalls);
		bool ready = m_Prepared && m_Item != null && m_InitCalls == 1;
		g_IAT_LifecycleProof.Check(ready, m_Name, "native frame callback runs after prepare and init");
		if (!ready)
			return NTFR(TFR.FAIL);
		if (m_BodyCalls < g_IAT_LifecycleProof.BodyFrames())
			return NTFR(TFR.PENDING);
		return NTFR(TFR.SUCCESS);
	}

	protected override TFR IAT_Cleanup(float dt)
	{
		if (m_Cleaned)
			return TFR.SUCCESS;
		++m_CleanupCalls;
		Emit("cleanup", m_CleanupCalls);
		if (m_Item && !m_DeleteRequested)
		{
			m_Item.Delete();
			m_DeleteRequested = true;
			++m_Deleted;
		}
		if (m_CleanupCalls < g_IAT_LifecycleProof.CleanupFrames() || m_Item)
			return TFR.PENDING;
		m_Cleaned = true;
		Emit("cleaned", m_Deleted);
		return TFR.SUCCESS;
	}

	protected override void IAT_OnComplete(bool failed, bool cleanupFailed)
	{
		g_IAT_LifecycleProof.Check(m_Cleaned && !m_Item, m_Name, "cleanup finished and entity was deleted");
		int expectedBody = g_IAT_LifecycleProof.BodyFrames();
		int expectedInit = 1;
		if (g_IAT_LifecycleProof.FailsPreparation())
		{
			expectedBody = 0;
			expectedInit = 0;
		}
		g_IAT_LifecycleProof.Check(m_BodyCalls == expectedBody && m_InitCalls == expectedInit, m_Name, "native callback counts, with none after failed preparation");
		IAT_Cleanup(0);
		IAT_Cleanup(0);
		g_IAT_LifecycleProof.Check(m_Created == 1 && m_Deleted == 1, m_Name, "repeat cleanup does not delete twice");
		Emit("complete");
		g_IAT_LifecycleProof.Completed(m_Name, failed, cleanupFailed);
	}
}
#endif
