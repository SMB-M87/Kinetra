# Control: driving a game with lines of text

How does a program play a game? It could look at the screen, but reading pixels is slow and easily goes wrong. Here it talks to the game instead: it sends a line of text such as "pause" or "run ten ticks", and gets a line back that tells what happened. The same lines can be written down and played again, and a computer player can use them to play thousands of rounds.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [How it works](#how-it-works)
- [Commands and answers](#commands-and-answers)
- [The socket](#the-socket)
- [Run records and replay](#run-records-and-replay)
- [Episodes](#episodes)
- [Invariants and contracts](#invariants-and-contracts)
- [Structure](#structure)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [Commands and answers](Engine-control-commands) · [Connecting a run](Engine-control-connecting) · [Run records and replay](Engine-control-records) · [Playing many runs](Engine-control-episodes) · [Changing and testing](Engine-control-tests)

## Purpose and scope

There are three reasons to operate a game by text.

**Finding a fault.** An agent, that is a program or an AI model, sees something odd. It pauses the run, lets it go one tick at a time, reads the values from the debug menu, and looks inside one object. No pixel is involved.

**Not losing a fault.** What happened once must be possible again. So a run can write down what was done to it, and be played again to the tick where it went wrong.

**Playing.** An agent that plays needs to see the game as data and to know when a round is over. With that you can have a computer player play a thousand rounds and compare the scores.

All of this is the same for every game, so it lives in the engine. What is different stays with the game: which values exist, how an object is called, what the player can do, when a round is lost. The game hands these over; the engine knows no game. Options on the command line and the names of files are Kinetra-Lab's.

The library is called `Kinetra::Control`. It needs no window.

## How it works

```mermaid
flowchart LR
    Agent["Agent, over<br/>a local port"] --> Interpreter
    Test["Test, in the<br/>same program"] --> Interpreter
    Player["Computer player,<br/>many rounds"] --> Interpreter
    Interpreter["Interpreter:<br/>one line in, one line out"] --> Run["The run: time, values,<br/>objects, keys"]
    Interpreter --> Record["Record of what<br/>changed the run"]
    Record -->|replay| Interpreter
```

*Takeaway:* there is one door. Whoever sends a command, it does the same thing, and everything that changes the run can be recorded there.

Suppose an agent sends `step 3` and then `get lab.world.count`. The first asks for three ticks. It gets its answer when they have run. The second waits its turn, so it reads the value *after* those ticks:

```text
{"ok":true,"tick":3,"command":"step","ticks":3}
{"ok":true,"tick":3,"command":"get","id":"lab.world.count","label":"COUNT","kind":"button","value":"3","ops":["set"]}
```

Commands are handled between two ticks, once per *frame*, which is one turn of the game's loop.

## Commands and answers

There are thirteen commands for every game: reading and changing values, pausing and stepping, pressing keys, looking at an object, asking whether it is over. A game adds its own for playing. [Commands and answers](Engine-control-commands) lists them, and shows how to add one.

## The socket

A program outside the game connects through a port on the same computer. It is closed unless the game opens it. [Connecting a run](Engine-control-connecting) shows what a game has to do to be operated, with a port or without.

## Run records and replay

A record holds the start of a run, each command that changed it, and a *fingerprint* of the world after each frame. When you replay it, the fingerprints are compared. The first one that differs tells you exactly where the two runs part. [Run records and replay](Engine-control-records) explains the file and what you need for an exact replay.

## Episodes

An *episode* is one whole round, played by a program from a certain seed. The engine plays many of them at once, on all cores of the computer, and returns the scores in order. [Playing many runs](Engine-control-episodes) has an example.

## Invariants and contracts

You can count on this:

- Every command gets one answer, in order. A command that fails says why, and has changed nothing.
- Every answer names the tick at which it was given.
- The same commands in the same frames give the same run. The interpreter never looks at a clock.
- Reading never ends up in a record. A command that a game adds for reading must therefore really only read.
- The port can only be reached from the same computer, by one client at a time.

A replay is exact on one condition, and the game has to meet it: a frame must run as it did live, and the fingerprint must cover everything that matters later.

## Structure

| Part | Code |
| --- | --- |
| The interpreter and what a game hands over | [interpreter.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h) |
| Values as JSON | [value.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/value.h) |
| The port | [socket.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/socket.h) |
| Recording and replaying | [record.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/record.h) |
| Playing many rounds | [episodes.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/episodes.h) |

Playing rounds in parallel uses the threads of [Experiment](Engine-experiment). A game that only uses Control does not notice that.

[Changing and testing](Engine-control-tests) tells what to look out for when you change something here. For finding a fault from beginning to end, see [troubleshooting as an agent](Work-workbench).
