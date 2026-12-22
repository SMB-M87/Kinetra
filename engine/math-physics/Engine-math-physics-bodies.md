# What a physics body holds

A ball, a crate and a wall are all the same kind of thing to the physics: a shape at a place, with a speed and a weight. This page describes what such a thing holds, what makes it move or stay put, and which values are refused.

## Table of contents

- [What a body holds](#what-a-body-holds)
- [Three ways to move](#three-ways-to-move)
- [What is refused](#what-is-refused)
- [Measuring a shape](#measuring-a-shape)
- [Making and moving one body](#making-and-moving-one-body)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## What a body holds

A `Body` is a plain value, declared in [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h). Copy it and you have a second body. A `World` stores copies; the free functions take a body by reference and keep nothing.

- **Its shape** is a circle, a box or a convex polygon. A circle reads `radius`, a box `half_extents` (from its center to its sides, before rotation), a polygon `vertices`. The fields of the other two shapes are ignored, but must still be positive.
- **Its state** is a position, a velocity, an acceleration, an angle and a turning speed. The position is the center of mass.
- **Its material** is a mass (1), a `restitution` or bounciness (0.4) and a `friction` (0.3). The last two run from 0 to 1.

A new body is a dynamic circle with a radius of half a unit. An acceleration stays until you change it; nothing clears it after a step.

Concave shapes, and bodies made of several shapes, do not exist here.

## Three ways to move

What a body does when something hits it depends on its `motion`:

| Motion | Moves by itself | Pushed out of an overlap | Turns and bounces when hit |
| --- | --- | --- | --- |
| `fixed` | No, its mass counts as infinite | No | No |
| `controlled` | Yes | Yes | No, the caller keeps its velocity |
| `dynamic` | Yes | Yes | Yes |

A wall is fixed. A crate is dynamic. A character that the player steers is controlled: it must not walk through walls, but a collision must not send it spinning either.

## What is refused

A single broken body can ruin a whole world, so every function that takes a body first checks it and throws `std::invalid_argument` when something is wrong. `validate(body)` does that check:

- every number is finite;
- the mass and all sizes are at least 0.0001;
- restitution and friction lie between 0 and 1;
- a polygon has 3 to 32 corners, counterclockwise, strictly convex, with its center of area at its own origin and no edge shorter than 0.0001.

A few cheap geometric queries skip the check: `bounds`, `local_extents`, `bounding_radius`, `inner_radius`, `swept_box_overlaps`, `swept_path_overlaps` and the `box_body` that takes an area. There the caller answers for the values.

Whether a corner is convex is normally decided in float. For a corner almost on the line between its neighbors, rounding can give the wrong answer. `validate(body, Predicates::exact)` decides it exactly ([exact signs](Engine-simulation-tolerances#exact-predicates)).

**Check once, use often.** Steering looks at the same bodies many times per step, and checking them every time is a waste. A `ValidBody` is a body that has passed the check. Steering and the stall detector accept it without checking again. You can only change it by assigning another `ValidBody`, or with `move_to`, which sets position, velocity and acceleration and refuses numbers that are not finite.

## Measuring a shape

- `bounds` is the upright box around the body where it now stands.
- `local_extents` and `bounding_radius` give a box and a circle that surely contain the shape.
- `inner_radius` is the largest circle around the center that fits inside. The world uses it so that its tolerance for resting contacts can never swallow a thin shape.

`regular_polygon(sides, radius)` makes a polygon with equal sides and its corners on a circle.

## Making and moving one body

`box_body(position, half_extents, motion)` and `circle_body(position, radius, motion)` make the two common bodies; a wall is a fixed `box_body`. The version that takes an area makes a dynamic box that fills it. It checks nothing, so an area narrower than 0.0002 gives a body that is refused later.

You do not need a world to use physics. `integrate` moves one body through time, with an optional `damping` that slows it down like air does. `apply_body_impulse` gives it a push at a point: a push beside the center also makes a dynamic body turn, and a fixed body ignores it. [Contacts and sweeps](Engine-math-physics-contacts) holds the functions for two bodies that meet.

`store_state` and `restore_state` write a body as text and read it back to the bit. Reading refuses text that the writer did not make, but it does not validate the body.
