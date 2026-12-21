# Building a tick

A simulation moves on in small equal steps, called *ticks*. In each of them a lot happens in a fixed order: decide, steer, move, collide, count the points. This page describes the parts with which you put a tick together, so that the order can be read in one place, and so that you always know which part sees what.

## Table of contents

- [A list of systems](#a-list-of-systems)
- [Who sees what](#who-sees-what)
- [Measuring and switching off](#measuring-and-switching-off)
- [Moods: a state machine](#moods-a-state-machine)
- [What happened: events](#what-happened-events)
- [Who touches whom: contacts](#who-touches-whom-contacts)
- [How many ticks](#how-many-ticks)

[Simulation](Engine-simulation) · [Documentation index](Home)

## A list of systems

Cut the tick into *systems*: small parts that each do one thing. A system is a type with a function `run(context)`. The context is your own type. It holds what the systems need, such as a reference to your world and the input of this tick.

`Pipeline<Context, Decide, Steer, Move>` in [pipeline.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/pipeline.h) runs them in the order you list them. The order is then written in one line instead of hidden in a long function. A system that need not run every time goes in an `Every<N, System>`, which runs it on every N-th tick.

The pipeline owns its systems. They keep their own data from tick to tick, and a copy of the pipeline goes on independently. Demo, Dotio and i4sim build their tick this way, so whoever knows one can read the others.

## Who sees what

The rule is simple: a system sees everything that earlier systems did in this tick. What later systems do, it sees in the next.

```mermaid
flowchart LR
    Decide["decide"] --> Steer["steer"]
    Steer --> Move["move"]
    Move --> Hit["collide"]
    Hit -.->|"seen in the next tick"| Decide
```

*Takeaway:* the order in the list decides who works with fresh information and who with that of the last tick.

If a system throws, the tick stops there. The systems after it do not run, and the exception goes to whoever called the pipeline.

## Measuring and switching off

You can pass a hook that is called before and after each system. `SystemTimes` is such a hook and adds up how long each one takes. A hook only watches: a run with one gives the same result as a run without.

`disable(i)` skips a system. **This is only for finding faults.** Offer it in a debug menu, never as a setting or on the command line. A result made with a system switched off is not a result of your program. `all_enabled()` tells whether everything was on, and a summary of a run should mention it when it was not. If a behavior must be optional, make a proper setting for it.

## Moods: a state machine

An enemy wanders, chases, hides. In each mood it behaves differently and remembers other things. `StateMachine<Wander, Chase, Hide>` in [state_machine.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/state_machine.h) holds exactly one of these at a time, each as its own type.

`change<Chase>(context)` ends the old mood and begins the new one. If a mood has a function `on_exit` or `on_enter`, that is called. The new mood starts **with fresh data**. That is why this is not a simple enum: with an enum you must remember yourself to reset the counters of the last chase. What does have to survive goes in a member called `memory`, of a nested type `Memory`. The machine keeps it until the next visit.

- Changing to the mood you are already in counts as leaving and entering again.
- A mood may change the mood while it is running. The change counts at once.
- `on_enter` and `on_exit` may not change it themselves; that throws `std::logic_error`.
- If building the new mood or `on_exit` throws, nothing has changed. If `on_enter` throws, you are already in the new one.
- Do not move the machine while one of its moods is running.

## What happened: events

A screen wants to show "mover 7 arrived", and a test wants to check it. `EventLog<Event>` in [events.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/events.h) is a list to which systems add what happened, in order. You choose the type of an event.

**No decision may read it.** That is why you can stop recording without changing the run. For an event that takes work to describe, use `add_from`, which does that work only while recording. The list grows until you `clear()` it, so do that in a long run.

## Who touches whom: contacts

Touching goes on for many ticks, but the bang sounds only once. `ContactTracker` in [contacts.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/contacts.h) makes that difference. In every tick you give it all pairs that touch now, and it tells which have `started()` and which have `ended()`.

You number the bodies yourself, and a number must keep meaning the same thing from tick to tick. The pair (3, 8) is the same as (8, 3). `clear()` forgets everything without reporting an end, for the start of a new round. Systems that run before the `update` still see the result of the last tick.

## How many ticks

A pipeline does not know how much time has passed. The [clocks](Engine-runtime#sessions-and-timing) decide how many ticks a frame runs. One thing about them surprises people: after a long hitch `FixedClock` runs at most 16 ticks and drops the rest. The simulation then lags behind the real time. The alternative is worse: the window would freeze while seconds of ticks are caught up.
