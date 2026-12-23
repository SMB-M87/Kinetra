# Smoothing the corners of a route

A route over a grid has corners, and a mover that follows it exactly looks like a robot. Smoothing turns the corners into something a body can walk at speed: a tighter line, a curve, or an arc. This page compares the ways to do it, explains why a smoothed route never cuts through a wall, and shows how to steer along the result.

## Table of contents

- [Which kind of smooth](#which-kind-of-smooth)
- [Why it stays out of the walls](#why-it-stays-out-of-the-walls)
- [The funnel](#the-funnel)
- [Curves and arcs](#curves-and-arcs)
- [Steering along a curve](#steering-along-a-curve)
- [Settings that are refused](#settings-that-are-refused)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Which kind of smooth

Smoothing sits between the planner and the follower. `smoothed(planner, clear, settings)` wraps a planner and is a planner itself, so nothing else has to change: the [follower](Engine-navigation-following) does not know the difference. `clear(a, b)` is the game's own test whether a straight line is free, for instance `Navigation::clear`.

You choose one of seven methods in `PathSmoothing`:

| Method | What you get | Curved |
| --- | --- | --- |
| `none` | The route as it came | No |
| `shortcut` | Every point left out that can be seen past | No |
| `funnel` | The shortest line through the cells the route crosses | No |
| `catmull_rom` | A curve through every corner of the shortcut | Yes |
| `funnel_catmull_rom` | The same curve through the corners of the funnel | Yes |
| `chaikin` | Corners cut off, and the new corners cut again, 3 rounds by default | Yes |
| `fillet` | A circular arc in each corner, of a radius you choose | Yes |

A curve is delivered as points at most `spacing` apart; a straight part stays one segment. Every method keeps the last point of the route exactly.

## Why it stays out of the walls

```mermaid
flowchart LR
    Route["Planner's route"] --> Short["shortcut: drop points<br/>that can be seen past"]
    Route --> Funnel["funnel: taut line<br/>through the cells"]
    Funnel -- "a segment not clear" --> Split["split in two,<br/>tighten each half"] --> Funnel
    Short & Funnel --> Spline["curve through the corners"]
    Spline -- "a part not clear" --> Line["straight there"]
    Short --> Cut["cut or round each corner"]
    Cut -- "a cut not clear" --> Corner["keep that corner"]
```

*Takeaway:* what fails falls back at that spot alone, never for the whole route.

Every segment of the result is one that `clear` accepted, or one that was already in the route. So a clear route gives a clear smooth route. The promise is exactly as strong as your `clear`: if that test lets a mover touch a wall, the smooth route may touch it too. Smoothing adds no distance of its own, except the margin of the funnel.

`clear` must give the same answer each time, since smoothing may ask any number of times. `SmoothedPath::fallbacks` counts how often a part had to fall back.

## The funnel

Imagine a rubber band through the row of cells the route crosses, pulled tight. It bends only at the corners where it touches. That is the *funnel*. The borders between the cells are its gates, called portals, and a `portal_margin` narrows each gate at both ends, by a quarter of a cell by default, so the band does not scrape the corners.

For this the game names a raster, a `CorridorGrid`: the cells of its weighted grid, or for a `Navigation` cells of one resolution with a grid point in the middle of each. In the second case the raster starts half a resolution before the corner of the planned area.

Where a route slips between two cells diagonally, the corridor includes the cell beside it that `clear` allows. If a route comes back to a cell, the loop is cut out.

The band is a line without width. With a wide mover, a margin of a fraction of a cell does not keep a box off a blocked diagonal neighbor, so the funnel often falls back and keeps more of the original route there. For a point it never had to on the random grids of the tests, with a margin of an eighth or a quarter of a cell.

## Curves and arcs

**A curve through the corners** (`catmull_rom`) passes through every corner, and has no loops or sharp tips. It is the *centripetal* form of the Catmull-Rom spline.

**Cutting corners** (`chaikin`) replaces a corner by two points, at a quarter and three quarters of its sides, and repeats that. Each corner works only up to the middle of the lines beside it, so neighbors do not get in each other's way, and a cut always stays inside the triangle of its corner. At most 8 rounds are allowed: that already gives 257 points per corner.

**An arc** (`fillet`) is the one to choose when speed matters. A mover at speed *v* that can accelerate sideways by *a* turns in a circle of at least *v² / a*. `turn_radius(speed, lateral_acceleration)` computes that. Use at least this value as `fillet_radius` and the mover can take every arc at full speed. A corner whose lines are too short for the arc stays sharp, and so does a U-turn; `SmoothedPath::sharp_corners` counts them, and there the mover has to brake.

A rounded corner can spoil the straight line that leads into the next one. If `clear` rejects that line, the cut before it is undone as well.

## Steering along a curve

A smooth route has many points close together. Aiming at the next one makes a mover nervous, and testing for each whether it is in sight costs time. *Pure pursuit* does neither: it steers toward the point a fixed distance ahead, measured along the route. `pursuit(lookahead)` makes that policy for the [follower](Engine-navigation-following#where-to-steer).

A point counts as passed when it is within the look-ahead and the mover is beyond it in the direction of the next segment. The mover cuts a curve by less than the look-ahead. A short look-ahead follows closely; a long one is calmer and cuts more.

### Keeping a point until the way on is clear

Picture a mover beside a wall, whose route first steps back to get around it. It is already past that step in the direction of the next segment, so plain pursuit drops the point at once and presses the mover against the wall. `pursuit(lookahead, clear)` prevents this. It takes the same kind of test as the smoothing, and drops a passed point only when the straight line from the mover to the point after it is clear.

When that line is blocked, the passed point moves to the nearest place on the route, within the look-ahead, that the mover can reach. Without such a place it stays, and the mover heads back to it. A route can also come back to the mover within the look-ahead, for instance in a hairpin. Plain pursuit can then hang around that spot for good; with the test, the mover skips the loop in between if it can reach the place where the route returns. A longer loop, or one around a wall, is walked.

The test runs only for a passed point or where the route returns, so an update in the middle of a segment costs none. The caller has three limits to respect:

- **Keep the look-ahead shorter than the walls are thick.** The place aimed at is not tested itself, so with a longer look-ahead it can lie behind a wall.
- **Make the test narrower than the narrowest passage on the route.** What counts is the width that `clear` tests, not that of the body. A test as wide as the passage calls every line there blocked, and the mover can get stuck.
- **Plan again when the mover is pushed off its line.** The test answers for where the mover stands at that moment. Pushed behind a wall after a point was dropped, it can stay there until it gets a new route.

## Settings that are refused

Settings are checked before any planning. The look-ahead of `pursuit` must be positive and finite, and its test may not be empty. `spacing` must be positive, `portal_margin` at least 0 and below 0.5, `chaikin_rounds` from 1 to 8, and `fillet_radius` positive for a fillet. The grid and the number of rounds are checked even when the chosen method does not use them, so a wrong setting shows up at once and not when somebody switches the method.

Two more limits: one segment may cross at most 2^20 cells of the corridor, and one part of a curve holds at most 1,024 points, however small the spacing.

Scale a scene by a power of two and the smooth route scales with it, bit for bit. The code is in [path_smoothing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/path_smoothing.h) and [path_smoothing.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/path_smoothing.cpp).
