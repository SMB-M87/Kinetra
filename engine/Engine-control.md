# Control

The headless library `Kinetra::Control`: the agent channel, by which a program drives a run without pixels. A command interpreter reads one command per line over the run's debug rows, its time, its inspector and a synthetic input device, and answers each with one JSON line; a local TCP socket on 127.0.0.1 carries the same lines to a run that already runs (decision D2 of [the workbench plan](https://github.com/SMB-M87/Kinetra/pull/422), SMB-M87/Kinetra#425).

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)

[Project overview](Project-overview) · [Documentation index](Home)

## Purpose and scope

An agent that troubleshoots a run should not read pixels: it pauses the run, steps it, reads and sets the rows a person would click, inspects an object and sends input, all by text. The interpreter is the base, in the process, so a test scripts a session without a port; the socket sits on top of it, off until the application opens it (Lab's `--control-port`). It knows no lab: which rows exist, how an object is named and what a tick does are the application's, handed over in a `ControlTarget`. Command-line flags are Lab's (`labs/shared`), never the engine's.

## Concepts

| Term | Meaning |
| --- | --- |
| Target | `ControlTarget`: what the interpreter borrows from a run, each part optional: the rows builder, `TimeControl`, the tick, the inspector, a `SyntheticInput`, the `Log` and a quit function |
| Row id | A debug row's stable id, `<lab>.<section>.<name>` (`DebugEntry::id`, `view/debug_menu.h`): what `get`, `set` and `do` address |
| Waiting command | `step <n>` and `run-to <tick>`: answered only once their ticks ran, and the commands behind them wait too |
| Typed value | An inspector row's value as data (`InspectorRow::typed`, `view/inspector.h`), beside its display text |

## Structure

| File | Holds |
| --- | --- |
| [`interpreter.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h) | `ControlTarget`, `ControlInterpreter` and the command table with the answer format: header-only |
| [`socket.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/socket.h), [`socket.cpp`](https://github.com/SMB-M87/Kinetra/blob/main/src/control/socket.cpp) | `ControlSocket` over POSIX sockets and Winsock, and `serve()`, one frame of socket and interpreter |

## How it works

```mermaid
sequenceDiagram
    participant A as Agent
    participant S as ControlSocket
    participant I as ControlInterpreter
    participant R as Run (frame loop)
    A->>S: step 3\nget lab.world.count
    R->>S: serve(): receive()
    S->>I: submit() each line
    I->>R: TimeControl::request_steps(3)
    R->>R: three frames, one tick each
    R->>I: serve(): drain()
    I->>S: step answer, then get answer
    S->>A: two JSON lines
```

*Takeaway:* a run calls `serve()` once per frame, after its ticks; `step` waits for its ticks, so the `get` behind it reads the state after them.

A run passes `time.limit(budget)` to its clock and `time.ran(ticks)` after it, so `run-to` runs at the run's rate and stops at its tick; a headless run does the same with one tick's time per frame. A loop that calls only `time.mode()` never ends a `run-to`: `mode()` says `running` until `ran()` counts its ticks off. The commands and every key of their answers are in the table of `ControlInterpreter` in `interpreter.h`, the one place they are written down.

## Invariants and contracts

- One answer per command line, in order; a blank or `#` line gets none. A failed command answers `"ok":false` with an `error` and changes nothing.
- Every answer carries the tick at which it was given: the tick after a waiting command's ticks ran.
- Deterministic: the interpreter reads no clock, so a command at a tick does the same in a replay. Every command is a `command` record of category `control` in the run's log, with `line` and `ok`; changes made through rows wrapped by `log_swaps` (`view/debug_steer.h`) are `swap` records too.
- The socket listens on 127.0.0.1 only, serves one client at a time and never blocks longer than the wait it is given. A client gets only its own answers: when a new one connects, `serve()` has the interpreter forget what the last one left (`ControlInterpreter::forget`). A line longer than `ControlSocket::max_line_bytes` drops its client. On the web there is none: its constructor throws.

## Changing this module

- A new command: a row in the command table of `interpreter.h`, a branch in `run()`, a case in `tests/control_tests.cpp`, and a line in the next step's notes when it changes the answer format.
- The socket's platform code stays in `socket.cpp`, under the project's warning flags on GCC, Clang and MSYS2; no third-party library.

## Tests

`tests/control_tests.cpp` (`kinetra_control`): `TimeControl`'s step N and run to tick N, the typed inspector rows, every command's answer and failure, the wait of `step` and `run-to`, and the socket with a client of the test's own on an ephemeral port, a client that leaves, a new client after one that left with a step still waiting, a line past the limit, and a port in use.
