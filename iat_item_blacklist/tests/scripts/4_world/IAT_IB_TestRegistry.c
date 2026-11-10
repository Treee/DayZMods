#ifdef DIAG_DEVELOPER
#ifdef IAT_TestFramework
modded class IAT_TestRegistry
{
	void IAT_TestRegistry()
	{
		Register("IAT_ItemBlacklist", "Membership", "IAT_IB_MembershipTests");
		Register("IAT_ItemBlacklist", "CreatesDefaultConfig", "IAT_IB_DefaultConfigTests");
		Register("IAT_ItemBlacklist", "LoadsExistingConfig", "IAT_IB_ExistingConfigTests");
	}
}
#endif
#endif
