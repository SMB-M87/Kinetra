# Recording a run and replaying it

An agent sees a fault, and then the run is gone. What did it do to get there? A run record writes that down: which commands came in which frame, and what state each frame ended in. With it you can play the run again, stop just before the fault, and look. And if the game has changed since, the replay tells where the two runs part.

## Table of contents

- [What is in a record](#what-is-in-a-record)
- [Recording](#recording)
- [Playing it again](#playing-it-again)
- [A small record for many runs](#a-small-record-for-many-runs)
- [Pausing and jumping in a replay](#pausing-and-jumping-in-a-replay)
- [When reading fails](#when-reading-fails)

[Control](Engine-control) · [Documentation index](Home)

## What is in a record

A record is plain text, written while the run goes. If the run crashes, everything up to that moment is there. This is the beginning of one that Demo keeps as a test:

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

The first line names the format, the game and the version of the game. Then comes what you need to build the run: the seed and the `config` lines. `start` describes the state before the first frame.

After that, one line for each frame, with the commands that came just before it. A *fingerprint* is a number computed from the whole state of the world: if two worlds differ, their fingerprints will practically always differ too ([more about them](Work-workbench#fingerprints-and-snapshots)).

A frame in which nothing happened gets no line, but it does count. So the numbers can jump, and the jump tells how many frames went by. `end` gives the total. A record without `end` is one of a crash; it can still be replayed to its last line.

**Why frames and not ticks?** A frame can run several ticks, or none. A key pressed during a pause does its work in a frame without a tick, and that must be in the record too.

Only commands that change the run are written: not `list`, `get`, `inspect`, `outcome` or `quit`, and no [queries](Engine-control-commands#a-games-own-commands).

## Recording

Make a `RunRecorder`, and it writes the header at once. Hang its `command()` on `ControlTarget::executed`, call `frame(tick, fingerprint)` after each frame, and `end()` when the run stops. It writes and flushes line by line. It takes nothing for granted: the first frame of Demo is paused, yet its fingerprint changes, and so it gets a line.

Files are the game's business. In Kinetra-Lab you use the options [`--record` and `--replay`](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-diagnostics#run-records).

## Playing it again

```mermaid
flowchart TD
    Check{"Same start?"} -->|no| Diverged["diverged"]
    Check -->|yes| Submit["Send the commands<br/>of this frame"]
    Submit --> Run["Run one frame"]
    Run --> Compare{"Tick and fingerprint<br/>as recorded?"}
    Compare -->|"no, or a command failed"| Diverged
    Compare -->|yes| Reached{"At the tick<br/>you asked for?"}
    Reached -->|yes| Passed["passed"]
    Reached -->|"no, next frame"| Submit
    Reached -->|"no frames left"| Short["short"]
```

*Takeaway:* the replay sends the same commands through the same door, and stops at the first frame that comes out differently.

`replay(record, target, options)` needs the run itself, freshly built from the seed and the config, and functions to run a frame and to read its tick and fingerprint. With `to_tick` you stop at a certain moment. `stop_at_divergence = false` goes on to the end and remembers the first difference. That is how you record a replay afresh after an intended change.

The result is one line of JSON:

- `passed`: it arrived, and everything matched.
- `diverged`: something differed. The line names the frame, the reason, and what was expected and found. With no frame, the start already differed.
- `short`: the record ended before the tick you asked for. Without `to_tick` a replay to the end counts as passed.

**A frame must run as it did live.** That includes frames without a line. They can move something that no fingerprint sees, such as a camera, or the rest that a clock keeps from frame to frame. If your fingerprint leaves out something that matters later, the replay reports a difference long after its cause.

## A small record for many runs

A line per frame is a lot when you keep thousands of runs. A *sparse* record writes a line only every so many ticks, and always one for the last frame. These lines are its *checkpoints*; Dotio writes one per second. The commands are all in it.

The price: a difference is found at the next checkpoint, not in the frame where it began. The frames between are played unchecked, and do not know their exact tick. So this is for a game whose frame does not depend on the recorded tick; other games keep a line for each frame, a *dense* record.

Give the recorder `checkpoint_ticks` and set `sparse` in the header; one without the other is refused. A sparse record has format 2, a dense one format 1, so older readers can still read the dense ones.

## Pausing and jumping in a replay

A game that shows a replay to a player wants to pause and jump. `RunReplayer` plays frame by frame: `next()` runs one, `tick()` tells where you are, `finished()` whether it is over.

To jump back, save `position()` now and then, together with a snapshot of your game. Later you load the snapshot, call `resume(position)`, and go on from there. The replayer keeps a reference to the record, so the record must live as long.

## When reading fails

`read_run_record(in, kind)` is strict. It refuses a record of another game, a line in the wrong place, a frame or tick that goes backward, and anything it does not know. The error names the line. Windows line ends are fine.

The version of the game is read, but not judged. The game compares it itself.

Writing is just as strict: what could not be read back is not written. A `config` key must be one word, and a value may not begin or end with a space. If the file cannot be written, the recorder throws `std::runtime_error`.

Commands given after the last frame, such as a `set` just before `quit`, are kept in the record. A replay does not run them, since no frame follows that could check them.

The code is in [record.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/record.h) and [record.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/control/record.cpp).
