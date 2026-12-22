# Finding a route around walls

A mover wants to go from here to there, and walls stand in between. The planner lays a grid over the world, searches it for the shortest way, and pulls the result straight, so that the mover does not walk in steps of the grid. This page tells how that works, what the planner does when the start or the goal lies in a bad place, and which limits it has.

## Table of contents

- [A photograph of the world](#a-photograph-of-the-world)
- [From start to goal](#from-start-to-goal)
- [A start or a goal in a bad place](#a-start-or-a-goal-in-a-bad-place)
- [Routes at any angle](#routes-at-any-angle)
- [Checking a line yourself](#checking-a-line-yourself)
- [Scale and limits](#scale-and-limits)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## A photograph of the world

You give the planner a rectangle and the bodies that stand in it, and it takes a photograph: `Navigation::rebuild(bounds, obstacles)`. From then on every question is answered from that photograph. If a wall moves, nothing happens until you call `rebuild` again. The planner does not watch the world, and it does not plan again by itself when something starts to move.

In the photograph each grid point is free or blocked. The mover is a circle with a radius, and a point is free when that circle fits there. The planner also stores which neighboring points the circle can travel between, and which points belong to the same *region*, a part of the world you can walk through without leaving it.

A new planner has seen nothing, so every route fails until the first `rebuild`. A rebuild that is refused, for instance because a body is invalid, keeps the previous photograph: everything is checked before anything changes. The one exception is running out of memory.

Two numbers shape the grid, both given when you make the planner:

- the **resolution**, the distance between grid points: 1 world unit by default;
- the **radius** of the circle, called the *clearance envelope*: 0.85 by default.

Touching the envelope counts as blocked. The circle is also a careful guess for a mover that is not round, so the planner may refuse a gap that a narrow box could just pass.

## From start to goal

`path(start, goal)` returns the points to walk to, without the start itself. An empty list means there is no route. It is not an exception, because an unreachable goal is a normal thing in a game.

```mermaid
flowchart TD
    Bounds{"Start and goal inside the area?"} -->|no| Empty["Empty route"]
    Bounds -->|yes| StartClear{"Is the start clear?"}
    StartClear -->|no| Depart["Step out first,<br/>then plan from there"]
    Depart --> Route["The points to walk to"]
    Depart -->|no way out| Empty
    StartClear -->|yes| GoalClear{"Is the goal clear?"}
    GoalClear -->|no| Project["Nearest grid point<br/>the start can reach"] --> Direct
    GoalClear -->|yes| Direct{"Straight line clear?"}
    Direct -->|yes| Route
    Direct -->|no| Search["Search the grid"]
    Search -->|unreachable| Empty
    Search --> Pull["Pull the route straight"] --> Route
```

*Takeaway:* the search over the grid is the last resort; an open field needs none, and a goal inside a wall becomes the nearest place that can be reached.

The search is A*, over steps in eight directions. Its result zigzags along the grid, so afterwards the planner pulls it straight like a string: it drops every point between two others that see each other. That test uses the real shapes, circles and turned boxes with their corners, not the grid.

A free goal keeps its exact position. The route ends there and not at the nearest grid point. A free goal in another region has no route.

## A start or a goal in a bad place

**The goal is inside something.** A player clicks on a wall and a whole crowd sets off. The planner picks the nearest grid point in the region of the start. It can do that quickly because the regions were labelled in the photograph, so a crowd does not cost one search per mover.

**The start is too close to something.** A mover may have been pushed against a wall, inside the envelope. Snapping it to a grid point could put it on the other side of that wall. Instead the planner tries sixteen points around the mover, two grid steps out, and plans from the one nearest to the goal that works. The step out may never bring the mover closer to a nearby surface. It becomes the first point of the route.

Even a start that is clear must have a free grid point within two steps, in sight, to join the grid. Without one there is no route.

## Routes at any angle

`any_angle_path()` answers the same question with another search, Theta*. While it searches, it looks past the previous point: if the one before that is in sight, it goes there straight. The route therefore leaves the eight directions earlier, before the string is pulled.

Its route is often shorter than the one from `path()`, but it can be a little longer, because Theta* picks its corners among grid points and the string may have found a better one. Both fail in exactly the same cases. On the grids with costs the [weighted grid](Engine-navigation-grids#straight-lines-while-searching) has its own version.

## Checking a line yourself

`clear(a, b)` tells whether the mover's circle can travel from `a` to `b` without touching a stored body. The planner, the [follower's aim](Engine-navigation-following#where-to-steer) and the [smoothing](Engine-navigation-smoothing) all use this one test, so they agree on what "free" means. It knows only the bodies: it does not stop at the edge of the area.

## Scale and limits

All lengths inside the planner are counted in grid steps. Scale the world, the resolution and the radius together and you get the same route, whether a floor is measured in meters or in millimeters. One length does not scale: the look-ahead of `route_target` stays 2 world units unless you pass another.

| Limit | What happens beyond it |
| --- | --- |
| 262,144 grid points in one area | `rebuild` throws |
| A body that covers more than 100,000 cells of the internal index | `rebuild` throws |
| Start or goal outside the area | The route is empty |
| A line far outside the area | `clear` can throw |

The internal index finds the bodies near a line. Its cells are four grid steps wide. In a long, narrow area they grow, so that no question about the area ever spans more than 300 of them along one side. That keeps every query under the limit of the `SpatialGrid` below it, which accepts 100,000 cells: with the few extra cells that index counts at the edges, 304 × 304 is 92,416. The cell size changes only the speed, never the answer.

The planner has one more setting, `Predicates`: how it decides whether a line runs exactly along the edge of a box. The default rounds, and treats nearly parallel as parallel. `Predicates::exact` computes without rounding ([exact predicates](Engine-simulation-tolerances#exact-predicates)).

The code is in [navigation.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/navigation.h) and [navigation.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/navigation.cpp).
