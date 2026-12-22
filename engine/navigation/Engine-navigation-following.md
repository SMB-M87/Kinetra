# Following a route and asking for a new one

A route is a list of points. Somebody has to remember which ones are still ahead, notice when the mover has arrived, and ask for a new route now and then, because the world changes. That is the follower. It remembers all of this for one mover and leaves the decisions to the game.

## Table of contents

- [One trip](#one-trip)
- [What the game brings](#what-the-game-brings)
- [The life of a trip](#the-life-of-a-trip)
- [Settings without defaults](#settings-without-defaults)
- [Where to steer](#where-to-steer)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## One trip

Say an enemy chases you. The game tells its follower where to go. In every tick the follower answers one question: which point should I steer toward now? Every so often it plans the route again, because you have moved on. When the enemy is close enough to the goal, the trip is over.

```mermaid
flowchart LR
    Policy["Game chooses a goal"] --> Follow["follow() or head_for()"]
    Follow --> Advance["advance(): plan when due,<br/>pick the point to steer to"]
    Advance --> Steer["Steer and avoid others"]
    Steer --> Physics["Game moves the body"]
    Physics --> Status{"Arrived, blocked<br/>or terrain changed?"}
    Status -->|"arrived: arrive()"| Policy
    Status -->|"blocked or changed: invalidate()"| Advance
    Status -->|continue| Advance
```

*Takeaway:* the engine plans and follows; the game decides where to go, when a route is out of date, and what counts as arrived.

`RouteFollower` holds the goal, the points ahead and the time until the next plan. It is a plain value: copy it and the copy follows on independently.

## What the game brings

The follower knows no map. Two functions come from the game, with each call:

- A **planner** takes a position and a goal and returns the points between them, or none. [`Navigation::path`](Engine-navigation-planning) fits, and so does a [weighted grid](Engine-navigation-grids) or a search of the game's own. A [smoothed](Engine-navigation-smoothing) planner fits too.
- A **target policy** takes the position and the route, removes the points the mover has passed, and returns the point to steer toward.

They are left open because the labs differ exactly there. Demo skips every point it can see past. Dotio passes a point once it comes within reach. i4sim plans again only when a mover is stuck. A follower that fixed one of these would carry the rule of one game.

## The life of a trip

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Following: follow() finds a route
    Idle --> Following: head_for(goal)
    Following --> Following: advance() returns the target
    Following --> Following: invalidate(), drop_route()
    Following --> Idle: arrive() within the arrival distance
    Following --> Idle: stop()
```

*Takeaway:* the follower has a goal exactly while it follows. Its route may be empty all the same, because it has not planned yet or the plan failed, and then `advance()` returns the mover's own position.

There are two ways to start. `follow(position, destination, planner)` plans at once and says whether a route was found; without one, the follower is idle, whatever it did before. `head_for(goal)` only notes the goal and plans at the next `advance()`. Until then the old route stays, so a line that the game draws does not blink.

During the trip:

- `invalidate()` makes the next `advance()` plan again. Use it when the terrain changed or the mover is stuck. [Noticing that](Engine-navigation-stalls) is not the follower's work.
- `drop_route()` forgets the points but keeps the goal, for a mover that is set aside for a while. `invalidate()` brings the route back.
- `replan(position, planner)` plans now. `replan_due()` tells whether it is time, for a game that wants to decide that itself and calls `advance` without a planner.

Call `arrive(position)` before `advance()` and a mover that has arrived plans and steers no more in that tick. Call it afterwards and it still does one last step. After arriving, `goal()` is empty, so read it first if you need it.

## Settings without defaults

The follower asks four things, and has no default for any of them, because each depends on the game:

- `replan_interval`: the time between plans, in the unit of the `dt` you pass. Infinity means: only when asked.
- `arrival_distance`: how close counts as arrived, in world units. Zero if the game decides that itself.
- `replan_goal`: what happens to the goal when a new route ends somewhere else. `kept` leaves it, `route_end` moves it to the end of the route. That matters with a planner that replaces a goal inside a wall by the nearest free point.
- `failed_replan`: what happens when a new plan finds nothing. `drops_route` makes the mover wait at its place; `keeps_route` lets it continue on the route it had.

Every plan starts the interval again, a failed one too. A planner that throws an exception changes nothing in the follower, and neither does invalid input, such as a position that is not a number.

## Where to steer

Aim at the next point and the mover brakes and turns at each corner. The ready-made policy `route_target(position, route, navigation, lookahead)` does better. It drops every point as soon as the one after it is in sight, and near a corner it aims up to `lookahead` world units (2 by default) past it. The mover takes corners without braking and slows down only for the last point.

[Pure pursuit](Engine-navigation-smoothing#steering-along-a-curve) is the other ready-made policy, for smooth curves. A policy may also remove every point; the follower then still has its goal, but no route.

When a game shifts the origin of its world, `translate(offset)` moves the goal and the points along ([moving the origin](Engine-navigation-state)).

The follower is in [route_follower.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/route_follower.h), a header without a library behind it. It is not thread-safe.
