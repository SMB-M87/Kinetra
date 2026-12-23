# Math and physics: how bodies move and collide

A ball falls, rolls against a crate and pushes it into a wall. Kinetra's physics makes that happen, without knowing whether it is for a game, a factory or a test. It is the part of the [simulation](Engine-simulation) that knows shapes, speeds and collisions, and it never draws anything.

## Table of contents

- [One step, told as a story](#one-step-told-as-a-story)
- [Units and conventions](#units-and-conventions)
- [Bodies and worlds](#bodies-and-worlds)
- [Collision and queries](#collision-and-queries)
- [Calculating with places and time](#calculating-with-places-and-time)
- [Shapes and turning in 3D](#shapes-and-turning-in-3d)
- [Limits](#limits)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [vectors, angles and aiming](Engine-math-physics-vectors) · [bodies](Engine-math-physics-bodies) · [bodies in a world](Engine-math-physics-world) · [what happens in a step](Engine-math-physics-step) · [moving with time](Engine-math-physics-integration) · [contacts and sweeps](Engine-math-physics-contacts) · [moving boxes yourself](Engine-math-physics-box-moves) · [distance and time of impact](Engine-math-physics-shapes) · [finding what may touch](Engine-math-physics-broad-phase) · [solid shapes in 3D](Engine-math-physics-solids) · [many solids in one scene](Engine-math-physics-solid-scene) · [a body on four wheels](Engine-math-physics-rolling-body) · [help for its balance](Engine-math-physics-rolling-body-help) · [how its board meets the ground](Engine-math-physics-rolling-body-board) · [turning in 3D](Engine-math-physics-turning)

## One step, told as a story

A *body* is a shape with a place, a speed and a weight. A *world* is a collection of bodies. You ask the world to move on by a small, fixed amount of time, and it does this:

```mermaid
flowchart LR
    Pull["gravity and acceleration change each speed"] --> Travel["everybody travels along one timeline"]
    Travel --> Meet{"do two meet?"}
    Meet -->|yes| Bounce["stop the clock, let them bounce"]
    Bounce --> Travel
    Meet -->|no| Tidy["push apart what still overlaps"]
```

*Takeaway:* the world does not jump to the end of the step; it stops at every collision on the way.

That stopping is the most important idea here. If you only look at where a ball is before and after a step, a fast one passes straight through a thin wall without anyone noticing. So the world searches the whole path between the two. [What happens in a step](Engine-math-physics-step) follows it in detail.

In code the whole thing is short: make a `World`, `insert` some bodies, set its `gravity`, and call `step(dt)` with the same `dt` every time.

## Units and conventions

Kinetra counts lengths in *world units* and leaves it to you what a unit is. It can be a meter, a cell of a maze or, in i4sim, a millimeter. The default settings suit bodies of about one unit.

| Quantity | Unit | Convention |
| --- | --- | --- |
| Position, length | World unit | X to the right, Y **up** |
| Speed, acceleration | Units per second, per second squared | An acceleration stays until you change it |
| Angle, turning speed | Radians, radians per second | Counterclockwise is positive |
| Contact normal | Length one | From the first body toward the second |

A screen counts Y downward. The [camera](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h) translates between the screen and the world, so that nothing in the physics has to know about pixels.

## Bodies and worlds

There are three shapes: circles, boxes and convex polygons. A wall is *fixed*, a crate is *dynamic*, and a character that the player steers is *controlled*: walls stop it, but a collision does not take over its speed. [Bodies](Engine-math-physics-bodies) describes them and lists what is refused.

In a world you name a body by its index, which can come to mean another body after a removal, or by a handle, which cannot. Bodies far from the player can be put to sleep. They then stand like walls, until *you* wake them. [Bodies in a world](Engine-math-physics-world) explains both.

## Collision and queries

You can ask every question the world asks itself without having a world.

- *Do these touch, and what does this one hit first on its way there?* [Contacts and sweeps](Engine-math-physics-contacts).
- *How far apart are they, how deep do they overlap, when do they meet if they also turn?* [Distance and time of impact](Engine-math-physics-shapes).
- *Do these floors together carry the whole of that part?* [Covered by several shapes](Engine-math-physics-shapes#covered-by-several-shapes).
- *Which of these thousand bodies can touch at all?* [Finding what may touch](Engine-math-physics-broad-phase), which also covers walls drawn on a grid.
- *How far may this box move if it has to keep a gap?* [Moving boxes yourself](Engine-math-physics-box-moves), for programs like i4sim in which nothing should bounce.

## Calculating with places and time

[Vectors, angles and aiming](Engine-math-physics-vectors) covers the everyday functions, and two less ordinary ones: how a slow body far from the origin still moves, and where to aim at a runner.

Time goes in steps, and a step makes an error. [Moving with time](Engine-math-physics-integration) shows the one method Kinetra uses, how large the error is, and what to do when something must react faster than a step.

A function that several programs would otherwise each write for themselves, such as the length of a route, belongs here. The scale between a program's own pixels or millimeters and world units stays with that program.

## Shapes and turning in 3D

Bodies and worlds are flat. For a program that computes in space itself, such as a board on ramps and rails, there are four tools beside them, in which z points up:

- *How far is the surface of this ramp, bowl or rail, and which way does it face?* [Solid shapes in 3D](Engine-math-physics-solids).
- *Which of these hundreds of solids is near, and what does a ray or a moving ball meet first?* [Many solids in one scene](Engine-math-physics-solid-scene).
- *How does a body on wheels ride over them, jump and slide?* [A body on four wheels](Engine-math-physics-rolling-body).
- *Which way does something face in space, and where does an arm bend to reach a point?* [Turning in 3D](Engine-math-physics-turning).

## Limits

- **Turning boxes can still tunnel.** By default only bodies that do not turn are followed along their whole path. `RotationalSweep::on` covers the rest ([turning bodies](Engine-math-physics-step#turning-bodies)).
- **A contact is one point.** Tall stacks wobble. There are no joints, and no bodies made of several shapes.
- **A heap placed inside itself is not untangled for sure.** The world pushes overlaps apart, but promises no result.
- **A world has no height.** It does not move or collide the 3D shapes. Only the [body on four wheels](Engine-math-physics-rolling-body) rides on them, and it does not meet the bodies of a world.
- **No collision layers.** You choose which bodies you ask about.
- **The same result on every computer has conditions.** Kinetra is built so that the same start gives the same bits on every platform it is tested on, but some compiler flags break that. [Same seed, same run](Engine-simulation-determinism) lists them.

The [simulation tests](Engine-simulation-tests) hold all of this in place, from conserved momentum to a run with 400 bodies. The [impact table](Tools-verify-impact) says which to run after a change.
