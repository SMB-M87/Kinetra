# Math and physics

Headless mechanisms use world units, seconds and radians. Positive rotation is counterclockwise, and world Y points up. This page holds the contracts of the vector math, rigid bodies and their `World`, contacts and sweeps, box moves, convex geometry and the broad phases; the [simulation guide](Engine-simulation) places them among the other mechanisms.

## Table of contents

- [Units and conventions](#units-and-conventions)
- [Vector math](#vector-math)
- [Bodies](#bodies)
  - [Bodies in a World: indices and handles](#bodies-in-a-world-indices-and-handles)
  - [Sleeping bodies](#sleeping-bodies)
- [Physics update flow](#physics-update-flow)
- [Integration scheme](#integration-scheme)
- [Collision and queries](#collision-and-queries)
- [Box moves](#box-moves)
- [Distance, penetration and time of impact](#distance-penetration-and-time-of-impact)
- [Broad phase](#broad-phase)
  - [Broad phase outside World](#broad-phase-outside-world)
  - [Occupancy grids](#occupancy-grids)
- [Limits and verification](#limits-and-verification)

[Project overview](Project-overview) · [Documentation index](Home)

## Units and conventions

| Quantity | Unit | Convention |
| --- | --- | --- |
| Position, length, extent | World unit | Y up; a scene of bodies about a unit in size suits the defaults |
| Velocity, acceleration | Units per second, per second squared | Acceleration persists until the caller changes it |
| Angle, angular velocity | Radians, radians per second | Counterclockwise positive |
| Contact normal | Unit vector | From the first body toward the second |

The headers are [math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h) (vectors, angles, bounds, portable `sin` and kin), [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h) (bodies, contacts, sweeps, box moves, `World`), [geometry.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/geometry.h) (GJK, EPA, time of impact), [spatial_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/spatial_grid.h) and [broad_phase.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/broad_phase.h) (broad phases), and [collision_grid.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/collision_grid.h) (occupancy grids). The resident chunks around a view are on the simulation page ([chunks around a view](Engine-simulation#chunks-around-a-view)).

Logical screen pixels point Y down; [camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h) maps them to the world and validates a finite positive viewport and zoom. Application-specific math adapters and the scale between an application's pixels or millimeters and world units remain consumer-owned; the mirror between a Y-down space and the world is `flip_y`. A function the applications would otherwise each write, such as a wrapped angle, a polyline's length or a box's center, lives here, and an application calls it with the same bits it computed by hand ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-math-sweep)).

## Vector math

`math.h` holds Vec2 arithmetic and exact equality, dot and cross, normalization, rotation by an angle or by a kept `Rotation` (one sine and cosine for several vectors), the signed angle, interpolation, distances, bounds, shape values and the exact orientation of three points (`orient2d`) with the `Predicates` mode that settings use to choose it ([exact predicates](Engine-simulation#exact-predicates)). It also holds `sin`, `cos`, `exp`, `atan2` and `asin` that round the same on every C library, `lead_angle` and `intercept_time` for aiming, `advance`, `wrapped_angle`, `unit_vector`, `flip_y`, `polyline_length` and `loop_length`, and `Relaxation` with `relaxation_time` ([integration scheme](#integration-scheme)).

- `Vec2` never validates: infinities and NaN propagate, and boundaries that need finite input check `finite()`. `==` compares exactly, so +0 equals −0 and a NaN equals nothing; it is meant for values that are copied or replayed, such as a position that must not have moved, and results that may round differently want a tolerance. `normalized({0,0})` returns zero; a degenerate segment's distance reduces to a point's distance.
- `atan2`, `asin`, `sin`, `cos` and `exp` compute in double and round once, so a float result is correctly rounded except in rare double-rounding cases near a midpoint; `atan2f` itself differs in the last bit between glibc 2.39 and 2.41, and one bit changes a chaotic trajectory. They are inline, so the caller's flags apply, and `-ffast-math` may narrow them back to the C library's float functions. `Rotation{0}` makes no call and rotates with the same bits as one that did. `exp` is infinite above about 88.7, like `expf`.
- `polyline_length` and `loop_length` are zero for fewer than two points; `polyline_length(start, points)` is zero for no points.
- `advance(position, move, carry)`: a float position holds steps of about its magnitude times 6·10^-8 only, so a smaller move added alone changes nothing however often it repeats; with the carry the moves add up to within one such step of their exact sum. Start the carry at zero, keep one per position and clear it when the position is set otherwise. `-ffast-math` or `-fassociative-math` removes it.
- `wrapped_angle` is `std::remainder(angle, 2π)`, exact, so an angle that keeps turning stays as precise as a fresh one; an odd multiple of π may come out at either end of the range, and nonfinite input gives NaN. `lerp_angle` takes the shorter way and does not wrap its result. `lerp` does not clamp `t`.
- `Aabb` is valid when `min <= max` on both axes, unchecked; touching boxes overlap. `expanded` with a negative margin shrinks, and past the center leaves an invalid box; `merged` of two valid boxes holds both. `center`, `half_extents` and `expanded` give a box's center, half size and margin.
- `polyline_within(start, points, radius)` is the part of a route from `start` that stays within `radius` of it: `start`, every point while inside, then the point where it first leaves the circle; a route that comes back in is not followed. To draw a body's own route up to its edge, pass its radius less half the line's width, since the result is a center line.
- `ToleranceMode` and `rounding_guard` size a mechanism's rounding guards ([rounding guards](Engine-simulation#rounding-guards)); `rounding_guard(k, M)` scales exactly with `M` under a power of two. `relaxation_time` throws for an unknown mode, a time constant that is not finite and positive, or, with `exact`, such a step.
- `orient2d` and the exact sums behind it need IEEE double with round to nearest and no extended precision, so not `-ffast-math` or `-fassociative-math`; a nonfinite coordinate gives an unspecified sign. Swapping two points negates the result exactly.
- `lead_angle(target_speed, projectile_speed, angle)` is `asin(sin(angle) * target_speed / projectile_speed)` with the sine clamped to [-1, 1], from this header's `sin` and `asin`, so a recorded game that aims with it is the same on every C library.
- `intercept_time(offset, target_velocity, projectile_speed, equal_speed_tolerance)` is the smallest t > 0 with |offset + target_velocity t| = projectile_speed t, solved as a quadratic in float. It is solved as linear when the quadratic term |target_velocity|² − projectile_speed² lies within the tolerance (squared speed units), and it is empty when the target cannot be met. The aim point is offset + target_velocity t; a cap on how long a lead may be is the caller's policy. Kinetra-Lab's capture tool aims its scripted Dotio player with it.

## Bodies

A `Body` is a value type: `World` stores copies, and the free functions take bodies by reference without keeping them. Its fields, with their defaults:

- `shape` (`circle`) says which geometry field applies: `radius` for a circle (0.5), `half_extents` for a box before rotation (0.5, 0.5), `vertices` for a polygon. The fields of the other shapes are ignored but must still be positive.
- `motion` (`dynamic`), `position`, `velocity`, `acceleration`, `angle` and `angular_velocity`, in the units above; the position is the center of mass.
- `mass` (1), positive; `restitution` (0.4, bounciness) and `friction` (0.3), both in [0, 1].

| Motion | Integration | Contact translation | Collision rotation and restitution |
| --- | --- | --- | --- |
| `fixed` | No; infinite mass | No | No |
| `controlled` | Yes | Yes | No: the caller keeps control of its velocity |
| `dynamic` | Yes | Yes | Yes |

**Validation.** `validate(body)` throws `std::invalid_argument` unless the state is finite, mass and dimensions are at least 0.0001, restitution and friction lie in [0, 1], and a polygon has 3 to 32 strictly convex counterclockwise vertices in local coordinates, centered on its area centroid. Edges shorter than 0.0001 world units, collinear vertices and concave or self-intersecting outlines are rejected. `validate(body)` decides the turn at each vertex in float, which rounding can flip for a vertex within an ulp of an edge's line; `validate(body, Predicates::exact)` decides it by `orient2d`, so it accepts the polygons exactly strictly convex for their float vertices at every scale, and throws for an unknown `Predicates` too.

Every function on bodies validates them and throws `std::invalid_argument`, except `local_extents`, `bounding_radius`, `inner_radius`, `bounds`, `swept_box_overlaps`, `swept_path_overlaps` and `box_body(Aabb)`. Body, camera, grid, navigation and clock entry points validate their contracts; arithmetic helpers follow IEEE propagation.

**ValidBody.** A `ValidBody` is a body that `validate()` accepted, the default body included; its constructor throws as `validate()` does. Besides an assignment of another `ValidBody`, only `move_to()` changes it: it sets position, velocity and acceleration, checks only that they are finite, and on a nonfinite component throws and leaves the body unchanged. Copies stay valid, and a move copies, so the source stays valid too. Steering and the stall detector take it in place of a `Body` without validating it again: a caller that passes the same bodies to several calls validates each once, and one whose bodies only move checks only their motion.

**Shapes.** `regular_polygon(sides, radius)` makes a centered polygon on a circle of `radius`; it throws for a side count outside 3–32, a radius below 0.0001 or degenerate geometry, and leaves the other fields at their defaults. `local_extents` and `bounding_radius` give conservative envelopes for all shapes, and `bounds` the world box at the body's pose. `inner_radius` is the radius of the largest circle around the center inside the shape: a circle's radius, a box's smaller half extent, a polygon's least distance from its origin to an edge's line; it bounds the resting tolerance of `World::step`, and a polygon without vertices gives the largest float. Polygon inertia integrates the uniform-density area about the local origin. Concave and compound bodies are not implemented.

**Bodies built for a place.** `box_body(position, half_extents, motion)` and `circle_body(position, radius, motion)` are the unrotated box and the circle at a position, every other field at its default; a wall is `box_body(p, h, Motion::fixed)`, and both throw what `validate()` throws. `box_body(area)` is the dynamic, unrotated, motionless `Shape::box` at `area.center()` with `area.half_extents()`, unvalidated: an area narrower than 0.0002 gives a body `validate()` rejects, and an inverted area negative half extents.

**Free functions.** `integrate(body, seconds, damping)` runs semi-implicit Euler on one body, angle included; `damping` is a nonnegative linear drag rate per second, a fixed body is left unchanged, and it throws for a negative or nonfinite time or damping. `apply_body_impulse(body, impulse, point)` applies a world impulse at a world point: a dynamic body gains angular momentum too, a fixed body does not move, and nonfinite input throws. `store_state` and `restore_state` write and read every field ([state as text](Engine-simulation#same-seed-same-run)); `restore_state` throws `std::runtime_error` for text `store_state` did not write and does not validate the body.

### Bodies in a World: indices and handles

A `World` keeps its bodies in one sequence, `bodies()`, which `step` visits in order: equal-time contacts and the correction passes follow it. A body has two names. Its **index** is its position in that sequence. Its **handle**, a `BodyHandle` of a slot and a generation, names it until it is removed or the world cleared. A handle is a value, equal to another when both fields are.

| Call | Sequence | Handles |
| --- | --- | --- |
| `add(body)`, `insert(body)` | Validate, then append at the end; `add` returns the index, `insert` the handle | The body gets a free slot, the most recently freed first, with that slot's next generation; or a new slot, generation 1 |
| `remove(handle)` | Swap-remove: the last body moves into the removed body's index; every other body keeps its index | The removed body's handles name no body from then on, also once its slot holds a new body |
| `clear()` | Empties it and resets the step statistics | Every handle names no body; the slots are freed from the last index to the first, so the next body gets the slot of the first |
| `index(handle)`, `handle(index)`, `handles()`, `body(handle)`, `contains(handle)` | Unchanged | Look a body up either way; an unknown handle or index throws `std::out_of_range`, and `contains` asks first |

**Throws and edge cases.**

- `World(cell_size)` takes the broad-phase cell in world units, 4 by default, finite and positive, else `std::invalid_argument`.
- `add` and `insert` throw `std::invalid_argument` for an invalid body, and `insert` `std::length_error` when all 2^32 − 1 slots a handle can name are in use or retired; both leave the world unchanged. `remove` of a handle that names no body throws `std::out_of_range` and changes nothing.
- The default handle, generation 0, names no body in any world. A handle belongs to the world that gave it and to copies of that world; another world reads its fields as its own and may hold a body under them.
- `body(index)` and `body(handle)` return a reference valid until the next `add`, `insert`, `remove` or `clear`; a change through it takes effect at the next `step`. `bodies()` and `handles()` are valid as long; `index(handle)` until the next `remove` or `clear`.

*Why swap-remove:* removal costs the same wherever the body sits, and no index but the last body's changes, so a caller that holds indices of the other bodies keeps them. The price is the order: the moved body now comes where the removed one did, which changes the results of later steps as adding the bodies in that order would. A world after removals steps bit for bit as a new world that adds the same bodies in its `bodies()` order. Without removal an index stays valid until `clear`, as before handles existed.

*Determinism:* the sequence, the handles and so every step follow only from the bodies and the order of the calls; free slots are reused last-freed-first, and a copy of a world copies its slots, so a handle names the same body in both. The slot table never shrinks (eight bytes per slot, as many slots as the world ever held bodies at once). A slot whose generation reaches the largest `std::uint32_t` is retired instead of reused, so no handle ever names two bodies. A removed fixed body leaves the broad phase at the next step: the fixed bodies' index is rebuilt whenever a fixed body changed its index.

### Sleeping bodies

`World::sleep(handle)` freezes a body and `wake(handle)` lets it go on; `asleep(handle)` tells which, and a handle that names no body throws `std::out_of_range` from all three. Neither changes a field of the body, and both are idempotent: a sleeping body stays asleep, an awake one awake. Whether a body sleeps is the caller's rule: the world never puts a body to sleep and never wakes one, not even on contact. An application keeps the bodies outside its active area asleep, for example.

| During `step`, a sleeping body | After `step` |
| --- | --- |
| Takes part as a `Motion::fixed` body: no integration, no gravity or acceleration, no impulse or correction moves or turns it, and its velocity is not read | Every field is as before, bit for bit: motion, position, velocity, acceleration, angle and angular velocity, also when `step` throws |
| Is met by the other bodies as a wall, in its index's place in the order; it is in the fixed bodies' grid and does not count toward the swept-event budget | A woken body goes on from that state, plus what the caller changed in between |

Sleep belongs to the body: swap-remove carries it along, `add` and `insert` give an awake body, `clear` forgets it and a copy keeps it. A caller may change a sleeping body through `body()`; the next step meets it at its new pose. The fixed grid keeps the sleepers as long as the same bodies sleep and none of them moves, so a steady set of sleepers is rebuilt into it once. A world in which nothing sleeps steps exactly as before sleep existed.

*Why a flag in the world, not a `Motion` value or a `Body` field:* the free functions on a `Body` (`collide`, `resolve_contact`, `integrate`) have no use for sleep, and a flag outside the body is not lost when the caller assigns the whole body anew. *Why the state is put back, not just left alone:* a contact adds zero times a fixed body's inverse mass to its position, velocity and angular velocity, which can turn a `-0` into `+0`. Putting the saved fields back keeps the contract to the bit, so a sleeping body steps exactly as an application's own fix and restore did.

## Physics update flow

```mermaid
flowchart TD
    Validate[Validate dt, gravity, settings and every body] --> Freeze[Sleeping bodies become fixed]
    Freeze --> Forces[Substep: gravity and acceleration act on velocity]
    Forces --> Sweep[Swept events: advance all bodies to the earliest contact and resolve it, until the time or the budget runs out]
    Sweep --> Index[Correction pass: index the moving bodies; the fixed index only when a fixed body changed]
    Index --> Query[Each mover queries both grids; candidates in body order]
    Query --> Correct[Narrow phase; impulse, friction and positional correction of each overlapping pair]
    Correct --> Passes{Six passes done?}
    Passes -->|no| Index
    Passes -->|yes| Substeps{Both substeps done?}
    Substeps -->|no| Forces
    Substeps -->|yes| Thaw[Sleeping bodies get their saved state back]
```

*Takeaway:* each of two substeps integrates forces once, sweeps on one timeline, then corrects overlaps in six passes; sleepers are frozen around it all.

[World::step](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/physics.cpp) accepts finite `0 < dt <= 0.1`; use a fixed timestep. It throws `std::invalid_argument` before any change for a step outside that range, nonfinite `gravity`, `contact_settings` that `validate()` rejects, an unknown `rotational_sweep` or an invalid stored body, sleeping or awake. A fixed body whose box `SpatialGrid` rejects (nonfinite or oversized) throws later, at the first correction pass that rebuilds the fixed index, as it would from one grid; sleeping bodies still get their state back. `gravity`, in units per second squared, acts on every body that is not fixed. It does not accumulate forces or clear acceleration for the caller.

Each correction pass indexes the bodies again, since a correction can create a new contact that only a later pass finds; a pass resolves pairs in body order, each seeing the corrections before it (Gauss-Seidel). Fixed bodies never move during a step, so they have a grid of their own, rebuilt only when the caller has changed, added or removed one of them since the last step or a removal moved one to another index. A change that leaves its box the same, such as turning a fixed circle, keeps the index. Only moving bodies query, and the results of both grids merge in body-index order. Sleeping bodies take part as fixed ones ([sleep](#sleeping-bodies)). `candidate_pairs()` counts the narrow-phase checks of the last step, swept and discrete, as a cost diagnostic, not distinct pairs.

## Integration scheme

Kinetra has one integration scheme, semi-implicit (symplectic) Euler, in two halves that a caller runs in this order:

1. **Velocity:** `integrate_velocity(velocity, acceleration, dt, speed_limit)` returns `velocity + acceleration × dt`, capped at `speed_limit` by `limited()`. The default limit caps nothing.
2. **Position:** `advance(position, velocity × dt, carry)` moves by the new velocity and keeps what the float sum drops for the next move.

`integrate()` and `World::step` run both halves for their bodies; a caller that moves its own agents runs them itself. Units are the caller's: velocity per time unit, acceleration per squared time unit, `dt` in the time unit. A caller whose time unit is its update, as i4sim's per-step units are, passes `dt = 1`, and the velocity is then `limited(velocity + acceleration, speed_limit)` bit for bit. `integrate_velocity` throws for a negative or nonfinite `dt` or a negative or NaN `speed_limit`; a nonfinite velocity or acceleration propagates.

A caller with several agents takes every agent's acceleration from one snapshot before any agent takes its velocity or moves; then the result depends on no agent order. The scheme does not enforce that order: the caller does.

**World's substeps.** `World::step` splits each step into `world_step_substeps`, two, each adding `acceleration × dt / 2` to the velocity and then moving by the new velocity over `dt / 2`. `world_step_position(position, velocity, acceleration, seconds)` is where that puts a body that meets nothing, sleeps not and keeps its acceleration, gravity included, bit for bit: `velocity × seconds + acceleration × seconds² × (n + 1) / (2 n)` up to rounding, ¾ of the velocity change for two substeps. It throws for a negative or nonfinite `seconds`; guaranteed avoidance computes with it under `StepDisplacement::world_step` ([guaranteed avoidance](Engine-navigation#guaranteed-avoidance)).

The scheme is first order: halving the step about halves the difference to the continuous trajectory. *Why not a higher order:* steering returns a clamped acceleration (speed and force limits, contact events), which caps any scheme at first order at the clamp, and a second evaluation per step doubles the cost of steering, most of a tick ([D3 of the numerical foundation](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-numerical-foundation#d3-the-integration-scheme)).

**Time constants at the step.** A mechanism that closes a gap with a time constant τ, steering toward the velocity it wants or an overlapping pair coming apart, asks for a rate: the gap over a time, held for one update `dt`. `relaxation_time(τ, dt, relaxation)` gives that time:

| `Relaxation` | Time | Share of the gap closed in one update | At `dt = τ` |
| --- | --- | --- | --- |
| `linear`, the default | τ, bit for bit, whatever `dt` | `dt / τ`: explicit Euler of the continuous model, with an error of order `dt / τ` | All of it |
| `exact` | `dt / (1 − e^(−dt/τ))`, between τ and τ + `dt` | `1 − e^(−dt/τ)`: what the continuous model closes in `dt`, at every step | 63 %, as the model |

For `dt` much shorter than τ the two agree to first order in `dt / τ`; a speed or acceleration cap after it still cuts the rate. `exact` computes in double with `std::expm1`, which keeps its precision for a step far shorter than τ, and rounds to float once, as `kinetra::exp` does, so it gives the same bits on every C library. `Steering` (`relaxation`, over `step`) and `AvoidanceSettings` (`relaxation`, over the `dt` of the call) carry the mode ([navigation](Engine-navigation#reciprocal-local-avoidance)); `linear` keeps every earlier result bit for bit.

*Why exact:* a time constant as short as the step, such as i4sim's 0.005 s response at 200 steps per second, closes the whole gap in one step under `linear`, so the motion at the default step departs from what finer steps converge to; `exact` follows the model at every step without a finer step ([D4](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-numerical-foundation#d4-time-constants-at-the-step)).

## Collision and queries

**Contacts.** `collide(a, b, settings)` detects circle, oriented box and convex polygon contact, touching included, and returns `std::nullopt` for shapes apart. Its `Contact` holds the unit normal from the first body toward the second, a representative contact point and the penetration along the normal, zero for touching shapes. Boxes and polygons use SAT for the axis of least overlap and clip the incident edge to the reference face's side planes, which gives one representative point without arbitrary corner torque; the clipped point is interpolated in double, so a centered face impact gets no spurious torque. There is no stacking manifold. A circle inside a box leaves by the nearest face.

`resolve_contact(a, b, contact, settings)` applies the impulses and correction `World::step` applies with the same settings, and throws for invalid bodies or settings, a normal that is not unit, or a penetration that is negative or not finite. `collide`, `resolve_contact`, `apply_body_impulse` and `integrate` are independently callable, so a consumer can use them without storing bodies in a `World`. A pair bounces only when it closes at `bounce_speed` or faster and neither body is `controlled`, which keeps resting contacts from jittering.

**Contact settings.** `ContactSettings` holds the tolerances and thresholds of contacts in world units; the defaults suit bodies of about a unit. `World::contact_settings`, `collide`, `resolve_contact`, `sweep_circle`, `sweep_translation` and `collide_grid` take the ones they use, and `validate(settings)` throws unless every length and speed is finite and nonnegative and the `ToleranceMode` known. A scene scaled by a power of two scales them with it and gets every result scaled bit for bit ([power-of-two scaling](Engine-simulation#power-of-two-scaling)).

| Field | Default | Kind | Meaning; with `ToleranceMode::relative` |
| --- | --- | --- | --- |
| `penetration_slop` | 0.001 | Model | The depth a correction leaves: corrections push a pair apart only by the depth beyond it |
| `bounce_speed` | 0.5 per s | Model | The closing speed below which a pair does not bounce |
| `coincident_distance` | 0.000001 | Guard | Two centers this close take a fixed normal; relative: 8 float epsilons of the pair's magnitude |
| `clip_depth` | 0.00001 | Guard | Clipped points this deep count as touching and are averaged; relative: 64 epsilons of that magnitude |
| `sweep_length_floor` | 1 | Guard | Floor of `sweep_translation`'s rebuild tolerance, 32 epsilons of the largest of it, both bounding radii and the coordinates at impact; relative: 0 |
| `closing_speed_floor` | 1 per s | Guard | Floor of `World::step`'s closing tolerance (below); relative: 0 |

A pair's magnitude is the largest coordinate of both centers and the larger bounding radius. The guards are rounding guards ([rounding guards](Engine-simulation#rounding-guards)): with `tolerances` set to `ToleranceMode::relative` they follow the pair's coordinates and extents and need no scaling. *Why 8 and 64:* each is the largest power of two whose relative guard for a pair of about a unit stays within the absolute default (8.4 and 84 epsilons there), so such a pair decides as before.

**Sweeps.**

- `segment_circle(start, end, center, radius)` returns the earliest fraction in [0, 1] at which the segment touches the circle, zero when `start` is inside or on it, and `std::nullopt` on a miss; it throws for nonfinite input or a negative radius. Double intermediates keep grazing hits and tiny relative motions. *Why no speed threshold:* a threshold can discard a real hit when target and projectile move together.
- `sweep_circle(circle, end, obstacle)` returns the earliest hit fraction and contact against the obstacle's current pose, ignoring its velocity and acceleration, with `collide`'s settings at the start. It includes initial overlap or touch at fraction zero and takes circles, boxes and convex polygons as obstacles. Normals point from the moving circle toward the obstacle. Offset faces and rounded corners avoid the false positives of an expanded box. A mover that is not a circle throws.
- `sweep_translation(body, end, obstacle)` takes every circle, box and convex polygon pair with fixed orientations; velocities and angular velocities are not read, and initial contact is included. Circle pairs reuse rounded-feature sweeps; convex pairs intersect the entry and exit times of every separating axis (swept SAT). Contact reconstruction uses a tolerance scaled to the geometry and coordinates, floored by `sweep_length_floor`, and throws `std::runtime_error` when a swept contact cannot be reconstructed numerically, `std::invalid_argument` for invalid bodies or, with `ContactSettings` passed, invalid settings.
- `sweep_translation(a, end_a, b, end_b)` sweeps both bodies with fixed orientations, using the relative travel and mapping the contact point back into world coordinates at the common hit fraction. Motion modes do not override these endpoints.
- `swept_box_bounds(from, to, extent)` is the box an axis-aligned box covers on the way. `swept_box_overlaps(from, to, extent, other)` tests strict interior overlap of axis-aligned footprints, reading only the other's center and half extents: touching is clear, equal endpoints test static overlap, and it validates nothing, so the caller supplies finite positions and positive half extents.
- `swept_path_overlaps(from, path, extent, other)` is `swept_box_overlaps` over each leg of the polyline from `from` through `path`, true at the first leg that overlaps and false for an empty path. Each leg is tested on its own, so the bounds of the whole path may cover the other box while no leg does.

**Sweeps inside a step.** `World::step` sweeps every supported fixed/moving or moving/moving pair on one shared timeline. It advances all bodies to the earliest approaching contact, resolves both velocities, and indexes the swept bounds again after each event. Acceleration and gravity act once per substep; angular motion follows the piecewise updated angular velocity. Sweep selection uses the same contact-point velocities, angular motion included, as impulse resolution, evaluated at the predicted impact poses. *Why the same velocities:* a spinning circle can show a tiny linear approach while its contact point separates, and a sweep that saw it would repeat a zero-time event that the impulse leaves unchanged, starving the frame.

A swept event counts only where the pair closes faster than `8 × float epsilon × max(closing_speed_floor, contact-point speeds)`; separating and slower contacts go to the correction passes. Contacts already touching or overlapping whose predicted normal travel stays within the resting tolerance go there too, instead of thousands of zero-time events. That tolerance is at most `penetration_slop` and at most 1 % of either shape's `inner_radius`, so it cannot swallow a thin shape; new impacts still use continuous detection. Equal-time contacts take stable body-index pair order, not a simultaneous solve.

With `World::rotational_sweep` set to `RotationalSweep::on` (default `off`, the behavior from before, bit for bit), a pair with a turning box or polygon is swept by `time_of_impact` with a quarter of `penetration_slop` as its touching distance, at least the rounding of the pair's coordinates. A turning body's swept bounds then cover the circle of its bounding radius along its travel. The contact it reports carries no depth: a pair that overlaps from the start is left to the correction passes. A pair that starts within that distance and parts at its contact point is swept again for the next time it comes within half the distance it has ([why](#distance-penetration-and-time-of-impact)). Pairs without a turning box or polygon keep their translation sweep bit for bit.

Each substep has a shared event budget of `8 × max(1, moving body count)`. Exhausting it discards the remaining translation and rotation of **all** bodies while keeping their velocities, favoring containment over accurate travel in extreme repeated bounces. `World::sweep_budget_exhausted()` reports whether either substep used this fallback, and resets at the next `step` or `clear`. Existing overlaps still get the correction passes; the sweep is not a general overlap-recovery guarantee.

Navigation sweeps a circular envelope against circles and oriented boxes; polygon obstacles use conservative oriented local bounding boxes. Steering uses conservative expanded bounds for local prediction. Callers select which bodies enter their queries; no general collision-layer or mask API is implemented.

## Box moves

Axis-aligned boxes that a caller moves itself, outside `World`, as i4sim's movers are, keep a gap with these. `clear_box_move` keeps the part of a box's move that stays a gap from one obstacle, cutting only the axis it enters last, so a box slides along instead of stopping. A cut can turn the move toward an obstacle tested before, so a caller loops until nothing changes. *Why gap and flush are arguments:* they depend on the unit; i4sim keeps 0.05 mm to a neighbor and 0.001 mm to a wall, above the rounding of a position on its largest floor.

**`clear_box_move(offset, move, extent, gap, flush, flush_exit)`** takes `offset`, the box's center minus the obstacle's, and `extent`, both half extents summed, so the boxes touch where `|offset.x| = extent.x` with `|offset.y| <= extent.y`, or with the axes swapped; the result is the same wherever the pair stands. On each axis the box may come no closer than `extent + gap`. Where it already is closer, but no deeper than `flush` inside touching, it may come no closer than it is: rounding that left a box flush, or a hair inside, does not stop it sliding along. `flush` is a tolerance near the rounding of a position in the caller's world, and `gap` is zero or more.

- A move that never enters that region, touching its edge at most, or only leaves it, comes back unchanged.
- A move that enters it keeps the component of the axis it enters first and is cut on the axis it enters last, at the point of entry; on a tie, as at a corner met exactly, `y` is cut.
- A box inside the region on both axes, more than `flush` deep on each, as after a contact, keeps its move but for the approaching component of the axis it overlaps least, which becomes zero; on a tie that axis is `x`.
- Each component of the result is the move's own or a share of it in [0, 1], so the result never turns the box.

`flush_exit` (`FlushExit`) says when a box leaves an axis on which it starts flush, up to `flush` inside touching. With `moving_away`, the default and the behavior from before the setting, it leaves as soon as it moves away on it, however little, so a box a hair inside on one axis that moves away by less than its depth is not cut on the other and can end overlapping on both. With `at_touch` it leaves only once it is out to touching there, so until then the other axis is cut where it enters. A tie at the edge of both regions then cuts the axis that is not flush, and a box flush on both that approaches on both comes no closer on either. From a start neither inside the region on both axes nor overlapping deeper than `flush` on one, the box then never overlaps the obstacle on both axes deeper than `flush` on one.

**`box_pair_time_of_impact(offset, move_a, move_b, extent, gap, flush, flush_exit)`** returns the moves of two axis-aligned boxes that both move over the same step, as a `BoxPairMoves` (`a`, `b`), cut at their time of impact. It is `clear_box_move` on the relative move `move_a - move_b`, with the cut shared: where that cuts the relative component on one axis to a share `t`, both boxes' components on that axis become `t` times their own, and both keep the other component. A pair inside the region on both axes loses both components on the axis it overlaps least, where it approaches.

- **No overlap:** from a start outside the region on one axis at least, the pair does not enter it during the step, touching its edge at most, up to the rounding of the offset.
- **Sliding:** at most one axis is cut, but for a pair flush on both axes under `at_touch`, which stops on both. Boxes moving along each other's face, or only apart, keep their moves bit for bit.
- **A fixed point:** the result passed back in comes back bit for bit, so a caller that cuts many pairs in rounds stops when no pair changes. For that, `t` is lowered while the rounded components would still enter the region, by a unit in the last place and then by doubling steps, down to 0 at most, which is always clear; a share of zero is `+0`.
- **Order-free and scaled:** swapping the boxes, with `-offset` and the moves swapped, swaps the result bit for bit, and scaling every length by a power of two scales it bit for bit.
- With `move_b` zero, `a` is `clear_box_move`'s result unless rounding lowered `t`. Each box keeps its own component or the same share of it for both, so a caller that combines several pairs per box takes the smaller share per axis.

*Why only that component:* the pair stops at the gap at the time of impact on the axis of contact and slides along the other, as `clear_box_move` lets one box slide. A cut of the whole move to `t`, as the prototype of step 2 of Kinetra-Lab's numerical foundation made, stopped movers sliding along a face; i4sim's Improved movers then blocked each other (40,142 mover-seconds of SAFETY STOP against 1,189) and one run overlapped ([Kinetra-Lab#397](https://github.com/SMB-M87/Kinetra-Lab/pull/397)). *Why doubling steps:* where the two components nearly cancel, their rounding is many units of their difference; doubling reaches a clear share in a few steps (at most 4 in 1.8 million random cuts) and 0 in about 25.

**Throws and edge cases.**

- Both throw `std::invalid_argument` for a nonfinite argument, a negative component of `extent`, a negative `gap` or `flush`, and an unknown `FlushExit`.
- The overloads on two centers, `clear_box_move(center, obstacle, move, extent, gap)` and `box_pair_time_of_impact(center_a, center_b, move_a, move_b, extent, gap)`, take no `flush`: they derive it as 2 float epsilons of the largest coordinate of both centers and component of `extent`, a [rounding guard](Engine-simulation#rounding-guards). The offset between two rounded positions is off by at most an epsilon of the larger, and the summed extent by half an epsilon of itself. So they scale with a scene by a power of two bit for bit without a caller's tolerance, and throw what the others throw.

## Distance, penetration and time of impact

[geometry.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/geometry.h) answers three questions about convex shapes from their support functions alone, so one routine serves circles, boxes at any angle, polygons, their Minkowski sums and rounded forms ([the geometry core](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#the-geometry-core-gjk-epa-and-time-of-impact)).

**Shapes.** A `ConvexShape` is the convex hull of its core points grown by `radius`: a circle is its center grown by its radius, a box or polygon its corners with radius zero, a capsule two points grown by a radius. Its support in a direction is the core's support plus `radius` along it. It is a value type of fixed size, at most 128 core points (`capacity`, room for the sum of two 32-gons twice over), so a query builds shapes without allocating. The queries need only a nonempty, finite core and work on its hull, whatever the order.

- `validate(shape)` throws unless it has 1 to 128 finite core points and a finite, nonnegative radius.
- `convex_hull(points, radius)` gives the core counterclockwise from the lowest, then leftmost, point, without collinear points, decided by `orient2d`, so the hull is exact for the float points: one point when all are equal, the two ends when all are collinear. It throws for no points, a nonfinite point or radius, a negative radius and a hull over the capacity.
- `convex_shape(body)` places the body's corners as `collide` does, so the queries see the same float corners as SAT; it validates the body. `rounded(shape, r)` adds to the radius; `minkowski_sum(a, b)` is the hull of every sum of core points, with both radii, and throws over the capacity. The sum of a shape and another's reflection through the origin holds the origin exactly when they overlap.
- `support(shape, direction)` is the first core point of largest projection plus the radius along the direction; a zero or nonfinite direction throws.

**`GeometrySettings`.** `predicates` chooses how GJK decides its signs: which side of a simplex edge the origin lies on, and whether it lies inside the simplex triangle, which decides overlap. `Predicates::filtered`, the default, takes them from double arithmetic; `Predicates::exact` takes the sign exact arithmetic gives for the float core points, through `orient2d`'s exact sums behind a static filter, and EPA's test of which edges a support sees takes the same signs. Which feature is nearest and every measured quantity stay double. `touching_distance`, 0.0001 by default, is where `time_of_impact` counts two shapes as touching, a model threshold that scales with a scene and never falls below 64 float epsilons of the pair's magnitude. `validate` throws for an unknown `Predicates` or a touching distance that is not finite and positive.

**The three queries.** Each validates its shapes and settings and throws `std::invalid_argument`; the `Body` overloads run on `convex_shape` of each body.

- **`distance`** runs GJK on the cores in double, after Box2D's `b2Distance`: a simplex of up to three vertices of the Minkowski difference, reduced to the feature nearest the origin, grown by the support toward it until a support repeats. The radii are subtracted after. It is exact for polygons up to rounding: the distance of two separated polygons is the least distance from a vertex of one to an edge of the other. Ties go to the first core point. Whether the cores meet, the origin inside the simplex, is a sign decision ([exact predicates](Engine-simulation#exact-predicates)).
- `ShapeDistance` holds the `distance`, zero when the shapes touch or overlap; `point_a` and `point_b`, each core's nearest point moved by its radius along `normal`, lying past each other where only the rounded forms overlap; the unit `normal` from the first core toward the second; and `overlap`, GJK's sign decision for the cores and, for rounded shapes, also a core distance within the sum of the radii. Where the cores meet, the normal and both points are zero, as no direction separates them, and `penetration` gives the deepest points.
- **`penetration`** returns `std::nullopt` for shapes apart. It seeds EPA with GJK's simplex, grown to a triangle around the origin, and expands the polytope toward the difference's nearest edge until the support adds nothing beyond 64 double epsilons of the difference's magnitude. Where only the rounded forms overlap, the depth is the radii less the core distance, along the cores' separating direction.
- `Penetration` holds `depth`, the shortest translation of the second shape along `normal` that separates them, zero for touching; the unit `normal` from the first toward the second, as `Contact::normal`; and the deepest points, with `point_a - point_b` equal to `normal * depth` up to rounding. Cores that meet in a point or a segment only have no direction: the normal is then {1, 0}, as `collide` takes for coincident circles, or the segment's perpendicular.
- **`time_of_impact(a, b, seconds, settings)`** advances conservatively (Mirtich): at each time GJK's distance `d` and normal `n`, and a bound `mu = dot(v_a − v_b, n) + |w_a| R_a + |w_b| R_b` on the closing speed, with `R` the bounding radius of a box or polygon and zero for a circle, give a time `(d − touching / 2) / mu` over which the pair cannot close below half the touching distance. Where that would pass `seconds`, it advances by `(d − touching) / mu` instead.

*Why EPA removes every edge the support sees, not only the nearest:* a support beyond the nearest edge can lie beyond its neighbors too, and inserting it into the nearest edge alone left a concave polytope whose nearest edge was wrong, on one pair of boxes and polygons in seven. For boxes and polygons EPA's depth is SAT's least overlap over the edge normals, so it equals `collide`'s within rounding; SAT and its clipping stay for the manifolds ([D3](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#d3-gjk-and-epa-beside-sat)). *Why double:* the core points are floats, so a difference of two is exact in double unless their exponents lie far apart, and the products keep 53 bits where float keeps 24; a measured distance or depth is rounded to float once. *Why time of impact is safe:* every point of a turning body moves no faster than the bound, so no contact is reported late and nothing passes through between the times visited.

**Time of impact: throws and edge cases.**

- `TimeOfImpact` holds `time` in [0, `seconds`], with the bodies at `position + velocity × time` and `angle + angular_velocity × time`; the unit `normal` from the first toward the second; the contact `point`, midway between the closest points; and the `distance` then, at most the touching distance except after the limit below, zero for bodies overlapping at the start.
- It returns `std::nullopt` exactly when the pair does not come within the touching distance within `seconds`, or when `mu` is zero or less, so they cannot approach. A pair that starts within the touching distance, or overlapping, gives time zero, with `penetration`'s normal where it overlaps.
- A `Motion::fixed` body stands still whatever its velocities, and accelerations are ignored: the motion is the one `World::step` takes between events.
- After 128 advances it stops and reports the time reached, at which the pair is still apart by more than the touching distance: conservative, never late. A loose bound, a thin body turning fast past a corner, converges slowly, and a frame must end.
- Scaling every length and speed of both bodies and the touching distance by a power of two scales the result's lengths and leaves its time, bit for bit. A `seconds` that is not finite and positive throws.

`World::step` uses it behind `RotationalSweep::on` ([sweeps inside a step](#collision-and-queries)). *Why a pair is swept again from where it touches:* a pair that touches after its own event and parts at the contact point was passed over for the rest of the substep, and a thin box turning fast then swung its other end through the wall. It now looks for the next time the pair comes within half the distance it has; the gap halves with each such contact until the rounding guard stops it and the correction passes take the pair. A scene without a turning box or polygon steps bit for bit alike in both modes.

## Broad phase

[SpatialGrid](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/spatial_grid.h) is a rebuildable index of boxes: `rebuild(bounds)` stores a copy, and index `i` in later queries is `bounds[i]`. `query(area)` returns the indices of the stored boxes that overlap `area`, touching included, sorted and unique. Negative coordinates and boxes over several cells are supported; there is no incremental update, so rebuild it whenever the boxes change. Choose the cell size, in the caller's units, near the typical box size. `World` keeps two: one of its moving bodies, rebuilt every pass, and one of its fixed bodies ([update flow](#physics-update-flow)).

**Throws and edge cases.**

- The constructor throws `std::invalid_argument` unless the cell size is finite and positive (4 by default).
- A box or query area may span at most 100,000 cells, with cell coordinates within ±10^9, which bounds the cost of one bad box. `rebuild` throws for a nonfinite, inverted or oversized box and keeps the previous index; if an allocation fails, the index is left empty.
- `query` throws for a nonfinite, inverted or oversized area. `query(area, result)` clears `result` first, reusing its storage, and leaves it unchanged when it throws.
- `bounds()` is the boxes of the last successful rebuild, by index, empty before the first; the view is valid until the next rebuild.

A grid of a few boxes keeps no cells and tests each box in index order; a compact one stores its cells in a dense array, at most 2^22 cells and four empty cells per entry, and a sparse one in a hash map that keeps the cells of the last two rebuilds. *Why:* the cells of a few boxes cost more than testing them, and a dense array beats a hash only while its memory stays proportional to the boxes.

### Broad phase outside World

For an application that moves its bodies itself, as i4sim does, [broad_phase.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/broad_phase.h) finds what can touch. Each class keeps what it found in the last tick, since bodies move little from one tick to the next. *Why each returns the plain result exactly:* then it can replace the plain computation anywhere without a second look; i4sim's recorded runs pin every bit ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#i4sim)). None tests a contact: touching bounds are candidates for the caller's narrow phase. None holds a reference to what it is asked about, and none is thread-safe: use one object per thread, or lock.

- **`BoundsCache::of(id, body)`** returns `bounds(body)`, with the same bits for a body `validate()` accepts, unvalidated. It remembers a rotated box, whose bounds cost a sine and a cosine, until its position, half extents or angle change; an unrotated box or another shape is computed anew, as cheaply as a lookup. `id` must name the same body in the next call. Storage grows to the largest `id` asked with a rotated box, so number bodies from zero without gaps, and keep one cache per place that reads them. `clear()` only drops storage a smaller set no longer uses.
- **`OverlapSweep::pairs(boxes)`** returns every pair `first < second` whose boxes overlap as `Aabb::overlaps` says, ascending: exactly what a test of every pair finds, whatever the boxes hold, a NaN (which overlaps nothing), an infinite edge or an inverted box included. It sweeps the boxes sorted by left edge, keeping the order between calls and repairing it by insertion sort, about one comparison per box when they moved little. Past 8 moves per box it sorts from scratch in O(n log n). Nothing throws but a failed allocation, and the view is valid until the next call. Boxes stacked above each other are all tested against each other, since the sweep runs along X.
- **`WideQuery::candidates(index, area, slack)`** asks `index` once for `area` grown by `slack` world units on every side and serves later areas from those ids, ascending and unique, while they lie inside the wider area (`covers`, edges included). The result is a superset for a caller that tests each candidate itself. **`query(index, area, slack, result)`** writes what `index.query(area, result)` writes, picked from the candidates by a test against `index.bounds()`; when it throws, `result` is unchanged. `ids()` holds the kept ids and means something only while a wider area is kept. Keep one per body and per index, and call `clear()` after the index is rebuilt.
- **`SweptNeighbors::pairs(agents, dt, settings)`** gives guaranteed avoidance its neighbors: the pairs of an avoidance snapshot whose `guarantee_bounds` overlap, by an `OverlapSweep` over those bounds, ascending ([guaranteed avoidance](Engine-navigation#guaranteed-avoidance)). A pair whose bounds do not meet cannot come within the clearance in the update; more neighbors are harmless. `bounds()` holds the last call's bounds; it throws as `guarantee_bounds` does.

**WideQuery: throws and edge cases.**

- It throws `std::invalid_argument`, keeping what it held, for a negative or nonfinite slack and for an area the index rejects: nonfinite, inverted or oversized. An inverted area inside the kept one is rejected too, though `covers` accepts it; an area with a NaN is never covered.
- When the index rejects the grown area for its size only, nothing is kept and the result is what `index.query(area, exact)` writes. The returned reference is to the kept ids or to `exact`, valid until either changes. A failed allocation keeps nothing.
- A larger slack asks the index less often and returns more candidates; choose it near the distance a body covers in the ticks one answer should last, with the index's cell size suited to an area that size.

Fixed obstacles kept in a `SpatialGrid` instead of in the snapshot are found by querying the grid with an area that holds the agent's `guarantee_bounds` grown by the obstacles' half of the clearance (and of the update's dip with `StepDisplacement::world_step`) and their rounding guard.

### Occupancy grids

A [CollisionGrid](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/collision_grid.h) is a borrowed, row-major view of occupancy: nonzero cells are solid, `cells` must stay alive while a query runs, and nothing is copied. Cell (row, column) covers `origin + (column, row) × cell_size` to one cell further, in world units; rows count along +Y from `origin.y`, columns along +X. An `OccupancyRaster` owns a raster with its planner ([navigation](Engine-navigation#occupancy-raster)).

- `segment_grid(start, end, grid)` returns the first blocked fraction in [0, 1], handling stationary and corner-crossing segments: zero when `start` is in a solid cell or outside the grid, `std::nullopt` when the whole segment is free. Travel outside the grid blocks.
- `collide_grid(body, grid, settings)` pushes a body out of every overlapping solid cell in eight passes, with `resolve_contact` against frictionless fixed boxes; cells outside the grid are not solid here.
- `grid_cell(position, cell_size, origin)` floors `(position − origin) / cell_size` per axis in float, also outside any grid, so a position on an edge belongs to the cell after it and a negative offset to a negative index. `grid_cell_center` adds half a cell, so `grid_cell(grid_cell_center(cell))` is `cell`. `contains(grid, cell)` checks a cell against the grid's dimensions only.

**Throws.** Every grid query throws `std::invalid_argument` unless rows and columns are positive, `cells` holds exactly rows × columns values, and the cell size and origin are finite with a positive cell size; `segment_grid` also for nonfinite endpoints, `collide_grid` for an invalid body or settings. `grid_cell` and `grid_cell_center` throw for a nonfinite origin or a cell size that is not finite and positive; `grid_cell` also for a nonfinite position or a cell beyond the range of `int`.

## Limits and verification

The solver uses a representative contact point. Continuous detection covers circle and nonrotating box or polygon pairs, moving/moving contacts included; with `RotationalSweep::on` it covers rotating boxes and polygons too, by `time_of_impact` ([how it works](#distance-penetration-and-time-of-impact)). By default (`off`) pairs with a rotating box or polygon stay discrete and can tunnel; once an impact gives a dynamic box or polygon angular velocity, its later pairs are discrete too, as the translation sweep is not rotational CCD. There are no joints, robust stacking manifolds or cross-machine bitwise determinism. Segment queries are not a complete scene raycasting API.

`kinetra::sin`, `cos`, `exp`, `atan2` and `asin` close the gap that moved trajectories between C libraries: they return the correctly rounded float, except in rare double-rounding cases near a midpoint between two floats. The float functions themselves differ in the last bit: `atan2f` and `asinf` between glibc 2.39 and 2.41 ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-22-linux-beyond-arch#problem)), and `sinf`, `cosf` and `expf` between glibc and Windows' C runtime ([Kinetra-Lab's design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-golden-tests-on-windows#problem)).

This needs IEEE-conforming float semantics: under `-ffast-math` or `-funsafe-math-optimizations` the compiler may narrow them back to the C library's float functions, and GCC does so for `sin`, `cos` and `asin`, and under `-ffast-math` for `exp`. Simulation code uses them instead of the `std::` functions on floats. It takes a length from `std::sqrt` of the sum of squares, which every platform rounds correctly, never from `std::hypot`, which differs between those two libraries as well. `pow` still comes from the C library; only the camera's zoom in `view/camera.h` calls it.

[Simulation tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/simulation_tests.cpp) cover shape boundaries, containment, momentum, rotation, material response, mixed modes, invalid inputs, grid queries and a 400-body workload. [Navigation tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/navigation_tests.cpp) also exercise zero vectors, degenerate segments, finite-value checks and exact endpoints. [Convergence tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/convergence_tests.cpp) hold the integration scheme to its contracts and measure an observed order of about 1 for `steer`, `avoid_collisions` and `reciprocal_steer` with the exact relaxation, `priority_steer` and `World::step`. Which suites to run for a change is in the [impact table](Tools-verify-impact); every suite is listed in [suites per module](Tools-tests#suites-per-module).
