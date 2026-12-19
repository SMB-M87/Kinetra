# Troubleshooting as an agent

How an agent, or a person, finds out what a run of a Kinetra application did, without adding print statements: what the engine offers today, and how to use it. Each step of the workbench plan (SMB-M87/Kinetra#422) extends this page: the run log first, then evidence from CI, stable ids, a control channel, fingerprints and snapshots, and run records.

## Table of contents

- [The run log](#the-run-log)
- [Categories](#categories)
- [Reading a log](#reading-a-log)
- [Cost](#cost)
- [Evidence of a failed test](#evidence-of-a-failed-test)
- [Fingerprints and snapshots](#fingerprints-and-snapshots)
- [Run records](#run-records)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

## The run log

`kinetra::Log` ([log.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/log.h), header-only, headless) is the log of one run. The run owns it and passes it by reference to whatever logs: there is no global log, in line with the [conventions](Work-conventions#state-units-and-determinism).

```mermaid
flowchart LR
    Code["Systems, labs, Runtime"] -->|"write(level, category, message, fields)"| Log
    Log -->|"enabled(category, level)?"| Log
    Log --> Ring["RingLogSink<br/>last N records in memory"]
    Log --> Json["JsonLinesLogSink<br/>one JSON object per line"]
    Log --> Text["TextLogSink<br/>readable lines, e.g. stderr"]
```

*Takeaway:* a record passes two filters, its category's level and each sink's level, and is built only when it passes.

- **Levels:** `error`, `warn`, `info`, `debug`, `trace`, and `off` to silence. A level lets that level and every more severe one through. `parse_log_level()` reads a command line's `--log-level` in lowercase only; `off` is never a record's level.
- **Categories:** dotted names, most general part first. `set_level("simulation", LogLevel::debug)` covers `simulation.pipeline`; the longest prefix wins; a category nothing was set for has the default level. `a.b` covers `a.b.c` but not `a.bc`. `set_level(category, level)` throws `std::invalid_argument` unless the category is one or more nonempty parts joined by dots.
- **Time:** the run calls `set_time({tick, frame})` at the start of each tick; every record carries that tick and frame. A headless run leaves the frame at 0.
- **Fields:** named values (`{"seed", 42}`) kept as a truth value, a whole number, a number or text: a signed whole number is kept as `std::int64_t`, an unsigned one as `std::uint64_t`, a floating-point one as double, text as UTF-8 passed through byte for byte. A `char` is a whole number, its code, not text: pass `std::string(1, c)` for a character. A double that is not finite is written as `null`, any other as the shortest decimal that reads back as the same double.
- **Sinks:** each has its own level, fixed at construction. A JSON-lines file at `trace` beside a terminal at `warn` is the usual pair. `JsonLinesLogSink` and `TextLogSink` borrow their stream, which must outlive them; the JSON sink flushes after an error record, so a crash right after it still leaves it on disk, and the text sink after every record. `RingLogSink` keeps the last `capacity` records and counts what it dropped (`dropped()`); a capacity of zero throws, and `clear()` empties it and resets `dropped()`. A sink's exception passes to the caller of `write()`. The log is not thread-safe: one thread writes at a time.
- **Text lines:** `TextLogSink` writes `[tick 12 frame 3] info simulation.pipeline: message seed=42 name="text"`; values as in JSON, and the category, message and keys escaped the same way without quotes, so a line break in them stays `\n` and every record is one line.
- **Events:** `write_events()` writes the events of an `EventLog` as records, one each.

The log only observes: no decision of the simulation reads it, so a run gives the same result with any levels and sinks.

## Categories

| Category | Written by | What |
| --- | --- | --- |
| `runtime.window` | `Runtime` | What the window does without, such as its icon (`warn`) |
| `runtime.pacer` | `Runtime` | VSync unavailable, and the rate frames are paced at instead (`warn`) |
| `debug.swap` | `log_swaps`, `switch_system` with a `Log` ([debug_steer.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_steer.h)) | One record per change made through a debug row or a system by name (`info`, message `swap`): `id`, `label`, `op` (`action`, `set`, `increase`, `decrease`, `switch`), `input` for `set`, and `old` and `new` (left out for a button) |

A `Runtime` given no log writes these warnings to stderr itself. Applications add their own categories under their name (`<lab>.<topic>`).

## Reading a log

A JSON line holds the keys `tick`, `frame`, `level`, `category`, `message` and `fields`, always in that order; a field repeated in `fields` is written as often as it occurs:

```json
{"tick":12,"frame":3,"level":"warn","category":"runtime.pacer","message":"VSync unavailable; pacing frames by the display's refresh rate","fields":{"reason":"...","frames_per_second":60}}
```

To find the first trouble of a run, filter by level and category, then read the ticks around it: `grep '"level":"error"' run.jsonl | head -1`, or `jq 'select(.category == "simulation" or (.category | startswith("simulation.")))'`, which covers a category and those below it as the log's own levels do.

## Cost

Logging that is off costs a comparison or two: `enabled()` first compares the record's level with the most permissive level any category and any sink accept, and a log without sinks accepts nothing. `write_from()` and `write_events()` build a record only when it will be written, so a record that is expensive to describe costs nothing while its level is off.

## Evidence of a failed test

A test that fails in CI leaves its log ring, seed and last inspector trace behind, so an agent reads why it failed without running it again (SMB-M87/Kinetra#423).

- **In a test:** link `Kinetra::TestArtifacts` and declare a `kinetra::testing::FailureArtifacts` (`<kinetra/testing/failure_artifacts.h>`, in `tests/support`) after the `RingLogSink` it reads. Give it the seed with `seed()`, the ring with `log()`, the inspector with `inspector()` each time it changes, and further files with `file()` or, for a file the run wrote such as a Lab run log, `copy()`. When the case ends after a check failed while it lived, or an exception leaves it, it writes them; a case that passes writes nothing, and a subcase that passes in a later run of the case leaves the evidence of one that failed.
- **Where:** into `$KINETRA_ARTIFACTS/<file stem>.<case>/`, the case name with every character other than letters, digits, `-`, `_` and `.` made `_`, and a name over 120 bytes cut to 111 and a hash. The files directly in the folder are removed before each write. With `KINETRA_ARTIFACTS` unset, as on a developer's machine, nothing is written.
- **What:** `evidence.json` (test, seed, records kept and dropped, the files), `seed.txt`, `log.jsonl` (the ring, one JSON line per record as above), `inspector.txt` (the title, `## <heading>` and `<label>: <value>` per row) and the further files.
- **In CI:** the `linux` and `windows` jobs of `ci.yml` set `KINETRA_ARTIFACTS` to `failure-evidence/` in the workspace and, when the job fails, upload it as the artifact `failure-evidence-linux` or `failure-evidence-windows-<MSYSTEM>`, kept 14 days. Read it with `gh run download <run id> -n failure-evidence-linux -D evidence`, then `cat evidence/*/evidence.json`. A run in which no test wrote evidence uploads none.

## Fingerprints and snapshots

Two runs that should be equal are compared by one number per tick, and a tick that throws leaves the state it threw in (SMB-M87/Kinetra#426). Everything is in [fingerprint.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/fingerprint.h) and [snapshot.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/snapshot.h), header-only and headless.

- **Fingerprint:** `kinetra::Fingerprint` is a 64-bit FNV-1a over the exact bits of what is added, eight bytes per value, the same on every platform. A state that hashes itself has `fingerprint()` (the `Fingerprinted` concept); `first_difference()` of two runs' fingerprints, one per tick, is the first tick where they part.
- **Per tick:** `FingerprintHook<State, Count>` is a `PipelineHook` that, once switched `on(true)`, fingerprints the state after each system of a pipeline run: `tick()` is the tick's fingerprint, `system(i)` the one after system `i`, so the first divergent system shows too. Off, it costs a branch per system. `tick()` and `system(i)` are `std::nullopt` while the hook is off, and `system(i)` also when system `i` did not run; an index at or past `Count` throws `std::out_of_range`. Switching the hook on or off forgets what it has.
- **Snapshot:** the `Snapshot<T, Rules...>` concept is `store(std::ostream&)`, `T::restored(std::istream&, rules...)` (returning a `T`, or a `std::unique_ptr<T>` for a state that cannot move) and `fingerprint()`, with the promise that store, restore and run on gives the same fingerprints as running on. A stored state starts with one header line, `kinetra-snapshot 1 <kind> <version> tick <tick> fingerprint <16 hex>` (`write_snapshot_header()`, `read_snapshot_header()`); `check_restored()` refuses a restored state whose fingerprint differs from the header's. The kind is a nonempty word of `a-z 0-9 _ - .`; `write_snapshot_header()` throws `std::invalid_argument` for any other before writing anything, and `read_snapshot_header()` throws `std::runtime_error` for a missing or malformed line, another header version or another kind. Each application's `<kind>` and `<version>` and what follows the header are its own; Kinetra-Lab's labs list theirs in their READMEs.
- **Exact text:** [exact_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/exact_text.h) writes a float or double as the 16 hexadecimal digits of its bits (`float_text()`, `double_text()`, `point_text()`) and reads them back (`float_of()`, `double_of()`), with `number_of()` and `flag_of()` for whole numbers and truth values: a stored state reads back to the same bits on every platform. A reader that gets anything else throws `std::runtime_error` naming the value.
- **A mechanism's state:** a snapshot stores state, not a replay. Each engine mechanism that changes while it runs (`ContactTracker`, `PassingCoordinator`, `MakeWay`, `RightOfWay`, `StallDetector`, `ProgressWindows`, `RouteFollower`, `TrafficGate`, `WeightedGrid` and the clocks) has `store_state(StateWriter&)` and `restore_state(StateReader&)`, and `Body` and `SteeringForces` have free functions of those names ([state_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_text.h), defined in [state.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/state.cpp)).

  The state is lines of a tag and exact words (a list is one line with its count, so a lost value cannot pass for another line, and a count above 2^24 is refused by default; an enumeration past its last value is refused; a reader of a whole state calls `end_line()` after its last value, so a word too many is refused as well; a `ContactTracker` stores the pairs of its last update, not the previous tick's, which the next update swaps in; a `WeightedGrid` stores its blocked cells and weights, and its size, a rule it was built with, must match); the rules a mechanism was built with are not in it, so the application builds the mechanism with the same rules and then restores into it. A reader throws `std::runtime_error` on a line, a word or an index it did not expect. Caches that never change a result (`BoundsCache`, `OverlapSweep`) and records no decision reads (`EventLog`) are not stored.
- **A fault:** `write_fault()` writes a `RingLogSink`'s records as JSON lines, then an error record in `simulation.fault` with the exception's text, and the state's snapshot as the throw left it. Which files they go to is the application's choice.

## Run records

A fault an agent saw once becomes a test when the run that led to it can be played again (SMB-M87/Kinetra#427, [#580](https://github.com/SMB-M87/Kinetra/pull/580)). A run record is that run as text: the seed and configuration that build it, then, frame by frame, the commands that changed it and the tick and [fingerprint](#fingerprints-and-snapshots) each frame reached. `replay()` builds the run anew, runs the same frames with the same commands and names the first frame where tick or fingerprint differ, in one JSON line. The format, the recorder and the replay are in [Control](Engine-control#run-records-and-replay).

```text
drive a run over the channel, recording --> see the fault at tick N
replay the record to tick N --> {"replay":"diverged","divergence":{"frame":..,"reason":"fingerprint",..}}
commit the record and a replay test --> the fault stays found
```

- **Why frames, not ticks.** An `input` acts in the next frame, and a paused frame that runs no tick still takes it; a record keyed by tick would lose that. A frame with nothing new has no line but keeps its number, so the replay runs it too.
- **In Kinetra-Lab**, Demo, Dotio and i4sim record a `--control-port` run with `--record FILE` and replay it with `--replay FILE --to TICK`, and each keeps a committed record that CI replays ([Lab's run records](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-diagnostics#run-records)).
- **A first divergence** is the tick to read the [run log](#the-run-log) at, or to store a [snapshot](#fingerprints-and-snapshots) before.
