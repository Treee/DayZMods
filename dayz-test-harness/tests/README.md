# Framework self-tests

This optional addon depends on IAT_TestFramework and exercises the framework
through real vanilla initialization/frame callbacks and disposable game items.

| Scenario | Prepare frames | Body calls | Cleanup frames |
| --- | --- | --- | --- |
| First | 2 | 1 | 5 |
| Second | 3 | 2 | 4 |
| FailedPrepare | 4 | 0 | 3 |
| AfterFailedPrepare | 5 | 4 | 2 |

FailedPrepare deliberately fails after creating its fixture. The proof expects
no test-body calls, successful cleanup, and execution of the following scenario.
Completed preparation and cleanup are explicitly called again to check that
they retain one fixture and perform only one deletion.

IAT_LifecycleProof is the test queue/observer; IAT_LifecycleProbe is the native
TestFramework-derived entity. Their behavior is independent of source layout.
The launcher verifier checks the logs for 37 passing assertions, ordering,
distinct frames, expected callback counts, and normal engine termination.

Pack framework and tests with RAG, then use the lifecycle-proof profile in
dayz-launch. Its `-iatLifecycleProof=1` argument selects the proof queue; ordinary
mod test profiles use the shared registry queue instead.

`IAT_AssertionFailureProbe` is a separate opt-in control for the generic mod-test
queue. With both addons packed, run:

```bash
./dayz-launch/dayz.sh autotest ./dayz-launch/profiles/item-blacklist -- -iatAssertionFailure=1
```

This inserts a deliberate failure before the mod scenarios. It must clean up,
allow the mod scenarios to finish, and produce launcher exit 1 with exactly its
expected failed assertion. A crash or cleanup/run error is exit 2 and invalidates
the experiment. Without that argument the failure control is not registered.
