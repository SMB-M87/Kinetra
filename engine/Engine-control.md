# Control

The headless library `Kinetra::Control`: the agent channel, by which a program drives a run without pixels. A command interpreter reads one command per line over the run's debug rows, its time, its inspector and a synthetic input device, and answers each with one JSON line; a local TCP socket on 127.0.0.1 carries the same lines to a run that already runs (decision D2 of [the workbench plan](https://github.com/SMB-M87/Kinetra/pull/422), SMB-M87/Kinetra#425). A run record keeps the commands a run ran, frame by frame, with the tick and fingerprint each frame reached, so `replay()` plays the run again to the tick where it went wrong (decision D6, SMB-M87/Kinetra#427, [#580](https://github.com/SMB-M87/Kinetra/pull/580)), and `RunReplayer` plays it a frame at a time, for a game's own replay player that pauses and seeks ([#589](https://github.com/SMB-M87/Kinetra/pull/589)). An application's query answers with data, and the `outcome` command says whether a run ended, why and what it scored, so an agent can play a run as well as troubleshoot it ([#624](https://github.com/SMB-M87/Kinetra/pull/624), SMB-M87/Kinetra#623), and the episode runner plays whole runs from a policy, one per seed, in parallel, to their outcome or a tick cap, keeping each one's sparse record ([#633](https://github.com/SMB-M87/Kinetra/pull/633)).

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Commands and answers](#commands-and-answers)
- [Queries and the outcome](#queries-and-the-outcome)
- [The socket](#the-socket)
- [Run records and replay](#run-records-and-replay)
- [Episodes](#episodes)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)

[Project overview](Project-overview) · [Documentation index](Home)

## Purpose and scope

An agent that troubleshoots a run should not read pixels: it pauses the run, steps it, reads and sets the rows a person would click, inspects an object and sends input, all by text. The interpreter is the base, in the process, so a test scripts a session without a port; the socket sits on top of it, off until the application opens it (Lab's `--control-port`). It knows no lab: which rows exist, how an object is named and what a tick does are the application's, handed over in a `ControlTarget`. Command-line flags are Lab's (`labs/shared`), never the engine's.

A bug an agent saw once must not be lost with the run: the run record writes down, as the run goes, every command that changed it and where each frame ended, and `replay()` runs the same frames again and compares. Files and their names stay the application's too: the record is written to and read from a stream (Lab's `--record FILE`, `--replay FILE --to TICK`).

An agent that plays a run, rather than troubleshoots it, needs two more things: the game's state as data, and to know when the run is over and how it went (gaps G1 and G2 of SMB-M87/Kinetra-Lab#1191). Both are mechanisms, so they live here and every lab gets the same: an application's query answers with a JSON tree, and the outcome part gives one meaning of "ended" for every lab, while the lab chooses its reasons and its scores. Playing many runs is a mechanism too (gap G3): the episode runner is the one loop that drives a run from a policy per seed until it ends, so no lab writes its own.

## Concepts

| Term | Meaning |
| --- | --- |
| Target | `ControlTarget`: what the interpreter borrows from a run, each part optional: the rows builder, `TimeControl`, the tick, the inspector, a `SyntheticInput`, the `Log`, a quit function, the application's own commands and its outcome |
| Application command | `ControlCommand`: a command a game adds to the interpreter, a name and exactly one of `run` or `query` over the words after it. A `run` acts, such as a game's input of a frame in its own replay; it goes through the interpreter as a built-in does, so it is answered, logged, recorded and replayed alike |
| Query | An application command with a `query`: it reads the game's state and returns a `ControlValue`, which the answer carries under `data`; it is logged but never recorded |
| Control value | `ControlValue` (`value.h`): a JSON tree of null, a boolean, a whole number, a real, a string, a `ControlArray` or a `ControlObject` of `ControlField{key, value}`. `to_json()` writes it, `parse_json()` reads it back |
| Outcome | `ControlOutcome{ended, reason, numbers}`, what `ControlTarget::outcome` returns: whether the run ended, the lab's word for why, and its named scores as `OutcomeNumber{name, value}` in doubles |
| Row id | A debug row's stable id, `<lab>.<section>.<name>` (`DebugEntry::id`, `view/debug_menu.h`): what `get`, `set` and `do` address |
| Waiting command | `step <n>` and `run-to <tick>`: answered only once their ticks ran, and the commands behind them wait too |
| Typed value | An inspector row's value as data (`InspectorRow::typed`, `view/inspector.h`), beside its display text |
| Frame | One turn of the run's loop, numbered from 0: the commands run before it, then the ticks it lets run. The unit of a run record, not the tick: an `input` acts in the next frame, and a paused frame that runs no tick still takes it |
| Run record | `RunRecord`: the run's kind and version, seed, `config` settings, start state, the commands by frame, the frames' tick and fingerprint, and the frame count at the end |
| Divergence | The first frame whose tick or fingerprint in the replay differs from the record's, or whose command failed |
| Episode | One run played from its start by a policy until its outcome ends or its tick reaches the cap: `run_episode()` for one seed, `run_episodes()` for many |
| Episode run | `EpisodeRun`, the lab's run as the runner sees it: its `target()` (with time, tick and outcome), `frame()`, `fingerprint()` and the record's `header()`; an `EpisodeFactory` makes one per seed |
| Policy, channel | `EpisodePolicy`, the agent: a function called once per decision with an `EpisodeChannel`, through which it sends the very lines a socket client sends; an `EpisodePolicyFactory` makes one per episode |
| Sparse record, checkpoint | A record that writes a frame line only every N ticks and at its last frame (`RunRecord::sparse`, `checks sparse`): the written frames are its checkpoints, and the frames between run unchecked. A game that keeps many runs records sparse to keep them small |

## Structure

- [`interpreter.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h): `ControlTarget`, `ControlCommand`, `ControlOutcome` and its `OutcomeNumber`, `ControlInterpreter` and the commands; header-only.
- [`value.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/value.h): `ControlValue`, `ControlArray`, `ControlObject`, `ControlField`, `to_json()`, `append_json()` and `parse_json()`; header-only.
- [`socket.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/socket.h), [`socket.cpp`](https://github.com/SMB-M87/Kinetra/blob/main/src/control/socket.cpp): `ControlSocket` over POSIX sockets and Winsock, and `serve()`, one frame of socket and interpreter.
- [`record.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/record.h), [`record.cpp`](https://github.com/SMB-M87/Kinetra/blob/main/src/control/record.cpp): `RunRecord`, `write_run_record()`, `read_run_record()`, `RunRecorder`, `ReplayTarget`, `RunReplayer` and its `ReplayPosition`, `replay()` and its JSON line, `to_json_line()`.
- [`episodes.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/episodes.h), [`episodes.cpp`](https://github.com/SMB-M87/Kinetra/blob/main/src/control/episodes.cpp): `EpisodeRun`, `EpisodeChannel`, the factories, `EpisodeSettings`, `EpisodeResult`, `run_episode()` and `run_episodes()`. They run on Experiment's `run_parallel`, so `Kinetra::Control` links `Kinetra::Experiment` privately; no header of Control names it.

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

**The target.** `ControlTarget` is borrowed, never owned: its functions and pointers must stay valid as long as the interpreter lives. Each part is optional, and a command whose part is missing answers with an error (`this run has no time control`), so a run offers what it has. `rows` is called anew for every command, as a menu builds its rows every update, and a row without an id is not listed. `tick` is what every answer carries; without it the tick is 0. `inspect` takes an object in the application's own syntax, the same as its `--inspect` flag, and returns nothing when no such object exists at this tick; it may throw `std::invalid_argument` for a name it cannot read, which becomes the command's error. `input` is the `SyntheticInput` whose `next_frame()` the application reads; `log` takes `log-level` and gets a `command` record (category `control_category`, `"control"`) for every command; `quit` ends the run. `commands` are the application's own (`ControlCommand`): a line whose first word is one's name calls its `run` or its `query` with the words after it, and one that throws fails the command with its reason, as a built-in's does; a `run`'s answer has no keys of its own, a `query`'s carries `data`. `outcome` is the run's [outcome](#queries-and-the-outcome), read by the `outcome` command. The interpreter refuses to be built (`std::invalid_argument`) when a name is empty, is not a word of `a-z 0-9 -`, is one of the 13 built-ins (`ControlInterpreter::built_in_commands`) or is given twice, or when a command has neither or both of `run` and `query`. `executed` is called with the trimmed line of every command that succeeded and can change the run, which is every command but `list`, `get`, `inspect`, `outcome`, `quit` and an application's query (`ControlInterpreter::changes_run()`); a `step` or `run-to` is reported when it is accepted, not when its ticks ran. A run record's `RunRecorder::command()` is what a recording run hangs there.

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
| `outcome` | Whether the run ended, why and what it scored (`ControlTarget::outcome`); never recorded | `ended`, `reason`, `numbers` |
| `<name> [<words>]` | An application's own command (`ControlTarget::commands`), with the words after its name | – for a `run`; `data` for a `query` |

Every answer is one JSON line without a line break, and starts `{"ok":true,"tick":<tick>,"command":"<command>"`, followed by the command's own keys. A failed command answers `{"ok":false,"tick":…,"command":…,"error":"<why>"}` and changes nothing: an unknown command, a missing or extra argument (`usage: …`), a row that does not exist, has no action or takes no value, a number that is not a whole number, `run-to` a tick that has passed, an object, key, button, event or log level that does not exist, an `outcome` of a run without that part, a line that holds a control character other than a tab (`holds_control_character()`), and any command while a `step` or `run-to` still waits. A command therefore always fits on one line of a run record.

A row object is `{"id","label","kind"` (`button`, `check`, `choice` or `group`), `"active"` (not for a button), `"value"` (when the row shows one), and `"ops"`, which of `do` and `set` the row takes`}`. An inspector group is `{"heading","rows":[{"label","text","value"}]}`, where `value` is the row's typed value as JSON: a number, `true` or `false`, `[x,y]`, a string, or `null` when the row has only its text.

The events of `input`: `press`, `release` or `tap` a key, by the names of `Key` in its order (such as `space`, `up`, `one`); `button-down`, `button-up` or `click` `left` or `right`; `move <x> <y>`, each a finite number in the C locale's decimal form; `scroll <notches>`; `type <text>`; `drop <path>`, a file dropped on the window (`SyntheticInput::drop`); and `lose-focus`.

## Queries and the outcome

A lab that lets an agent play hands it a query and an outcome. Take a game whose agent must see its health and the enemies near it, and must know when the player died:

```cpp
target.commands.push_back({.name = "observe", .query = [&](std::span<const std::string_view>) -> kinetra::ControlValue {
    return kinetra::ControlObject{{"health", health}, {"enemies", kinetra::ControlArray{kinetra::ControlObject{{"x", 1.5}}}}};
}});
target.outcome = [&] { return kinetra::ControlOutcome{.ended = dead, .reason = "died", .numbers = {{"seconds", seconds}}}; };
```

`observe` then answers `{"ok":true,"tick":T,"command":"observe","data":{"health":3,"enemies":[{"x":1.5}]}}`, and `outcome` answers `{"ok":true,"tick":T,"command":"outcome","ended":true,"reason":"died","numbers":{"seconds":12.5}}`: `numbers` is an object with the outcome's numbers in the order given. An agent over the socket reads these lines as any JSON; one in the process reads them with `parse_json()`, as `kinetra::parse_json(*interpreter.execute("observe")).at("data").at("health").integer()`. A program that only needs the outcome, such as the [episode runner](#episodes), calls `ControlTarget::outcome` itself, typed, and reads a score with `ControlOutcome::number(name)`, which is empty for a name it does not hold.

**Why a query is never recorded.** A query reads; recording every `observe` of an agent would fill a run record with lines that replay nothing. A query that changes the run breaks replay, so a command that acts is a `run`.

**Why the values are built, not written.** A `ControlValue` can only be well-formed JSON: strings are escaped as the log escapes them, numbers are written by `to_chars` as the log writes them, so an answer is the same on every platform, and an object that names a key twice is refused when it is written, since a reader would not know which value holds. The outcome's numbers are doubles, which hold a count exactly up to 2^53, so a lab names its own scores without a type per score.

**Reading a value.** `boolean()`, `number()`, `integer()`, `text()`, `array()` and `object()` return the value as that type and throw `std::invalid_argument` (`the value is not a number`) for another. `number()` takes any number; `integer()` takes a whole number that fits `std::int64_t`, not a real. `at(key)` and `at(index)` throw `std::out_of_range` for a key or element that is not there, `find(key)` returns `nullptr` instead, and `size()` counts an array's elements or an object's fields. `is_null()` and `is_number()` ask without throwing.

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

## Run records and replay

A record is text, written line by line while the run goes, so a run that crashes still leaves the record of what led there. The start of Demo's committed record:

```text
kinetra-run 1 demo 1
seed 7
config scenario terrain
start tick 0 fingerprint 7de89c3f844af4c1
frame 0 tick 0 fingerprint d8ba467a549cd334
command 1 resume
frame 1 tick 1 fingerprint 599c812163f37780
command 2 run-to 150
frame 2 tick 2 fingerprint cca10aa145330011
...
end 309
```

- **The header**, in the style of a [snapshot's](Work-workbench#fingerprints-and-snapshots): `kinetra-run <format> <kind> <version>`, where the format is 1 for a record that checks every frame and `run_record_format` (2) for a sparse one, so older readers still read a dense record, and the kind and version are the application's; then `seed <n>`, any number of `config <key> <value>` lines (what builds the run, as the application names it), `checks sparse` in a sparse record, and `start tick <tick> fingerprint <16 hex>`, the state before the first frame.
- **The body:** `command <frame> <line>` for each command that changed the run, right before the line of its frame, and `frame <frame> tick <tick> fingerprint <16 hex>`, the state after that frame. Frame numbers only rise; a frame that followed no command and left tick and fingerprint as they were has no line, but keeps its number, so the gaps say how many frames ran between two lines.
- **`end <frames>`** last: how many frames the run ran. A record without it, the record of a crash, still reads and replays to its last line. Commands after the last frame, such as a `set` just before `quit`, are kept; no frame follows to check them, so a replay does not run them.

**Recording.** `RunRecorder(out, header)` writes the header at once; the run hangs `command()` on `ControlTarget::executed`, calls `frame(tick, fingerprint)` after every frame and `end()` when the run stops. `frame()` writes a line only when a command came since the last line or tick or fingerprint changed, and counts the frame either way. Every line is flushed. The recorder compares, it does not assume: Demo's first paused frame changes its fingerprint without a tick, and gets its line.

**A sparse record.** `RunRecorder(out, header, checkpoint_ticks)` with `header.sparse` set writes a frame line only when the tick has moved `checkpoint_ticks` since the last line, and the last frame at `end()`, so a run's end is always checked; Lab's Dotio writes one a second (`60`) where a dense record writes one every ticking frame. Commands are held until the frame they belong to is written and go just before its line; `end()` writes the held-back last frame, then commands held after it. A changed rule is still found, at the next checkpoint after it. A frame without its line runs unchecked, and its `frame()` gets the last checkpoint's tick, which the record does not know better: a sparse record is for a game whose frame does not step by the recorded tick, and a game that does records dense.

```mermaid
flowchart TD
    Check["start equals the record's?"] -->|no| Diverged["divergence at frame null"]
    Check -->|yes| Frame["next frame up to end"]
    Frame --> Submit["submit the frame's commands,<br/>drain the answers"]
    Submit --> Run["target.frame(recorded tick)"]
    Run --> Compare{"tick and fingerprint<br/>as recorded?"}
    Compare -->|"no, or a command failed"| Diverged
    Compare -->|yes| Reached{"recorded tick at least to_tick?"}
    Reached -->|yes| Passed["passed"]
    Reached -->|no| Frame
    Frame -->|"no frame left"| Short["short, unless no to_tick was given"]
```

*Takeaway:* the replay runs every frame the run ran, written or left out, through the same `submit()` and `drain()` a socket uses, and stops at the first frame that reaches the tick asked for or at the first divergence. In a sparse record only the written frames are compared.

**Replaying.** `replay(record, target, options)` takes a `ReplayTarget`: an `interpreter` built over the run being replayed, `frame(recorded_tick)`, which runs one frame of the loop, and `tick()` and `fingerprint()`, which read the state after it. A left-out frame is compared with the line before it, and its `frame()` gets that line's tick. `frame()` must run a frame as the live loop did: a left-out frame can still move what no fingerprint sees, such as a clock's remainder below the frame rate or a camera. `ReplayOptions::to_tick` stops at the first frame whose recorded tick reaches it, even when one frame jumps past it; `stop_at_divergence = false` runs on to the end and keeps the first divergence, which is how a lab records a replay afresh. The interpreter may be null when no command falls in the frames that run, such as a run driven by its own ticks without a channel.

**Stepwise.** `replay()` is a loop over `RunReplayer(record, target, stop_at_divergence)`, which a player calls itself to play, pause and seek. `next()` runs one frame and returns whether one ran: false once `finished()`, or after a divergence when it stops there. `tick()` is the tick the last frame reached as recorded, or as run on an unchecked frame; `frames()` the frames run; `result()` the answer so far. `position()` is where it stands: save it beside the game's own snapshot, and after restoring that snapshot `resume(position)` goes on from there and clears a divergence. The replayer keeps a pointer to its record, so a temporary record is refused at compile time ([#589](https://github.com/SMB-M87/Kinetra/pull/589)).

**The answer** is one JSON line (`to_json_line()`): `{"replay":"passed"|"diverged"|"short","frames":<frames run>,"reached":{"tick","fingerprint"}`, then `"to"` when a tick was asked, and on a divergence `"divergence":{"frame","reason","expected","actual"}`, where `frame` is `null` for the start, `reason` is `tick`, `fingerprint` or `command failed: <answer>`, and `expected` and `actual` are tick and fingerprint. `ReplayResult::passed()` is true only for `passed`: arrived, with no divergence. `short` is a replay that ran out of frames before the tick asked for.

**Throws and edge cases**

- `read_run_record(in, kind)` throws `std::runtime_error` naming the line for a missing or foreign header (another magic, format or kind), a line out of place (seed, config or start out of order, a command or frame before the start, anything after `end`), a frame number that goes back, a command whose frame is not the frame line after it, a tick that goes back, a fingerprint that is not 16 hexadecimal digits, and an unknown line, and a `checks` line in format 1, twice, before the seed, after the start, followed by a `config` line, or with a word other than `sparse`; formats 0 and 3 are foreign. It reads a `\r` before a line break away. The application's version is read, not checked: the application compares it, as it does a snapshot's.
- `write_run_record()` and the recorder throw `std::invalid_argument` for what could not be read back: a kind or config key that is not a word of `a-z 0-9 _ - .`, a config value or command with a control character other than a tab or with outer spaces, lines out of order, or a tick that goes back. The recorder also throws it for a sparse header without a checkpoint interval or an interval without a sparse header. The recorder throws `std::runtime_error` when its stream fails and `std::logic_error` for a line after `end()`; a second `end()` does nothing.
- `replay()` throws `std::invalid_argument` without `frame`, `tick` or `fingerprint`, and without an interpreter when a command falls in the frames that run. `RunReplayer::resume()` throws `std::invalid_argument` for a position whose frame line or command index does not belong to its frame, or past the record's frames.

## Episodes

A lab whose agent plays, rather than troubleshoots, wants many whole runs: each seed played by its policy to the end, the score of each, and a record of each to look at later. Take Dotio, played by a rule player in decisions of six ticks, capped at twenty minutes:

```cpp
struct DotioEpisode final : kinetra::EpisodeRun { /* target(), frame(), fingerprint(), header() over the lab's run */ };
const auto results = kinetra::run_episodes(
    [&](std::uint64_t seed) { return std::make_unique<DotioEpisode>(seed, difficulty); },
    [&](std::uint64_t) { return RulePlayer(weights); },
    {.seeds = {1001, 1002}, .tick_cap = 20 * 60 * 60, .decision_ticks = 6, .jobs = kinetra::default_jobs()});
```

A `RulePlayer` is a callable `void(kinetra::EpisodeChannel &)` that reads `channel.ask("observe").at("data")` and acts with `channel.execute("go 1 0")`. Each `EpisodeResult` holds its seed, the `ControlOutcome` (`outcome.number("seconds")`), whether it was `capped`, the ticks and decisions it ran, the last fingerprint, and the sparse record as text, which `read_run_record()` and `replay()` play back.

```mermaid
flowchart TD
    Start["factory(seed) makes the run,<br/>policy(seed) the policy;<br/>the run is paused"] --> Ended{"outcome ended?"}
    Ended -->|yes| Done["result: outcome, ticks, record"]
    Ended -->|no| Cap{"tick at the cap?"}
    Cap -->|yes| Capped["result, capped"]
    Cap -->|no| Decide["policy(channel):<br/>queries, input, maybe a step"]
    Decide --> Moved{"did the decision move the tick?"}
    Moved -->|no| Step["step min(decision_ticks, cap - tick)<br/>through the channel"]
    Moved -->|yes| Ended
    Step --> Ended
```

*Takeaway:* the policy decides, the runner moves time when the policy did not, and the episode stops at the first frame whose outcome ends or at the cap; time moves only through commands, so the record replays as a socket session would.

**The channel.** `execute(line)` hands the line to the interpreter and returns its answer text, a failed one too; a `step` or `run-to` returns once its frames ran, each frame calling the run's `frame()` and checkpointing the record. `ask(line)` parses that answer with `parse_json()` and throws `std::runtime_error` with the answer's `error` when it says `"ok":false`. `seed()` and `tick()` say where the episode stands. The policy uses the lines a socket client sends, in the process, so it runs where no socket does, such as on the web.

**Why a policy per episode.** Episodes run on several threads through `run_parallel`; a policy made per episode keeps its own memory without locks, and a result depends only on its seed. `run_episodes()` returns the results in the order of the seeds, the same on one thread or on several, records included.

**The record.** The runner records sparse, with `checkpoint_ticks` (60 by default) as the checkpoint interval: it takes the run's `header()` and sets its seed, `sparse` and start state itself, and hangs the recorder before the run's own `executed`, which still gets every command. Queries and `outcome` are never in it, so a policy's reads replay nothing. `record = false` keeps none, and `record` is then empty.

**A run's frame.** A frame consumes one tick per pending `step`: `TimeControl::mode()` returns `single_tick` while a step waits. `run-to` works only when the run's `frame()` also handles `RunMode::running`, with `TimeControl::limit` and `ran`; a policy should `step`. When the outcome ends inside a step of several ticks, the runner cancels the rest of the step at that frame; the `step` answer still names the ticks asked.

**Throws and edge cases**

- `run_episode()` and `run_episodes()` throw `std::invalid_argument` for a `tick_cap` of 0, a `decision_ticks` of 0, a `jobs` of 0, a recorded episode with a `checkpoint_ticks` of 0, a factory that makes no run or no policy, and a run whose target has no time control, tick or outcome.
- They throw `std::runtime_error` for a frame that runs no tick and takes no step while a step waits ("a frame of the episode ran no tick"), a decision that, with the runner's step, moves no tick while the outcome is open ("a decision of the episode ran no tick"), and a failing command sent through `ask()`. The check on decisions sits on the decision, not on each frame, because a `run-to` frame may rightly run no tick while its budget fills.
- An exception of one episode leaves `run_episodes()` as `run_parallel` lets it: the one of the lowest seed index that threw ([Experiment's runner](Engine-experiment#the-runner)).
- A run that has already ended at its start asks its policy nothing. The cap is a tick, counted from zero, not a length: a run that starts at or past it ends capped at once. Only the runner's own steps are clipped to the cap: a policy that steps past it itself ends capped with `ticks` above the cap.

## Invariants and contracts

- One answer per command line, in order; a blank or `#` line gets none. A failed command answers `"ok":false` with an `error` and changes nothing.
- Every answer carries the tick at which it was given: the tick after a waiting command's ticks ran.
- Deterministic: the interpreter reads no clock, so a command at the same frame does the same in a replay. Every command is a `command` record of category `control` in the run's log, with `line` and `ok`; changes made through rows wrapped by `log_swaps` (`view/debug_steer.h`) are `swap` records too.
- The socket listens on 127.0.0.1 only, serves one client at a time, and its `receive()` never blocks longer than the wait it is given. A client gets only its own answers. Its edge cases are under [the socket](#the-socket).
- A run record reads back as it was written (`write_run_record()` refuses what it could not read), and the record a replay writes afresh of an unchanged run equals the original line for line. Frame numbers only rise, ticks never go back, and every frame the run ran is counted, written or not.
- A query is never passed to `executed`, and neither is `outcome`: neither is in a run record. A query whose data cannot be written, such as an object that names a key twice, fails the command with the reason; so does an outcome that names a number twice.
- A whole number is held signed (`std::int64_t`) unless only `std::uint64_t` holds it, whichever integer type built it, so a value written and read back compares equal (`==`). A `char` builds no value (that constructor is deleted), so `'a'` is never read as `true`. A real that is not finite is written `null`, as the log writes it.
- `parse_json()` reads exactly one JSON value, with spaces, tabs and line breaks around it, and throws `std::invalid_argument` naming the offset (`not JSON at 12: …`) for anything else: text after the value, a bad escape or number, a surrogate without its other half, an object that names a key twice, arrays and objects nested more than 64 deep, and a real out of range, such as `1e400`. Reals are read in the JSON form whatever the C locale's decimal point. A whole number past 64 bits reads as a real, and `-0` as the real `-0`, which writes back as `-0`.
- An episode is deterministic for its seed when its run and policy are: `run_episodes()` gives the same results, in seed order, whatever `jobs` says. Every tick it runs is moved by a recorded command, so its record replays to its last tick with its fingerprint.
- A replay is exact only when its target runs a frame as the live run did, from the same seed and configuration, and fingerprints all the state a frame changes that a later frame reads. `RunRecord` and its parts have `{}` on every member, so an application builds them with designated initializers under `-Wmissing-field-initializers`.

## Changing this module

- A new command: a row in the [command table](#commands-and-answers) on this page, a branch in `run()` of `interpreter.h`, a case in `tests/control_tests.cpp`, and a line in the pull request's description when it changes the answer format, since agents and scripts parse it.
- A command that only reads (a new query like `list`): add it to `changes_run()`, or every recorded run writes it down. A game's own command that only reads is a `query`, which is never recorded. A command that changes the run needs nothing more: it is recorded and replayed as it is.
- A game's own command goes into its `ControlTarget::commands`, and a game's own end and scores into its `ControlTarget::outcome`, not into this module.
- A change of `ControlValue`'s JSON is a change of every answer's format: keep `to_json()` and `parse_json()` each other's inverse, with a case in `tests/control_tests.cpp`.
- A lab's episodes go through `run_episodes()` with its own `EpisodeRun` and policy, never a loop of its own; a change of how the runner moves time keeps its record replayable, with a case in `tests/episodes_tests.cpp`.
- A change of the record's lines raises `run_record_format` and is refused by older readers; a dense record keeps writing format 1 as long as its lines are those of format 1; a lab's change of what it fingerprints or builds raises the lab's version. Committed records then follow by being recorded afresh from a replay (Lab's `--replay IN --record OUT`), never by hand.
- The socket's platform code stays in `socket.cpp`, under the project's warning flags on GCC, Clang and MSYS2; no third-party library.

## Tests

`tests/control_tests.cpp` (`kinetra_control`): `TimeControl`'s step N and run to tick N, the typed inspector rows, every command's answer and failure, the wait of `step` and `run-to`, an application's own commands (run, answered, failed with their reason, recorded through `executed`, and refused names), queries (answered with their data, read back, never recorded, refused with both or neither of `run` and `query`, failed on a key named twice), the `outcome` command (its answer, its errors without the part and with a number named twice), `ControlValue` written and read back (escapes, surrogates, the edges of each integer range, reals, nesting depth, every broken form and the wrong type), `input drop`, and the socket with a client of the test's own on an ephemeral port, a client that leaves, a new client after one that left with a step still waiting, a line past the limit, and a port in use.

`tests/record_tests.cpp` (`kinetra_record`): a record written and read back, with Windows line ends and without its end; every malformed or foreign record refused with its reason; the recorder's idle frames left out and their numbers kept; the `executed` hook for commands that succeeded and change the run only; replays to the end, to a tick, past the last tick (`short`), to the start, with a changed rule found at its first frame, a different start, a failed command and a divergence run past; an input tapped while paused; left-out frames that still move unseen state; a replay recorded afresh equal line for line; a recorder whose stream fails; a sparse record's checkpoints every N ticks and at its end, its format 2 read and written back, its held commands, a changed rule found at the next checkpoint and a replay to a tick on an unchecked frame; and the replayer frame by frame, resumed from a saved position to the same end, refusing a position outside its record, and stopping at or running past a divergence. Lab replays a committed record of each lab ([Lab's run records](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-diagnostics#run-records)).

`tests/episodes_tests.cpp` (`kinetra_episodes`): a policy per seed played to its outcome, results in seed order; the tick cap held exactly in decisions of several ticks, counted from tick zero also for a run that starts later; a policy that steps itself, and `run-to`; the same results and records on one thread and on four; the sparse record replayed to its last tick with no query in it, also from a later start; the run's own `executed` still called; an outcome that ends inside a decision stopping the episode at that frame; a run that has ended at its start; a failing command answered `"ok":false` through `execute()` and kept out of the record; a policy made for each seed, whose channel names it; and every refusal: bad settings, a bad run or factory, a frame or decision that moves no tick, and a failing `ask()`.
