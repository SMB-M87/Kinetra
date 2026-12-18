# Troubleshooting as an agent

How an agent, or a person, finds out what a run of a Kinetra application did, without adding print statements: what the engine offers today, and how to use it. Each step of the workbench plan (SMB-M87/Kinetra#422) extends this page: the run log first, then evidence from CI, stable ids, a control channel, fingerprints and snapshots, and run records.

## Table of contents

- [The run log](#the-run-log)
- [Categories](#categories)
- [Reading a log](#reading-a-log)
- [Cost](#cost)

[Project overview](../README.md) · [Documentation index](README.md) · [Agent rules](../.agents/README.md)

## The run log

`kinetra::Log` ([log.h](../include/kinetra/simulation/log.h), header-only, headless) is the log of one run. The run owns it and passes it by reference to whatever logs: there is no global log, in line with the [conventions](conventions.md#state-units-and-determinism).

```mermaid
flowchart LR
    Code["Systems, labs, Runtime"] -->|"write(level, category, message, fields)"| Log
    Log -->|"enabled(category, level)?"| Log
    Log --> Ring["RingLogSink<br/>last N records in memory"]
    Log --> Json["JsonLinesLogSink<br/>one JSON object per line"]
    Log --> Text["TextLogSink<br/>readable lines, e.g. stderr"]
```

*Takeaway:* a record passes two filters, its category's level and each sink's level, and is built only when it passes.

- **Levels:** `error`, `warn`, `info`, `debug`, `trace`, and `off` to silence. A level lets that level and every more severe one through.
- **Categories:** dotted names, most general part first. `set_level("simulation", LogLevel::debug)` covers `simulation.pipeline`; the longest prefix wins; a category nothing was set for has the default level.
- **Time:** the run calls `set_time({tick, frame})` at the start of each tick; every record carries that tick and frame.
- **Fields:** named values (`{"seed", 42}`) kept as a truth value, a whole number, a number or text.
- **Sinks:** each has its own level, fixed at construction. A JSON-lines file at `trace` beside a terminal at `warn` is the usual pair.
- **Events:** `write_events()` writes the events of an `EventLog` as records, one each.

The log only observes: no decision of the simulation reads it, so a run gives the same result with any levels and sinks.

## Categories

| Category | Written by | What |
| --- | --- | --- |
| `runtime.window` | `Runtime` | What the window does without, such as its icon (`warn`) |
| `runtime.pacer` | `Runtime` | VSync unavailable, and the rate frames are paced at instead (`warn`) |

A `Runtime` given no log writes these warnings to stderr itself. Applications add their own categories under their name (`<lab>.<topic>`).

## Reading a log

A JSON line holds the keys `tick`, `frame`, `level`, `category`, `message` and `fields`, in that order:

```json
{"tick":12,"frame":3,"level":"warn","category":"runtime.pacer","message":"VSync unavailable; pacing frames by the display's refresh rate","fields":{"reason":"...","frames_per_second":60}}
```

To find the first trouble of a run, filter by level and category, then read the ticks around it: `grep '"level":"error"' run.jsonl | head -1`, or `jq 'select(.category == "simulation" or (.category | startswith("simulation.")))'`, which covers a category and those below it as the log's own levels do.

## Cost

Logging that is off costs a comparison or two: `enabled()` first compares the record's level with the most permissive level any category and any sink accept, and a log without sinks accepts nothing. `write_from()` and `write_events()` build a record only when it will be written, so a record that is expensive to describe costs nothing while its level is off.
