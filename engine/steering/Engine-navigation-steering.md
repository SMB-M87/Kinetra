# Steering a mover to its target

A route says where to go. Steering says how to push the body this very moment: speed up, turn, slow down before the goal, and dodge what comes in the way. This page explains the simplest steering of the engine, which looks a short time ahead and swerves around the first thing it would hit.

## Table of contents

- [Speeding up and arriving](#speeding-up-and-arriving)
- [Looking ahead](#looking-ahead)
- [Two ways to swerve](#two-ways-to-swerve)
- [Time constant and parts](#time-constant-and-parts)
- [Why did it do that?](#why-did-it-do-that)
- [What to watch for](#what-to-watch-for)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Speeding up and arriving

You call `steer(agent, target, obstacles, settings)` and get an acceleration back. It does not move the body; the game does that ([integration](Engine-math-physics-integration#integration-scheme)).

Without anything in the way, the mover wants to go straight to the target at full speed. Within `slow_radius` of it the wanted speed falls evenly, and within `stop_radius` it is zero. Steering does not jump to the wanted velocity. It closes the gap over a short time, `response_time`, and never accelerates more than `max_acceleration`. With the defaults, a mover drives at 5, starts to slow 3 units before its target and stands still within 0.15.

Optionally movers push each other apart: *separation*, within `separation_radius`. It is off by default.

## Looking ahead

To avoid something you must see it in time. The mover looks `lookahead` time units ahead, 1 by default. It takes its own velocity and that of each obstacle, and asks: if we both go on like this, will we touch? Each obstacle is made larger by the size of the mover and by a `clearance` of 0.3, so that touching the enlarged box means coming too close. The mover answers the one it would meet first.

A few choices in this are easy to trip over:

- **Leave the mover itself out of the obstacles.** It would dodge itself. A `SpatialGrid` query gives you the bodies nearby.
- **A fixed body counts as standing still**, whatever its velocity field says.
- **A slow mover looks where it wants to go**, not where it goes. Below `travel_speed`, 0.2 by default, its own velocity says nothing useful. The value is a speed, so scale it when you scale `max_speed`.
- **The mover counts as a circle around its shape.** That is careful, and closes passages that a box could just pass. With `rectangular_clearance` two boxes that are not turned are compared as boxes.

This is steering, not planning. In a dead end it goes nowhere: for that you need a [route](Engine-navigation-planning) with points around it.

## Two ways to swerve

What happens after the mover has seen an obstacle depends on `Steering::avoidance`.

**The plain escape** (`escape`, the default) forgets the target for a moment and steers away from the obstacle and past it, at full speed. It picks the side by where the target lies seen from the obstacle, and keeps to that. The side closest to the target would flip each time a mover in the middle crosses its own line of sight.

The plain escape is all or nothing, and that is its weak spot. One update it sees the obstacle and turns away. Now its velocity points past the obstacle, so in the next update nothing is ahead, and it turns back to the target. Then the obstacle is ahead again. With small time steps the mover slides neatly along the edge. With large ones it overshoots each time and shivers in place.

**The bounded escape** (`bounded_escape`) fixes this: it never turns further than the edge. It also knows what to do in narrow places, where the plain escape would stand still. It has a [page of its own](Engine-navigation-escape). It needs to know the length of one update, `Steering::step`.

```mermaid
flowchart LR
    Look["Look ahead"] --> Hit{"Would I touch<br/>something?"}
    Hit -->|no| Seek["Go to the target"]
    Hit -->|yes| Escape["Steer away and past it"]
    Seek --> Cap["Limit the acceleration"]
    Escape --> Cap
```

*Takeaway:* in the plain escape it is one or the other, never a mix, and that is why it can shiver between them.

i4sim uses the bounded escape, Demo the plain one. There are two other families: [reciprocal avoidance](Engine-navigation-avoidance), where two movers share the work of dodging, and [priority steering](Engine-navigation-priority) for boxes in a hall with walls. The [overview](Engine-navigation#seek-and-avoid-steering) compares them.

## Time constant and parts

`response_time` is a time constant: how fast the gap to the wanted velocity closes. In small steps the usual formula, gap divided by time, is fine. When a step is as long as the response time, it closes the whole gap at once, and the motion depends on the step. `Relaxation::exact` computes what the smooth model would do, for any step. The default is `Relaxation::linear`. The page on [math and physics](Engine-math-physics-integration#integration-scheme) explains the difference with numbers. `exact` needs `Steering::step` too.

Everything in `Steering` is in world units and seconds. Another unit of time works as well, as long as every value with time in it uses the same one.

## Why did it do that?

When a mover does something odd, you want to see its reasons. `steer_forces()` returns the same acceleration, bit for bit, together with its parts:

- `seek`, the pull toward the target, and `separation`, the push from neighbors;
- `avoidance`, the swerve, which replaces the other two when something is ahead;
- `desired`, the velocity the mover would like to have;
- `encounter`, the obstacle it reacts to: which one, when they would meet, and where both would be.

A view can draw these. `steer()` itself leaves them out, so a run without a picture pays nothing for them.

## What to watch for

- Invalid settings throw: every value must be finite and not negative, `response_time` positive, and `slow_radius` larger than `stop_radius`.
- With a positive `step`, a velocity that would become absurdly small ends at exactly zero. Relaxing toward zero never quite arrives, and such tiny numbers are slow on some processors.
- Two guards decide what counts as standing (`min_avoidance_speed`) and as moving parallel to an edge (`parallel_speed`). In a world of a very different size let them follow the speeds with `ToleranceMode::relative` ([rounding guards](Engine-simulation-tolerances#rounding-guards)).

The code is in [steering.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) and [steering.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/steering.cpp).
