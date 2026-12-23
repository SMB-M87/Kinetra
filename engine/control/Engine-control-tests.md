# Changing and testing the Control library

Agents and scripts read the answers of this library, and committed recordings depend on every detail of a frame. A small change can therefore break things far away. This page tells what to keep in mind when you change something, and which test guards what.

## Table of contents

- [Where a change belongs](#where-a-change-belongs)
- [Adding or changing something](#adding-or-changing-something)
- [Tests](#tests)

[Control](Engine-control) · [Documentation index](Home)

## Where a change belongs

First ask whether it belongs here at all. This library knows no game. A command for one game goes into that game's `ControlTarget::commands`, and its end and scores into `ControlTarget::outcome`. Options on the command line and files are Kinetra-Lab's.

## Adding or changing something

**A new command.** Add it to `run()` in [interpreter.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h), to the list `built_in_commands`, to the [table of commands](Engine-control-commands#the-commands), and add a case to the tests. If the form of an answer changes, say so in the pull request: others parse it.

**A command that only reads.** Name it in `changes_run()` as well. Otherwise every recording will contain it. A command that changes the run needs nothing extra; it is recorded by itself.

**How values are written.** Every answer changes with it. Writing and reading must remain each other's inverse.

**The form of a recording.** Raise `run_record_format`, so that older readers refuse it instead of misreading it. A dense record stays format 1 as long as its lines do not change.

**What a game includes in its fingerprint.** Raise the version of that game, and make its committed recordings again by replaying them (`--replay IN --record OUT` in Lab). Never edit them by hand.

**How an episode moves time.** Its recording must still replay to the last tick. A game does not write a loop of its own to play rounds; it uses `run_episodes()`.

**The socket.** Keep everything that differs per system in [tcp.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/network/tcp.cpp), and use no library. That file belongs to [Network](Engine-network#changing-and-testing-the-library), whose client and broker use it too, so run the `kinetra_mqtt` suites as well when you change it.

## Tests

There are three suites, and none opens a window.

**`kinetra_control`** ([control_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/control_tests.cpp)) covers the commands: every answer and every failure, waiting for ticks, a game's own commands and queries, and the outcome. It writes and reads values at their limits: escapes, the largest numbers, deep nesting, broken text. And it talks to a real socket with a client of its own, one that leaves, one that sends too much, and a port that is taken.

**`kinetra_record`** ([record_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/record_tests.cpp)) covers recording and replay. Every kind of damaged record is refused with its reason. A changed rule is found in its first frame, or at the next checkpoint of a sparse record. A replay that is recorded afresh is equal to the original, line for line. The step-by-step player is resumed from a saved position and reaches the same end.

**`kinetra_episodes`** ([episodes_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/episodes_tests.cpp)) covers playing many rounds: the time limit to the tick, the same results on one thread and on four, a recording that replays to its last tick, a round that ends in the middle of a decision, and everything the runner refuses.

Run them with:

```sh
cmake --build --preset dev --target kinetra_control_tests kinetra_record_tests kinetra_episodes_tests
ctest --preset dev -R '^kinetra_(control|record|episodes)'
```

Kinetra-Lab adds the test that says most. Each lab keeps one real recording and [replays it](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-diagnostics#run-records), so a change of behavior that nobody intended shows up there.
