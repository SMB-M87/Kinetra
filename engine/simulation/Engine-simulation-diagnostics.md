# Looking inside a paused simulation

You see an agent do something odd. You pause, click on it, and want to see the arrows that push it around. But the program had not recorded those arrows for this agent, and a paused simulation computes nothing new. This page describes how the arrows still appear, exactly as they were in the last tick.

## Table of contents

- [The problem](#the-problem)
- [Computing the last tick again](#computing-the-last-tick-again)
- [Using the record](#using-the-record)
- [Which method to choose](#which-method-to-choose)
- [Edge cases](#edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## The problem

Two kinds of information help when you look at one agent. The **forces** are the parts of its acceleration: how much comes from its goal, how much from avoiding others. The **aids** are what it took into account: where it looked, which speed it wanted, which neighbor it gave way to.

Recording this for every agent in every tick costs time, also in the thousands of runs that nobody watches. So a tick records it only for the agents you chose. Choose another while the simulation is paused, and there is nothing to show.

## Computing the last tick again

The solution is to keep not the answers but the *questions*. A tick remembers what the steering read: where everyone was, how fast they went. When you select someone else, the steering is computed again from that, without moving anything.

```mermaid
sequenceDiagram
    participant V as debug view
    participant R as DiagnosticRecord
    participant T as tick
    participant F as RefillDiagnostics (each frame)
    T->>R: begin(bodies, DiagnosticInputs::kept), then the chosen bodies
    Note over V,F: paused: no tick runs
    V->>R: select(other body)
    F->>R: needs_refill()? yes: restart()
    F->>F: the lab steers again from the kept inputs, moves nothing
    R-->>V: aids(body), forces(body)
```

*Takeaway:* as long as you select nothing else this costs one comparison per frame, and after that you get bit for bit what the last tick would have recorded.

## Using the record

`DiagnosticRecord` in [diagnostic_record.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/diagnostic_record.h) keeps two things apart: what you *want* to see, and what it was last *filled* for.

1. **Choose** with `record_forces`, `record_aids` and `select`: the forces of everyone or of no one, and the aids of no one, of the selected one or of everyone. A choice counts from the next fill on. Switching something off works at once.
2. **Fill** in the tick. `begin` empties the record and says whether you keep the inputs. Then call `set_forces` and `start_aids` for the bodies that were chosen. For any other body they throw.
3. **Refill** once per frame, after the ticks, with `RefillDiagnostics`. It calls your own function that repeats the steering, and only when it is needed.
4. **Read** with `forces(body)` and `aids(body)`. They give a null pointer for a body that was not recorded, so check for it.

Call `forget()` when the bodies themselves change, for example because part of the world was replaced.

Name a body by its handle or its index. A handle of a body that is gone finds nothing, even when another has taken its place. An application with keys of its own tells through `DiagnosticSlot` how to turn one into a small number.

Recording only watches. A lab that uses it has a test that a run which records everything ends in exactly the same state as one that records nothing.

## Which method to choose

Keeping the inputs also costs a little. This is the rule for every lab:

- **Normally: keep and repeat**, as described above.
- **Keep always** when it costs less than 1 percent of the ticks per second in the lab's largest benchmark without a window. Demo does this.
- **Keep on request** when it costs more. i4sim measured 4 percent, so it is off in runs without a window, in sweeps and in recordings. The interactive view switches it on before its first tick.
- **Record everything, without repeating**, only when the calculation that explains also moves the bodies, and recording costs next to nothing. Dotio's enemies work this way.

The bookkeeping is in Kinetra because it is the same everywhere. Repeating the steering stays in the lab, because only the lab knows how it steers.

## Edge cases

- `restart()` throws `std::logic_error` when no inputs were kept.
- If your repeat function throws, the record forgets everything. It shows nothing rather than half of the new choice.
- With "aids of the selected one" and nobody selected, no one gets aids.
- An application that keeps its forces in its own bodies uses `NoForces`.
- The record is not made for use from several threads.
