# Navigation and steering

`Kinetra::Simulation` provides body-aware path planning and local steering without SDL/OpenGL. Applications choose goals and when to retry.

## Table of contents

- [Planning and following](#planning-and-following)
- [Route following](#route-following)
- [Contracts](#contracts)
- [Seek and avoid steering](#seek-and-avoid-steering)
  - [The bounded escape, part by part](#the-bounded-escape-part-by-part)
  - [Why each part](#why-each-part)
  - [Time constant and parts](#time-constant-and-parts)
- [Reciprocal local avoidance](#reciprocal-local-avoidance)
  - [Guaranteed avoidance](#guaranteed-avoidance)
  - [Seeking with reciprocal avoidance](#seeking-with-reciprocal-avoidance)
  - [Limits of avoidance](#limits-of-avoidance)
- [Predictive passing](#predictive-passing)
  - [Passing coordinator](#passing-coordinator)
- [Moving the origin](#moving-the-origin)
- [Stall detection](#stall-detection)
  - [Waiting by displacement](#waiting-by-displacement)
- [Right of way](#right-of-way)
- [Making way](#making-way)
- [Traffic admission](#traffic-admission)
- [Weighted grids and priority steering](#weighted-grids-and-priority-steering)
- [Flow fields and slot tracking](#flow-fields-and-slot-tracking)
- [Flocking](#flocking)
- [Occupancy raster](#occupancy-raster)
- [Application policies](#application-policies)
- [Verification](#verification)

[Project overview](Project-overview) · [Documentation index](Home)

## Planning and following

`Navigation::path(start, goal)` plans in this order (`src/simulation/navigation.cpp`, `plan()`):

```mermaid
flowchart TD
    Bounds{"Start and goal inside the rebuilt area?"} -->|no| Empty["Empty route: the application decides the retry"]
    Bounds -->|yes| StartClear{"Start clear of the envelope?"}
    StartClear -->|no| Depart["Plan from each of 16 points two grid steps out,<br/>outward only, nearest to the goal first"]
    Depart -->|none plans| Empty
    Depart -->|one plans| Route["Waypoints after the start"]
    StartClear -->|yes| Source{"A free grid point within two steps, in sight?"}
    Source -->|no| Empty
    Source -->|yes| GoalClear{"Goal clear?"}
    GoalClear -->|no| Project["Nearest grid point in the start's region"] --> Direct
    GoalClear -->|yes| Direct{"Start to goal clear?"}
    Direct -->|yes| Route
    Direct -->|no| Search["A* (path) or Theta* (any_angle_path)<br/>over the cached swept links"]
    Search -->|unreachable| Empty
    Search --> Pull["String pulling against the stored bodies"] --> Route
```

*Takeaway:* a route that cannot be planned is empty, not an exception; an occupied goal moves to the nearest grid point the start can reach, and a free goal keeps its exact coordinates.

A route then drives a mover tick by tick, through a [`RouteFollower`](#route-following):

```mermaid
flowchart LR
    Policy["Application chooses a goal"] --> Follow["follow() or head_for()"]
    Follow --> Advance["advance(): plan when due,<br/>target policy picks the point"]
    Advance --> Steer["steer: arrival and local avoidance"]
    Steer --> Physics["Application applies the acceleration<br/>and steps physics"]
    Physics --> Status{"Arrived, blocked or terrain changed?"}
    Status -->|"arrived (arrive())"| Policy
    Status -->|"blocked or changed: invalidate()"| Advance
    Status -->|continue| Advance
```

*Takeaway:* the engine plans and follows; when to plan again and what counts as arrival are the application's.

`any_angle_path()` plans the same way with Theta* in place of A*: a grid point may be reached straight from its predecessor's predecessor, or from the start, where that leg is clear, so the route's legs leave the eight directions before string pulling. Theta* picks its corners among grid points, so its route is often shorter than `path()`'s and can be a little longer, where string pulling found a better corner. It is empty exactly when `path()` is, and every leg after the departure is clear. Route calculation and following share the same swept-clearance predicate. When to replan and what counts as arrival stay decisions of the application; [`RouteFollower`](#route-following) keeps the state of both.

## Route following

[`RouteFollower`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/route_follower.h) keeps one mover's trip: its goal, the waypoints still ahead, the time until the route is planned again, and the arrival. It holds no rule. The planner and the target policy are callables the caller passes with each call, so the same follower runs on `Navigation::path` with `route_target`, on a `WeightedGrid`, or on an application's own search and waypoint rule. It is header-only and needs only `math.h`.

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Following: follow(position, destination, planner) finds a route
    Idle --> Following: follow(route) / head_for(goal)
    Following --> Following: advance() counts the replan time down, plans at zero, returns the target
    Following --> Following: replan() / invalidate() / drop_route()
    Following --> Idle: arrive(position) within the arrival distance
    Following --> Idle: stop() / follow() without a route
```

*Takeaway:* a follower has a goal exactly while it follows; its route may be empty then (not planned yet, a failed plan, every waypoint passed), and `advance()` then returns the mover's own position.

| Call | What it does |
| --- | --- |
| `follow(position, destination, planner)` | Plans now. With a route the goal is its last waypoint and the result is true; without one the follower follows nothing |
| `follow(route)` | Takes a route the caller planned; its last waypoint is the goal |
| `head_for(goal)` | Sets the goal and leaves the plan to the next `advance()`; an earlier route stays until then |
| `advance(position, dt, planner, target)` | Subtracts `dt` from the replan time, plans from `position` when it is zero or less, and returns `target(position, route)`, which erases the waypoints passed |
| `advance(position, dt, target)` | The same without planning: the caller calls `replan(position, planner)` when `replan_due()` and its own condition hold |
| `arrive(position)` | Ends the trip when `position` is closer to the goal than `arrival_distance`. Called before `advance()`, an arriving mover plans and steers no more in that tick; called after it, the mover still steers by the route in the tick it arrives |
| `invalidate()`, `drop_route()`, `stop()` | Plan at the next `advance()`; forget the waypoints but keep the goal; end the trip |
| `translate(offset)` | Moves the goal and every waypoint for a caller whose origin moved; the replan time stays ([moving the origin](#moving-the-origin)) |

[`RouteFollowerSettings`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/route_follower.h) has no defaults: `replan_interval` in the unit of `dt` (seconds or ticks; infinity for a follower that plans only when asked), `arrival_distance` in world units (zero when the caller decides arrival itself), `replan_goal` (a successful replan keeps the goal, or moves it to the route's end, where a planner that replaces an occupied goal says the trip ends) and `failed_replan` (a replan without a route drops the waypoints or keeps them). Every plan restarts the replan time. Invalid settings, a nonfinite position, goal or waypoint and a negative or nonfinite `dt` throw `std::invalid_argument` before anything changes; an exception from the planner passes through, also before anything changes.

A waypoint counts as reached when the target policy erases it, not at a distance the follower knows: `route_target` erases a waypoint once the next one is in sight, `pursuit` once the mover is within the look-ahead and past it, and an application's rule may use a reach. The follower asks for a new path when its replan time runs out in `advance()`, after `invalidate()`, or on `replan()`; noticing a blocked mover is the caller's ([stall detection](#stall-detection)).

The two callables have fixed shapes. A **planner**, `planner(position, goal)`, returns the waypoints after `position`, the last one where the route ends, or none when it finds no route; `Navigation::path` or `WeightedGrid::path` behind a lambda is one, and so is an application's own search. A **target policy**, `target(position, route)`, erases the leading waypoints the mover has passed and returns the point to steer toward; whether waypoints in sight are skipped is its choice. The follower calls it only with a waypoint left, and the policy may erase every one, which leaves the follower heading for its goal without a route.

`ReplanGoal::kept` leaves the goal where it was also when the new route ends elsewhere; `ReplanGoal::route_end` moves it to the new route's last waypoint. `FailedReplan::drops_route` drops the waypoints, so `advance()` returns the mover's own position until a later plan succeeds; `FailedReplan::keeps_route` keeps following the route it had.

**Throws and edge cases**

- The constructor throws `std::invalid_argument` for settings outside their ranges: `replan_interval` positive (infinity allowed), `arrival_distance` nonnegative and finite, each enumeration one of its values.
- `follow(position, destination, planner)` without a route leaves the follower following nothing, whatever it followed before, and returns false. `follow(route)` with an empty route stops the follower.
- `head_for(goal)` keeps the waypoints of an earlier trip until the next `advance()` with a planner plans, so what the caller draws does not blink; they stay beyond that when the plan fails and `failed_replan` keeps routes.
- `drop_route()` keeps the goal and the replan time, for a mover set aside for a while; `invalidate()` then brings the route back at the next `advance()`. `invalidate()` does nothing while the follower follows nothing.
- `replan(position, planner)` plans now whatever the replan time, restarts it, and returns whether a route was found. While the follower follows nothing, `replan()` and `arrive()` return false without calling anything, and `advance()` returns `position` and does nothing else.
- `replan_in()` is meaningless while the follower follows nothing; `replan_due()` is false then. `goal()` is empty then: a caller that needs the point it arrived at reads `goal()` before `arrive()`.
- The replan time is committed only after the plan, so a planner that throws changes nothing.
- `translate(offset)` rounds each point once, so a sum that is a float is exact; a component of `offset` that is exactly zero, of either sign, leaves that coordinate of every point alone, bit for bit, so a zero offset changes nothing, not even a −0. With every moved point exact, the follower then behaves bit for bit as one given everything in the moved frame from the start. A sum beyond the range of float becomes infinite: the caller keeps its world within range. Only a nonfinite `offset` throws.
- A follower is a value type: a copy follows on independently. It is not thread-safe, and its results are deterministic for the same calls.

*Why the planner, the policy and the order of arrival are the caller's:* the applications differ in exactly these. Demo skips waypoints in sight and plans on a `Navigation`; Dotio passes a waypoint within a reach on its own grid; i4sim plans again only once a mover is blocked. A follower that fixed one of them would be one application's rule ([refactor program](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#decisions)).

### Path smoothing

[`path_smoothing.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/path_smoothing.h) smooths a grid route between the planner and the follower. `smoothed(planner, clear, settings)` is itself a `RoutePlanner`: it calls the planner and returns `smooth_path()` of its route from the position it was called with, so `RouteFollower`, its replanning, `translate()` and every target policy stay as they are. `clear(a, b)` is the caller's own clearance test, `Navigation::clear` or `WeightedGrid::clear` with the footprint.

```mermaid
flowchart LR
    Route["Planner's route"] --> Short["shortcut: drop waypoints in sight"]
    Route --> Corridor["corridor_cells, corridor_portals"] --> Funnel["funnel: taut path"]
    Funnel -- "a segment not clear" --> Split["split at the middle waypoint, tighten each half"] --> Funnel
    Short & Funnel --> Spline["centripetal Catmull-Rom, sampled every spacing"]
    Spline -- "a span not clear" --> Line["the straight segment between its corners"]
    Short --> Cut["chaikin or fillet: cut each corner between points on its legs"]
    Cut -- "a cut not clear, or a fillet that does not fit" --> Corner["the corner kept"]
```

*Takeaway:* every segment of a smoothed path is one that `clear` accepted or one of the route's own, so a clear route smooths to a clear path; a failure falls back locally, never for the whole path. The guarantee is exactly as strong as the caller's `clear`: smoothing adds no distance to walls of its own, beyond the funnel's `portal_margin`.

| `PathSmoothing` | Result |
| --- | --- |
| `none` | The route unchanged |
| `shortcut` | From each kept corner, the last waypoint of the leading run in sight; the first one not in sight ends the run |
| `funnel` | The shortest path through the corridor of cells the route crosses, its portals narrowed by `portal_margin` (a quarter cell by default) at both ends, so it keeps off the corners the clearance test sees |
| `catmull_rom` | A centripetal spline (α = ½) through the shortcut's corners, through every corner and without cusps or loops |
| `funnel_catmull_rom` | The same spline through the taut path's corners |
| `chaikin` | `chaikin_rounds` rounds (3 by default) of Chaikin corner cutting at each of the shortcut's corners, between the middles of its legs (or the start or goal of an end leg); each cut stays inside the triangle of its corner |
| `fillet` | A circular arc of `fillet_radius` tangent to both legs of each of the shortcut's corners, sampled every `spacing`; a corner whose arc would need more than those leg parts, or a U-turn, stays sharp (`SmoothedPath::sharp_corners`) |

`fillet_radius` is at least `turn_radius(speed, lateral_acceleration)`, v² / a_lat for the mover's top speed and sideways acceleration, so a mover takes every arc at full speed; it slows down only at a sharp corner. A corner method tests each cut with `clear` from the path's last point, through the straight run of the leg before it, to its last point; a cut that fails keeps its corner, and so does every cut before it whose straight run into that corner `clear` rejects, so every segment is still one `clear` accepted or one of the shortcut's own.

`pursuit(lookahead)` is a target policy beside `route_target`: pure pursuit steers toward the point `lookahead` along the route from the mover, without a visibility test, and passes a waypoint once it is within the look-ahead and the mover is past it along the next segment. On a sampled curve it follows the curve and cuts it by less than the look-ahead.

The corridor is a raster the caller names (`CorridorGrid`): a `WeightedGrid`'s cells, or for a `Navigation` cells of one resolution centered on its grid points. Where a route passes a cell corner, the corridor takes the side cell the clearance test accepts between the cell centers, and a cell reached again cuts the loop. The spline is sampled at most every `spacing` along a curve; a straight part is one segment. `SmoothedPath::fallbacks` counts the spans and splits that fell back. Each method keeps the route's last waypoint bit for bit, and lengths and tolerances follow the route, the cell and the spacing, so a scene scaled by a power of two smooths to the same path scaled, bit for bit.

On random 16 by 12 grids a quarter blocked, a point mover's taut path never falls back with a margin of an eighth or a quarter cell; a footprint of 0.3 by 0.2 cells falls back on most routes, since a portal end narrowed by a fraction of a cell does not keep a box that wide off a blocked diagonal neighbor, and the path keeps more of the route there.

The corridor's frame: cell (0, 0) has its corner at `CorridorGrid::origin`, rows run along +Y and columns along +X; for a `Navigation` the origin lies half a resolution before the rebuilt area's minimum, so each grid point is a cell center. A `Portal`'s `left` end lies counterclockwise of the travel direction (towards +Y when travelling along +X), `right` clockwise; the start and the goal are portals of one point. The funnel (the "simple stupid funnel") bends only at portal ends; a corner on the line of the path is not one, and ties go by portal order. The spline has mirrored end points, so the curve leaves the start and reaches the goal along its chord, and knot intervals are measured in spacings, so a scaled route keeps its parameters. Chaikin cuts at a quarter and three quarters of each segment.

**Throws and edge cases**

- `PathSmoothingSettings`, checked by `validate()`, `smooth_path()` and `smoothed()` before any plan: `spacing` finite and positive; `grid` with a finite origin and a finite positive cell, checked also for methods that do not read it; `portal_margin` in [0, 0.5); `chaikin_rounds` in [1, 8] (`max_chaikin_rounds`, a corner then has 2^8 + 1 points), checked also when the method is not `chaikin`; `fillet_radius` finite and nonnegative, positive for `fillet`; the method one of `PathSmoothing`'s values. Anything else throws `std::invalid_argument`.
- The clearance test `clear(a, b)` must be deterministic and must not depend on earlier calls: smoothing calls it any number of times.
- `shortcut()` keeps the waypoint after a kept corner without a test, which is why every segment is one `clear` accepted or one of the route's own. It returns an empty vector for an empty route and throws for a nonfinite start or waypoint. `smooth_path()` throws for invalid settings, a nonfinite start or waypoint, or a `corridor_cells()` failure.
- `corridor_cells()`: a point on a cell edge belongs to the cell after it, as in `grid_cell()`; a segment passes a corner when its crossings of a column and a row edge lie within a 1024th of a cell, measured in cells so it does not depend on the segment's length, and the column's neighbor joins when `clear` accepts the way through it, else the row's. Empty for an empty polyline; throws for a nonfinite point, an invalid grid, a cell beyond the range of `int`, or a segment crossing more than 2^20 cells, before the corridor is allocated.
- `corridor_portals()` throws for an invalid grid, a margin outside [0, 0.5), or two consecutive cells that share no edge.
- A spline span holds at most 1,024 samples, however small the spacing.
- `SmoothedPath::fallbacks` is zero for `none` and `shortcut`; `sharp_corners` is zero for every method but `fillet`.
- `turn_radius(speed, lateral_acceleration)` throws unless `speed` is finite and nonnegative and `lateral_acceleration` finite and positive.
- `pursuit_target(position, route, lookahead)` erases each leading waypoint but the last that lies within `lookahead` and that the mover is past along the next segment; it returns the point `lookahead` along the polyline, the last waypoint when the polyline is shorter, and `position` for an empty route. It throws for a nonfinite or nonpositive `lookahead` or a nonfinite position; `pursuit(lookahead)` throws for the same lookahead when it is made, before any call.
- `smoothed(planner, clear, settings, fallbacks)` leaves an empty route empty; with a `fallbacks` pointer each plan adds its count to it, and the counter must outlive the planner.

## Contracts

| Interface | Responsibility |
| --- | --- |
| [Navigation](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/navigation.h) | Configurable positive finite grid resolution and circular envelope, and the `Predicates` that decide whether a sweep meets a box edge and a polygon is convex (`filtered` by default, `exact` by `orient2d`, [exact predicates](Engine-simulation#exact-predicates)); owns a snapshot of obstacle bodies |
| `rebuild(bounds, obstacles)` | Validates the bounds and every body first, then caches grid occupancy, swept neighbor links and connected-region labels; a rejected rebuild keeps the previous snapshot |
| `path(start, goal)` | Returns waypoints excluding start; empty means failure; free endpoints retain exact coordinates |
| `clear(a,b)` | Swept-circle clearance against stored geometry; does not enforce navigation bounds |
| `route_target(position, route, navigation, lookahead)` | Consumes visible intermediate waypoints and supplies a target up to `lookahead` world units (2 by default) past a near corner |
| [steer](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) | Bounded acceleration with arrival, optional separation and predictive local avoidance |
| [reciprocal_steer](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) | `steer`'s arrival as the preferred velocity of `avoid_collisions`; the same bits as the two called in turn |

The raster is limited to 262,144 cells. The default resolution is one world unit and clearance radius 0.85. Touching the clearance envelope is blocked. Disconnected free goals fail; occupied goals project within the source region. Starts inside the conservative margin may depart outward, but never cross a surface. Rebuild can allocate; it is not a transaction guarantee on allocation failure.

Every length inside the planner is in grid steps: the obstacle index (a `SpatialGrid`) has a cell of four steps, a start inside the envelope departs two steps, and the planner's two tolerances, the margin by which A* skips a stale entry and the cross product below which a sweep counts as parallel to a box edge, scale with the step and its square. A scene in other units, with the resolution and radius scaled alike, therefore plans the same route in those units: a floor in millimeters as in meters, where a cell fixed in world units would give one sweep more cells than `SpatialGrid` accepts. At the default resolution of one world unit each value is the world-unit value it always was. `route_target`'s lookahead stays two world units at every resolution.

The index cell grows beyond four steps where the widest query of `path()`, a sweep across the rebuilt area grown by the radius on both sides, would otherwise span more than 300 cells along an axis: in a long, narrow area or with a radius of many grid steps. Every sweep between points of the area then stays within the 100,000 cells that `SpatialGrid` accepts. The cell changes only how fast a query runs, never its answer, since a query returns exactly the boxes that overlap its area. A body so large that it spans more than 100,000 cells makes `rebuild` throw before anything changes, and a sweep far beyond the area can still throw from `clear`.

*Why 300 cells:* `SpatialGrid` rejects a query of more than 100,000 cells and counts up to four more per axis than an area covers, and (300 + 4)² = 92,416 stays below that.

`rebuild` caches the connected regions once per terrain change so that an occupied goal, such as a click into a wall for a whole crowd, picks the nearest reachable grid point without a Dijkstra search per mover. A start that is not clear (after a contact or a manual move into the envelope) is joined to the grid from its actual pose, never snapped through an obstacle to a cell. A departure is accepted only where the convex distance to every nearby surface does not decrease along it.

**Throws and edge cases**

- The constructor throws `std::invalid_argument` unless `resolution` (grid spacing) and `radius` (clearance envelope), both in world units, are finite and positive, and for an unknown `Predicates` value. `Predicates::filtered` counts a sweep and a box edge whose cross product is within a millionth of a squared grid step as parallel and leaves them to the clearance test; `Predicates::exact` decides by `orient2d`, which has no parallel case.
- A new `Navigation` has an empty area: `path()` fails until the first `rebuild`.
- `rebuild` throws `std::invalid_argument` for invalid bounds, more than 262,144 grid points, an invalid body, or a body spanning more than 100,000 cells of the obstacle index, whose cell is at least four grid steps and at least a 300th of the area's larger side plus twice the radius. All of them are checked before anything changes, so `path()` and `clear()` still answer from the previous snapshot.
- `path()` is empty when the start or goal lies outside the rebuilt area or no route exists. A start inside the envelope departs two grid steps first, and that departure point is the first waypoint.
- `route_target(position, route, navigation, lookahead)` returns `position` for an empty route and throws for a nonfinite or negative lookahead. It passes intermediate corners without arrival braking; only the final waypoint gets normal arrival.

Pathfinding uses Euclidean heuristic and orthogonal/diagonal travel costs. Smoothing tests actual circle/rotated-box geometry, including corners. Moving obstacles are not continuously replanned automatically. Finite grids and conservative envelopes can reject physically passable gaps.

`Steering::rectangular_clearance` is an opt-in for axis-aligned box pairs: avoidance
uses summed half extents plus clearance instead of a circumscribed agent circle.
This permits physically clear rectangular passages. Rotated boxes and other shape
pairs retain the conservative envelope; the option is off by default.

## Seek and avoid steering

[steering.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) provides `steer(agent, target, obstacles, settings, walls, goals)`: a bounded acceleration for one agent, not a position change; the caller integrates it ([integration](Engine-math-physics#integration-scheme)). *Arrival:* the desired velocity points at the target at `max_speed`, slows down linearly inside `slow_radius` and is zero within `stop_radius`. *Avoidance:* the agent, as a circle of its bounding radius, looks ahead `lookahead` time units against each obstacle's bounds widened by that radius and `clearance`, and answers the obstacle it would meet first. With `rectangular_clearance`, two unturned boxes meet as their summed half extents instead; every other pair keeps the circle, which is conservative.

Supply the obstacles from a `SpatialGrid` query and leave the agent itself out of them, or it is avoided like any other body. A fixed obstacle (`Motion::fixed`) counts as standing, whatever its velocity field holds. Optional separation pushes away from neighbors within `separation_radius`, weighted by `separation_weight`; zero turns it off. This is local steering, not path planning: a concave trap needs waypoints.

`Steering` is in world units and seconds, or in another time unit when every value with a time in it uses that one. Its defaults: `max_speed` 5, `max_acceleration` 12, `response_time` 0.25, `slow_radius` 3, `stop_radius` 0.15, `lookahead` 1, `clearance` 0.3, no separation. Two rounding guards ([rounding guards](Engine-simulation#rounding-guards)): `min_avoidance_speed` (0.00001), at or below which the velocity looked along counts as standing and `steer` skips avoidance; and `parallel_speed` (0.000001), at or below which a component of the velocity relative to an obstacle counts as parallel to its axis. With `ToleranceMode::relative` they are 16 and 1 float epsilons of the speeds they compare: the largest powers of two within the absolute defaults at `max_speed` 5 (16.8 and 1.7 epsilons there).

`steer` looks ahead along the agent's velocity when it is faster than `Steering::travel_speed`, 0.2 by default, and along the velocity it wants otherwise, so an agent that stands or creeps sees what lies between it and its target. The value is a speed in the units of `max_speed`, not a share of it.

`Steering::avoidance` says what `steer` does once its look ahead meets an obstacle, the nearest hit within `lookahead`:

- **`SteerAvoidance::escape`**, the default and the behavior from before the setting: it aims for an escape velocity at `max_speed`, away from the obstacle and past it on a side kept relative to the goal (the side closest to the goal would flip every time a centered agent crosses its ray), in place of seek and separation. The escape is on or off at the edge of the ray test, and the ray follows the agent's own velocity, which the escape itself turns. When one update moves the velocity further than the approach needs to clear the widened bounds, the velocity overshoots the edge, the hit is gone, seek turns the agent back and the hit returns: a limit cycle every two or three updates that a finer step resolves into a slide along the edge.

  Kinetra-Lab measured it for i4sim's movers (Kinetra-Lab #411): at 200 steps per second the acceleration cap moves the velocity 120 mm/s per update, against an approach of 30 to 60 mm/s, and the chatter held 827 of 1,364 waiting mover-seconds, against 46 of 603 at 1600 steps per second.
- **`SteerAvoidance::bounded_escape`**: the escape, but no update carries the velocity across the edge of a look ahead, and where the escape would stand or turn back it takes a way out or around. The velocity after an update is the agent's plus the acceleration over `Steering::step`, capped at `max_speed` as `integrate_velocity` caps it, so `step` must be positive. Each update does what the parts below say.

### The bounded escape, part by part

**Cut at the edge, sliding along it.** On a hit the escape's acceleration is cut to the share at which the velocity after the update just stops meeting the met obstacle's widened bounds within `lookahead`, plus the part of the rest along the edge of that look ahead that speeds the agent up along it. Without a hit, seek and separation are cut to the share at which the velocity after the update would first meet any obstacle's look ahead, plus the part of the rest along that edge, and cut once more; the escape is cut alike for every obstacle but the one it answers. Along the edge means along the face the look ahead just reaches at `lookahead`, or, where it grazes a corner sooner, along the relative velocity itself, a line through zero relative velocity. The velocity then ends each update at the edge from either side and slides along it, as the escape does at a fine step.

**Within the clearance.** On or inside an obstacle's widened bounds, where every look ahead meets them, an update instead loses only the part of the velocity that would close in on their nearest face, and keeps the rest: the agent slides along the face. The escape there passes on the side the agent already moves along, relative to the obstacle, faster than `travel_speed`; else on the side of the target from the obstacle's center; else on the escape's side; and on the other side where that one is closed (below). Where the agent closes in on that obstacle's nearest face, the escape's cut stops only the closing in and keeps its part along the face whole.

**Around a blocked goal.** An obstacle that the look ahead along the desired velocity meets while the agent's own does not, or, below `travel_speed`, while the agent lies outside its widened bounds, blocks the way to the goal. A standing obstacle (not moving faster than `travel_speed`) that the look ahead along the desired velocity meets no sooner than the agent reaches its target blocks nothing: the agent stops there or passes on along the caller's route.

*Why:* i4sim's mover 77 (8640x4800, seed 25) had its waypoint 15 mm ahead and a parked mover 62 mm ahead; that parked mover, the border and a waiting mover closed every side, and 77 backed off into the waiting mover's goal, both standing for 500 s. The agent then aims along the face it lies in front of, the one of the axis on which it lies farthest out, on the side chosen as within the clearance, at `max_speed`, keeping its own velocity toward the face; within one look ahead of the end of the face of an obstacle that stands still it holds the speed it has along it. `SteerForces::encounter` then reports the look ahead along the desired velocity.

**Closed sides, walls and giving way.** A side of the obstacle met is closed where, before the agent passes the end of its face along that side, the agent's bounds would meet one of the `walls` given to `steer`, or it would enter another obstacle's widened bounds or close in on one it is within; or where the escape along it neither speeds the agent up along it nor leaves it moving along it, each by more than the standing guard of `min_avoidance_speed` (within the clearance: does not speed it up along it at all). A corridor too narrow for two closes both sides. Walls are segments of any direction and serve only this decision: no clearance, no push, so an agent flush along a wall, 0.001 mm off it, and clear of every obstacle steers bit for bit as without it; `SteerAvoidance::escape` ignores them. The escape takes the other side where the chosen one is closed.

Where both are, the agent backs off with the whole escape, cut only so that it backs into no other obstacle; where neighbors close that way too, it stands. It backs off along the first of these that no wall and no other obstacle closes within twice its bounding radius: the way it came, against its desired velocity; against its own velocity; straight away from the face less the part along the neighbor's heading, out of its way; against that heading. None may head toward the neighbor or along its heading, the direction of its velocity where it moves faster than `travel_speed`: the back off reads no neighbor's goal or desired velocity, which `steer` is not always given. Where all are closed, it backs off straight away from the face, as before.

Against a neighbor that is not `Motion::fixed` and moves faster than `travel_speed`, only one backs off: where exactly one of the two can, the one that can, else the one whose position is lexicographically smaller, x before y, then velocity x before y. One can back off where the way against its velocity, straight away from the other less the part along the other's heading, or against that heading, is allowed as above and no wall closes it within twice its bounding radius; each decides this for both from the two bodies and the walls alone. The other keeps to its desired velocity less the part that closes in on the one giving way faster than that one moves away, cut at the edge like the escape, and so follows it out. Both decide from the same two bodies, with no identity, so the choice does not depend on which steers first.

**A goal within the clearance.** An obstacle whose widened bounds hold the target cannot be passed to it: from outside them its escape aims to stand, its velocity relaxing to zero within `max_acceleration`, and the agent rests at their edge, neither drifting on nor backing off from a neighbor that closes in, which would take it along that neighbor's heading; from within them the agent still leaves them, out of the way of the obstacle that stands on its goal.

Given the obstacle's own goal (`steer`'s `goals`, one per obstacle, each that obstacle's target or its position where it heads nowhere), the agent outside a neighbor that is not `Motion::fixed` steps out of its way instead of standing in it: where it lies in that neighbor's lane, the widened bounds swept from the neighbor toward its goal, ahead of it and short of that goal, the goal lies outside the agent's own widened bounds and no wall crosses the neighbor's way to the agent, it steps across the lane to the nearer side, or the other where a wall or another obstacle closes that one, else leads the neighbor ahead along the lane first, along one straight line to a point out of it at most as far as the neighbor's goal, the shortest lead first.

The leads it tries are eight equal parts of the way left to the neighbor's goal, about 30 mm for a neighbor 250 mm short of it, finer than a mover's half width. The step aside never heads toward the neighbor's face, at most at `max_speed` and slow enough to stop where it leaves the lane, and it stands once out, also while it moves faster than `travel_speed`.

While that neighbor's look ahead meets it, it answers that neighbor before any other its own look ahead meets. On the middle of the lane, the agent that gives way by position takes the side of the lexicographically smaller direction. Where the neighbor's goal lies within the agent's widened bounds too, each holds the other's goal: the smaller of the two by bounding radius, on equal radii the one that gives way by position, steps aside as above, and the other waits only while it sees that one move out of its way faster than `travel_speed`, along the step that one would take as far as the other sees it with its own obstacles and walls; else it steps aside too, so from a stand both do. Once the agent moves along its step faster than `travel_speed`, it carries the step on until it is out of the lane.

*Why:* the one that gives way may not step aside at all. i4sim's mover 8 (test-environment), which gives way by position, stood flush against a wall in a corner, heading for a waypoint it moved out of the bounds of mover 9, and mover 9 waited for it until the end of the run: at seed 6 (1600 steps per second) where 9 saw no way out for 8, at seed 27 (800 steps per second) where it saw one along walls that only 8 is given. A step that stopped as soon as 8 seemed free stopped half way, and both stood again. Where both sides are closed, it stands. Without `goals` the agent stands as before, bit for bit. A velocity that an update would leave subnormal, as relaxing toward zero does without end, ends at zero instead (with a positive `Steering::step`).

**A waypoint within the clearance.** All of the above holds for the target where the trip ends, `Steering::final_target`, the default. A caller that gives `steer` a waypoint on the way sets it to false, and the bounded escape then moves a waypoint within an obstacle's widened bounds across a face of those bounds to `stop_radius` past their edge, and steers for that point as for any target: around the obstacle where it blocks the way, and straight to the point where it does not, as a look ahead that meets an obstacle whose bounds hold the waypoint no sooner than the agent travels to the point does not count. Of the four faces of every bounds that hold the waypoint, it takes the point clear of every obstacle's bounds with the shortest move, on an equal move the lexicographically smaller point; where none is clear, the shortest move.

Moved out of one obstacle after another, in their order, a waypoint within two ended at a point that depended on that order: in i4sim's pressure-lane-intrusion at 200 steps per second, mover 0's passing target lay within the bounds of movers 1 and 2, and its desired velocity was (1.95903623, 0.402711987) with neighbors [1, 2] and (1.95868111, 0.404436141) with [2, 1].

**One order of the obstacles.** The bounded escape takes the obstacles, with their goals, in one order fixed by their fields, position first, x before y, whatever order the caller passes, and every order gives the same result bit for bit; `SteerForces::encounter` still names the caller's index. `SteerAvoidance::escape` keeps the caller's order.

*Why:* the escape's slides along faces, its cuts at the edge of each look ahead and the first of equal hits take obstacles one after another; i4sim's metamorphic test of movers in reverse order (pressure-lane-intrusion, 200 steps per second) saw the same three movers arrive after 5.800 and 6.890 s, on paths up to 439 mm apart, and a permutation test of crowded scenes found a quarter of them order-dependent, for the trip's end as for a waypoint. The caller's route passes the waypoint from there: a `route_target` that sees the next waypoint, or a rule that passes a waypoint within a reach at least as deep as the waypoint lay within the bounds. `SteerForces::desired` aims for the moved point; `SteerAvoidance::escape` ignores the setting.

**Neighbors that move.** Against an obstacle that is not `Motion::fixed`, every test above, cut and slide, uses the agent's velocity plus twice the update's change, the reciprocal share of RVO: each of two movers that steer takes half the correction. Outside the widened bounds, a body that does not steer leaves the agent half of the rest each update, which closes in on the edge without crossing it. Within the obstacle's widened bounds the share is reciprocal only where both close in on each other along the normal of the nearest face: against a neighbor that stands, or that moves away, the agent takes the whole correction itself.

**A neighbor that drives away.** Within the widened bounds of a neighbor that is not `Motion::fixed`, moves away from the agent along the nearest face's normal while the agent does not move away from it, and so opens the gap, no update accelerates the agent toward that neighbor: the slide along faces removes that part, whichever obstacle the escape answers. Where that neighbor is the one met first, and the agent closes in on no other obstacle it is within, the agent does not escape: it follows seek and separation, less the part that would have the gap shrink, cut by every other obstacle as seek is without a hit.

Each share is found by halving [0, 1] 24 times, which reaches the float spacing just below 1, finer than a share can be told apart in a velocity: along a line of velocities those that meet an obstacle's look ahead, or close in on its face, form one interval, as the velocities whose ray meets a convex box within the look ahead form a convex set. The slide along faces is a projection, repeated up to four times for faces that do not meet at right angles. An update costs one more look ahead per obstacle, another along the desired velocity when the agent's own is clear, and 24 for each obstacle whose edge it would cross, twice where it slides along that edge.

Where the obstacle met first and a second one form a corner, the escape turns away from one into the other, and the bounded escape closes in on neither: in i4sim's corner (a neighbor 0.19 mm above, a parked one corner to corner 0.05 mm to the right) it moves away from both, or stands when its escape points between them, and no move it makes is cut by i4sim's SAFETY STOP. Out of the clearance between two neighbors the paths at 200 and 1600 steps per second round the far corner of the standing neighbor differently and lie up to 28 mm apart a second later; they come free at the same time.

The escape answers the obstacle met first alone, and the cut of every other one stops only an update that turns into its look ahead, not one that already heads into it: in i4sim's dump, once over the neighbor on its goal and making for that goal, the mover came to 1.66 mm of it at 200 steps per second and 1.88 mm at 400, and SAFETY STOP cut one of its moves at 200 beside the fixed mover beyond; at 800 and 1600 neither.

### Why each part

Each part answers a fault measured on i4sim-sized movers, 113 or 120 mm, at 200 to 1600 steps per second (Kinetra-Lab#244):

- Seek is cut, not only the escape: with the escape cut alone seek steps a whole capped update into the cone after each cut escape, and the agent runs half that step inside the edge, a bias that grows with the step (paths 14 to 100 mm apart between 200 and 1600 steps per second, against 1.1 to 3.2 mm now and 4.0 to 7.2 mm for the escape).
- The cut keeps what runs along the edge: cut along its whole line, an update beside a neighbor could neither speed up nor turn along it, and the agent kept the speed with which it reached the edge, a speed that depends on the step.
- Within the clearance it slides: cut along its whole line to the share before an edge that lies behind it, an update was zero, and a mover flat against a wall between a standing neighbor 1.969 mm away and a parked one 0.05 mm away stood for seconds (in i4sim at 1600 steps per second, t = 225.7 s). Now it comes free within 12 ms at every step, up along the standing neighbor and over it, closer to neither and never cut by SAFETY STOP. The side of the target, not the escape's: steer() does not see walls, and the escape's side, kept relative to the goal, pointed into the wall.
- The reciprocal share: each of two movers within each other's clearance corrected as if the other kept its velocity, both overshot the edge together, saw the way clear and turned back: a dance of period two at the full cap (i4sim, t = 139.4 s). In three such crossings the bounded escape turned back 121 to 1,255 times, more the finer the step; with the reciprocal share none, and they pass in 0.14 to 0.29 s instead of 0.33 to 0.69 s. Without it they still turned back 2 to 24 times at 200 steps per second, and the head-on paths of the convergence test parted by 7 mm between 200 and 1600 steps per second, past its 5.5. A velocity of the neighbor that does not depend on its last reaction, the other way to break the cycle, is not one steer() can know: a body holds its velocity alone.
- Around a blocked goal: below `travel_speed` the look ahead follows the desired velocity, so the escape from a standstill stopped once the agent moved faster than `travel_speed`, after which seek, cut at the edge, left it coasting along the obstacle at just above that speed: in a version of this change without it, 43 mm/s at 1600 steps per second and faster at 200, where one update overshoots more, so that two movers that stood 2 mm apart head-on reached their goals 2.4 s after the start at 200 steps per second and 3.2 s at 1600. Now they do in 1.63 s at every step. The face the agent lies in front of, not the one the look ahead enters: near a corner the look ahead enters either, and the way around would turn between them. Its velocity toward the face is kept, as its own look ahead is clear of it: turning it away has seek turn it back once the goal clears, update after update at the edge of that test.

  The speed is held near the end of a still obstacle's face, where speeding up only turns the agent harder around the corner.
- Closed sides and giving way: `steer` saw no walls, so the side it chose could run into one, which the caller's border then took away, and the agent stood. In i4sim (4320x2400) more than three quarters of the remaining waiting were such windows, a mover flat against a wall at exactly the clearance of a parked neighbor (11 s) and two movers of 155 and 113 mm head-on in a corridor of 240 mm, each turned to its own wall (18 s). A wall given as an obstacle with clearance does not do: flush along it, 0.001 mm off, the mover lies within its clearance and the escape fights it. Now the mover beside the parked neighbor comes free within 10 ms and passes over it, and in the corridor the mover at the smaller x backs out while the other follows, and they pass in 2.0 to 2.1 s at 200 to 1600 steps per second, never closer than the clearance, bit for bit the same whichever steers first.

  In a crossing of arms 200 mm wide (i4sim's "a manual goal ends shuttling for that mover only", Kinetra-Lab#244), the mover that gave way by position backed off straight away from the other, into the arm that one headed for, which parked in its mouth and shut it in for good; it could back off nowhere else, while the other could back off the way it came. Now the one that can gives way, the other never enters that arm, and both reach their goals in under 3 s at 200 to 1600 steps per second. The back off is whole: cut at the edge like the escape, it only braked, and the two movers crept to a stand at the clearance over seconds, where both fell below `travel_speed` and both backed off.

  A side counts as closed by another neighbor from its geometry, not only from the escape: a mover drifting 0.0002 mm toward a block at the clearance already headed into its look ahead, the cut of keep_clear skipped it, and at 200 steps per second the escape along that side drove the mover 0.6 mm into the block.
- A neighbor that drives away (i4sim, 4320x2400, seed 7, 200 steps per second, t = 251.6 s; 22 of the run's 42 SAFETY STOPs): a mover within the clearance of a neighbor that drove away from it at 250 mm/s, held back each update by SAFETY STOP, wanted to go the other way, yet accelerated toward that neighbor at the cap, while the neighbor's acceleration across its way changed sign every update. The escape aims away and along at top speed: it sent the mover across its own way, and the escape from a second neighbor within the clearance pushed it after the one that drove away, which the reciprocal share allowed up to half of that one's speed. Against a neighbor that moves away, half a correction only feeds a dance of period two: that one does not answer.

  Hence only within the clearance, and the rule for a neighbor that drives away only for an agent that does not move away itself: outside the clearance the nearest face says nothing about two movers passing, and the whole correction there made the crossings above turn back again, 1 to 143 times; two movers that both move apart, as after their own escapes, would each follow seek toward the other and turn back too.
- The escape slides forward only: along a side of the cone, slowing down turns the agent back from its way around.
- A goal within the clearance: the escape away and along would slide the agent along the face, away from its goal, for as long as it was there; in i4sim's traced chatter (a goal 11 mm ahead, inside a fixed neighbor's widened bounds) it drifted along the neighbor at 55 mm/s. Now it rests 2 mm from the neighbor, in the same place at every step. It stands, not only stops closing in: keeping the rest of its velocity, i4sim's mover in the crossing (Kinetra-Lab#244, junction-crossing.json, 200 steps per second) drifted at (-0.0145, -0.0069) mm/step for 11 s beside the neighbor on its waypoint, and once that neighbor closed in, it backed off at that neighbor's speed along its heading, into the arm the neighbor headed for, and ended shut in under it.

  Two movers each with its goal within the other's clearance (i4sim, t = 139.4 s) drifted past each other in that way, short of both goals; they now stand, and given each other's goals one steps aside: i4sim's movers 25 and 93 (8640x4800, seed 12, 1600 steps per second), 2 mm apart, stood for 500 s with velocities of 5.6e-45 mm per step; now 25, the smaller, steps aside, 93 arrives within 1.7 s and 25 within 2.3 s at 200 to 1600 steps per second, and the velocity of a mover that stands is zero. From within, the agent still leaves: in i4sim's dump of the mover that stood 7.6 s, its goal lay under the neighbor 1.969 mm to its left, and resting there kept it in that neighbor's way. That neighbor crept closer at 0.026 mm/s, and an escape cut along its whole line to stop the creep shrank to it: the cut within the bounds keeps the part along the face whole.

  On i4sim's dump the mover now leaves within 11 ms at 200 to 1600 steps per second and waits over the neighbor, where it stood before.
- Stepping out of the way given the neighbor's goal (Kinetra-Lab#244 step 11, i4sim's test-environment, seed 1, 200 steps per second, t = 584.4 to 600 s): mover 8 stood at the edge of mover 9, whose widened bounds held its goal, while mover 9 stood in front of it, headed north through it with its sides and its way back closed by walls, both to the end of the run; at 1600 steps per second the run waited 211.6 s per goal-hour, against about 21 with the bounded escape before and 5.5 with the escape. Now mover 8 steps out of the lane, mover 9 passes and mover 8 reaches its goal, in 3.0 s at 200 to 1600 steps per second. In the dumped state itself, the wall at x = 720 closed the west of mover 8 and the parked mover 10 its east: it steps east toward a point 31 mm ahead along the lane of mover 9, the shortest lead that no wall or neighbor closes, mover 9 reaches its goal in 2.2 to 2.3 s and mover 8 its own in 3.8 to 4.1 s.

  Stopping where it leaves the lane: at `max_speed`, the look ahead of mover 8 met mover 10 first, and the escape from it carried mover 8 on along its face, away from both goals. Not without the neighbor's goal: a neighbor that stands is as often parked on its own goal within the agent's clearance (i4sim, t = 139.4 s), where stepping aside only takes the agent from its goal into a wall `steer` was not given; a lane toward the agent itself would turn with the agent as it steps aside, which then never leaves it. Never toward the neighbor's face: the lane turns as the neighbor moves, and a step across a lane turned toward the agent closed in on that face, 0.006 mm within the clearance at 400 steps per second.
- Passing a waypoint within a parked neighbor (Kinetra-Lab#244 step 11, i4sim's test-environment, seed 1, 200 steps per second, t = 289.3 to 294.4 s): mover 8 stood 5 s at the edge of the widened bounds of mover 9, parked at (870, 473), 34 mm from it, because its route's next waypoint (840, 600), the target `steer` took, lay within them; it waited until the route was planned again, and at 1600 steps per second the run still waited 191.6 s per goal-hour against a goal of about 21. With `final_target` false it goes around 9 to the point past the top face, passes the waypoint within 40 mm in 0.93 s and reaches a goal beyond 9 in 2.94 to 2.95 s, at 200 to 1600 steps per second, at least 2.007 mm from 9 and uncut by SAFETY STOP. Not by dropping the rule: the trip's end within a neighbor still needs it, where the agent would otherwise slide along the face away from its goal.

  Not without the look-ahead exception: a look ahead toward a point just outside a face meets that face behind the point, and the agent went around it, away from the point.
- Goals are optional: `steer` knows no neighbor's goal unless given one, and a neighbor that stands is as often parked on its own goal, so without `goals` the agent waits at the edge as before.
- Not the edge of a velocity obstacle: the edge avoidance of Kinetra #185 turned the desired velocity onto the edge of the obstacle met first alone, and in i4sim it steered movers into the corner a second neighbor formed, where they stood. The bounded escape keeps the escape's answer and keeps every update clear of every obstacle's look ahead; the edge avoidance was removed with no user.

### Time constant and parts

`Steering::response_time` is the time constant with which seek and `steer`'s avoidance close the gap to the velocity they want. `Steering::relaxation` says how: `Relaxation::linear`, the default and the behavior from before the setting, divides the gap by `response_time`; `Relaxation::exact` divides it by its exact relaxation over the update `Steering::step`, in the time unit of `response_time` (1 for a caller whose time unit is its update), which must then be positive. Both come before `max_acceleration` caps the result. A `response_time` as short as the step then closes 63 % of the gap in one update, as the continuous model does, instead of all of it ([time constants at the step](Engine-math-physics#integration-scheme)). `priority_steer` and `tangent_steer` keep the linear relaxation.

`steer_forces` returns the parts of `steer`, as `SteerForces`: `seek`, the arrival acceleration capped at `max_acceleration`; `separation`, the push from neighbors within `separation_radius` before the cap; `avoidance`, the acceleration toward the escape velocity, which replaces the other two, under `SteerAvoidance::bounded_escape` cut at the edge of the look ahead, or zero without an obstacle ahead within `lookahead`; and `acceleration`, which equals `steer` bit for bit, with the same exceptions, and under `SteerAvoidance::bounded_escape` without an obstacle ahead is seek and separation cut at the edge of every obstacle's look ahead. Beside them it names what decided them, for a view that explains a deviation:

`desired`, the velocity seek aims for, and `encounter` (`encounter.h`), the obstacle whose nearest hit decides `avoidance`, by its index in `obstacles`, with the hit time and where the agent, along the velocity it looks ahead with (under `SteerAvoidance::bounded_escape` around a blocked goal, the desired one), and the obstacle, along its own or standing when it is fixed, are then. `priority_steer` names the same in `SteeringForces`: `desired`, and as `encounter` the neighbor whose first overlapping pair of steps `(i, j)` comes soonest for the agent, at `i × prediction_step`, with the agent at its step `i` and the neighbor at its step `j`, which may be another moment, since the prediction compares paths. Both come from the loops that compute the forces, and no acceleration changes. `steer`, which returns the acceleration alone, leaves them out, so a caller that steers without drawing pays nothing for them;

`priority_steer`, which always returns its forces, pays for a comparison per predicted neighbor: 0.32% more instructions on Kinetra-Lab's `3840x2400` floor under Original, and 0.05% under its default profile.

**Throws and edge cases**

- `steer`, `steer_forces` and `reciprocal_steer` throw `std::invalid_argument` for an invalid body, a nonfinite target, wall end or goal, `goals` neither empty nor one per obstacle, or `Steering` outside its ranges: every value finite and nonnegative, `response_time` positive, `slow_radius` larger than `stop_radius`, a known `ToleranceMode`, `Relaxation` and `SteerAvoidance`, and a positive `step` with `Relaxation::exact` or `SteerAvoidance::bounded_escape`. `reciprocal_steer` validates `Steering`'s avoidance fields as `steer` does though it does not use them, and also throws for what `avoid_collisions` rejects and for an unknown `PreferredVelocity`; `dt`, every time in both settings and every velocity use one time unit.
- The `ValidBody` overloads of `steer` and `steer_forces` skip validating the bodies again and throw the same for everything else.
- Without an obstacle ahead within `lookahead`, or with a velocity looked along at or below `min_avoidance_speed`, the result is seek and separation alone.
- With a positive `step`, an acceleration that would leave a velocity component subnormal after the update ends it at zero instead; zero and normal velocities, and a `step` of zero, keep the acceleration bit for bit. *Why:* relaxing toward zero never reaches it; i4sim's movers that stood for 500 s kept velocities of 5.6e-45 mm per step, slow on some processors.
- `SteerForces::encounter` is empty when no obstacle lies ahead and names the first in the fixed order on a tie; `priority_steer`'s is empty without a prediction and names the first in `neighbors` on a tie.
- Under `bounded_escape` the fixed order of obstacles puts −0 before +0, which compare equal but can steer apart; a missing goal reads zero. Two bodies equal in position and velocity both give way.
- A waypoint moved past a face is nudged outward by at most 8 float steps until the bounds no longer hold it, since their edge counts as within.
- `walls` and `goals` change only `SteerAvoidance::bounded_escape`; `SteerAvoidance::escape` ignores both, and `Steering::final_target`.

## Reciprocal local avoidance

[avoidance.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/avoidance.h) provides `avoid_collisions(agent, preferred_velocity, neighbors, dt, settings)` in `Kinetra::Simulation`. Its circular velocity-obstacle construction follows [Optimal Reciprocal Collision Avoidance](https://gamma-web.iacs.umd.edu/ORCA/), with a speed disc and a reachable-velocity disc for the caller's acceleration bound.

- Supply one immutable snapshot per update, unique stable agent IDs, positive circular radii and consistent time units. Cooperative neighbors share pairwise corrections equally; noncooperative neighbors retain their supplied velocity and assign full avoidance responsibility to the caller. Convex body consumers can use `bounding_radius` for conservative envelopes.
- Set `half_extents` to positive components for a rectangle, or leave both zero for a circle; `angle`, finite and ignored for a circle, turns the rectangle counterclockwise in radians, as a `Body`'s angle does, and stays fixed during the query. Box/box pairs use their Minkowski sum, each box grown by half the `clearance` on every side: a rectangle when both are axis-aligned or turned alike, an octagon when they turn apart. Their finite-horizon velocity obstacle is projected onto its visible cutoff edges and two tangent rays. Overlap recovery uses the timestep cutoff, or `overlap_horizon` when the caller sets one: the time within which a pair that already overlaps is to come apart, so that a caller with a step of adjustable length does not ask for a faster escape at a finer step. That time is the escape's time constant:

  `relaxation`, `Relaxation::linear` by default, asks for the overlap over it, and `Relaxation::exact` for the overlap over its exact relaxation over `dt`, so a time constant as short as the update closes 63 % of the overlap in it, not all of it ([time constants at the step](Engine-math-physics#integration-scheme)). Mixed circle/box pairs keep enclosing circles by default; `radius` must therefore enclose any supplied rectangle. With `mixed_pairs = MixedPairs::shapes` they meet as the box rounded by the circle's radius plus `clearance`, whose velocity obstacle adds the visible rounded corners to the edges and rays. A fixed obstacle, such as a turned wall, is a noncooperative agent at rest. Bodies that turn during the horizon still need conservative circular envelopes.
- All supplied neighbors contribute constraints. Stable ID ordering makes input order irrelevant. The selected velocity stays closest to the passing-adjusted preferred velocity within the discs and half-planes. A small right-hand passing preference starts near forward neighbors before a symmetric crowd reaches a packed standstill; its magnitude scales down with preferred speed to permit arrival. Set `passing_bias=0` for an unmodified preference.
- `velocity` and `acceleration` describe the next bounded control update. Existing overspeed may persist while decelerating, but selection cannot increase it. `dt` and `horizon` use the caller's time units, permitting consistent second/tick conversions.
- If constraints cannot be met within the motion bounds, a bounded minimax relaxation reduces the largest violation. `feasible=false` and `violation` expose this condition. Approximate feasibility uses `feasibility_tolerance` (0.00001 velocity units by default), and the solver's own decisions `velocity_tolerance` and `disc_line_tolerance` (10^-6 velocity and squared velocity units by default), all of `AvoidanceSettings`, which a scene scaled by a power of two scales with it ([power-of-two scaling](Engine-simulation#power-of-two-scaling)), or which `ToleranceMode::relative` derives from the solver's speed ([rounding guards](Engine-simulation#rounding-guards)); feasibility is not a certificate for acceleration tracking, unseen obstacles or subsequent noncooperative decisions.
- `predicates` decides the signs of the solver: which side of a half-plane a candidate lies on, and on which side of a circle pair's offset the relative velocity passes, which picks its tangent. `Predicates::filtered`, the default, takes them as the doubles and floats round; `Predicates::exact` as exact arithmetic does, with the tolerances inside the exact comparison ([exact predicates](Engine-simulation#exact-predicates)).
- `guarantee = AvoidanceGuarantee::hard` keeps pairs apart by construction ([below](#guaranteed-avoidance)); `off`, the default, is the behavior from before the setting, bit for bit. Its settings: `braking_deceleration`, at most `max_acceleration` and by default equal to it; `displacement`, how the caller moves an agent (`StepDisplacement::end_velocity`, `position + velocity × dt`, by default; `world_step` as `World::step` moves a body under the result's acceleration). With `hard`, an agent may be a convex polygon (`polygon`: 3 to 32 vertices relative to `position`, counterclockwise with a left turn at every corner, turned by `angle` as a `Body`'s, each within `radius`, `half_extents` zero), exact in the hard constraints and its enclosing circle in the ORCA planes and `first_contact`. The polygon is a view: its vertices must outlive the call.

  A neighbor with `hard_only` set, such as terrain beside a route, adds its hard constraint and no ORCA plane or passing preference; with `off` it has no effect.

`AvoidanceSettings`' defaults, per caller time unit: `max_speed` 4, `max_acceleration` 12, `horizon` 1.5, `clearance` 0.1 world units, `passing_bias` 0.05 of the preferred speed (capped at `max_speed`). *Why a passing bias:* a passing convention must start before a perfectly symmetric crowd reaches a packed standstill, where the velocity planes alone can lock it. With `ToleranceMode::relative`, the three guards are 4 (`velocity_tolerance`), 0.5 (`disc_line_tolerance`, times the speed squared) and 16 (`feasibility_tolerance`) float epsilons of the solver's speed, the largest of `max_speed`, `max_acceleration × dt`, the preferred and the agent's speed. *Why 4 and not less:* the velocity tolerance widens the discs, the half-plane test and the start of the infeasible bisection, so the result depends on its size; at 2 epsilons i4sim's Reciprocal made 18 % more cuts (Kinetra-Lab #394).

**Throws and edge cases**

- `avoid_collisions` throws `std::invalid_argument` for a nonfinite state or preferred velocity, a nonpositive radius, `half_extents` not both positive or both zero, an invalid polygon, duplicate ids, a neighbor with the agent's id, a nonpositive `horizon` or `dt`, a negative or nonfinite setting, an unknown `MixedPairs`, `ToleranceMode`, `Relaxation`, `Predicates`, `AvoidanceGuarantee`, `StepDisplacement` or `GuaranteeMutation`, and with `hard` a braking deceleration that is not positive and at most `max_acceleration`; also for speed or acceleration limits whose square leaves the float range.
- `first_contact` throws for an agent or neighbor that `avoid_collisions` rejects, a neighbor with the agent's id, a horizon or clearance outside `AvoidanceSettings`' ranges, or an unknown `MixedPairs`. It is empty when no neighbor touches within the horizon; a pair that overlaps meets at zero; a tie names the first in `neighbors`.
- `guarantee_bounds(agent, dt, settings)` throws for the same arguments, reading `guarantee` as `hard`. It holds all an update can make the agent occupy: a cooperative agent's envelope moved by any reachable velocity over `dt` and then its stopping distance, a noncooperative one's moved by its own velocity and then its stopping distance; plus half the clearance (and half the `world_step` dip) and a rounding guard. Two agents whose bounds do not overlap need no hard constraint on each other.
- Two agents whose envelopes tie for the escape face of an overlap choose opposite sides in their two reciprocal calls, also for coincident centers and thin boxes overlapping sideways.
- `feasible` is false when `violation`, the largest residual half-plane violation in velocity units, exceeds `feasibility_tolerance`; the acceleration stays bounded either way.
- `Encounter` (`encounter.h`), which `first_contact`, `steer_forces` and `priority_steer` return, names the neighbor by its index in the caller's span, its time in the caller's time unit from now (zero for a pair that touches), and both positions at that contact as the solver that names it predicts them.

### Guaranteed avoidance

`avoid_collisions` with `AvoidanceGuarantee::hard` keeps every pair of cooperating agents, and each against fixed obstacles and bodies that keep their velocity over the update, at least the clearance apart at every update and every step size ([guaranteed reciprocal avoidance](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#guaranteed-reciprocal-avoidance), D1 and D2 A), and lets a cooperative pair brake together (braking trajectories, Kinetra-Lab #245). It closes the breaks of the chain there:

Of `hard`'s settings, `braking_deceleration` is per caller time unit squared and a lower value keeps longer gaps; it, `displacement` and `mutation` are not read with `off`. The hard constraints meet every pair as its exact shapes whatever `mixed_pairs` says, which still shapes the ORCA planes. The agent that runs the call reaches as a cooperative agent does, whatever its own flag says. Hard constraints are built by ascending id, and a cooperative pair's split is computed from the body with the lower id, so both sides agree bit for bit; its direction is GJK's separating direction, else EPA's where the envelopes overlap, else the centers', else the x axis. Any unit direction gives a sound split, and GJK's the widest.

*No bound on the step or the speed:* braking is modelled as the caller's own update at its `dt`, so the guarantee holds at every positive step size, at any speed the discs allow and for any valid radius; what it needs is that every agent of the snapshot runs with the same values.

**When it holds.** Every cooperative agent runs it on one snapshot with the same `dt`, clearance, limits, braking deceleration and displacement; gets at least the neighbors whose `guarantee_bounds` meet its own (`SweptNeighbors` pairs them); and moves as `displacement` says without turning. Every noncooperative body is fixed or keeps its velocity over the update. Then a pair that started at least `clearance` apart, counting its braking trajectories (against a noncooperative body, its braking regions), stays so through the update and ends so. A pair that starts closer is counted in `AvoidanceResult::unguarded`; `binding` names the neighbor whose hard constraint holds the result back, the one with the least slack within the velocity tolerance, and is empty with `off`. With `hard`, `violation` and `feasible` speak of the ORCA planes only: a hard constraint is never relaxed.


- **Braking is the caller's update repeated.** Each update takes `b dt` off the speed (`braking_deceleration`, by default `max_acceleration`), or the rest of it, and moves as `StepDisplacement` says: by `v' dt` (`end_velocity`, the default) or as `World::step` moves a body under the result's acceleration, `(v + ¾ (v' − v)) dt` over its two substeps (`world_step`, `world_step_position` in [physics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/physics.h)). A body's *braking trajectory* is where that puts it after each update, a quadratic in the update's number until the speed runs out; braking in this update keeps a body on its braking trajectory exactly, so every constraint below admits braking.

  *Why the caller's integration:* `World::step` moves a braking body `¼ b dt²` further per update than `v' dt`; a guarantee computed with `v' dt` let Demo's pairs close by that much per braking update (Kinetra-Lab #442), and pairs of a crowd moved by `world_step_position` but computed with `end_velocity` fell outside the guarantee.
- **A cooperative pair brakes together.** Both bodies' braking trajectories are taken at the same updates: the hull of where the second stands relative to the first after each update is split from where their envelopes meet by GJK, in double, on its support (the update that lies farthest along a direction is the vertex of a quadratic, so a few values decide it), and the least gap along that direction over all updates is measured exactly. Each keeps its lead on its own braking trajectory along it, after every update from now on, within half the gap beyond the clearance.

  *Why:* braking regions that may not meet made a follower behind an equally fast leader keep `2r + v²/(2a) + v dt + clearance`, about 1.65 at 4 u/s, where Demo's Swarm slots lie 1.06 apart; braking together, it needs the clearance and about `v dt` of lead per update for each, 1.02 there. *Why the hull:* if any direction keeps every update's gap at least the clearance, GJK's does, so a pair kept apart along last update's direction is found within the guarantee again.
- **A noncooperative body may keep its velocity** (D1 A). Against it the agent keeps its braking region, its envelope swept along its stopping distance, apart from the body's region, its envelope swept along its own motion over `dt` and then its stopping displacement: GJK on the two regions as exact `ConvexShape`s gives the split, and the agent takes the whole gap beyond the clearance. A fixed obstacle is such a body at rest.
- **Hard and soft.** A hard constraint is no half-plane, as the stopping distance grows with `|v|²`. The solver gets a plane in its place, first and never relaxed: the constraint on the update's motion and the stopping distance after it, with `|v|` taken as the fastest speed the discs allow, lowered only as far as keeps the braking velocity on its allowed side. The ORCA planes follow; where they conflict the minimax relaxation relaxes them only, from the braking velocity. The result is then checked against the hard constraints themselves, its update measured as the caller's float update moves the agent, and a violation falls back along the line toward the braking result by bisection.

  *Why the float update:* a pair held at no room must not close by the rounding of the update, which, repeated, carried a slow agent far from the origin below the guarantee where its motion is finer than its coordinates. A neighbor marked `AvoidanceAgent::hard_only` adds its hard constraint and no ORCA plane: terrain beside a route keeps the agent from touching it without costing the route its progress.
- **Exact signs, swept neighbors.** The solver decides its signs with `Predicates::exact` whatever the settings say. `guarantee_bounds` holds all that an update can make a body occupy, its envelope moved by any reachable velocity over `dt` and then its stopping distance at that speed, and half the clearance; two bodies whose bounds do not meet need no hard constraint, and `SweptNeighbors` lists the pairs whose bounds meet through `OverlapSweep`.

With `world_step` the path bends between the substeps, so a pair's gap may dip within the update below its gap at both ends, by at most `max_acceleration dt² / 4`; the split and the bounds keep that dip beyond the clearance too. A rounding guard of 32 float epsilons of each body's coordinates, radius and reach widens what the split keeps, so the float corners do not take a pair below it. A pair that starts closer than the clearance, counting its braking trajectories or regions, is outside the guarantee: it is counted in `AvoidanceResult::unguarded`, its split gives each side no room beyond braking, and the ORCA planes part it as they do with `off`. `binding` names the neighbor whose hard constraint holds the result back. The guarantee costs about 25 % more instructions per call than `off` with the same settings on a crowd of 48 agents among walls, most of it GJK and the bounds of each neighbor; braking together costs about 5 % more than the disjoint braking regions before it.

**A mutation check.** `AvoidanceSettings::mutation` (`GuaranteeMutation`) breaks the guarantee on purpose, for tests and bench variants only: `drop_hard_constraint` leaves out the tightest hard constraint of a call (the smallest margin, the earliest id on a tie; its ORCA plane stays), `minimax_relaxation` reverts to `off`'s minimax relaxation over the hard and ORCA planes alike, without the check against the hard constraints. Kinetra-Lab's guarantee gates must fail under either ([step 9 of the plan](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#plan-in-pull-requests)); `none`, the default, is the guarantee. *Why in the engine:* the faults sit inside `avoid_collisions`, where no caller can reach them, and a test-only copy of the solver would check the copy, not the code the labs run.

### Seeking with reciprocal avoidance

`reciprocal_steer(agent, target, neighbors, dt, steering, avoidance)` in [steering.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h) combines the two: `steer`'s arrival, without obstacles, sets the preferred velocity, and `avoid_collisions` keeps it clear of the neighbors. The preferred velocity is the agent's velocity plus seek's acceleration over the time `PreferredVelocity` names: `response_time` (the default), the velocity seek reaches in one `Steering::response_time`, which is its desired velocity unless `max_acceleration` holds it back; or `update`, the velocity after one update `dt` of seek alone. The result is that of calling the two functions in turn, bit for bit, so a caller that composed them by hand keeps its results. Seek relaxes over `dt`: with `Relaxation::exact` it reads `dt`, not `Steering::step`, and the identity holds for a `steer` whose `step` is `dt`.

`Steering`'s own avoidance (`lookahead`, `clearance`, separation, `rectangular_clearance`, `travel_speed`, `avoidance`) takes no part, since ORCA replaces it; the two settings stay separate, and a caller that wants one speed and acceleration limit gives both the same values. `reciprocal_steer_forces` adds the parts for a view: `desired`, `seek`, `preferred`, and `alone`, the acceleration `avoid_collisions` chooses toward `preferred` with no neighbor, so that `result.acceleration - alone` is what the neighbors changed; it costs a second `avoid_collisions` without neighbors.

ORCA chooses a velocity against every neighbor's half-plane at once and names none as the reason. `first_contact(agent, neighbors, settings)` gives a view that reason: the neighbor whose envelope, as `avoid_collisions` builds it with `clearance` and `mixed_pairs`, touches the agent's first when both keep their current velocities, within `horizon`; zero for a pair that overlaps, the first in the span on a tie, and both centers at that time. A caller computes it only for the bodies it draws, so a headless run pays nothing.

### Limits of avoidance

This is holonomic local avoidance. Applications still own route planning, static geometry selection, traffic scheduling, starvation prevention, deadlock recovery and vehicle steering limits. Circular envelopes can reject passages that actual polygons could traverse; `MixedPairs::shapes` keeps such a passage beside a rectangle open for a circle, and the passing preference still looks at the circles of each pair. No collision-free behavior is promised for arbitrary crowds beyond what `AvoidanceGuarantee::hard` states, and no globally live behavior at all: with the guarantee a crowd stays apart, but may still stand.

## Predictive passing

[Passing geometry](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing.h) helps an application coordinate a head-on encounter between two axis-aligned footprints (`PassingApproach`: center, positive half extents, a heading of length one or zero, and the final goal, in world units). `passing_conflict_time` predicts the time of closest approach for opposing headings (a cosine between them of at most −0.8) at one common speed, and returns it, in the caller's time unit, when the footprints grown by the gap would overlap within the horizon.

`passing_lane_candidates` gives six candidates, each a `PassingLanes` pair in the order the participants were supplied, in a fixed order: each side, then shifts in either direction. A candidate is empty when it lacks formation room, the longitudinal distance between the participants, or runs past a destination. `PassingMargins` holds `gap` (extra space per side of the lane divider and beyond each exit before the destination), `exit_offset` (extra distance beyond the midpoint and the two bodies at each exit) and `formation_room`, all finite and nonnegative world units. Each participant goes to its entry, then traverses to its exit. The application checks the swept legs against the world and reserves the first acceptable candidate.

During the maneuver a `PassingLaneGuard` classifies neighbors whose centers lie ahead along the entry-to-exit axis, since the first leg often runs sideways. A stationary footprint ahead that overlaps a remaining leg blocks it. Moving neighbors ahead are sampled over the horizon on the reachable path, braking distance included (`speed²/acceleration`, conservative). A moving neighbor predicted in that reach blocks the lane when it travels against the lane axis faster than a quarter of the speed limit; otherwise it is crossing traffic, which asks for a wait at `braking_target()`. The guard holds a snapshot and borrows nothing. The caller leaves out the partner, decides which moving neighbors have priority, and owns the response and its timing. [ADR 0016](https://github.com/SMB-M87/Kinetra/wiki/2026-11-26-decision-0016-predictive-passing)

### Passing coordinator

The [passing coordinator](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing_coordinator.h) runs that geometry as a plan lifecycle for applications that need no factory rules. Each step the caller hands it every mover as a `PassingMover`: a body, a route heading (length one or zero), a destination and a state. *Free* follows its own route and may join and keep a plan; only a free mover with a nonzero heading joins a new one. *Busy* moves under another control, *standing* stands still for now and blocks a remaining leg it stands on whatever the priority, and *absent* does not exist in this step, such as an empty slot of a pool, so indices stay stable. A plan whose participant is no longer free ends at once as `unavailable`.

Any shape takes part through its footprint, the axis-aligned box around its bounds centered on its position. The coordinator forms plans between oncoming movers whose headings bring them into contact, nearest in time first, looking far enough ahead for two lane changes before they meet. It asks the caller to approve each leg against the world (`PassingLaneCheck`; an empty function approves all), and itself checks the legs against third movers and the space older plans reserved: plans never share swept space.

*Who passes:* within a plan neither participant yields to the other. Movers are taken in index order, each with its oncoming partners nearest in time first, and the first candidate whose legs pass every check is the plan: its side, then its shift, decides which lane each takes. Both drive to their entries at once, each on its own side of the divider, and cross once both stand there. Waiting is only ever for a third mover.

It guards every plan with a `PassingLaneGuard`: a participant waits at its braking point while a mover with priority is predicted in its lane ahead, and resumes after the lane stayed clear for `resume_steps`. A plan yields to movers in no plan and to the participants of older plans. *Why the braking point:* within the braking distance the lane reserves, the stop needs no more than the acceleration limit and the participant does not overshoot.

```mermaid
sequenceDiagram
    participant C as Caller
    participant P as PassingCoordinator
    participant G as PassingLaneGuard
    C->>P: step(movers, settings, lanes_clear)
    P->>P: validate every input, else throw before any change
    loop each plan, oldest first
        P->>G: inspect neighbors ahead on the remaining legs
        G-->>P: clear, crossing or blocking
        P->>P: wait, resume, or end the plan
    end
    loop oncoming pairs, nearest in time first
        P->>C: lanes_clear(mover, from, to, half_extents) per leg
        C-->>P: approved or not
        P->>P: form the plan if third movers and older plans leave room
    end
    P-->>C: events: ended and crossing first, then formed
    C->>P: target(mover) for each participant
```

*Takeaway:* the caller only approves legs against its world and steers to `target()`; the coordinator owns plans, waits and timing.

Plan ids start at 1 for a coordinator's first plan and increase; `plans()` lists the active ones oldest first, and events come in the order the coordinator made them (`clear()` cancels in plan order). A plan ends as `completed` (both reached their exits), `unavailable`, `obstructed` (a stationary mover stands on a remaining leg, an oncoming one drives into the lane, or a wait lasted `timeout_steps`), `no_progress` (the participants' summed distance to their targets did not fall `progress_distance` below its best for `timeout_steps`), or `cancelled` by `cancel()` or `clear()`. A plan that failed keeps its pair out of new plans for `retry_steps`, so they do not thrash; after a completed or cancelled one they may pass the next oncoming mover at once, since waiting would only let it come too close for a plan.

`clear()`, an absent mover and `cancel()` drop a retry delay, so a new occupant of an index starts afresh. Times are in steps and velocities in world units per step; every value of `PassingCoordination` is the caller's tuning, with no defaults: `arrival_distance` (a participant within it of its target and slower than `stop_speed` has arrived), `stop_speed` (per step), `timeout_steps` and `progress_distance` are positive. `progress_distance` is a distance, not a share of the speed per step, so a caller with a finer step keeps the same threshold. The caller steers each participant to `target()` (its braking point while it waits, else its entry and, once crossing, its exit) and plans its route again after the plan ends.

Demo, Dotio and i4sim use it; i4sim maps its factory states to `PassingMoverState` and keeps its traffic controls and event log around it. [ADR 0017](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0017-passing-coordinator), [ADR 0018](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0018-stall-remedies-in-the-engine)

**Throws and edge cases**

- `step` throws `std::invalid_argument` before changing anything for invalid settings, or for a mover with an invalid body (also an absent one), a nonfinite destination, a heading whose length is not one or zero within 0.001, or a state outside `PassingMoverState`. Nothing after that check throws.
- A guard or lane query wider than the spatial grid answers cheaply (4,096 cells), or a footprint beyond 10^8 grid cells from the origin, scans the footprints one by one instead, so no query throws. *Why the grid's cell is near the largest footprint, or an eighth of the formation range when that is longer:* a formation query then visits a few cells at any scale, without returning every mover of a dense crowd, where a range set by slow braking (speed²/acceleration) would span more cells than the grid allows.
- `PassingLaneGuard`'s constructor needs an axis-aligned box with finite position, velocity and extent and throws for an invalid `PassingPrediction` (positive finite speed and acceleration, a nonnegative horizon and a positive sample interval in whole time units).
- `passing_conflict_time` needs headings of length one or zero, a finite positive speed and a finite nonnegative horizon and gap.
- Mover indices are positions in the step's span. A caller that renumbers its movers calls `clear()` first; one with a pool marks empty slots absent and cancels a slot's plan when a new occupant takes it. Results are deterministic for the same inputs; the coordinator is not thread-safe. `store_state` and `restore_state` keep what changes while running, not the rules.

## Moving the origin

Far from the origin floats step coarsely: at 32,768 units by 1/256 of a unit, more than a contact slop. A caller with a floating origin, such as Demo's terrain, therefore simulates near an origin of its own and moves that origin by whole chunks as the view travels: every point it keeps then moves by `offset`, the old origin minus the new one. The two parts here that keep world points across steps move theirs with `translate(offset)`:

| Part | What moves | What stays |
| --- | --- | --- |
| `PassingCoordinator` | Each lane's entry and exit, the space each plan reserved, each participant's braking point | Plan ids, mover indices, the waits and progress counters, the retry delays and the step count; no plan ends and no event is reported |
| `RouteFollower` | The goal and every waypoint | `following()`, `replan_in()` and the settings; a follower that follows nothing does nothing |

The contract is the same for both. Each point becomes `point + offset` in one addition, so it rounds at most once, and a sum that is a float is exact. A component of the offset that is exactly zero leaves that coordinate alone, bit for bit, since −0 + 0 is +0: a rebase along one axis keeps the other, and a zero offset changes nothing. A nonfinite offset throws `std::invalid_argument` before anything changes, and nothing else throws; a sum beyond the float range becomes infinite, so the caller keeps its world within range.

*Why exactness matters:* translation then commutes with the next step. A coordinator moved after any step, whose caller from then on passes its movers moved too (position and destination plus `offset`, heading and velocity unchanged), gives every later event, target and plan bit for bit as one that ran in the moved frame from the start, whenever every moved value is exact: each sum a float, and the points the other coordinator computed this one's plus `offset`, as on a grid coarse enough that no coordinate rounds in either frame. A follower moved mid-trip and then advanced or replanned in the moved frame likewise follows as one given everything in that frame, with the same replan timing. A chunk of 32 units is a power of two, so a move by whole chunks keeps every point that lies on a coarse enough grid exact.

`World` has no `translate`: the caller sets its bodies' positions, and the world rebuilds the index of its fixed bodies when one changes. A point the caller keeps elsewhere, such as an agent's home, is the caller's to move.

## Stall detection

[stall_detector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/stall_detector.h) provides `StallDetector` in `Kinetra::Simulation`, beside the passing coordinator. After each step the caller supplies its movers (`StallMover`), each with:

- its body, a `ValidBody`, also for an absent mover;
- the point it heads for now, such as the next waypoint: its *leg* runs from the body's position to this point;
- its goal, the final destination of the trip;
- the consecutive steps it went without progress, as the caller measures progress, zero after a step with progress;
- a state: *observed* (follows its own route and is watched; to others a moving neighbor that can oppose or push), *busy* (under another control, such as a wait or a passing plan; to others a moving neighbor, never an opposing one), *standing* (parked or held; a stationary blocker on another's leg) or *absent* (no neighbor at all, such as an empty slot of a pool).

Lengths are in world units and velocities in world units per step. A mover's footprint is the box around its bounds, centered on its position, as for passing.

**The observation.** The detector watches a mover that is observed and has gone at least a step without progress. Within an observation it sets an axis once the mover has moved `excursion` from its anchor, counts a reversal when the mover backs up `excursion` from its farthest point along the axis, and takes a new axis after a sideways excursion. An observation starts afresh when the mover is not watched, its goal changes, or its count does not grow, so a caller may restart its count and count the next step at once.

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Observing: watched, anchored at the mover
    Observing --> Observing: goal changed or count did not grow, anchor again
    Observing --> Episode: observed steps reach threshold_steps, event started
    Episode --> Observing: goal changed or count did not grow, event ended
    Episode --> Idle: no longer watched, event ended
    Observing --> Idle: no longer watched
```

*Takeaway:* an episode lasts exactly as long as one unbroken observation past the threshold, and keeps the diagnosis it started with.

**The diagnosis.** When an episode starts it takes the first evidence that applies, in this order:

- a standing mover on the mover's leg within reach, wherever it lies in mover order, is a *stationary blocker*;
- an observed mover blocks the leg, and the mover blocks its leg in turn, on legs at more than the tuned angle, with neither making headway along its own leg: an *opposing mover*; *why along the leg:* reciprocal avoidance can keep a pair moving sideways in place;
- the mover backs away from its target faster than `stop_speed` while a moving neighbor ahead, within reach, drives at it faster than `stop_speed`: *pushed back*; a mover near its goal can be pushed away by a neighbor whose route runs through its place, both creeping, so neither stands nor opposes;
- at least `oscillation_reversals` reversals: *oscillating*;
- otherwise *unknown*.

*Within reach* is the part of the leg the mover can cover before it reacts and stops: twice its half diagonal plus `lookahead`, its footprint grown by `clearance`. A neighbor on a later leg may have left by the time the mover gets there. `StallDiagnosis` keeps the reason, the step it was found (`detected_at`) and the blocker's index. The episode ends, with an event, when the observation starts afresh; a span shorter than the last step's ends the episodes of the indices it leaves out, first.

**Tuning.** `StallObservation` is in world units and steps, with no defaults: `threshold_steps`, `excursion` and `oscillation_reversals` positive; `lookahead` and `clearance` nonnegative; `stop_speed` positive (the speed along a leg at or below which a mover makes no headway, and the backward speed above which it is pushed back); `opposing_cosine` in (−1, 0); `pushing_reach` positive, in multiples of the two half extents' lengths combined; `ahead_cosine` in [0, 1), the angle off the leg within which a pusher lies ahead.

**Only progress, most steps.** Until an episode starts, the detector reads of a mover only its position, goal, count and state. A caller with many movers passes those as `StallProgress` every step, with a function (`StallMovers`) that returns the movers in full: the detector calls it once, only in a step in which an episode starts, before it changes anything, and checks that the movers match the progress. *Why:* computing every footprint is most of a diagnosis's cost, and almost no step starts one. i4sim fills its movers' bodies and targets this way only in those few steps. A caller that has its movers in full passes them as before. A caller whose movers only move keeps last step's entries and moves each body with `ValidBody::move_to()`, which checks only the motion.

The detector changes no motion; the remedies decide what to do with an episode ([ADR 0018](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0018-stall-remedies-in-the-engine)). `pushing_neighbor()` is the push test on its own (`pushing_neighbors()` for every mover at once, validating once), `opposing_neighbor()` the head-on test, and `validate()` the input check the detector and the right of way share.

**Throws and edge cases**

- `validate()` throws `std::invalid_argument` for settings outside their ranges, or a mover with a nonfinite target or destination or a state outside `StallMoverState`; bodies are valid by their type.
- `observe(progress, settings, movers, now)` throws before changing anything for invalid settings, progress with a nonfinite position or destination or an unknown state, an empty `movers`, movers that `validate()` rejects or that do not match the progress; an exception from `movers` passes through, also before anything changes. The span it returns must stay valid until `observe()` returns.
- `observe(movers, settings, now)` throws for what `validate()` rejects, also in a step in which no episode starts.
- `pushing_neighbor()`, `opposing_neighbor()` and `clearing_direction()` throw as `validate()` does, and `std::out_of_range` for an index outside the movers. They name the first neighbor in mover order, or nothing.
- `clear()` ends every observation without events, for a caller that renumbers its movers. Results are deterministic; the detector is not thread-safe.

### Waiting by displacement

[progress_windows.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/progress_windows.h) provides `ProgressWindows`, beside the stall detector: a measure of waiting that holds at every step. After each tick the caller gives each agent's position, its destination and whether it expects the agent to progress (i4sim: an active goal, not held, not yet within the arrival distance), with the simulated time `now` in seconds, computed as `tick / rate` and not summed step by step, so that a boundary falls on the tick it should.

Time is cut into windows `[k × window, (k + 1) × window)`. A window opens at the first observation at or after its start and closes at the first at or after its end, so a step that does not divide the window gives windows a tick longer or shorter. A time within a billionth of a window of a boundary counts as on it: `0.3 / 0.1` is 2.9999999999999996 in doubles, which would move the boundary a tick. The tolerance lies far below one tick at any rate a simulation runs, and far above the rounding of a run of 10^6 windows.

A window counts as waiting for an agent when, at every observation from its opening to before its close, the agent expected progress and kept the destination it had at the opening, and its position at the close lies within `distance` of its position at the opening. *Net displacement, not path length:* an oscillation in place waits, at 200 and at 3,200 steps per second alike, where a measure of one tick's speed sees it move. A window whose conditions break partway does not count, so a wait shorter than a window is not seen, and neither is a window already open when the agent's observation began.

`waiting_windows(agent)` counts an agent's windows, `current_waiting_windows(agent)` the consecutive ones up to the last closed (its wait is this times the window), and `total_waiting_windows()` and `waiting_seconds()` (agent-seconds) every agent ever observed. A span shorter than the last ends the observation of the indices it leaves out, and an index that comes back starts afresh with zero counts; the totals keep every window. `clear()` resets all, as a new instance. The window and the distance are the caller's (i4sim: 0.1 s and 1 mm) ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation#the-waiting-measure)).

**Throws and edge cases**

- The constructor throws `std::invalid_argument` unless `window` is positive and finite and `distance` nonnegative and finite.
- `observe` throws before changing anything for a nonfinite or decreasing `now` and for a sample with a nonfinite position or destination.
- A copy observes on independently; the object is not thread-safe.

## Right of way

[right_of_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/right_of_way.h) provides `RightOfWay`, a temporary motion fallback for a mover that a neighbor keeps from its goal: one that a neighbor pushes back, or one of two that stand head-on. Each step the caller passes the movers as for the stall detector, with the same tuning and a window in steps (`RightOfWaySettings::window_steps`, positive, no default).

- An observed mover whose steps without progress reach the detector's threshold gets the right of way until the window has passed when `pushing_neighbor()` finds it pushed back, or else when `opposing_neighbor()` finds a neighbor opposing it head-on. Of a head-on pair the first to reach the threshold gets it, and the first in mover order when both do in one step. `grant()` names the neighbor and the reason, `pushed_back` or `opposing_mover`; so do the `granted` events.
- It loses it earlier when its goal changes, or when it is no longer observed: it arrived, stopped, came under another control or is absent, or a shorter span leaves it out.
- When its window passes while it is still stalled and pushed, it gets a new one in the same step. A head-on pair takes turns instead: the holder whose window passed gets none in that step, so its neighbor, if still stalled and head-on, gets the next one.
- The neighbor a right of way names never holds one itself: a mover gets none while the neighbor it stalls against holds one, or while a right of way names it, so a holder and its neighbor never each wait for the other to make room. Two holders that do not name each other can still meet.

*Why the push test first:* a head-on pair is rare and its test sweeps both legs, so only a stalled mover that no neighbor pushes takes it. `step()` first ends the rights of way whose window passed, whose goal changed or whose mover is no longer observed, then grants new ones; the events come in that order, each part in mover order. The fallback changes no motion and measures no progress itself. The caller keeps steering a holder at its target, and stops counting on it to make room. i4sim passes it to its other movers as a fixed body: under reciprocal avoidance they take the whole avoidance instead of half, and under its seek-and-avoid steering they avoid it as a standing body. The holder still avoids them itself.

That is enough for a pusher, which drives on past the holder, but not for a head-on pair: a neighbor that avoids a fixed body nose to nose only stops. `clearing_direction()` gives the neighbor of a head-on holder a way out: across the holder's leg to the side it lies on, and back along the leg as much, until it no longer blocks the leg within reach. On the leg's axis it steps to its right as it faces the holder, the side on which `avoid_collisions()` passes. *Why back as well:* it gives room to turn aside, where a step straight across stopped against a third mover or a wall more often. It is nothing for a holder at its target or one mover given twice.

i4sim steers the neighbor at a point ahead in that direction while the right of way lasts and the neighbor blocks the leg, then lets it go on along its route ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-29-i4sim-head-on-standstills)). The window is the caller's tuning; i4sim's 480 ticks were measured against shorter windows and against a return as soon as progress resumes, which did worse than no fallback ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-27-stall-remedies-in-the-engine)).

**Throws and edge cases**

- `step()` throws `std::invalid_argument` before changing anything for a zero window or for what `validate()` rejects; nothing after that check throws.
- A window that would run past the clock's range lasts to its end instead of wrapping.
- `clear()` ends every right of way without events, for a caller that renumbers its movers. Results are deterministic for the same inputs; the object is not thread-safe.

## Making way

[make_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/make_way.h) provides `MakeWay` for applications that can temporarily move a blocking neighbor. On each step it advances existing trips first, then considers current stall episodes, each in mover order. It tries a checked alternate route for the beneficiary before asking the neighbor to move: even a neighbor that cannot yield may leave an alternate route. If the neighbor can yield, it chooses the nearest checked refuge that also opens a checked route for the beneficiary; the application's order of refuges breaks ties. The limits on unsuccessful searches (`retry_steps` between them, at most `max_searches`) apply to the current stall episode.

The yielding neighbor drives to the refuge, waits for the beneficiary to clear its home, then returns by a checked route. A request ends as `cleared`, `cancelled` (a changed goal, a hold, a disabled policy or a participant withdrew), `timed_out` (the beneficiary still needed the space after `timeout_steps`) or `obstructed` (the checked yielding route became unavailable). *Why a deadline releases the home:* an expired or invalidated request cannot keep home reserved for the beneficiary forever; the route planner still checks the current footprint. An obstruction can stop the yielding mover, braking in place without releasing its goal, while the engine keeps checking for a return. Each request reports its outcome once, which can be earlier than the actual return; a blocker within `home_tolerance` of home has returned.

The application implements `MakeWayWorld`: live mover state (`MakeWayMotion`: idle, moving, held, unreachable, a hold taking priority; its reserved home; whether its goal still belongs to `MakeWay`), the stall episode and blocker of each mover, refuge positions, checked routes per purpose (beneficiary or yielding, each with its own clearance rules), and the commands `assign`, `brake` and `returned`, with events reported synchronously in order. Queries read live state, so an earlier command in a step can affect a later request; `route()` returns an empty route where none is available, and `assign` installs only a nonempty one and must update `mover()` before it returns; no callback may reenter `MakeWay`, and `MakeWay` keeps no view or result of a callback past the `step()` call. Positions and routes share the world units.

It decides which neighbors can yield and which traffic reservations each route respects. i4sim keeps products, queue positions and parking reservations in the factory ([ADR 0018](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0018-stall-remedies-in-the-engine)).

**Throws and edge cases**

- `step(world, count, now, enabled, settings)` throws `std::invalid_argument` before any state change for invalid settings: step counts and the search limit must be positive, and `home_tolerance` finite and positive. `now` is the caller's monotonically increasing step index.
- Indices identify the same movers across steps; those a smaller `count` leaves out cancel their requests. Disabling the policy stops new requests and lets existing trips return.
- `clear()` forgets all trips and searches; the caller resets any goal it assigned from them, and calls it before reusing indices or resetting its clock. Concurrent calls need external synchronization.

## Stored state

`PassingCoordinator`, `StallDetector`, `ProgressWindows`, `RightOfWay` and `MakeWay` write the state that changes while running with `store_state(StateWriter&)`; `restore_state(StateReader&)` reads it into an object built with the same rules, after which it behaves as the stored one did. The rules it was built with are not part of the text. `restore_state` throws `std::runtime_error` for text `store_state` did not write. `SteeringForces` (of `priority_steer`) stores and restores every field the same way.

## Traffic admission

[traffic.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/traffic.h) provides `TrafficGate` in
`Kinetra::Simulation`, independently of geometry and steering. Call `update` once
per control step with complete unique-ID request and physical-occupancy snapshots
for one exclusive conflict zone. New requests join in stable ID order; existing
requests keep their FIFO turn. The admitted request persists until cancelled.
Physical occupancy takes precedence over the queue, even if an occupant cancels
its request, stops, or is absent from the request set. Multiple occupants report
`occupied_conflict` and admit nobody; applications must still permit occupants to
leave. `waiting` counts requesting agents other than the admitted agent.

The three-argument `update(requests, occupants, ineligible)` overload permits
application-owned readiness checks, such as exit clearance. Ineligible IDs must be
unique members of `requests`; they keep their tickets while new admission selects
the oldest eligible request. An existing admission remains valid even if later
marked ineligible. This avoids revoking a grant during approach; the application
must retain any space reserved for that grant until it is safely released. With
all requests ineligible and no occupant/grant, admission is empty. The
two-argument overload treats every request as eligible.

No timer revokes an approaching grant. Cancel only when the agent can safely stop
outside the zone. Fair progress depends on admitted agents eventually clearing it.
Applications own zone discovery, safe stopping lines, exit availability, stalled
occupants, multi-zone dependencies and deadlock recovery. `clear` resets logical
state when the caller deliberately disables or replaces the policy; it does not
move bodies. Duplicate IDs throw before changing queue state. See
[ADR 0012](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0012-traffic-admission) and the
[traffic tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/traffic_tests.cpp).

## Weighted grids and priority steering

`WeightedGrid` is eight-neighbor A* over rectangular cells with nonnegative congestion weights. Positions are in the caller's world units with the grid's corner at (0, 0); cell ids are row-major, `y * width() + x`. The constructor covers the world with whole cells and drops a partial last row or column; every cell starts free with weight zero. `block()` changes topology; `weights()` replaces the whole cost array at once. An edge costs its physical length times one plus the weight of the cell it enters, and the heuristic is the Euclidean distance. A diagonal move needs both side cells free, so no route cuts a blocked corner. Free endpoints keep their exact coordinates; an unreachable or blocked endpoint gives an empty path. The caller supplies occupancy and the retry policy.

`search(start, accept, enter, half_extents)` looks for a cell with a property (cover, a free spot, an exit) instead of a known goal. With the same moves and costs but no heuristic (Dijkstra), it offers each reachable cell once to `accept`, the start's own cell first and then in nondecreasing route cost, and returns the route to the center of the first cell `accept` takes; `enter` limits the cells a route may enter. Because the order is fixed, an `accept` that counts the cells it is offered is well defined (Kinetra-Lab's Dotio skips a number of hidden cells before it takes a shelter).

`path(start, goal, half_extents)` optionally checks every endpoint and swept link against an axis-aligned rectangular footprint; the default zero footprint plans for a point. `clear(start, goal, half_extents)` exposes the same predicate: true when the rectangle moving from start to goal stays inside the grid and enters no blocked cell. Touching a surface is permitted. Exact endpoints are used when checking the first and last link.

`any_angle_path(start, goal, options)` is Theta* on the same moves: a cell may instead be reached straight from its predecessor's predecessor where that leg is in sight, that is clear for the footprint grown by `AnyAngleOptions::clearance` and overlapping no cell the caller's `forbidden(cell, from, to)` takes. A zero `half_extents` is a point; the clearance keeps a leg in sight that distance from blocked cells and from the grid's edge, and applies to legs in sight only; an empty `forbidden` forbids no cell. A move to a neighboring cell is still taken as `path()` takes it. Such a leg costs its length in each cell its line crosses times one plus that cell's weight: the line is cut at every column and row border, and each piece is weighed by the cell that holds its middle, so a line along a border counts the cell on one side.

A leg wins a tie with the moves it replaces, within a share of 1e-9 of their cost, so a straight run of cells leaves no waypoint at each center although rounding makes the two differ in their last bits.

*Why a hook:* a game rule, such as i4sim's lanes that keep a leg off a place it does not end at, decides which legs are in sight; the grid offers the cells and the leg. Without weights the route is never longer than `path()`'s, but for rounding; with no leg in sight it is `path()`'s route. `borders()` merges contiguous collinear edges of the free-cell union, outer boundaries included, so raster seams do not show up as corners in steering and contact geometry. `cell_size()` returns the cell size the grid was built with, with its bits.

**Throws and edge cases**

- The constructor throws `std::invalid_argument` for nonfinite or nonpositive sizes, a world smaller than one cell, more than 100,000 cells along an axis or more than a million cells.
- `cell(position)` returns -1 outside the grid or for a nonfinite position. `center`, `block` and `weight` throw `std::out_of_range` for an invalid id; `blocked` counts an id outside the grid as blocked.
- `weights(values)` throws `std::invalid_argument` and keeps the old weights unless there is one finite nonnegative value per cell.
- `clear` throws for nonfinite points or negative half extents; `path` and `search` throw for negative half extents, and `any_angle_path` for negative or nonfinite half extents or clearance. `path` is empty when an endpoint is nonfinite, blocked or outside the grid, and `any_angle_path` exactly when `path` is.
- `search` always admits the start's own cell, and returns only its center when that cell is accepted. It is empty when the start is nonfinite, blocked or outside the grid, or no reachable admitted cell is accepted. Its predicates, like `forbidden`, may be called any number of times and must not change the grid.

[box_route.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/box_route.h) takes a box's grid route around other axis-aligned boxes that stand on the grid, which the grid does not know ([how it works](Engine-simulation#routes-of-a-box-among-boxes)). `route_around_boxes(grid, start, route, obstacles, options)` returns `route` with its bits when each leg from `start` is clear: `grid.clear()` for `BoxRouteOptions::half_extents`, and no obstacle overlapped by the box swept along it grown by `clearance` (`swept_box_overlaps`). Otherwise it returns the shortest clear path from `start` to the last waypoint through the waypoints and the clear corners of the obstacles near the route, `corner_margin` beyond touching each, or an empty route when there is none or the corners bring the nodes above `max_nodes`.

`shortest_clear_path(nodes, clear)` is that search for any edge test: Dijkstra over the dense graph from `nodes[0]` to `nodes[1]`, asking `clear` only about edges that would improve. `fitting_point(grid, target, half_extents)` returns the point of the target's cell nearest to it where the box stands clear, moving each coordinate at most into the cell, or none. The three throw `std::invalid_argument` for nonfinite points or nodes and for nonfinite or negative sizes; the obstacles are not validated, and only their position and half extents are read.

[`route_target(position, route, grid, options)`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/weighted_grid.h) skips a prefix of raster waypoints as the next point becomes visible, and keeps the exact final waypoint; it returns `position` for an empty route. `GridRouteOptions::half_extents` sets the footprint for every clearance check, and `GridRouteOptions::lookahead` the distance budget in grid world units for a visible point past an upcoming corner; zero still skips visible waypoints without looking past a corner. Shortcuts use geometric clearance only (`grid.clear`): weights and search predicates do not constrain them, so follow the original waypoints where congestion or admission rules must.

The follower checks a straight run with one sweep, since a clear sweep to the end of a run covers the shorter sweeps on that ray. Waypoints count as on the ray only exactly, by the cross product in double (`Predicates::filtered`, the default) or by `orient2d` (`GridRouteOptions::predicates`), since an angular tolerance could group a waypoint on the other side of an obstacle; each must also lie in a free cell, even where a point sweep only touches a corner. Order is kept when that sweep is blocked or the route turns. The caller supplies a route in grid coordinates whose leading waypoint is reachable, and decides when to replan if the raster changes. It throws `std::invalid_argument` for a nonfinite position, nonfinite or negative option values or an unknown `Predicates` value, before erasing any waypoint.

`priority_steer` accepts axis-aligned boxes and axis-aligned border segments. It returns overlap, predictive and seek forces plus capped acceleration. Immediate overlap recovery precedes prediction and arrival; `overlap_recovery` returns that recovery force alone, for a caller that steers by other means. `constrain_borders` then limits normal velocity toward wall segments, expanded by the footprint with finite end caps, while preserving feasible tangential steering and braking: the acceleration budget left after the normal braking goes to the tangent and the goal. This function can also constrain another steering profile. It assumes one semi-implicit integration step per call. Its stopping bound includes the next step's travel; lookahead provides additional damping. Only penetration requests a smooth bounded outward recovery, so a stationary body touching a wall, such as one parked on its goal, is not repelled; the outward request grows continuously from zero at a depth of zero.

Beside the end of a segment, the face the body would reach last at its current velocity applies, as in a swept-box test, so a body sliding flush along one wall passes the convex corner where another wall begins; the larger gap alone braked that slide where both gaps were zero. A face counts as reached only within `max_speed / max_acceleration + border_lookahead`, the time to brake from full speed plus the lookahead; when neither face is, the larger gap decides, so a residual drift toward a far face cannot brake a move along the other (a body at rest 3 units beside a wall's end stayed braked by it). "Far" means farther than the horizon times the drift: a body resting closer to the face, about 1.6e-4 for a drift of 3e-5 at i4sim's settings, still gets the old choice, and at large coordinates, where a float cannot absorb the drift, it stays braked.

`border_distance` and `border_strength` tune penetration recovery; `border_lookahead` tunes inward approach speed. Conflicting constraints in overlaps receive bounded recovery, not a collision-free guarantee: where two bounds on one axis cannot both hold, the midpoint between them is taken, so the result depends neither on segment order nor on a sum of unbounded reactions. `SteeringForces::border` reports the applied acceleration correction (at most twice the acceleration cap), not an unbounded inverse-square diagnostic force. Arrival can be disabled at intermediate waypoints.

The caller supplies settings for its distance and time scales, including border recovery, arrival and prediction. Two of them default to 1 for a caller whose step never changes: `response_time`, the time units in which seek closes the gap to the wanted velocity, and `push_acceleration`, the acceleration of one full predictive or collision push, which `overlap_recovery` takes as an argument. A caller with a step of adjustable length converts them with its speeds, or a finer step makes seek stiffer and every push the full force. Caller-owned integration and clock must use consistent units. Neighbor spans exclude the agent. Coincident bodies receive a finite separating force. Unsupported rotated/circular bodies and invalid settings throw, among them a prediction of more than `longest_prediction_steps` (1024) steps, the limit that `tangent_steer`'s horizon shares; a caller whose horizon is fixed in seconds therefore steps at most 1024 times per horizon.

`tangent_steer` is experimental tangent/spring local steering translated from i4sim. It returns bounded acceleration with explicit speed, force and horizon, a response time that defaults to one step, as `PrioritySteering::response_time` does, and its tuning in world units in `TangentSteering` (push gain 0.1 per unit, degenerate distance 0.00001, least slowing radius 0.01, below which the slowing radius, otherwise 0.9 times the bounding radius, never falls; the degenerate distance a rounding guard that `ToleranceMode::relative` derives from the positions and radii: 64 float epsilons of them, the largest power of two within the absolute default, which is 84 epsilons in a scene of about a unit); callers keep integration and boundary/contact handling. It is not a collision-free velocity solver.

`priority_steer` and `tangent_steer` accept at most `longest_prediction_steps`, 1024 steps of prediction: a caller with a horizon in seconds needs `horizon × steps per second`, so 1024 steps of a 0.16 s horizon allow 6,400 steps per second. A neighbor costs prediction work only when near enough to meet the agent within the horizon, and then in proportion to the steps. Every float of `PrioritySteering` must be finite and positive, and `prediction_steps` lie in [0, 1024].

A passing target can feed any solver through a caller adapter. The solvers keep their own footprint models and diagnostics, so an application can combine overlap correction or border constraints with another controller. See [ADR 0011](https://github.com/SMB-M87/Kinetra/wiki/2026-11-15-decision-0011-weighted-navigation-and-priority-steering) and [weighted navigation tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/weighted_navigation_tests.cpp).

## Flow fields and slot tracking

[`DistanceField`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/distance_field.h) gives the travel time to a goal from every cell of a `WeightedGrid`, and its descent as a flow field: an agent that steers along `direction()` descends to the goal without a route of its own, so one field serves every agent heading for that goal. It is built from a grid, a goal and optional half extents, and copies what it needs, so it does not follow later changes of the grid; a caller rebuilds it when the grid changes. Fields per goal, their lifetime and the last metre by route are the caller's. *When to use which:* a path per mover (`Navigation` or `WeightedGrid::path`) where each mover has its own goal; a `WeightedGrid` where congestion weights, a box footprint or a search for a cell with a property matter; a field where many movers share one goal or a group of goals, since one march then replaces a search per mover.

It marches from the goal outwards (fast marching), solving the eikonal equation |∇T| = 1 + weight on the cell centers by first-order upwind differences over the four side neighbors, cells settled in order of time with ties by the lower cell id. `time(cell)` is in the grid's world units of length times one plus weight, the cost of `path()` for a route entering that cell. It is never above the cost of the route of side moves, equal to `path()`'s cost along a row or column of equal weights from a goal at a cell center, and elsewhere follows the straight line where the eight-neighbor route zigzags.

A cell is reachable when its center is clear for the footprint and a chain of clear moves between side neighbors joins it to the goal's cell, whose center the footprint reaches straight from the goal; the goal's cell starts at its distance from the goal times one plus its weight. `direction(position)` is a unit vector: straight at the goal in the goal's cell, and elsewhere the descent −∇T, bilinear between the four nearest cell centers that the position's cell joins by a clear move (a diagonal one through both side neighbors), each the upwind difference towards its lower side neighbor on each axis.

*Why the descent keeps out of cells it does not join:* a bilinear blend near a wall corner points into the corner cell, and on a ridge between two valleys the upwind differences of two cells point at each other. So a component towards a side neighbor the cell does not join goes, and of a diagonal towards a corner cell that is not joined or not lower only the larger component stays (x on a tie). A step shorter than a cell then never enters a cell the position's cell does not join, and on the tests' random grids every descent reaches the goal ([paths design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-paths-smoothing#flow-fields-for-crowds)).

With a list of goals (`DistanceField(grid, goals, half_extents)`) the field marches from all of them at once: every usable goal starts its cell at its distance from the center (the least where goals share a cell, the first goal on a tie), and each cell is settled from the goal nearest in travel time, so one field leads a crowd heading for a group of goals to the nearest of them and spreads it over the group. A cell's time is at most the least of the goals' own fields, and equal to it except where its upwind step takes one neighbor from each of two goals' basins, which lowers it by less than one cell's step times its slowness (half a cell at most on the tests' random grids); along a row it is that least exactly. One goal in a list marches as the constructor of one goal, bit for bit.

**Throws and edge cases**

- Both constructors throw `std::invalid_argument` for negative or nonfinite half extents. A goal that is nonfinite, outside the grid or not clear for the footprint reaches nothing; with a list, nothing is reachable when no goal is usable.
- `time(cell)` is infinity where the cell is unreachable or outside the grid; `reachable(cell)` is false for an id outside the grid.
- `direction(position)` is zero at the goal and where the position is nonfinite, outside the grid or in an unreachable cell. In a goal's cell shared by several goals it points at the goal that started the cell.
- `goal()` is the goal passed, or the first of the goals; the origin without one. `width()` and `height()` are the grid's.
- The same grid and goals, in the same order, give the same field bit for bit.

[`track_slot`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/slot_tracking.h) gives the velocity of an agent that holds a slot of a moving formation: the slot's velocity plus `SlotTracking::gain` (2 per second by default) times the offset from the agent to the slot, capped at `SlotTracking::max_speed` (1 by default). Where the slot moves slower than the cap, the offset decays as exp(−gain t) and the agent then moves with the slot. It throws `std::invalid_argument` for nonfinite input or a negative gain or top speed. The slots, their velocities and the assignment of agents to them are the caller's, for example by `min_cost_assignment` on squared distances.

*Why the slot's velocity:* a leg to a point ahead of the slot lags behind a turning formation; with the slot's own velocity fed forward, the offset closes at the gain's rate and stays at the explicit step's error ([paths design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-paths-smoothing#fleets-slots)).

## Flocking

[`flock_forces`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/flocking.h) gives Reynolds' three flocking rules (1987, 1999) as steering forces for one boid among `mates`, each the desired velocity minus the boid's own, capped at `FlockSettings::max_acceleration`. A mate counts when its squared distance is positive and at most `radius` squared; one at the boid's position, such as the boid itself, is skipped and never divided by.

- *Separation* aims at `max_speed` along S = Σ (p − m) / |p − m|² over the mates within `separation_radius`, so a nearer mate weighs more; zero when no mate is that close or S is zero.
- *Alignment* aims at `max_speed` along the mates' mean velocity, and is zero where that mean is zero: there is no heading to align to, so it does not brake.
- *Cohesion* is arrival at the mates' centroid c, slowing linearly over `radius`: (c − p) · `max_speed` / `radius`, at most `max_speed` since c lies within the radius.

A rule with no mate in its range is zero; `FlockForces` holds each rule capped and before its weight, and `acceleration`, the weighted sum (1.5, 1, 1 by default) capped at `max_acceleration`, zero without mates. `FlockSettings` is in world units and seconds, or any one set of units: `radius` positive, `separation_radius` within [0, `radius`] (zero turns separation off), the weights, `max_speed` and `max_acceleration` nonnegative, every value finite; both distances are inclusive. Settings outside these ranges or a nonfinite position, velocity or mate throw `std::invalid_argument`.

[`contain`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/flocking.h) keeps a body inside an `Aabb`: per axis, within `margin` of an edge or beyond it, the desired component is `max_speed` inward and the steering component the part of that the body's velocity lacks, never outward and never a brake on a body that moves inward at `max_speed` or faster. An axis farther than `margin` from both edges gives zero; within `margin` of both, in a box narrower than twice the margin, the lower edge wins. The whole is capped at `max_acceleration`. It throws `std::invalid_argument` for a nonfinite position or velocity, bounds that are not finite with `min` ≤ `max`, a `margin` that is not finite and positive, or a negative or nonfinite `max_speed` or `max_acceleration`.

Both use only +, −, ·, / and sqrt in one order over the mates as given, so an input gives the same bits on GCC, Clang and MinGW, while reordering `mates` can change the last bit of a sum; the [flocking tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/flocking_tests.cpp) hold recorded values. The mates, their search (a `PointIndex` or `SpatialGrid` query) and the integration are the caller's. Kinetra-Lab's Evo steers its Boids teacher by them (Kinetra-Lab#633).

## Occupancy raster

[`OccupancyRaster`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/occupancy_raster.h) owns a raster of walls and a `WeightedGrid` with one planning cell per raster cell, and keeps them in step: `set_cell(row, column, value)` writes the cell and blocks its planning cell when the value is nonzero (a wall), frees it otherwise, and `fill` writes every cell so. Routes therefore see the walls that `collide_grid` and `segment_grid` see through `view()`, a borrowed `CollisionGrid` whose origin is (0, 0), as the planner's is; the view is valid while the raster lives and is not moved from. `navigation()` is the planner itself. Kinetra-Lab's Dotio keeps its maze in one.

Cell (row, column) covers (column, row) · `cell_size` to one cell further, in the caller's world units, and its planning cell has the id `row * columns + column`. `revision()` counts the writes, one per cell written, so equal counts mean the same walls and a caller can keep a result computed from them, such as a failed search, until it changes.

**Throws and edge cases**

- The constructor throws `std::invalid_argument` for dimensions that are not positive, a cell size that is not finite and positive, and a size whose extent the planner would cover with fewer whole cells (15 cells of 0.3 cover 4.5, which is 14.99 cells in float), besides what `WeightedGrid`'s constructor rejects.
- `cell` and `set_cell` throw `std::out_of_range` outside the raster, before anything changes.

## Application policies

Applications own goal selection, the replanning schedule and arrival distance they give a `RouteFollower`, streamed obstacle residency and game-specific AI. Coordinate adapters and legacy graph representations belong to consumers rather than the engine.

## Verification

[Engine navigation tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/navigation_tests.cpp) compare Theta* with A* on 60 random scenes of circles and turned boxes (every leg clear, deterministic, shorter in some and never more than a percent longer) and check its departure and goal replacement against `path()`; the [weighted navigation tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/weighted_navigation_tests.cpp) do so on 200 random grids, with and without a footprint and clearance (never longer than A*, every leg clear, legs in sight clear for the grown footprint and past no forbidden cell), and check that with every cell forbidden it is A*'s route, with weights too.

They also exercise configurable geometry, exact endpoints, projection, invalid settings, a rejected rebuild that keeps the previous snapshot and NaN goals, and plan the same routes at three world scales, two of them away from the origin: around a box (by A*, to an occupied goal and from inside the envelope, which departs two grid steps), through a gap in a wall of more posts than an index without cells holds, along one row of 262,143 grid points and with a radius of 700 grid steps, the two settings that widen a sweep across the area most.

The [route follower tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/route_follower_tests.cpp) run at two world scales: every way a trip starts and ends, the replan time, both goal and both failed-plan policies, invalid input that changes nothing, and two followers written by hand, tick for tick on a real `Navigation` with `route_target`; and `translate` by 1,024 chunks of 32 east and 3 south, at five points of a trip and before replans under both goal policies, against a follower in the moved frame from the start, bit for bit, a follower without a trip or with a goal and no route, a zero offset and a rebase along one axis that keep a −0, a nonfinite one that changes nothing and an inexact one within half an ulp.

The [path smoothing tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/path_smoothing_tests.cpp) check the shortcut's run in sight, the corridor's loop cut and side cell, its portals, and the funnel against a brute-force shortest path through its portals on 400 random corridors; every method on 300 random `WeightedGrid` routes, with and without a footprint, and on `Navigation` routes among random boxes, with no blocked segment and the route's last waypoint kept; a spline span that leaves the clearance falling back alone; and routes scaled by 2^-3, 2 and 2^5 smoothing to the scaled path, bit for bit. Every fillet on those random routes turns on at least its radius away from the shortcut's corners; Chaikin's cuts stay inside their corners; a fillet swung into an obstacle falls back, one too wide for its legs stays sharp, and a kept corner whose run in is not clear undoes the cut before it.

Pure pursuit passes waypoints behind the mover within the look-ahead, scales bit for bit, and drives a follower along a filleted route around a wall to its goal, never farther than the look-ahead from the path.

The [convergence tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/convergence_tests.cpp) run `steer`'s two avoidances on encounters of i4sim-sized movers, a fixed box met frontally and grazing, a standing body and two movers head-on, at 200 to 1600 steps per second: the bounded escape never turns back to the other side between updates, keeps the clearance from a body that does not steer, and takes a path at 200 steps per second within 5.5 mm of the one at 1600. Beside a fixed neighbor whose widened bounds hold the goal, it never turns back where the escape does every update, and comes to rest in the same place at every step; in i4sim's corner between a neighbor above and a parked one beside, it closes in on neither and SAFETY STOP cuts none of its moves, whichever is listed first, where the escape runs into the neighbor above.

Flat against a wall between a standing neighbor and a parked one within the clearance, it comes free within 20 ms, over the standing one, closer to neither and uncut by SAFETY STOP; three crossings of two movers within each other's clearance pass without a turn back between updates, where the escape turns back more than 50 times; the time to pass and to come free is the same at 200 to 1600 steps per second within 10 ms; and between neighbors on every side within the clearance it stands. On i4sim's dumps of both faults, the mover within the clearance of the neighbor on its goal leaves it within 20 ms, closer to neither neighbor and uncut by SAFETY STOP, and the two dancing movers never turn back after their first correction and pass each other.

With its next waypoint within the widened bounds of a parked neighbor and given as a waypoint, i4sim's mover goes around that neighbor, passes the waypoint in 0.93 s and reaches its goal in 2.94 to 2.95 s at 200 to 1600 steps per second, never within the clearance and uncut by SAFETY STOP; given as its trip's end, the waypoint holds it at the edge as before. With one or two more parked neighbors, one of which holds the waypoint too, it passes the waypoint and reaches its goal on the same path, bit for bit, for every order of the neighbors at 200 to 1600 steps per second, never within the clearance and uncut by SAFETY STOP. On i4sim's state where the runs with the movers in either order parted, mover 0 steers alike for either order of its two neighbors, bit for bit.

Within the clearance of a neighbor that drives away, at 200 to 1600 steps per second, the mover never accelerates toward it, the gap never shrinks and it reaches its desired velocity within 50 ms, along its desired direction, also with a second neighbor within its clearance whose escape points toward the one driving away; that neighbor's acceleration never changes sign two updates running.

Implementation: [navigation.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/navigation.cpp), [path_smoothing.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/path_smoothing.cpp), [steering.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/steering.cpp).

The [weighted navigation tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/weighted_navigation_tests.cpp) also check passing candidate order and guard classification.

The [passing coordinator tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/passing_coordinator_tests.cpp) run plans through a minimal host at two world scales: completion without contact, the world check between sides, obstruction and the retry delay, waits for crossing traffic and a wait that outlasts the timeout, the priority between plans, participants that turn busy or standing, absent movers, the progress timeout, parallel plans, cancellation and the retry delays it drops, circle, polygon and rotated-box footprints, tuning whose slow braking widens the formation range, and queries far beyond the grid.

A host on a grid of 1/512 runs `translate` by 1,024 chunks of 32 east and 3 south against a coordinator in the moved frame from the start, comparing events, targets and plans bit for bit after every step: a head-on pair, a pair that waits for a crossing mover and resumes, a pair whose wait for a creeping one times out, after which the retry delay still holds it apart, and two pairs whose second plan forms around the space the first reserved, each moved before formation, while approaching, waiting, crossing and while the retry delay runs; a zero offset keeps a −0 in a lane, as a rebase along x does its y, a nonfinite one changes nothing and an inexact one rounds each point within half an ulp.

The [stall detector tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/stall_detector_tests.cpp) run at two world scales: the threshold and the end on progress, each reason and its order (a standing blocker before a push), what is no blocker or no push, a round blocker, oscillation, the restarts of an observation, absent movers, invalid input that changes nothing, progress that asks for the movers only in the steps the full movers start an episode in, and progress or movers that do not match it, which change nothing.

The [right-of-way tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/right_of_way_tests.cpp) run at two world scales: the grant at the threshold and the window, a new window at once for a mover still pushed, no grant below the threshold, without a push or for a mover not observed, the early end, the end on a new goal, no right of way for a holder's pusher or for a mover whose pusher holds one, a shorter span with its ends in mover order, the push test against the detector's reason and for every mover at once, and, at one scale, a window past the clock's end and invalid input that changes nothing.

The [make-way tests](https://github.com/SMB-M87/Kinetra/blob/main/tests/make_way_tests.cpp) cover alternate routes, refuge choice, the retry limit, the deadline and an obstructed or cancelled trip returning on a checked route.


