# Helping a body on four wheels keep its balance

A board on wheels falls easily: a landing at a wrong angle or the foot of a steep bank is enough. A program can ask the engine to help. This page tells which three kinds of help there are, when each one acts, what it costs, and when to switch it off.

## Table of contents

- [Three moments, three settings](#three-moments-three-settings)
- [One axle in the air](#one-axle-in-the-air)
- [When to switch settling off](#when-to-switch-settling-off)
- [What adds energy](#what-adds-energy)
- [Limits](#limits)

[A body on four wheels](Engine-math-physics-rolling-body) · [Math and physics](Engine-math-physics) · [Documentation index](Home)

## Three moments, three settings

By default nobody helps the [body](Engine-math-physics-rolling-body): balancing it is up to the controls. That is a *strict* ride. Three settings in `RollingSettings` change it. Each is the largest torque the help may use, in newton meters, and each is 0 by default, which switches it off.

| Setting | Acts | What it does | A good start |
| --- | --- | --- | --- |
| `balance_help` | with an axle on the ground, or with the body [on its board](Engine-math-physics-rolling-body-board#balance-on-the-board) | keeps the board upright sideways, beyond what the load on its wheels allows | 200 to 300 |
| `settle_help` | while exactly one axle is held | turns the lifted axle down to the ground | 1000 |
| `landing_help` | in the air, touching nothing | turns the board toward the surface it will land on, and toward its course, and slows its own spin | 150 |

The values suit the default board with its rider. `landing_help` acts once the weight will land within `landing_sight` seconds.

## One axle in the air

Ride at 4 meters per second onto a bank of 30 degrees. The front wheels meet the foot of the bank and turn up, and the back wheels come off the floor. The weight above keeps its speed, so the body pitches forward over the front axle until it hits the ground. The balance help cannot stop this, because it only works sideways.

`settle_help` is for this moment. While exactly one axle is held, by the ground or by an edge it slides on, the body looks below the other one. It [sweeps](Engine-math-physics-solid-scene#what-a-ray-or-a-ball-meets) a wheel from the lifted axle downward, as seen from the board, over one wheelbase. If that wheel meets a surface, the distance gives the angle left to turn, and the help turns the body that way. On the bank all four wheels are then down again, level with the slope.

If the sweep meets nothing, as when the front rolls over a high lip, the help does nothing. It also does nothing with both axles down or both in the air.

**The turn is paid for.** Turning the body takes work, and work from nowhere would lift the board a little at every bank. So that work comes out of the ride's speed, and it is never more than the ride holds. A larger limit therefore gives no extra height, but the board leaves the foot of a bank a little slower than it came. A body that stands still has nothing to pay with: the help can only slow its fall.

## When to switch settling off

The help cannot know that you lifted an axle on purpose. In a manual, where a rider rolls on two wheels, it would push the other two down. Set `settle_help` to 0 for as long as such a trick lasts, and set it back afterwards. The settings can change between two steps:

```cpp
kinetra::RollingSettings settings = board.settings();
settings.settle_help = in_manual ? 0.f : 1000.f;
board.settings(settings);
```

## What adds energy

Work from nowhere would let a ride climb higher than it started. `settle_help` avoids that by paying with the ride's speed. `landing_help` avoids it by turning the board about its weight, as a falling cat turns, without giving it spin. A jump gains no height from it, however large the limit.

That turn is not in `state().angular_velocity`, which holds only the spin the board has of its own. To know how fast a helped board turns in the air, compare its rotation before and after a step.

Even without help the board rights itself after a lean, as quickly as `lean_rate` says and as far as the load on its wheels allows. That adds practically no height, on blocks or on a `Field`. The exception is a `Field` with creases in both directions and steps as long as 1/60 second: there a few rides in 10,000 gained more than 2 centimeters, and at most 8.

What does add energy is a push, a moved weight, a wanted spin and `balance_help`. Leaning with `balance_help` on gave up to 0.15 meters of height, even on level ground.

## Limits

- With `settle_help`, a body that rolls off a drop of 0.2 meters at 1 meter per second or slower ends standing still: the turn used up its speed. Without it, the body falls.
- It makes a fall from standing slower. A body tilted 25 degrees on one axle takes 1.3 seconds to fall instead of 0.5.
- Even with all three helps on, a slow body whose weight leans back can tip off a low ledge. At 1.0 to 3.4 meters per second almost none falls off a ledge of 0.30 meters, but about a third do at 0.35, and a few end at rest on the edge, on their board.
- In a steep half pipe without a deck behind its lip, a body can come down with the edge between its axles and stay there, lying on its board. Switching the help off does not free it. With a deck this hardly happens.
