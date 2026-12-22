# Distance between shapes and time of impact

Two shapes do not touch. How far apart are they? Two others overlap: which shortest push separates them? And two that both move and turn: when do they meet? This page explains three methods that answer these questions for every convex shape, with the same code for a circle, a tilted box and a polygon. A fourth answers a question about many shapes: do these floors together carry the whole of that part?

## Table of contents

- [One way to describe every shape](#one-way-to-describe-every-shape)
- [Distance](#distance)
- [Penetration](#penetration)
- [Time of impact](#time-of-impact)
- [Covered by several shapes](#covered-by-several-shapes)
- [Precision](#precision)
- [Building shapes](#building-shapes)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## One way to describe every shape

Asking "which point of you lies furthest in this direction?" is enough to know a convex shape completely. For a circle it is the center plus the radius in that direction. For a box it is one of the corners. That question is called the *support*, and distance, penetration and time of impact ask nothing else. That is why one routine serves all shapes.

A `ConvexShape` in [geometry.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/geometry.h) is a set of core points, wrapped in a tight band, and then grown by a radius. One point with a radius is a circle. Four points without a radius are a box. Two points with a radius are a capsule. It holds at most 128 core points and has a fixed size, so making one allocates nothing.

There is one more trick. Subtract every point of shape A from every point of shape B. The results form a new shape, the *Minkowski difference*. If A and B share a point, that point minus itself is zero, so the new shape contains the origin. If they are apart, the distance from the origin to the new shape is exactly the distance between A and B. Two shapes have become one shape and a point.

```mermaid
flowchart LR
    Pair["two shapes"] --> Diff["their difference, seen from the origin"]
    Diff --> Inside{"origin inside?"}
    Inside -->|no| Gap["distance: nearest point to the origin"]
    Inside -->|yes| Depth["penetration: nearest edge to the origin"]
    Gap --> Time["time of impact: repeat while time moves on"]
```

*Takeaway:* these three questions are all about one point and one shape.

## Distance

`distance(a, b)` never builds the whole difference, which could have thousands of points. It starts with one point of it, looks from there toward the origin, and asks for the support in that direction. It keeps at most three points, the triangle nearest to the origin, and stops when a new question brings nothing nearer. This is the *GJK* algorithm.

The answer is a `ShapeDistance`: the distance, the nearest point on each shape, the direction from the first to the second, and whether they overlap. When the cores overlap there is no direction, so the normal and both points are zero; ask `penetration` instead.

## Penetration

`penetration(a, b)` is for shapes that overlap; for shapes apart it returns nothing. It takes the last triangle around the origin and blows it up: find the edge nearest to the origin, ask for the support beyond it, add that point, and repeat until the edge cannot move outward any more. The distance to that edge is how deep the shapes overlap. This is *EPA*, the expanding polytope algorithm.

A new point can lie outside several edges at once. All of those must go. Removing only the nearest leaves a dent in the shape, and from then on the nearest edge is the wrong one.

The answer holds the `depth`, the normal along which moving the second shape separates them, and the deepest point of each. For boxes and polygons the depth equals that of [`collide`](Engine-math-physics-contacts#do-they-touch) up to rounding. `collide` stays the function for contacts, because it also makes a good contact point.

Shapes that only just meet in a point have no direction. They get the normal (1, 0), or the perpendicular when they meet along a line.

## Time of impact

When do two bodies touch that both move *and* turn? There is no neat formula, but there is a safe way to approach it. Say they are 10 apart and can never close in faster than 5 per second. Then for 2 seconds nothing can happen. Jump ahead that far, measure again, and repeat.

`time_of_impact(a, b, seconds)` does this. The highest closing speed is the speed at which they move toward each other, plus for each body its turning speed times its radius. No point of a turning body moves faster than that, so a contact is never reported too late, and nothing slips through between two moments. The name for it is *conservative advancement*.

- It stops when the distance is at most the `touching_distance`, 0.0001 by default. That is a choice about your world, so it scales with it.
- No answer means that they do not come that close in the given time, or that they cannot approach at all.
- What touches or overlaps at the start gives time 0.
- After 128 jumps it stops and gives the time it has reached. A thin body that turns fast past a corner needs many small jumps, and a frame must end. The answer is then too early, never too late.
- A fixed body stands still, whatever its velocity says. Accelerations are ignored: this is the motion a [world step](Engine-math-physics-step) uses between two events.

A `TimeOfImpact` holds the time, the normal, the contact point halfway between the nearest points, and the distance left at that moment.

## Covered by several shapes

A builder puts a ramp on a floor of separate tiles. No single tile lies under the whole ramp, but together they may. Testing the corners is not enough: a tile can be missing in the middle.

`covered(shape, covers, tolerance)` works like a cookie cutter. It cuts away from the shape what the first cover takes, then cuts what is left with the next one, and so on. The shape is covered when nothing is left. There is no grid and no smallest cell, so the answer is exact up to rounding, at any angle.

Tiles rarely fit perfectly, so every edge of every cover first moves outward by the `tolerance`, which is 0 by default. With a tolerance of 1 cm:

- **Over an edge** the shape may hang out by 1 cm.
- **At a corner** it may hang out a little further, at most about 1.4 cm, because both edges there have moved.
- **A gap between two covers** may be 2 cm wide, because both sides move toward each other.

At tolerance 0, tiles that touch at a slant can leave a gap as small as the rounding of their corners, and the answer is then no. Give a tolerance above the rounding of your positions.

A cover without an area, such as a point or a line, covers nothing. Shapes with a radius are refused with `std::invalid_argument`, because moving straight edges outward is not exact for round ones; so is a tolerance that is negative or not finite.

## Precision

The corners are floats, but the methods compute in double and round a measured distance to float once, at the end. The difference of two floats is then exact in all normal cases, and the products keep more than twice as many bits.

One decision is not a measurement but a yes or no: does the origin lie inside the triangle? For shapes that barely touch, rounding can flip it. `GeometrySettings::predicates` set to `Predicates::exact` takes the sign that exact arithmetic would give ([exact predicates](Engine-simulation-tolerances#exact-predicates)).

## Building shapes

- `convex_shape(body)` makes the shape of a body where it now stands, with the same corners that `collide` uses.
- `convex_hull(points, radius)` gives the outline around loose points, decided exactly.
- `rounded(shape, r)` grows a shape; `minkowski_sum(a, b)` adds two together.
- `support(shape, direction)` is the basic question itself.

Each query checks its shapes and settings and throws `std::invalid_argument` for a shape without points or with more than 128, for numbers that are not finite, for a negative radius, and for a time that is not finite and positive. The reasons for these methods beside the older one are in the [geometry design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#the-geometry-core-gjk-epa-and-time-of-impact).
