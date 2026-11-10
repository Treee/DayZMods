# Item Blacklist tests

These diagnostic tests inherit vanilla `TestFramework`, use its `AddInitTest`
callbacks, and opt into the preparation/cleanup hooks from
[dayz-test-harness](../../dayz-test-harness/README.md). Production scripts are
unchanged. There are no annotation-based suites or native autotest JSON files.

| Scenario | Coverage |
| --- | --- |
| Membership | Empty lists, included/absent names, case sensitivity, exact names versus descendants/prefixes, duplicates, JSON round trips, and nonserialized fixture paths |
| CreatesDefaultConfig | Missing file creation, empty/default settings, repeated preparation and loading |
| LoadsExistingConfig | Stored entries/debug settings, updated file contents, repeated preparation without reseeding |

The three entities register 11 native initialization callbacks.
`IAT_IB_TestRegistry.c` contributes their descriptions to the shared registry;
the shared mission runs every registration from the loaded mods. Adding another
test entity requires registering it here, with no corresponding launcher edit.

The file fixture subclasses the production config only to redirect its protected
path fields. Files stay under the current run's `$profile:/IAT_ItemBlacklistTests`
directory. Preparation is guarded against repeating its initial write, and
cleanup explicitly runs twice and verifies removal of the fixture file and
directory. It never uses the normal `ItsATreeMods` config directory.

## Build and run

Use the existing RAG builder with these source/output selections:

| Source relative to repository root | Addons | Output |
| --- | --- | --- |
| dayz-test-harness | framework | Z:/DayZ/Modding_Packed/@IAT_TestHarness |
| iat_item_blacklist | scripts, tests | Z:/DayZ/Modding_Packed/@IAT_ItemBlacklist |

The harness `tests` addon is optional for normal mod tests. It is needed only for
the lifecycle proof and deliberate failure control. Rebuild changed addons before
launching; the launcher consumes packed output without building it.

From the repository root in Git Bash:

```bash
./dayz-launch/dayz.sh autotest ./dayz-launch/profiles/item-blacklist
```

The profile loads the shared runtime and packed Item Blacklist folder, using
`test.chernarusplus`. Results, individual assertion messages, cleanup phases, and
engine logs stay in `dayz-launch/profiles/item-blacklist/autotest/<run>/`.
`verification.json` records the final result. Exit 0 means verified success,
1 means completed test failures, and 2 means a run/cleanup/engine error.

The test addon requires only the production addon. Its scripts are guarded by
both `DIAG_DEVELOPER` and `IAT_TestFramework`, keeping the harness optional in
ordinary launches.

## Verified results

On November 10, 2026, DayZDiag 1.30.164.289 passed all 51 assertions across the
three scenarios, and the launcher returned 0. Evidence:
`dayz-launch/profiles/item-blacklist/autotest/20261110T185543Z.cr2EUP/verification.json`.

The opt-in failure control ran first, cleaned up, and allowed all three mod
scenarios to pass afterward. The launcher returned 1 with only the deliberate
assertion failing:
`dayz-launch/profiles/item-blacklist/autotest/20261110T185418Z.WPvZt2/verification.json`.
Both reports retain the accepted vanilla diagnostics separately from failures.

## Scope

This local mission tests configuration behavior in the real engine. Dedicated
server connect/disconnect hooks and deleting items from identified multiplayer
inventories need a dedicated-server fixture; these tests do not exercise them.
