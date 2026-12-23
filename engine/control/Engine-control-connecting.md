# Connecting a running game to Control

How does a line of text reach a game that is running? The game hands over the parts that may be operated, calls one function per frame, and opens a port if somebody from outside should be able to join. This page is for whoever wants to make a new game or tool controllable.

## Table of contents

- [What the game hands over](#what-the-game-hands-over)
- [One frame](#one-frame)
- [Without a socket](#without-a-socket)
- [The socket](#the-socket)
- [Why our own socket](#why-our-own-socket)
- [What is guaranteed](#what-is-guaranteed)

[Control](Engine-control) · [Documentation index](Home)

## What the game hands over

The interpreter knows no game. Everything it can do, it does through a `ControlTarget`, a list of parts that the game fills in. You offer what you have. A command whose part is missing answers with an error, for example `this run has no time control`.

| Part | What it is for |
| --- | --- |
| `rows` | Builds the rows of the debug menu, anew for each command |
| `time` | Pausing, stepping and running to a tick |
| `tick` | The tick that every answer carries; without it that is 0 |
| `inspect` | Looks up an object by the name the game uses for it |
| `input` | A keyboard and mouse that the game reads like real ones |
| `log` | Gets a line for every command, and takes `log-level` |
| `quit` | Ends the run |
| `commands` | The game's own [commands and queries](Engine-control-commands#a-games-own-commands) |
| `outcome` | Whether the run ended, and how |
| `executed` | Called after each command that changed the run; [recording](Engine-control-records) uses it |

The interpreter only borrows these. They must live as long as it does. It throws at the start when a command of the game has a wrong or duplicate name.

`inspect` returns nothing when there is no such object at this moment. If it cannot understand the name, it may throw `std::invalid_argument`, and that text becomes the error in the answer.

## One frame

```mermaid
sequenceDiagram
    participant A as Agent
    participant S as ControlSocket
    participant I as ControlInterpreter
    participant R as Run
    A->>S: "step 3" and "get lab.world.count"
    R->>S: serve(), once per frame
    S->>I: submit() each line
    I->>R: ask for three ticks
    R->>R: three frames, one tick each
    R->>I: serve(): drain()
    I->>S: answer to step, then to get
    S->>A: two lines
```

*Takeaway:* commands run between two ticks, never in the middle of one, and an answer that needs ticks simply waits for a later frame.

The game calls `serve(socket, interpreter, wait)` once per frame, after its ticks. That one call takes in new lines, runs what can run, and sends the answers that are ready. With a window, `wait` is 0. A run without a window that is paused may wait on it, so that it does not spin.

**Time needs two calls.** The game passes `time.limit(budget)` to its clock, which holds the clock back at the tick of a `run-to`. After the ticks it reports them with `time.ran(ticks)`. If you forget the second one, a `run-to` never ends.

## Without a socket

A test needs no port. It can use the interpreter directly, in two ways:

- `execute(line)` runs one line now and returns the answer. For a `step` that still has to run it returns nothing. `waiting()` is then true, and new commands are refused.
- `submit(line)` puts a line in the queue, and `drain()` returns the answers that are ready. Call `drain()` once per frame, after the ticks. The socket works this way too.

`forget()` drops the queue. A command that is still waiting then finishes, but gives no answer.

## The socket

`ControlSocket(port)` listens on 127.0.0.1, so only programs on the same computer can reach it. With port 0 the system picks a free one, and `port()` tells which. Each game decides whether it opens one at all. In Kinetra-Lab that is the option `--control-port`; its page on [diagnostics](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-diagnostics#agent-channel) shows how to use it.

One client at a time. The next can join when the first has left.

- **A client that leaves** has its last complete lines carried out. The answers go nowhere. A half line is dropped.
- **A new client** never gets answers meant for the one before.
- **A client that sends too much** without a line break, more than 64 KiB, is disconnected.
- **A client that does not read** holds up the run for at most one second, and is then disconnected.

If the port is taken, the constructor throws. In a browser there are no sockets, so there it always throws.

## Why our own socket

The code uses the sockets of the system itself, on Linux, macOS and Windows, without a library. Three settings prevent annoying surprises:

- A run that restarts can use the same port at once (`SO_REUSEADDR` on POSIX systems). Otherwise the closing connection of the previous run could keep it occupied for a while.
- A client that disappears does not end the run. By default some systems send a program a signal that stops it when it writes to a closed connection. That is switched off.
- A program that the run starts, such as the [file dialog](Engine-runtime-file-dialog) on Linux, does not inherit the socket. Otherwise a dialog left over after a crash would keep the port occupied.

The socket is not thread-safe: use it from the frame loop only.

## What is guaranteed

- Every command gets exactly one answer, in the order in which they came.
- The interpreter reads no clock. The same command in the same frame does the same thing, and that makes replaying possible.
- The log gets a line for each command, in the category `control`, with the text and whether it worked.
- `receive()` never waits longer than you allow.

The code is in [interpreter.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/interpreter.h), [socket.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/control/socket.h) and [socket.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/control/socket.cpp), on top of the system calls in [tcp.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/network/tcp.cpp).
