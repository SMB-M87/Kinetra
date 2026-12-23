# A body on four wheels that rolls, jumps and slides in 3D

A board rolls into a bowl, climbs the far side almost as high as it started, jumps onto a rail and slides along it. This page describes the body that does this: how it keeps its speed in a hollow and loses it at an edge, how it steers and jumps, and what it tells you after each step. It knows wheels, grip and a weight that can move, but no tricks and no rider: those belong to your program.

## Table of contents

- [A first ride](#a-first-ride)
- [What the body is](#what-the-body-is)
- [Keeping speed in a curve, losing it at an edge](#keeping-speed-in-a-curve-losing-it-at-an-edge)
- [Steering, pushing and jumping](#steering-pushing-and-jumping)
- [In the air and along an edge](#in-the-air-and-along-an-edge)
- [The board itself](#the-board-itself)
- [Help, or strict riding](#help-or-strict-riding)
- [Reading what happened](#reading-what-happened)
- [Invariants and contracts](#invariants-and-contracts)
- [Limits](#limits)

[Math and physics](Engine-math-physics) · [Helping it keep its balance](Engine-math-physics-rolling-body-help) · [How its board meets the ground](Engine-math-physics-rolling-body-board) · [Many solids in one scene](Engine-math-physics-solid-scene) · [Documentation index](Home)

## A first ride

The body is a `RollingBody`, in [rolling_body.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/rolling_body.h). It rides on the solids of a [scene](Engine-math-physics-solid-scene), here one flat floor:

```cpp
kinetra::SolidScene park;
park.insert(kinetra::Solid{kinetra::box_block({40, 40, 0.5f}), {.position = {0, 0, -0.5f}}});

kinetra::RollingSettings settings;
kinetra::RollingBody board{
    settings, kinetra::rolling_state_at({.position = {0, 0, settings.wheel_radius}})};
kinetra::RollingControls controls;
controls.push = 520;
for (int i = 0; i < 72; ++i)
    board.step(park, controls, 1.f / 120);
```

After 0.6 seconds of pushing with 520 newtons it rides at 4.1 meters per second, about 15 kilometers per hour.

The *settings* say what the body is and rarely change. The *controls* say what it should do in this step. The *state* is where it is and how it moves. Units are meters, kilograms, seconds and radians. In the body's own frame x points forward, y to the left and z up.

## What the body is

It is one stiff body that turns around its center of mass, with two axles of two wheels each. An axle can tilt sideways, so both its wheels stay down where the ground is twisted. It tilts only as far as both wheels stay out of every solid.

The center of mass is not fixed to the board. `weight` is its place above the middle between the axles, 0.6 meters up by default, and the controls can move it. That is how a rider crouches and stretches.

So there are two positions. `state().position` is the center of mass; `state().pose()` is the board itself, at the height of the wheel centers. To place a body, give `rolling_state_at` the pose of the board. The defaults describe a skateboard with a rider of 75 kilograms.

## Keeping speed in a curve, losing it at an edge

Suppose each step simply removed the part of the speed that goes into the ground. In a hollow the ground faces another way at every step, so every step would cost a little, and the board would climb less high each time. In a measurement in a bowl that cost 18% of the height.

A hollow should only turn the speed. The body therefore takes half of the ground's push at the start of the step, along the old surface, and half at the end, along the new one. The errors of the two halves cancel almost completely: from 1.4 meters up, the default board without friction keeps more than 99% of its height over six turns.

This holds only where the surface bends along, which is what its [kind](Engine-math-physics-solids#face-smooth-or-edge) tells:

```mermaid
flowchart LR
    Meet["a wheel meets<br/>new ground"] --> Was{"was it already<br/>on the ground?"}
    Was -->|no| Lose["a landing: the speed<br/>into the surface is lost"]
    Was -->|yes| Kind{"does the surface<br/>bend smoothly?"}
    Kind -->|yes| Turn["the speed turns along"]
    Kind -->|no| Lose
```

*Takeaway:* only a wheel that stays on a smooth surface keeps all its speed; a landing, a flat side or an edge takes the part that goes into it.

A fast wheel does not skip a thin wall. Wheels and weight are [swept](Engine-math-physics-solid-scene#what-a-ray-or-a-ball-meets) along their path, and a hit divides the step into parts, at most eight.

## Steering, pushing and jumping

**Steering is leaning.** `lean` tilts the body, positive to the left, and a tilted axle points its wheels into the curve. The radius of the circle is `wheelbase / (2 * steer * tan(lean))`: 3.6 meters at a lean of 0.3, and a little more at speed, where the wheels slip. Lean too far at high speed and the board skids. A high weight makes that worse, so ride at about 0.6 meters.

**Pushing and braking** need wheels on the ground. `push` is a force along the nose, and a negative one pushes backward. `brake` goes from 0 to 1, and `brake_grip` sets how hard the full brake is. The default of 0.5 can tip the board over; 0.25 to 0.4 is calmer.

**A jump is not a command.** Move the weight up quickly, and the wheels leave the ground by themselves. From 0.55 to 0.9 meters, with a `weight_speed` of 5 and a `weight_acceleration` of 45, the board rises 0.7 meters. Crouch slowly, at a speed of 1 and an acceleration of 8, or the wheels come loose then too.

## In the air and along an edge

`spin` is the turning speed you want in the air around each of the body's own axes. A zero leaves that axis alone. `spin_torque` limits how strongly the body turns itself.

With `slide` on, an edge may catch the board: a [slide edge](Engine-math-physics-solids#edges-to-slide-on) of a rail or a block that is close to both axles and points nearly the same way as the board. The board is then drawn onto it and slides, with `slide_grip` as friction, until you turn `slide` off, the edge ends, the board jumps off, or it tilts more than 60 degrees. An edge also catches a board whose wheels are down, so turn `slide` on only in the air and during a slide.

## The board itself

The wheels alone would let the lip of a ramp pass between the axles. So the underside of the board collides too, between the axles, `board_height` above the axle line: the body lies on the lip and slides over it. [How the board meets the ground](Engine-math-physics-rolling-body-board) tells how.

## Help, or strict riding

By default nobody helps the board: balancing it is up to the controls. Three settings change that, each for its own moment: `balance_help` on the ground, `settle_help` while only one axle is down, and `landing_help` in the air. [Helping the body keep its balance](Engine-math-physics-rolling-body-help) tells what they do and cost.

Even without help the board rights itself after a lean, as quickly as `lean_rate` says and as far as the load on its wheels allows. That adds [practically no energy](Engine-math-physics-rolling-body-help#what-adds-energy).

## Reading what happened

After a step, `state()` holds:

- **`wheels`**: front left, front right, rear left, rear right. Each is empty in the air, or a `RollingContact` with the solid, the point, the normal, the kind and the `load` in newtons. During a slide they may be empty.
- **`weight_contact`**: set when the body itself hit something. That is a fall.
- **`board_contact`**: set when the underside of the board lies on something: the solid, the point, the normal and the whole `load` on the board.
- **`slides`**: for each axle the solid, the edge and the place along it.

`wheels_touching()`, `sliding()` and `forward_speed()` give the usual summaries, and `board.wheel(i)` the center of a wheel. No wheel down does not mean in the air: the body can lie on its board alone, [which `board_contact` tells](Engine-math-physics-rolling-body-board#reading-the-boards-contact).

A contact tells what was touched *during* the step. A step that pushes the body out of a surface still reports that surface, so it can be a few centimeters away by the end. To know what the body touches at this moment, ask the [scene](Engine-math-physics-solid-scene#what-is-near-a-point).

## Invariants and contracts

- The same start, controls and scene give the same ride, bit for bit, under the [conditions for that](Engine-simulation-determinism). Use one fixed step; 1/120 second is what most tests use.
- `RollingState` is a plain value: a copy goes on exactly as the original. `store` and `restored` write and read it as text, and `fingerprint` compares two rides. Save the settings yourself.
- A wheel or the weight asks a solid for its distance only when that solid can be in reach. A wheel that was 50 centimeters away and moved 10 is still at least 40 away. This saves time and never changes a ride, as long as every shape keeps [the rule for its distance](Engine-math-physics-solids#invariants-and-contracts).
- A state may start inside a solid. The first step moves the body out, by meters if it is that deep, and takes any height gained from its speed. From the lower half of a floor it leaves through the underside and falls.
- A state holds handles of solids. After loading, build the scene again in the same order.
- `step` throws `std::invalid_argument` for a time that is not above zero, a brake outside 0 to 1, or a control that is not finite. The body then stays as it was.
- Mass, inertia and sizes must be above zero, other settings not negative, except `gravity` and `steer`, which must only be finite. `lean_limit` is at most 1.
- `wheel(i)` throws `std::out_of_range` from 4 on.

## Limits

- The wheels, the underside of the board between the axles and a ball around the weight collide. The nose, the tail and the trucks pass through things, [as does a thin wall along the board](Engine-math-physics-rolling-body-board#limits).
- Each wheel meets one surface per solid, as everywhere in a scene.
- A body that lies on the ground cannot move its weight.
- A moved weight can pass its target by a few millimeters before it settles.
- On a curved surface the `load` of a wheel can, rarely, be zero in the step in which it hits. The motion is right.
- Very rarely, a body that hangs over a narrow ledge is clamped there: it stands still while it reports speed, until its weight moves.
- Keep each solid well under a kilometer. In a larger one that is tilted, rounding can exceed the margin with which the body leaves solids out, and it may miss a touch.
- Solids do not move: the body pushes nothing away.
