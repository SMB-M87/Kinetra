# Moving a body forward in time

A computer cannot let time flow; it can only jump ahead in small steps. This page tells how Kinetra turns an acceleration into a speed and a speed into a new place, how large the error of that is, and what to do when something must react faster than one step.

## Table of contents

- [Integration scheme](#integration-scheme)
- [Many agents at once](#many-agents-at-once)
- [Two half steps in a world](#two-half-steps-in-a-world)
- [Time constants at the step](#time-constants-at-the-step)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## Integration scheme

There is one method, and everything in Kinetra uses it. First change the velocity, then move with the *new* velocity:

1. `integrate_velocity(velocity, acceleration, dt, speed_limit)` returns the new velocity, no faster than the limit. Without a limit nothing is capped.
2. `advance(position, velocity × dt, carry)` moves, and [remembers what rounding dropped](Engine-math-physics-vectors#tiny-moves-that-disappear).

This is called *semi-implicit Euler*. `integrate` and `World::step` do both for their bodies. If you move your own agents, you call the two yourself, in this order. The steering functions only ever return an acceleration or a velocity; they never move anything.

The time unit is yours. A caller who counts in ticks instead of seconds passes `dt = 1`, as i4sim does.

The method is *first order*: a step half as long gives about half the error. More accurate methods exist, but they would not help here. Steering cuts its answer off at a top speed and a maximum force, and contacts change the speed abruptly. At such a kink every method falls back to first order. A better method would also ask for the steering twice per step, and steering is most of the work.

`integrate_velocity` throws for a negative or nonfinite `dt` and for a speed limit that is negative or NaN. A velocity that is already infinite just travels on.

## Many agents at once

Let every agent choose its acceleration first, and only then move them all. If the first agent moves before the second has looked, the second sees a different world, and the result depends on who comes first in the list. Kinetra does not enforce this; it is up to the caller.

## Two half steps in a world

A `World` cuts each step into two halves and runs the method in each. For a body that starts at rest and accelerates evenly, that puts it at three quarters of `acceleration × dt²`, where the exact answer is one half and a single whole step would give one.

`world_step_position` gives exactly that place, to the bit, for a body that meets nothing. You need it when you want to know beforehand where the world will put something. The [guaranteed avoidance](Engine-navigation-guarantee) uses it to promise that two bodies stay apart.

## Time constants at the step

Many things in a simulation should happen gradually. An agent that wants another speed closes that difference over a *response time*; two agents that overlap come apart over some time. Such a time is called a time constant.

Trouble starts when the time constant is about as short as the step. i4sim's movers respond in 0.005 seconds and are computed 200 times per second, so one step *is* the whole response time. The simple calculation then closes the entire gap in one step. The continuous model would have closed 63 percent of it. Compute with finer steps and you get different behavior, which means the result was partly an effect of the step.

`relaxation_time(τ, dt, relaxation)` gives the time to divide the gap by, in one of two ways:

| `Relaxation` | Share of the gap closed in one step | When the step equals the time constant |
| --- | --- | --- |
| `linear`, the default | `dt / τ` | All of it |
| `exact` | `1 − e^(−dt/τ)` | 63 percent, as the continuous model |

For steps much shorter than the time constant the two are almost equal. `exact` follows the model at every step, so a caller can keep a coarse step and still get what finer steps would give. It gives the same bits on every platform. `linear` is the default only because it keeps earlier results the same to the bit.

Both `Steering` and `AvoidanceSettings` have a `relaxation` field for this. A limit on speed or acceleration that comes afterward still applies. An unknown mode throws, and so does a time constant that is not finite and positive. With `exact` the step must be finite and positive too. The reasoning behind the choice is in the [numerical foundation](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-numerical-foundation#d4-time-constants-at-the-step).
