# Control

The headless library `Kinetra::Control`: the agent channel, by which a program drives a run without pixels. A command interpreter reads one command per line over the run's debug rows, its time, its inspector and a synthetic input device, and answers each with one JSON line; a local TCP socket on 127.0.0.1 carries the same lines to a run that already runs (decision D2 of [the workbench plan](https://github.com/SMB-M87/Kinetra/pull/422), SMB-M87/Kinetra#425).

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Commands and answers](#commands-and-answers)
- [The socket](#the-socket)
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

- [`interpreter.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h): `ControlTarget`, `ControlInterpreter` and the commands; header-only.
- [`socket.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/socket.h), [`socket.cpp`](https://github.com/SMB-M87/Kinetra/blob/main/src/control/socket.cpp): `ControlSocket` over POSIX sockets and Winsock, and `serve()`, one frame of socket and interpreter.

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

A run passes `time.limit(budget)` to its clock and `time.ran(ticks)` after it, so `run-to` runs at the run's rate and stops at its tick; a headless run does the same with one tick's time per frame. A loop that calls only `time.mode()` never ends a `run-to`: `mode()` says `running` until `ran()` counts its ticks off.

**The target.** `ControlTarget` is borrowed, never owned: its functions and pointers must stay valid as long as the interpreter lives. Each part is optional, and a command whose part is missing answers with an error (`this run has no time control`), so a run offers what it has. `rows` is called anew for every command, as a menu builds its rows every update, and a row without an id is not listed. `tick` is what every answer carries; without it the tick is 0. `inspect` takes an object in the application's own syntax, the same as its `--inspect` flag, and returns nothing when no such object exists at this tick; it may throw `std::invalid_argument` for a name it cannot read, which becomes the command's error. `input` is the `SyntheticInput` whose `next_frame()` the application reads; `log` takes `log-level` and gets a `command` record (category `control_category`, `"control"`) for every command; `quit` ends the run.

**Running a line.** A command runs at once, between two ticks; only `step` and `run-to` wait for ticks. `execute(line)` runs one line now and returns its answer. It returns nothing for a blank or `#` line, and for a `step` or `run-to` whose ticks have still to run: `waiting()` is then true, and `drain()` gives the answer once they ran. While one waits, `execute()` refuses a new command with an error. A frame loop, and so every socket client through `serve()`, uses the queue instead: `submit(line)` queues a line, and `drain()`, called once per frame after the frame's ticks, returns the answers that are ready in order: the waiting command's once its ticks ran, then those of the queued lines, run one after another until one waits. `forget()` drops the queued lines, and a command that still waits keeps waiting for its ticks but gives no answer.

## Commands and answers

| Command | Does | Answer's own keys |
| --- | --- | --- |
| `list` | Lists the rows that have an id | `rows`: one row object each |
| `get <id>` | Reads one row | the row object's keys |
| `set <id> <value>` | A check row takes `on` or `off` and runs its action when that differs; a row that takes a number takes a whole number | `old`, then the row object's keys after the change |
| `do <id>` | Runs the row's action, as a click | `id` |
| `pause`, `resume` | `TimeControl::set_paused` | `paused` |
| `step <n>` | Queues n single ticks (`TimeControl::request_steps`), n at least 1; answered once they ran | `ticks` |
| `run-to <tick>` | Runs to that tick at the run's rate and pauses (`TimeControl::run_to`); answered once there | – |
| `inspect <object>` | The inspector's details of an object | `object`, `title`, `groups` |
| `input <event>` | One `SyntheticInput` event (below) | `event` |
| `log-level [<category>] <level>` | `Log::set_level` | `level` |
| `quit` | `ControlTarget::quit` | – |

Every answer is one JSON line without a line break, and starts `{"ok":true,"tick":<tick>,"command":"<command>"`, followed by the command's own keys. A failed command answers `{"ok":false,"tick":…,"command":…,"error":"<why>"}` and changes nothing: an unknown command, a missing or extra argument (`usage: …`), a row that does not exist, has no action or takes no value, a number that is not a whole number, `run-to` a tick that has passed, an object, key, button, event or log level that does not exist, and any command while a `step` or `run-to` still waits.

A row object is `{"id","label","kind"` (`button`, `check`, `choice` or `group`), `"active"` (not for a button), `"value"` (when the row shows one), and `"ops"`, which of `do` and `set` the row takes`}`. An inspector group is `{"heading","rows":[{"label","text","value"}]}`, where `value` is the row's typed value as JSON: a number, `true` or `false`, `[x,y]`, a string, or `null` when the row has only its text.

The events of `input`: `press`, `release` or `tap` a key, by the names of `Key` in its order (such as `space`, `up`, `one`); `button-down`, `button-up` or `click` `left` or `right`; `move <x> <y>`, each a finite number in the C locale's decimal form; `scroll <notches>`; `type <text>`; and `lose-focus`.

## The socket

`ControlSocket(port)` listens on 127.0.0.1 at `port`; 0 lets the system choose a free one, which `port()` then names. It accepts one client at a time (`connected()`), splits what the client sends into lines and sends each answer as a line. It is the project's own code over POSIX sockets and Winsock, without a library, and not thread-safe.

- `receive(wait)` waits at most `wait` until a client connects or sends something, accepts a waiting client when none is connected, and returns the complete lines received, in order, without their line breaks; it returns at once when it has lines. Lines end at `\n`, and a `\r` before it is dropped. `accepted()` says whether that call accepted a new client: the lines it returned are that client's first, and nothing sent before belongs to it.
- `send(line)` sends the line and a line break. With no client, or one that left, the line is dropped. A client that reads slower than the run writes holds `send()` for up to a second each time its buffer is full; one that takes nothing in that second is dropped.
- `serve(socket, interpreter, wait)` is one frame of the channel: it receives, has the interpreter forget the last client's leftovers when a new one connected, submits each line, and sends every answer `drain()` gives. It waits at most `wait`, and not at all while a command waits for ticks. It returns whether a client is connected. A run calls it once per frame with a wait of 0; a run that is paused and headless may wait on it instead.

**Why the socket options.** On a POSIX system the listening socket is opened with `SO_REUSEADDR`, so a run restarted on the same port binds at once, even while the last run's connection lingers in closing. Where `send` has no `MSG_NOSIGNAL` (macOS, the BSDs), the client socket gets `SO_NOSIGPIPE`: a client that left would otherwise end the run with `SIGPIPE`.

**Throws and edge cases**

- The constructor throws `std::runtime_error` when the port cannot be opened, such as a port already in use, and always on the web, which has no socket.
- A client that leaves frees the socket for the next. Its complete lines are still returned and run; their answers go nowhere. What it sent after its last line break is dropped.
- A client that sends more than `ControlSocket::max_line_bytes` (64 KiB) without a line break is dropped.
- A new client never gets the answers of the one before: `serve()` calls `forget()` when `accepted()` is true.

## Invariants and contracts

- One answer per command line, in order; a blank or `#` line gets none. A failed command answers `"ok":false` with an `error` and changes nothing.
- Every answer carries the tick at which it was given: the tick after a waiting command's ticks ran.
- Deterministic: the interpreter reads no clock, so a command at a tick does the same in a replay. Every command is a `command` record of category `control` in the run's log, with `line` and `ok`; changes made through rows wrapped by `log_swaps` (`view/debug_steer.h`) are `swap` records too.
- The socket listens on 127.0.0.1 only, serves one client at a time, and its `receive()` never blocks longer than the wait it is given. A client gets only its own answers. Its edge cases are under [the socket](#the-socket).

## Changing this module

- A new command: a row in the [command table](#commands-and-answers) on this page, a branch in `run()` of `interpreter.h`, a case in `tests/control_tests.cpp`, and a line in the pull request's description when it changes the answer format, since agents and scripts parse it.
- The socket's platform code stays in `socket.cpp`, under the project's warning flags on GCC, Clang and MSYS2; no third-party library.

## Tests

`tests/control_tests.cpp` (`kinetra_control`): `TimeControl`'s step N and run to tick N, the typed inspector rows, every command's answer and failure, the wait of `step` and `run-to`, and the socket with a client of the test's own on an ephemeral port, a client that leaves, a new client after one that left with a step still waiting, a line past the limit, and a port in use.
