# DayZ diagnostic launcher

One Bash script starts the diagnostic server, client, or engine tests for a
selected profile. Use **Git Bash on Windows**, with Steam running. Test
verification also requires Python 3.
Launch commands consume already-packed mods; they do not build them.

From this folder:

```bash
./dayz.sh server profiles/treemods
# Wait for the server to finish starting, then:
./dayz.sh client profiles/treemods
```

Select `profiles/westernz` or `profiles/vanilla` the same way. If your shell needs
an explicit interpreter, use `bash ./dayz.sh ...`. Close the client and server
yourself before starting another setup; all three default to port 2302.

Server/client startup clears only that role's old root-level logs immediately
before launching. Starting a client leaves server logs intact. For optional manual
cleanup, stop both processes and run:

```bash
./dayz.sh clear-logs profiles/treemods
```

The script clears `.log`, `.rpt`, `.mdmp`, and `.adm` files, case-insensitively,
directly inside the selected role's profile folder. It retains nested files,
settings, permissions, mission saves, and other profiles. A cleanup failure
prevents startup. Check `server/launcher.log` or `client/launcher.log` for native
launch output, and the same directory's script/RPT files for engine output.
The printed process number is a Bash process identifier; Windows can report a
different PID. A successful server/client command means the process was started,
not that scripts compiled or a client connected. Autotest instead waits for
verification and retains each run's logs.

## Autotests

```bash
./dayz.sh autotest profiles/item-blacklist
./dayz.sh autotest profiles/lifecycle-proof
```

Item Blacklist runs every registered scenario from its loaded test addon. The
lifecycle-proof profile separately runs four framework self-test scenarios.
The shared runtime and probe source live beside the launcher in
[dayz-test-harness](../dayz-test-harness/README.md).
RAG builds the framework and its optional self-test addon; the launcher consumes
the packed output. The harness folder contains only source and documentation.

The profile selects `missions/test.chernarusplus`. That mission creates a fresh
local survivor, initializes the handler required by vanilla OnUpdate, and starts
the shared registry queue. Mods contribute registrations in their test addons;
the launcher does not list individual cases. The lifecycle-proof profile passes
`-iatLifecycleProof=1` to select its separate observer/queue instead. The mission
omits unrelated effect-area/bunker-object spawning. Existing
server missions retain their own startup and economy behavior.

The profile's testing settings are:

```bash
AUTOTEST_MISSION='../../missions/test.chernarusplus'
AUTOTEST_PROFILE='autotest'
AUTOTEST_MODS=(
  'Z:/DayZ/Modding_Packed/@IAT_TestHarness'
)
AUTOTEST_VERIFY='../../lib/verify_tests.py'
AUTOTEST_TIMEOUT=90
AUTOTEST_ARGS=(
  -window -x=800 -y=600 -noPause -dologs -scriptDebug=true
  -scrAllowFileWrite -noFilePatching -nosplash
)
```

`AUTOTEST_MODS` load first, followed by the profile's ordered Workshop and local
mods. Server/client launches ignore the test-only array. Every test-only mod
must contain a packed PBO under Addons; missing output prevents startup. Paths
resolve beside profile.conf. There is no native `-autotest` argument, suite
selection JSON, or duplicate list of addons to pack.

Each run gets a fresh `autotest/<UTC timestamp>.<unique suffix>/` directory:

- Native script/RPT/error/crash logs and `launcher.log` with the resolved command.
- `process-exit.txt` recording raw shell status, normalized status, and timeout.
- `verification.log` with the verifier's explanation.
- `verification.json` from the selected verifier.

Previous runs and other role directories are retained. `clear-logs` still only
clears server/client root logs. Configuration and test arguments are validated
before the test process starts. Managed mission/profile/mod arguments and
connection/native-autotest flags cannot be overridden by terminal arguments.

Unlike server/client startup, autotest waits and returns the verified outcome:

| Exit | Meaning |
| --- | --- |
| 0 | The selected verifier accepts the completed run |
| 1 | Completed test/proof assertions failed |
| 2 | Configuration, timeout, compilation, crash, incomplete run, or verification error |

The deadline applies to the process started by this invocation. Timeout or
interruption cleanup targets that child only. Diagnostic exit -1 appears as 127
in this Git Bash installation (or 255 in shell fixtures); normalization alone
cannot pass a run. The verifiers additionally require current test evidence,
normal RPT termination, and no unexpected script errors or crash artifacts.
Accepted vanilla debug-profile and single bunker-manager leak diagnostics remain
recorded in the report and raw logs.

`AUTOTEST_VERIFY` is a Python script invoked with the run directory and
`--process-exit=<normalized status>`. It returns 0, 1, or 2. Use
`lib/verify_tests.py` for registered mod scenarios and `lib/verify_lifecycle.py`
for the framework's four-scenario self-test. They share baseline engine-log
inspection in `lib/engine_logs.py`. The generic verifier checks registrations,
assertions, cleanup, completion/destruction ordering, and final counts. A normal
failed assertion allows later scenarios to run; cleanup/run errors stop the queue
and reject the run. Missing tests or zero assertions cannot pass.

The Item Blacklist profile adds its packed folder to `LOCAL_MODS`; the framework
is in `AUTOTEST_MODS`. Its three scenario registrations belong to the mod's
`tests` addon. The same pattern allows additional mods to contribute tests just
by loading their packed test addons. Existing IAT_ScenarioCase suites require
explicit migration to vanilla TestFramework subclasses.

To pack the framework and its self-tests in RAG, select:

| Setting | Value relative to repository root |
| --- | --- |
| Source | `dayz-test-harness` |
| Addons | `framework`, `tests` |
| Output | `Z:/DayZ/Modding_Packed/@IAT_TestHarness` |

Build profiles and staging remain with RAG; no build helper or generated output
is kept inside dayz-test-harness. Pack the Item Blacklist `scripts` and `tests`
addons separately from `iat_item_blacklist` to
`Z:/DayZ/Modding_Packed/@IAT_ItemBlacklist`. The harness self-test addon is optional
for normal mod runs. See [the mod's test guide](../iat_item_blacklist/tests/README.md).
Verification is launcher tooling under `lib/`. There is one game-launch path:
`dayz.sh`. No PBO or
runtime source belongs inside the launcher folder.

## Settings

Every profile directory contains exactly one maintained `profile.conf`:

```text
profiles/treemods/
  profile.conf
  autotest/      # timestamped test runs, when configured
  server/        # generated/private server settings and logs
  client/        # generated/private client settings and logs
```

Edit this file to change the player name, port, server address, paths, and mods.
It is trusted Bash configuration: use `#` for comments and arrays for mod lists
and launch arguments.

```bash
GAME_DIR='/y/SteamLibrary/steamapps/common/DayZ'
WORKSHOP_DIR="$GAME_DIR/!Workshop"
SERVER_CONFIG='../../configs/treemods.cfg'
SERVER_PROFILE='server'
CLIENT_PROFILE='client'
SERVER_IP='127.0.0.1'
PORT=2302
CLIENT_NAME='RandomSurvivor'

SERVER_ARGS=(
  -server
  -limitfps=120
  -noPause
  -forcedebugger
  -scriptDebug=true
  -dologs
  -adminlogs
  -newErrorsAreWarnings=1
  -scrAllowFileWrite
)
CLIENT_ARGS=(
  -window
  -x=1280
  -y=720
  -forcedebugger
  -scriptDebug=true
  -dologs
  -newErrorsAreWarnings=1
)

WORKSHOP_MODS=(
  '@CF'
  # "@Lad's Lighting Overhaul"
)
LOCAL_MODS=(
  'Z:/DayZ/Modding_Packed/@IAT_MoreDoors'
)
```

`SERVER_ARGS` and `CLIENT_ARGS` control the flags for their respective launches.
Remove or change entries freely; keep `-server` in `SERVER_ARGS` to run a
dedicated server. Empty or omitted arrays add no flags. Each array entry is one
argument; quote entries containing spaces. The supplied clients request a
1280×720 window. For 1024×768 instead, edit the entries to `-x=1024` and `-y=768`.

You can also pass additional arguments for a single launch:

```bash
./dayz.sh server profiles/treemods -- -freezecheck
./dayz.sh client profiles/treemods -- -noPause
```

The `--` separator is optional. Arguments go to DayZ after the selected profile's
array, preserving their order and quoting. The launcher does not interpret or
merge duplicate flags; use the profile to change an existing flag rather than
depending on which duplicate the engine honors. Use the named profile settings
for paths, mods, port, address, and player name so the launch summary and log
cleanup match the engine's directories. `clear-logs` accepts no extra arguments.

- Relative paths in settings resolve beside `profile.conf`, independently of
  your terminal's working directory. The directory supplied on the command line
  resolves from your terminal's working directory.
- Git Bash paths (`/y/...`) and absolute Windows paths (`Y:/...` or `Y:\...`)
  are accepted. The script passes absolute native paths to DayZ and runs it from
  its installation directory.
- Runtime server/client directories must be separate, non-overlapping children
  of the selected profile directory. This confines log deletion to that setup.
- Workshop entries are folder names under `WORKSHOP_DIR`. Local entries name
  existing packed directories. Workshop mods load first, followed by local
  mods; each array preserves its order. Empty arrays load no mods.
- The WesternZ local list retains its existing `P:/Mods/@IAT_EnhancedMedical`
  mapping. Run in your normal Windows user context with P: mounted.
- `SERVER_CONFIG` points to DayZ's own server `.cfg`, which selects the mission.
  Each supplied `.cfg` uses a separate full mission path under `missions/`.
  The script reads the absolute `template="..."` assignment and also supplies
  `-mission` to the server: the installed engine otherwise prefixes the path
  with `mpmissions\` and does not run the external mission's `init.c`.
  Keep that assignment on its own line. Update these paths if you relocate this
  checkout. Windows engine paths use backslashes in launch arguments.

Missing configuration or invalid launch settings fail before old logs are
cleared. `clear-logs` only needs valid profile paths; it works even if Steam,
the game executable, or packed mods are unavailable.

## Migrated setups

TreeMods and WesternZ retain their original active/commented mod selections,
copied server settings, permissions, and mission saves. Their clients have
independent copies of your existing client mod settings and controls. Originals
in Steam and Documents are unchanged. Old and new copies do not synchronize.

One stale TreeMods path was corrected: `Modding_Packed/@IAT_FacePaints` does not
exist, so its entry uses the already-packed local
`iat_facepaints/.hemttout/dev` output. That mod stays in the same load position;
no mod was rebuilt. The correction is commented in `profile.conf`.

Vanilla loads no mods and starts with fresh profiles. Its mission contains the
installed vanilla server `init.c`; default Chernarus economy data comes from the
game's `worlds_chernarusplus_ce.pbo`, without the custom TreeMods economy files.

Actual `configs/*.cfg`, generated server/client directories, mission storage,
and the copied private ReportTool configuration are ignored by Git. Sanitized
`configs/*.cfg.example` files are tracked. On a fresh checkout, copy each example
to the corresponding `.cfg`, set any private passwords, and update mission paths.

## Verification

The Item Blacklist profile passed three registered scenarios and all 51
assertions on November 10, 2026, on DayZDiag 1.30.164.289, returning 0. Its report
is `profiles/item-blacklist/autotest/20261110T185543Z.cr2EUP/verification.json`.
The failure-control run at
`profiles/item-blacklist/autotest/20261110T185418Z.WPvZt2/verification.json`
returned 1: its deliberately failed first scenario cleaned up, then all three
mod scenarios passed. File fixtures were removed before entity destruction.
Dedicated-server inventory deletion is outside this local configuration-test
coverage.

On November 10, 2026, `dayz.sh autotest profiles/lifecycle-proof` passed all
37 assertions across four scenarios on DayZDiag 1.30.164.289 and returned 0.
The latest verified run is
`profiles/lifecycle-proof/autotest/20261110T185704Z.mfBo7G/verification.json`,
after adding the shared mod registry and runner. Earlier integration and
separated-addon runs are also retained.
Raw shell exit 127 was normalized to -1, with complete test evidence and normal
RPT termination independently verified. The first run's exit-mapping rejection
remains recorded in its own directory.

All 43 launcher/verifier checks pass. They cover profile-relative paths, test-only mod
ordering, retained evidence, waiting, native Windows exit normalization,
deadlines, verification failures, rejection of exit-zero runs without tests,
registered-case evidence, assertion failures, and lifecycle ordering.

Run the disposable filesystem/substitute-executable checks with Python 3:

```bash
python -m unittest discover -s dayz-launch/tests -v
```

Run that command from the repository root. Python is used for development tests
and autotest verification. Server/client startup needs Bash and the utilities
bundled with Git Bash.
If necessary, set `DAYZ_BASH` to the real Git Bash executable for tests. No JSON
parser or third-party Python packages are required.

All three server/client pairs connected in the engine. The WesternZ server
crashed during manual shutdown on two verification attempts, including one
after player logout completed; its shutdown is not verified clean. Vanilla
and TreeMods terminated successfully. Server/client commands leave game lifetime
under your control; autotest can stop only its own child on timeout/interruption.
