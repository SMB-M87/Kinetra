# Many solids in one scene: what is near, what is hit

A skate park is a few hundred ramps, bowls and rails. What moves through it does not ask about one of them, but about all at once: what is near this wheel, what does this ray meet, how far can this ball go? This page describes the collection that answers those questions, and what it says in the awkward cases: a ball that already touches something, is pressed into it, or starts inside it.

## Table of contents

- [Filling a scene](#filling-a-scene)
- [What is near a point](#what-is-near-a-point)
- [What a ray or a ball meets](#what-a-ray-or-a-ball-meets)
- [Starting in touch, sunk in or inside](#starting-in-touch-sunk-in-or-inside)
- [A wheel, a ray and a camera](#a-wheel-a-ray-and-a-camera)
- [The order of the answers](#the-order-of-the-answers)
- [Leaving out what is far away](#leaving-out-what-is-far-away)
- [Invariants and contracts](#invariants-and-contracts)
- [Known limits](#known-limits)

[Math and physics](Engine-math-physics) · [Solid shapes in 3D](Engine-math-physics-solids) · [A ray along a seam](Engine-math-physics-solid-scene-seams) · [A body on four wheels](Engine-math-physics-rolling-body) · [Documentation index](Home)

## Filling a scene

A `SolidScene` holds [solids](Engine-math-physics-solids), each a shape with its place. Nothing in it moves by itself, and nothing bounces: it only answers questions. It is in [solid_scene.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/solid_scene.h).

```cpp
kinetra::SolidScene park;
const auto crate = park.insert(
    kinetra::Solid{kinetra::box_block({1, 1, 0.5f}), {.position = {4, 0, 0.5f}}});
const auto hit = park.sweep({0, 0, 0.5f}, {10, 0, 0.5f}, 0.25f);
```

The ball of radius 0.25 stops after 2.75, against the side of the crate at x = 3. `hit->solid` equals `crate`.

`insert` gives a `SolidHandle`, which works like the [handle of a body](Engine-math-physics-world): it names this one solid until you remove it, and never a later one that takes its place. To move a solid, remove it and insert it again. It then has a new handle.

## What is near a point

- `surfaces_within(point, reach, found)` fills your list with every solid whose surface is at most `reach` away, nearest first.
- `nearest(point, reach)` gives only the first of those, or nothing. Without a `reach` it looks everywhere.

Each answer is a `SceneSurface`: the handle of the solid, and the [surface point](Engine-math-physics-solids#asking-for-the-surface) with its distance, normal and kind. The distance is negative inside a solid, so the solid you are deepest in comes first.

There is one answer per solid. In a valley of a `Field`, a wheel can rest on two slopes at once, and you hear only of the nearer one.

## What a ray or a ball meets

A wheel at 15 meters per second moves 12.5 centimeters in a step of 1/120 second. A rail is 4 centimeters wide. Whoever looks only at the end of the step finds the wheel beyond the rail and misses it. So these two questions are about the whole path:

- `cast(ray, reach)` follows a ray. Its direction may have any length; distances are in world units all the same.
- `sweep(from, to, radius)` follows a ball along a straight line.

Both give the first `SceneHit`, or nothing when the way is free: the solid, the `distance` travelled, the `center` of the ball at that moment, and the surface there. `point()` is the place on the surface where it touches.

The ball is not tested at a fixed number of places, because a thin rail can always fall between two of them. It goes from place to place, and each step is only as long as the shape itself proves to be free:

```mermaid
flowchart LR
    Ask["how far is the surface?"] --> Touch{"in touch, and<br/>moving further in?"}
    Touch -->|yes| Hit["a hit, here"]
    Touch -->|no| Free["step as far as the shape<br/>proves to be free"]
    Free --> End{"end of the path?"}
    End -->|no| Ask
    End -->|yes| None["nothing in the way"]
```

*Takeaway:* no thin part is skipped, and the hit is at the contact itself rather than at the nearest sample.

A ray, or a ball of radius 0, goes the same way, except against a `Block`: its sides are flat, so the scene computes directly where the ray enters.

Ramps and floors are often built from solids that touch. A ray has no width, so exactly along the seam between two of them it only grazes both. The scene stops it there all the same, as if the solids were one: see [how a ray meets a seam](Engine-math-physics-solid-scene-seams).

A hit means that going on would press the ball in. A ball that comes to rest exactly against a wall at the end of its path therefore hits nothing, while `nearest` and `surfaces_within` do include a surface exactly at their reach.

## Starting in touch, sunk in or inside

A wheel that rests on the ground touches it at the start of every step. If that counted as a hit, it could never roll. These cases have fixed answers:

| At the start, the ball | Answer |
| --- | --- |
| Touches a solid and moves along it or away | It moves on |
| Is sunk in, with its center outside | For that solid it counts as the smaller ball that just fits there, so it can leave; it stops at once only when it moves further in |
| Has its center inside a solid | A hit at distance 0, whatever the direction |

In the last case the scene does not choose a way out for you. Ask `nearest`: its normal points out, and its distance says how deep you are.

## A wheel, a ray and a camera

**A wheel.** The [body on four wheels](Engine-math-physics-rolling-body) does this for you. For a wheel of your own, `sweep` tells how far its center can go, and `surfaces_within` with the radius and a small margin tells what it stands on. In a hollow the straight path of a step cuts into the curve, so the sweep hits again at once. Sweep a ball a few millimeters smaller than the wheel to catch what it would pass, and take the contact itself from `surfaces_within`.

**A ray from a surface.** Start it about a millimeter off that surface. A ray that starts exactly on a `Field` and runs along it may meet it at once.

**A camera.** Sweep a ball from what the camera follows to where it would like to be. `hit->center` is where it can stand. The [cameras that follow, orbit and fly](Engine-ui-camera-views-free#near-a-wall) do this for you, and also find the way around a corner.

## The order of the answers

Two solids can be equally far away. Which comes first must not depend on the order in which the park was built, or the same park gives two different runs. The scene therefore keeps its solids sorted by their contents: kind, pose and sizes. Adding them in another order, or removing some and adding them again, changes no surface, distance or order in an answer. Only the handles differ, so do not sort by those.

## Leaving out what is far away

A tree 150 meters away should not cost a wheel anything. So the scene cuts the ground into 64 strips along x and 64 along y, and remembers which boxes around solids reach into each strip. A question looks up the strips it touches, and only solids that share a strip with it in both directions are looked at. Strips are narrow where many solids stand, so far-away trees do not make them coarse in the middle of the park.

This changes the time, never an answer: the strips leave out only solids that cannot matter, and the rest are asked in the scene's fixed order. What a question costs depends mostly on what stands near it. Height does not count, so solids stacked above each other are all candidates. A ray that comes down exactly on a [seam](Engine-math-physics-solid-scene-seams#what-it-costs) costs a hundred times as much as another, or more. With fewer than nine solids, the scene simply looks at each.

## Invariants and contracts

- `remove` and `solid` throw `std::out_of_range` for a handle whose solid is gone; `contains` asks first. A reference from `solid(handle)` lasts until the next `insert` or `remove`.
- `surfaces_within` empties the list you pass before it fills it, so one list can serve every step.
- Points, paths and directions must be finite, a direction must not be zero, a sweep's radius and a ray's reach must not be negative, and no reach may be NaN. Anything else throws `std::invalid_argument`.
- `bounds(solid)` gives the box around a solid in the world, an `Aabb3`. The scene uses the same box to [leave out what is far away](#leaving-out-what-is-far-away).

## Known limits

- Contact is found within a *tolerance*: four millionths of the largest coordinate, in the world or in the solid's own frame. That is 0.12 millimeters at 30 meters. A ray can meet a `Field` up to three times that far above it. Keep a scene near the origin.
- A path that ends less than half a tolerance inside a solid finds nothing, because the ball does not count as in touch until it is that deep. On a ground of 500 meters to each side that is 1 millimeter: a ball whose step ends less than that under its surface is not stopped in that step. The same holds for a ray whose reach ends that shallow in a tube, a basin or a curve. Make a ground no larger than the park needs.
- A solid so large that the box around it is not finite, such as a tube as long as the largest float, is only half there. `nearest` and `surfaces_within` find it; `cast` and `sweep` pass it as if it were not in the scene, even where it runs through the path. Its rounding is as large as the solid itself, so no ray can tell where its surface is. Keep every solid's sizes far below that.
- A path that clips a corner by less than that rounding may, very rarely, get the normal of the side it leaves through.
- Where solids touch, a ray can still go wrong in rare cases: stop at its start in the crease of a narrow groove, pass between thin panels or tiles, or name a hidden side. The page on seams [lists them](Engine-math-physics-solid-scene-seams#known-limits).
- A ball with a radius of about 0.03 millimeters or less, but not 0, can pass through the corner of a turned `Block` when it moves almost along an edge, and far from the origin also through the seam between two solids. So close to a corner, rounding tilts the direction to the surface, and the ball seems to be moving away; at a seam, only a ray gets the extra look around it. Use a radius of at least 0.1 millimeters, or a ray.
