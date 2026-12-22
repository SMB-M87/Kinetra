# Do two shapes touch, and what is hit first?

Do these two shapes touch, and if so, where and how deep? And if this one moves over there, what does it hit first? Those are the two questions behind every collision. This page describes the functions that answer them for one pair at a time, so you can also use them without a world.

## Table of contents

- [Do they touch?](#do-they-touch)
- [What a contact does](#what-a-contact-does)
- [What is hit first?](#what-is-hit-first)
- [Boxes that stay upright](#boxes-that-stay-upright)
- [Contact settings](#contact-settings)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## Do they touch?

`collide(a, b)` answers for any two circles, boxes and convex polygons, at any angle. When they are apart the answer is empty. Otherwise you get a `Contact` with three things:

- the **normal**, the direction from the first body to the second in which they press on each other;
- one **point** where they touch;
- the **penetration**, how deep they overlap. It is zero when they only just touch.

For boxes and polygons it looks for a direction in which the two shadows of the shapes do not overlap. If there is one, the shapes are apart. If there is none, the direction with the least overlap is the shortest way out, and becomes the normal. This is the *separating axis theorem*, or SAT.

Two boxes that lie flat on each other touch along a whole edge, but the answer is a single point in the middle of it. That keeps a straight push from making a box spin. It is also why tall stacks are not stable here. A circle with its center inside a box leaves by the nearest side.

## What a contact does

`resolve_contact(a, b, contact)` lets the pair bounce and rub, and pushes them apart. It does exactly what a world does with the same settings.

A pair only bounces when it meets at half a unit per second or more, and when neither body is `controlled`. Without that lower limit a ball at rest on the floor would keep trembling. The push leaves a tiny overlap of 0.001 unit in place on purpose, for the same reason.

It throws for a normal that does not have length one and for a negative penetration.

## What is hit first?

A sweep follows a body along a straight line and returns the *fraction* of the way at which it first touches something: 0 is the start, 1 the end. No answer means nothing was hit. What already touches at the start gives 0.

| Function | What moves | Against |
| --- | --- | --- |
| `segment_circle` | A point | A circle |
| `sweep_circle` | A circle | A circle, box or polygon that stands still |
| `sweep_translation(body, end, obstacle)` | Any shape, without turning | Any shape that stands still |
| `sweep_translation(a, end_a, b, end_b)` | Both shapes, without turning | Each other |

The end points you give are what counts: the sweeps do not read the bodies' velocities. The contact comes back with the fraction, with the normal from the moving body toward the obstacle.

`segment_circle` computes in double and has no lower limit on speed. Such a limit looks harmless, but when an arrow and its target move along together their relative speed is tiny, and a limit would throw away a real hit.

For a long sweep between large coordinates the contact cannot always be computed back within the tolerance. `sweep_translation` then throws `std::runtime_error` rather than return a wrong contact.

Shapes that turn need another method, the [time of impact](Engine-math-physics-shapes#time-of-impact).

## Boxes that stay upright

For movers that are upright boxes there is a faster test. `swept_box_overlaps(from, to, extent, other)` tells whether an upright box, moving in a straight line, overlaps another. Touching does not count as overlapping. It looks only at the center and half size of the other body, and checks nothing: you answer for sensible numbers.

`swept_path_overlaps` does the same for every leg of a route. It tests the legs one by one, because the box around a whole route also covers places the route never visits.

There is no way to put bodies in layers that ignore each other; which bodies you ask about is your choice.

## Contact settings

The limits above are fields of `ContactSettings`. Their defaults suit bodies of about one unit. In a world of millimeters or of kilometers they do not, and then you scale them with it. `World::contact_settings`, `collide`, `resolve_contact` and the sweeps all take them.

| Field | Default | What it decides |
| --- | --- | --- |
| `penetration_slop` | 0.001 | The overlap that is left in place |
| `bounce_speed` | 0.5 per second | The slowest meeting that still bounces |
| `coincident_distance` | 0.000001 | Two centers this close count as the same point, and get a fixed normal |
| `clip_depth` | 0.00001 | Which corners count as touching when the contact point is made |
| `sweep_length_floor` | 1 | The smallest length a sweep's tolerance is computed from |
| `closing_speed_floor` | 1 per second | The smallest speed a step's closing tolerance is computed from |

The first two are choices about your world: how much overlap you accept, how bouncy slow contacts are. The other four only absorb rounding. Set `tolerances` to `ToleranceMode::relative` and Kinetra derives those four from the size of the numbers it compares, so they need no scaling ([rounding guards](Engine-simulation-tolerances#rounding-guards)). Every value must be finite and not negative.

A `CollisionGrid` answers the same questions for walls drawn on a grid ([walls on a grid](Engine-math-physics-broad-phase#occupancy-grids)). The functions of this page are declared in [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h).
