#ifdef DIAG_DEVELOPER
// EOn events also reach the original TestFramework. Gate its ordinary Run call
// instead of trying to suppress a parent engine event through an override.
modded class TFModule
{
	protected TestFramework m_IAT_Owner;
	protected bool m_IAT_InitModule;

	void IAT_BindLifecycle(TestFramework owner, bool initModule)
	{
		m_IAT_Owner = owner;
		m_IAT_InitModule = initModule;
	}

	override bool Run(bool fatal, float dt)
	{
		if (!m_IAT_Owner || !m_IAT_Owner.IAT_LifecycleEnabled())
			return super.Run(fatal, dt);
		if (!m_IAT_Owner.IAT_ModuleMayRun(m_IAT_InitModule))
			return false;
		bool complete = super.Run(fatal, dt);
		// Native TestFramework deletes on a true frame-module result. The
		// lifecycle controller owns that decision once cleanup has completed.
		return m_IAT_InitModule && complete;
	}
}
#endif
