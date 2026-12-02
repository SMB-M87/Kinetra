# Math and physics

Headless mechanisms use world units, seconds and radians. Positive rotation is counterclockwise; world Y points up.

## Table of contents

- [Public contracts](#public-contracts)
- [Physics update flow](#physics-update-flow)
- [Collision and queries](#collision-and-queries)
- [Limits and verification](#limits-and-verification)

[Project overview](../../README.md) · [Documentation index](../README.md)

## Public contracts

| API | Contract |
| --- | --- |
| [math.h](../../include/kinetra/simulation/math.h) | Vec2 arithmetic and exact equality, dot/cross, normalization, rotation by an angle or by a kept `Rotation` (one sine and cosine for several vectors), signed angle, `sin`, `cos`, `exp`, `atan2` and `asin` that round the same on every C library, the lead angle with which a projectile meets a moving target (`lead_angle`) and the time at which it does (`intercept_time`), `advance`, which moves a position and keeps what the float sum drops for the next move, an angle wrapped to [-pi, pi] by whole turns (`wrapped_angle`), the unit vector of an angle (`unit_vector`), the Y mirror between a Y-down space and the world (`flip_y`), interpolation, distances, the length of a polyline or a closed loop (`polyline_length`, `loop_length`), bounds with their center, half extents and a margin (`Aabb::center`, `half_extents`, `expanded`) and shape values |
| [physics.h](../../include/kinetra/simulation/physics.h) | Body state, contacts, integration, impulses and World with its stable `BodyHandle`s and swap-remove ([indices and handles](#bodies-in-a-world-indices-and-handles)) and its sleeping bodies ([sleep](#sleeping-bodies)); a shape's envelope (`local_extents`, `bounding_radius`) and its largest centered inner circle (`inner_radius`); the moves of axis-aligned boxes outside `World` (`clear_box_move`, `swept_path_overlaps`, `box_body`) |
| [spatial_grid.h](../../include/kinetra/simulation/spatial_grid.h) | Rebuildable AABB index; sorted unique overlapping input indices; `bounds()`, the boxes of the last rebuild by index |
| [broad_phase.h](../../include/kinetra/simulation/broad_phase.h) | The broad phase of a caller that moves its bodies itself: `BoundsCache`, `OverlapSweep` and `WideQuery`, each equal to the plain computation it stands in for |
| [collision_grid.h](../../include/kinetra/simulation/collision_grid.h) | Row-major occupancy collision and first blocked segment fraction; `grid_cell`, `grid_cell_center` and `contains` for the cell of a position and back |
| [camera.h](../../include/kinetra/view/camera.h) | Logical screen pixels Y-down ↔ world Y-up; validates finite positive viewport/zoom |

`normalized({0,0})` returns zero; degenerate segment distance reduces to point distance. Arithmetic helpers generally follow IEEE floating-point propagation; `finite` lets boundaries reject invalid vectors. Body, camera, grid, navigation and clock entry points validate their contracts. A `ValidBody` is a body that `validate()` accepted, the default body included; besides an assignment of another `ValidBody`, only `move_to()` changes it, setting its position, velocity and acceleration and checking only that they are finite. Steering and the stall detector take it in place of a `Body` without validating it again, so a caller that passes the same bodies to several calls validates each once, and one whose bodies only move checks only their motion. AABB touching counts as overlap.

| Motion enum | Integration | Contact translation | Collision rotation / restitution |
| --- | --- | --- | --- |
| fixed | No | No | No |
| controlled | Yes | Yes | No |
| dynamic | Yes | Yes | Yes |

Body dimensions and mass must be finite and positive. `Shape::polygon` uses 3–32 strictly convex counterclockwise `Body::vertices` in local coordinates, centered at the area centroid. Edges shorter than 0.0001 world units, collinear vertices and concave/self-intersecting outlines are rejected. `radius` applies to circles and `half_extents` to boxes. `regular_polygon(sides, radius)` creates centered geometry. `local_extents` and `bounding_radius` provide conservative envelopes for all shapes; `inner_radius` is the radius of the largest circle around the center inside the shape, which bounds the resting tolerance of `World::step`. Polygon inertia integrates the uniform-density area about the local origin; contacts use SAT and a clipped representative point. Concave/compound bodies are not implemented. Acceleration persists until the caller changes it.

### Bodies in a World: indices and handles

A `World` keeps its bodies in one sequence, `bodies()`, which `step` visits in order: equal-time contacts and the correction passes follow it. A body has two names. Its **index** is its position in that sequence. Its **handle**, a `BodyHandle` of a slot and a generation, names it until it is removed or the world cleared.

| Call | Sequence | Handles |
| --- | --- | --- |
| `add(body)`, `insert(body)` | Appends at the end; `add` returns the index, `insert` the handle | The body gets a free slot, the most recently freed first, with that slot's next generation; or a new slot, generation 1 |
| `remove(handle)` | Swap-remove: the last body moves into the removed body's index; every other body keeps its index | The removed body's handles name no body from then on, also once its slot holds a new body |
| `clear()` | Empties it | Every handle names no body; the slots are freed from the last index to the first, so the next body gets the slot of the first |
| `index(handle)`, `handle(index)`, `handles()`, `body(handle)`, `contains(handle)` | Unchanged | Look a body up either way; an unknown handle or index throws `std::out_of_range`, and `contains` asks first |

*Why swap-remove:* removal costs the same wherever the body sits, and no index but the last body's changes, so a caller that holds indices of the other bodies keeps them. The price is the order: the moved body now comes where the removed one did, which changes the results of later steps as adding the bodies in that order would. A world after removals steps bit for bit as a new world that adds the same bodies in its `bodies()` order. Without removal an index stays valid until `clear`, as before handles existed.

*Determinism:* the sequence, the handles and so every step follow only from the bodies and the order of the calls; free slots are reused last-freed-first, and a copy of a world copies its slots, so a handle names the same body in both. The slot table never shrinks (eight bytes per slot, as many slots as the world ever held bodies at once), and a slot whose generation reaches the largest `std::uint32_t` is retired instead of reused, so no handle ever names two bodies. A removed fixed body leaves the broad phase at the next step: the fixed bodies' index is rebuilt whenever a fixed body changed its index.

### Sleeping bodies

`World::sleep(handle)` freezes a body and `wake(handle)` lets it go on; `asleep(handle)` tells which, and a handle that names no body throws `std::out_of_range` from all three. Whether a body sleeps is the caller's rule: the world never puts a body to sleep and never wakes one, not even on contact. An application keeps the bodies outside its active area asleep, for example.

| During `step`, a sleeping body | After `step` |
| --- | --- |
| Takes part as a `Motion::fixed` body: no integration, no gravity or acceleration, no impulse or correction moves or turns it, and its velocity is not read | Every field is as before, bit for bit: motion, position, velocity, acceleration, angle and angular velocity |
| Is met by the other bodies as a wall, in its index's place in the order; it is in the fixed bodies' grid and does not count toward the swept-event budget | A woken body goes on from that state, plus what the caller changed in between |

Sleep belongs to the body: swap-remove carries it along, `add` and `insert` give an awake body, `clear` forgets it and a copy keeps it. A caller may change a sleeping body through `body()`; the next step meets it at its new pose. The fixed grid keeps the sleepers as long as the same bodies sleep and none of them moves, so a steady set of sleepers is rebuilt into it once. A world in which nothing sleeps steps exactly as before sleep existed.

*Why a flag in the world, not a `Motion` value or a `Body` field:* the free functions on a `Body` (`collide`, `resolve_contact`, `integrate`) have no use for sleep, and a flag outside the body is not lost when the caller assigns the whole body anew. *Why the state is put back, not just left alone:* a contact adds zero times a fixed body's inverse mass to its position, velocity and angular velocity, which can turn a `-0` into `+0`. Putting the saved fields back keeps the contract to the bit, so a sleeping body steps exactly as an application's own fix and restore did.

## Physics update flow

```mermaid
flowchart TD
    Validate[Validate dt, gravity and bodies] --> Substep[Two substeps per World::step]
    Substep --> Forces[Apply gravity and persistent acceleration to velocity]
    Forces --> Sweep[Repeated earliest-hit search, shared advance and swept impulses]
    Sweep --> Bounds[Rebuild the grid of moving bodies; the fixed bodies' grid only when one changed]
    Bounds --> Candidates[Query from movers; unique unordered candidate pairs]
    Candidates --> Narrow[Circle / OBB / convex polygon narrow phase]
    Narrow --> Contact{Contact?}
    Contact -->|yes| Resolve[Linear/angular impulse, friction and positional correction]
    Contact -->|no| Next[Next candidate]
    Resolve --> Next
    Next --> Pass[Repeat six resolution passes with rebuilt bounds]
    Pass --> Continue[Next substep, then return updated bodies]
```

[World::step](../../src/simulation/physics.cpp) accepts finite `0 < dt <= 0.1`. It does not accumulate forces or clear acceleration for the caller. Rebuilding after each correction pass discovers contacts introduced by corrections. Sleeping bodies take part as fixed ones ([sleep](#sleeping-bodies)). Fixed bodies never move during a step, so they have a grid of their own, rebuilt only when the caller has changed, added or removed one of them since the last step or a removal moved one to another index; queries merge both grids in body-index order.

## Collision and queries

- `collide` returns a normal from the first body toward the second, contact point and penetration, including touching contacts.
- `resolve_contact`, `apply_body_impulse` and `integrate` are independently callable. Consumers can use these without storing bodies in `kinetra::World`.
- `sweep_circle(circle, end, obstacle)` returns the earliest hit fraction and contact against the obstacle's current pose, ignoring its velocity. It includes initial overlap/touch at fraction zero and supports circles, OBBs and convex polygons as obstacles. Normals point from the moving circle toward the obstacle. Offset faces and rounded corners avoid the false positives of an expanded box.
- `sweep_translation(body, end, obstacle)` supports every circle/box/convex-polygon pair with fixed orientations. Velocities and angular velocities are not used by this query. Circle pairs reuse rounded-feature sweeps; convex pairs intersect the entry/exit time intervals for all separating axes (swept SAT). Contact reconstruction uses a floating-point tolerance scaled to geometry and world coordinates.
- The four-argument `sweep_translation(a, end_a, b, end_b)` overload sweeps both bodies with fixed orientations, using relative travel and mapping the contact point back into world coordinates at the common hit fraction. Motion modes do not override these explicit endpoints.
- `swept_box_overlaps(start, end, extent, other)` tests strict interior overlap for axis-aligned footprints. Touching is clear, and equal endpoints test static overlap. The caller supplies finite positions and positive half extents. The query reads only the other box's center and half extents.
- `swept_path_overlaps(from, path, extent, other)` is `swept_box_overlaps` over each leg of the polyline from `from` through `path`, true at the first leg that overlaps and false for an empty path; it validates nothing either. `box_body(area)` is the `Shape::box` body at `area.center()` with `area.half_extents()`, unvalidated.
- `clear_box_move(offset, move, extent, gap, flush)` returns the part of `move` that keeps an axis-aligned box at least `gap` from an axis-aligned obstacle, for `offset` the box's center minus the obstacle's and `extent` both half extents summed ([how it works](../../src/simulation/README.md#box-moves)). Where the box is closer already, but no deeper than `flush` inside touching, it may come no closer than it is. A move that enters that region is cut on the axis it enters last, at the point of entry, `y` on a tie; a box inside it on both axes loses the approaching component of the axis it overlaps least, `x` on a tie. Each component of the result is the move's own or a share of it. Both tolerances are in world units, and it throws `std::invalid_argument` for a nonfinite argument or a negative extent, gap or flush.
- `World::step` sweeps every supported fixed/moving or moving/moving pair on one shared timeline. It advances all bodies to the earliest approaching contact, resolves both velocities, and rebuilds the remaining swept bounds after each event. Acceleration/gravity are applied once per substep; angular motion follows the piecewise updated angular velocity. Sweep selection uses the same contact-point velocities (including angular motion) as impulse resolution, evaluated at the predicted impact poses. Separating contacts and closing speeds at or below `8 * float epsilon * max(1, contact-point speeds)` are deferred to discrete passes. This avoids repeatedly selecting zero-time contacts that the impulse solver leaves unchanged. Already-touching/overlapping contacts whose predicted normal travel stays within positional slop are handled by the bounded discrete passes rather than repeated zero-time events. This resting tolerance is at most 0.001 world units and at most 1% of either shape's centered inscribed radius; new future impacts still use continuous detection. Equal-time contacts use stable body-index pair order, not a simultaneous constraint solve. `candidate_pairs()` includes swept and discrete candidate checks, not distinct pairs.
- Each substep has a shared event-iteration budget of `8 * max(1, moving body count)`. Exhausting it discards the remaining translation and rotation of **all** bodies while retaining their velocities, favoring containment over accurate elapsed travel in extreme repeated-bounce cases. `World::sweep_budget_exhausted()` reports whether either substep used this fallback; the flag resets on the next `step` or `clear`. Existing overlaps still receive discrete correction passes; the sweep is not a general overlap-recovery guarantee.
- A caller that moves its bodies outside `World` finds what can touch with [broad_phase.h](../../include/kinetra/simulation/broad_phase.h) ([how it works](../../src/simulation/README.md#broad-phase-outside-world)). `BoundsCache::of(id, body)` returns the `Aabb` of `bounds(body)`, with the same bits for a body that `validate()` accepts, and remembers it for a rotated box until its position, half extents or angle change. `OverlapSweep::pairs(boxes)` returns every pair of indices `first < second` whose boxes overlap as `Aabb::overlaps` says, ascending: exactly the pairs a test of every pair finds, whatever the boxes hold, a NaN, an infinite edge or an inverted box included. `WideQuery::query(index, area, slack, result)` writes what `index.query(area, result)` writes, from the ids of one query over `area` grown by `slack` world units, kept while the areas asked for lie inside it; `candidates()` returns those ids unfiltered. It throws `std::invalid_argument` for a negative or nonfinite slack and for the areas the index rejects, keeping what it held, and needs `clear()` after the index is rebuilt. None of the three tests a contact: touching bounds are candidates for the caller's narrow phase.
- `segment_circle` returns the earliest fraction, including starts inside. Double intermediates protect grazing/small relative-motion hits.
- `segment_grid` blocks solid cells and outside-view travel. `collide_grid` resolves overlapping cells using engine contacts.
- `grid_cell(position, cell_size, origin)` floors `(position - origin) / cell_size` per axis in float, also outside any grid, so a position on an edge belongs to the cell after it and a negative offset to a negative index; `grid_cell_center` adds half a cell, so `grid_cell(grid_cell_center(cell))` is `cell`. Both validate the raster's origin and cell size, and `grid_cell` the position and an index beyond `int`. `contains` checks a cell against a `CollisionGrid`'s dimensions. An `OccupancyRaster` owns a raster with its planner ([navigation](navigation.md#occupancy-raster)).
- `lead_angle(target_speed, projectile_speed, angle)` is `asin(sin(angle) * target_speed / projectile_speed)` with the sine clamped to [-1, 1], from this header's `sin` and `asin`, so a recorded game that aims with it is the same on every C library.
- `intercept_time(offset, target_velocity, projectile_speed, equal_speed_tolerance)` is the smallest t > 0 with |offset + target_velocity t| = projectile_speed t, solved as a quadratic in float, or as linear when the quadratic term |target_velocity|² − projectile_speed² lies within the tolerance (squared speed units), and empty when the target cannot be met. The aim point is offset + target_velocity t; a cap on how long a lead may be is the caller's policy. Kinetra-Lab's capture tool aims its scripted Dotio player with it.
- Navigation sweeps a circular envelope against circles and oriented boxes; polygon obstacles use conservative oriented local bounding boxes. Steering uses conservative expanded bounds for local prediction.
- Callers select which bodies enter their queries; no general collision-layer/mask API is implemented.

Application-specific math adapters and the scale between an application's pixels or millimeters and world units remain consumer-owned; the mirror between a Y-down space and the world is `flip_y`. A function the applications would otherwise each write, such as a wrapped angle, a polyline's length or a box's center, lives here, and an application calls it with the same bits it computed by hand ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-math-sweep)).

## Limits and verification

The solver uses a representative contact point. Continuous detection covers circle and nonrotating box/polygon pairs, including moving/moving contacts. Pairs containing rotating boxes/polygons remain discrete and can tunnel. If an impact imparts angular velocity to a dynamic box/polygon, subsequent pairs containing that body also use discrete detection; the translation sweep is not rotational CCD. There are no joints, robust stacking manifolds or cross-machine bitwise determinism. `kinetra::sin`, `kinetra::cos`, `kinetra::exp`, `kinetra::atan2` and `kinetra::asin` close the gap that moved trajectories between C libraries: they return the correctly rounded float, except in rare double-rounding cases near a midpoint between two floats. The float functions themselves differ in the last bit: `atan2f` and `asinf` between glibc 2.39 and 2.41 ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-22-linux-beyond-arch#problem)), and `sinf`, `cosf` and `expf` between glibc and Windows' C runtime ([Kinetra-Lab's design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-golden-tests-on-windows#problem)). This needs IEEE-conforming float semantics: under `-ffast-math` or `-funsafe-math-optimizations` the compiler may narrow them back to the C library's float functions, and GCC does so for `sin`, `cos` and `asin`, and under `-ffast-math` for `exp`. Simulation code uses them instead of the `std::` functions on floats. It takes a length from `std::sqrt` of the sum of squares, which every platform rounds correctly, never from `std::hypot`, which differs between those two libraries as well. `pow` still comes from the C library; only the camera's zoom in `view/camera.h` calls it. Segment queries are not a complete scene raycasting API.

[Simulation tests](../../tests/simulation_tests.cpp) cover shape boundaries, containment, momentum, rotation, material response, mixed modes, invalid inputs, grid queries and a 400-body workload. [Navigation tests](../../tests/navigation_tests.cpp) also exercise zero vectors, degenerate segments, finite-value checks and exact endpoints. Which suites to run for a change is in [testing](../testing.md#choosing-targeted-tests); every suite is listed in the [test map](../../tests/README.md#test-map).
