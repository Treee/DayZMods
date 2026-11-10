---
name: dayz-test-harness
description: Prepare test addons and build, run, and interpret engine-backed tests with this workspace's DayZ test harness and DayZDiag. Use for harness execution, fixture setup, and build or runtime diagnosis; test design and production behavior remain with the TDD roles.
---

# DayZ test harness

Provide the DayZ-specific execution mechanics for test authors and implementers. Preserve the selected behavioral contract and task scope. Do not weaken assertions, change gameplay, or modify the harness simply to make a run pass.

## Locate and read the maintained guidance

Locate the harness from the user's supplied path or the current workspace, normally `dayz-test-harness/`. A harness root contains `run.ps1`, `lib/`, and `source/`. Do not assume it is beside the installed skill or copy machine-specific paths into this skill. If it is absent, ask for its location rather than installing tools or reconstructing a runner.

Paths below are relative to that harness root:

- Read `README.md` for the supported workflow and `CAPABILITIES.md` for verified behavior and limits before setting up or running tests. Treat dated observations as evidence, not guarantees for every engine version.
- Inspect the selected machine config, normally `config.local.json`, and the mod's `dayz-tests.json`. Use `config.example.json` only when configuration needs to be created.
- For new addons, inspect `templates/mod/`, including `tests/config.cpp`, `tests/$PBOPREFIX$`, and the example scenario script. Use `examples/baseline/` for a working fixture and cleanup example.
- When diagnosing behavior not explained by the docs, inspect `run.ps1`, the relevant `lib/` helper, or `source/iat_test_harness/`. These maintained files are the authority for current implementation details.

Reuse these resources rather than maintaining duplicate templates or a second command wrapper in the skill.

## Resolve the execution context

Use `-Describe` to inspect resolved configuration when necessary; it does not build, launch DayZ, or create run artifacts. Confirm source, packed output, addon selections, and dependency locations. Read local versus Workshop dependency conventions from the README; preserve their configured order and existing drive or junction paths.

On the configured machine, sandboxed automation cannot see the user's P: mapping. Build/game commands need the Windows context that can access P:, the builder, and external packing folders. Use the normal execution permission mechanism when required. Do not rewrite permanent config to physical paths to work around a missing drive mapping, or write through an out-of-workspace junction without the needed permission.

Builds write packed output and staging files; game runs create logs and profiles. Keep source and packed output distinct. A packed-only mod is run with `-SkipBuild`. Only one harness pipeline may run at a time; do not parallelize engine runs or terminate another diagnostic instance just to acquire the slot.

When source edits are prohibited or inaccessible, a standalone test addon can load the already-packed mod as a dependency. Give it its own identity, prefix, and output; do not silently replace the target mod's tests or production addon. Rebuild a dependency only when its source changed and that action is in scope.

## Prepare engine-backed tests

Follow the current starter conventions. Preserve these invariants:

- Test addon `requiredAddons` references the production **CfgPatches name**, plus config dependencies needed by fixtures. The PBO prefix and CfgMods script paths agree; the test addon has its own identity.
- Both `DIAG_DEVELOPER` and `IAT_TestHarness` guard harness script references. The harness is optional for ordinary gameplay; do not add it as a mandatory addon dependency.
- Cases extend `IAT_ScenarioCase`, identify `Mod`, `Suite`, and a unique `Name`, and register in `IAT_ScenarioRegistry`. `Mod` matches the selected mod config. Review registration against intended coverage: a forgotten case cannot be detected by the runner.
- `Prepare`, `Execute`, and `Cleanup` are frame-driven stages: false waits, true completes. Arrange deterministic state in Prepare, act once in Execute, and use `Check` for informative assertions. Guard actions that must run once across frame waits. Use bounded stages rather than sleeps.
- Cases share the mission player. Cleanup restores changed effects/state and deletes created objects, including after partial setup or a failed assertion. Use per-run profile storage for mutable test data; do not change the shared mission for an individual case.

Use the current packed, frame-driven workflow. A new native TestFramework integration, file-patching workflow, or dedicated-server runner is separate harness development, not a routine test setup choice.

## Build and run

Invoke the public runner from the appropriate workspace directory, substituting the actual mod path and optional test name:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\dayz-test-harness\run.ps1 -Mod 'P:\my_mod'
powershell -NoProfile -ExecutionPolicy Bypass -File .\dayz-test-harness\run.ps1 -Mod 'P:\my_mod' -Test 'CaseName'
powershell -NoProfile -ExecutionPolicy Bypass -File .\dayz-test-harness\run.ps1 -Mod 'P:\Mods\@PackedMod' -SkipBuild
```

Use the discovered runner path if its location differs. Use `-Config` for a selected machine config and `-HashArtifacts` when loaded-PBO identity needs stronger evidence.

Run the targeted case during an increment, then the affected suite for regression verification. Do not use `-SkipBuild` after source or test edits: it would exercise stale selected-mod PBOs. RAG's saved settings and the pipeline own build behavior as documented; do not override pipeline-owned paths, addon selection, or evidence options. Let the runner manage process lifetime and verification.

## Interpret and route the result

Read the current run's `result.json`, then `test-report.json` and discovery when present. Use `run.json` for configuration and loaded-artifact provenance. For build errors inspect build summaries/logs; for script errors or crashes inspect the run's profile logs. Never infer success from an old report, a single assertion line, or process exit alone.

- **Exit 0 / PASS:** Selected discovered cases passed and verification accepted their cleanup and engine termination. State what those cases prove.
- **Exit 1 / TEST_FAILURE:** Inspect the reason. A behavioral assertion may establish TDD red; a stage timeout is not automatically a failure for the intended behavior. An intentionally failing probe succeeds as an experiment only when the expected assertion failed and fixture, cleanup, and engine verification remained valid.
- **Exit 2 / RUN_ERROR:** A build, configuration, discovery, cleanup, script, crash, whole-run timeout, or verification problem invalidates the run. This is infrastructure or fixture work, not behavioral red. A crash after the expected assertion still invalidates the experiment.

The engine process exit code differs from the runner exit code. Delegate installed-engine quirks and known-diagnostic filtering to the maintained verifier. Do not broaden its exceptions, ignore crash evidence, or rerun until green without investigating an unexplained error. Diagnose and make an evidence-supported correction within scope; if blocked by an unavailable tool or permission, report the exact blocker without claiming execution.

Hand a valid behavioral failure to the implementer, a faulty assertion to the test author, and a contract ambiguity to requirements gathering. Keep isolated deliberately failing probes out of normal mod test runs. For harness implementation changes, use `tests/checks.ps1` and the relevant documented engine probes; ordinary skill edits do not require another game launch.

Report the command, run directory, status, selected cases, material failure reason, cleanup outcome, and verification limits. Engine-backed component tests do not alone establish full action/animation, dedicated-server, multiplayer, or persistence behavior. If available, the sibling `tdd-cycle` skill coordinates the broader workflow; this execution skill also works independently.
