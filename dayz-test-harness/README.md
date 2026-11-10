# DayZ testing framework

Normal DayZ mod source for an opt-in preparation/cleanup lifecycle around vanilla
`TestFramework`. Build it with your RAG profile. Missions, launch profiles, logs,
and verification belong to [dayz-launch](../dayz-launch/README.md).

```text
dayz-test-harness/
  framework/    # Runtime addon: lifecycle, registry, queue, mission ticking
  tests/        # Optional self-test addon: lifecycle and failure controls
  README.md
```

## Runtime API

Test classes inherit vanilla `TestFramework` and register callbacks with its
`AddInitTest` and `AddFrameTest` methods. Override these added hooks as needed:

| Hook | Contract |
| --- | --- |
| `bool IAT_UsesLifecycle()` | Return true to opt in. Default false retains vanilla execution. |
| `TFR IAT_Prepare(float dt)` | PENDING waits another entity frame; SUCCESS starts tests; FAIL starts cleanup. |
| `TFR IAT_Cleanup(float dt)` | PENDING waits; SUCCESS or FAIL completes the lifecycle. |
| `void IAT_OnComplete(bool failed, bool cleanupFailed)` | Receives the outcome before the entity is queued for deletion. |
| `float IAT_StageTimeout()` | Stage deadline in seconds; default 5. |
| `bool IAT_Check(bool passed, string description, string expected = "true", string actual = "")` | Record an assertion and its context; a false result marks the scenario failed. |

Fixture implementations own idempotence: reuse objects/state recorded during
preparation, tolerate partial preparation, and make repeated cleanup safe.
Initialization callbacks retain vanilla's synchronous semantics; frame callbacks
can return TFResult with TFR.PENDING. The lifecycle wraps one framework entity,
not each callback registered inside it.

An assertion failure proceeds to cleanup; a cleanup failure is a run error.
The vanilla init module still runs its registered synchronous callbacks as a
batch. Ordinary assertion failures allow the queue to run the next entity after
cleanup and actual destruction. Cleanup errors stop the queue. A stage deadline
also leaves time for cleanup; the launcher imposes the overall run deadline.

The completion hook is an optional observer. Queue notification happens in the
runtime after that hook, so overriding it does not require a super call.

## Registering a mod's tests

Each mod owns its test classes and adds their descriptions in a modded registry
constructor. For example, Item Blacklist contributes:

```c
modded class IAT_TestRegistry
{
    void IAT_TestRegistry()
    {
        Register("IAT_ItemBlacklist", "Membership", "IAT_IB_MembershipTests");
        Register("IAT_ItemBlacklist", "CreatesDefaultConfig", "IAT_IB_DefaultConfigTests");
        Register("IAT_ItemBlacklist", "LoadsExistingConfig", "IAT_IB_ExistingConfigTests");
    }
}
```

Guard these scripts with `DIAG_DEVELOPER` and `IAT_TestFramework`. Each scenario
inherits `TestFramework`, opts in, and registers native callbacks in its own
constructor. Use `IAT_Check` for assertions so the verifier receives failure
context. Every participating scenario needs at least one callback and assertion.

The mission creates `IAT_TestRun`, which constructs the registry and runs every
entry. Empty/duplicate registrations are errors. Descriptions are stored before
entity creation; each entity is created only when its turn starts. The queue
waits for both completion and destruction before starting the next entry.
Test methods are explicitly registered; annotations are not involved.

The launcher profile chooses packed mods; their test addons contribute the
registry entries. There is no second mod/build selection JSON. See the working
[Item Blacklist example](../iat_item_blacklist/tests/README.md).

## Execution boundary

DayZ dispatches EOn events to multiple levels of the inheritance chain. Adding an
override cannot suppress the original TestFramework handler, and calling super
can duplicate it. See [Bohemia T164047](https://feedback.bistudio.com/T164047).

The runtime keeps the native handlers and TFModule execution/results. Its
ordinary `TFModule.Run` override gates callback execution until preparation and
withholds completion until cleanup, preventing premature entity deletion.
The shared registry queue creates scenarios contributed by loaded test addons.
The separate lifecycle proof uses its own observer to check the runtime itself.

## Packing and running

| RAG setting | Value |
| --- | --- |
| Source | This dayz-test-harness folder |
| Runtime addon | framework |
| Self-test addon | tests (optional for other consumers; required by lifecycle-proof) |
| Packed output used by the supplied profile | Z:/DayZ/Modding_Packed/@IAT_TestHarness |

The runtime defines CfgPatches `IAT_TestFramework`; it is distinct from the older
scenario harness's IAT_TestHarness API. Consumer addons can guard references with
that define to keep the runtime optional in ordinary gameplay.
Both new addons compile their testing scripts only in diagnostic builds.

After packing both addons, run from the repository root in Git Bash:

```bash
./dayz-launch/dayz.sh autotest ./dayz-launch/profiles/lifecycle-proof
```

The mission and run profile live in dayz-launch; Python verification is at
dayz-launch/lib/verify_lifecycle.py. Mod test profiles instead use the generic
dayz-launch/lib/verify_tests.py, which checks registrations, assertions, lifecycle
ordering, destruction, summary counts, and engine termination. Both share engine
diagnostic handling in engine_logs.py. There are no build scripts, staging folders,
packed outputs, or run logs maintained in this source folder.

## Verification scope

The [self-tests](tests/README.md) check waiting across frames, native callback
ordering, cleanup after failed preparation, real fixture deletion, idempotence,
and transition to the next scenario. After adding mod registration, the addons
still passed all 37 assertions on DayZDiag 1.30.164.289 on November 10, 2026.
Evidence is retained at
dayz-launch/profiles/lifecycle-proof/autotest/20261110T185704Z.mfBo7G/verification.json.
The first consumer, Item Blacklist, passed 51 assertions across three registered
scenarios. Its opt-in deliberately failing control also verified cleanup and
continuation to the mod scenarios, with launcher exit 1. See its test guide for
the retained reports and coverage limits.

Timeout/error branches beyond those scenarios, nonparticipating tests,
multiplayer, and full actions/animations require separate characterization.
Historical standalone proof evidence is preserved under that launch profile's
autotest/archive/standalone-proof folder. The original P: harness is unchanged.
