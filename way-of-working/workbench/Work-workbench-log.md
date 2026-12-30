# Kinetra's run log and its channels

A log is most useful when it was already on before something went wrong. That works only when it costs almost nothing and when you can silence the parts you do not care about. Kinetra's log is built for that: each part of a program writes under its own name, and you choose per name how much you want to hear.

## Table of contents

- [From an event to a line](#from-an-event-to-a-line)
- [Choosing what you hear](#choosing-what-you-hear)
- [Where it goes](#where-it-goes)
- [What a record holds](#what-a-record-holds)
- [Categories](#categories)
- [Cost](#cost)

[Finding out what a run did](Work-workbench) · [Documentation index](Home)

## From an event to a line

```mermaid
flowchart LR
    Code["Systems, labs, Runtime"] -->|"write(level, category, message, fields)"| Log
    Log -->|"enabled(category, level)?"| Log
    Log --> Ring["RingLogSink<br/>last N records in memory"]
    Log --> Json["JsonLinesLogSink<br/>one JSON object per line"]
    Log --> Text["TextLogSink<br/>readable lines, e.g. stderr"]
```

*Takeaway:* a record passes two filters, the level of its category and the level of each sink, and is made only when it passes.

A run makes one `kinetra::Log` ([log.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/log.h)) and passes it by reference to whatever writes in it. There is no global log, because [global state is not allowed](Work-conventions#state-units-and-determinism). It needs no window. One thread writes at a time: the log is not safe for several.

At the start of each tick the run calls `set_time({tick, frame})`, and every record then carries that tick and frame. Without a window the frame remains 0.

## Choosing what you hear

A record has a **level**: `error`, `warn`, `info`, `debug` or `trace`, from serious to detailed. Choose a level and you get that one and everything more serious. `off` silences.

It also has a **category**, a name with dots and the most general part first, such as `simulation.pipeline`. `set_level("simulation", LogLevel::debug)` counts for everything below `simulation` too. When several apply, the longest name wins. `a.b` covers `a.b.c` but not `a.bc`. A category without a level of its own gets the default. An empty part in the name throws `std::invalid_argument`.

On a command line, `parse_log_level()` reads `--log-level`, in lowercase only.

## Where it goes

A *sink* is a place where records end up. Each has its own level, given when you make it. A usual pair is a file with everything at `trace` and the terminal at `warn`.

- **`JsonLinesLogSink`** writes a file for programs, [one object per line](Work-workbench#reading-a-log). It flushes after an error, so a crash right after it still leaves the error on disk.
- **`TextLogSink`** writes for people: `[tick 12 frame 3] info simulation.pipeline: message seed=42 name="text"`. A line break inside a text stays `\n`, so every record is one line. It flushes after every record.
- **`RingLogSink`** keeps the last records in memory and counts what it dropped (`dropped()`). `clear()` empties it. A size of zero throws.

The first two write to a stream that you own, and that must live longer than they do. If a sink throws, whoever wrote the record gets the exception.

## What a record holds

Next to its message a record has *fields*, values with a name: `{"seed", 42}`. Two things may surprise you. A `char` is stored as a number, its code; pass `std::string(1, c)` when you mean the letter. And a number that is infinite or not a number becomes `null`. Any other number is written so that reading it back gives exactly the same value.

`write_events()` writes what an `EventLog` holds, one record per event.

## Categories

| Category | Written by | What |
| --- | --- | --- |
| `runtime.window` | `Runtime` | What the window has to do without, such as its icon or Wayland (`warn`); that it opened on Wayland (`info`) |
| `runtime.scene` | `Runtime` | That a tilted view keeps [hard edges](Engine-ui-camera-views-drawing#smooth-edges), a lit scene is not drawn with [fewer pixels](Engine-ui-camera-views-lit-resolution#invariants-and-contracts) or goes without [shadows](Engine-ui-camera-views-lit-shadows#invariants-and-contracts), and why (`warn`) |
| `runtime.history` | `Runtime` | Why the [last seconds of frames](Engine-runtime-history) are not kept (`warn`) |
| `runtime.file_dialog` | `Runtime` | Why the [file dialog](Engine-runtime-file-dialog) failed (`warn`) |
| `runtime.pacer` | `Runtime` | That VSync is not available, and at which rate frames are drawn instead (`warn`) |
| `debug.swap` | The [debug menu](Engine-launcher-overlays), and switching a system by name | One record per change (`info`): what was changed, how, and the old and new value |

A `Runtime` without a log writes its warnings to the terminal. A game adds categories under its own name, `<lab>.<topic>`.

## Cost

A record that nobody wants costs a comparison or two. The log first compares its level with the most talkative level that any category and any sink accept. So you can leave the calls in the code.

When it is expensive to *describe* something, use `write_from()`. It makes the record only when it will be written.
