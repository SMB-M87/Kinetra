# Reciprocal avoidance: each mover does half

Two people walk toward each other in a hallway. If both step aside as if the other were a statue, they step too far, or both to the same side. It goes well when each does half. Reciprocal avoidance gives movers that habit. It is the steering for crowds, in which everybody moves and everybody pays attention.

## Table of contents

- [Doing half each](#doing-half-each)
- [Using it well](#using-it-well)
- [Circles and boxes](#circles-and-boxes)
- [A small habit to the right](#a-small-habit-to-the-right)
- [When there is no way out](#when-there-is-no-way-out)
- [Walking to a target](#walking-to-a-target)
- [Why did it do that?](#why-did-it-do-that)
- [Limits](#limits)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Doing half each

You give each mover a *preferred velocity*, the one it would choose if it were alone. `avoid_collisions(agent, preferred_velocity, neighbors, dt, settings)` returns the velocity closest to it that keeps it clear of all neighbors for the coming time, `horizon`, 1.5 by default.

For each neighbor there is a set of velocities that lead to a collision within that time. To get out of that set something has to change. Of that change this mover takes half, and trusts the neighbor to take the other half. The method is known as [ORCA](https://gamma-web.iacs.umd.edu/ORCA/), Optimal Reciprocal Collision Avoidance.

```mermaid
flowchart LR
    Want["Preferred velocity"] --> Choose["Closest velocity that<br/>every neighbor allows"]
    Neighbors["Per neighbor: half of<br/>the correction"] --> Choose
    Limits["Top speed and<br/>acceleration"] --> Choose
    Choose --> Result["Velocity and acceleration"]
```

*Takeaway:* all neighbors count at once, not just the nearest one, and the result is always a velocity that the mover can really reach in this step.

Halving works only if both sides do it. Mark a body that will not cooperate, such as a wall or the player, with `cooperative = false`; the mover then takes the whole correction.

## Using it well

- Every mover must decide from the **same snapshot** of positions and velocities. Compute all first, then move all.
- Every mover needs a **unique id** that stays the same. Constraints are taken in the order of the ids, so the order of your list does not matter.
- `dt`, `horizon`, speeds and accelerations share **one unit of time**, seconds or ticks.

`clearance` is the gap that movers want to keep, 0.1 by default. A mover that is already above its top speed may need several steps to slow down, but it never gets faster.

## Circles and boxes

A mover is a circle by default. Give it `half_extents` and it is a box, which may be turned by `angle`. Two boxes are then compared as real boxes, so they pass where circles around them would not fit. The `radius` must still enclose the box.

A box and a circle are compared as two circles, unless you set `mixed_pairs` to `MixedPairs::shapes`. Then the circle sees a box with rounded corners, and passages beside it stay open. Bodies that turn during the horizon still need a circle around them, since the angle counts as fixed.

If two bodies already overlap, the method asks how fast they must come apart. By default that is within one step. With a fine step that means a violent jump, so `overlap_horizon` sets a fixed time instead.

## A small habit to the right

Put a crowd in a perfectly symmetric setting and everybody gives way by the same amount, until they stand nose to nose. That is why each mover leans a little to its right when somebody comes from ahead. `passing_bias` sets how much: 5 % of the preferred speed. A mover that slows down near its goal leans less, so it can still arrive. Set it to 0 to switch it off.

## When there is no way out

In a dense crowd the constraints can contradict each other. Then no velocity satisfies them all. The method chooses the one that breaks the worst constraint as little as possible, and says so: `feasible` is false, and `violation` tells by how much, as a speed.

Do not read `feasible = true` as a promise. It says that this one choice fits the neighbors you passed. It knows nothing of bodies you left out, of a neighbor that changes its mind, or of an update that does not carry out the acceleration. If you need a promise, there is [guaranteed avoidance](Engine-navigation-guarantee).

## Walking to a target

Most games do not have a preferred velocity; they have a target. `reciprocal_steer(agent, target, neighbors, dt, steering, avoidance)` takes the "speed up and arrive" part of [plain steering](Engine-navigation-steering) as the preference and then avoids. The result is the same as calling the two after each other, bit for bit. Demo's crowd can walk this way.

There are two groups of settings, `Steering` and `AvoidanceSettings`. The avoidance part of the first is not used, since the second replaces it. Each has its own top speed and acceleration. Give them the same values if you want one limit.

`PreferredVelocity` says how far ahead the preference looks: the velocity after one `response_time` (the default), or after one update.

## Why did it do that?

The method weighs all neighbors at once, so it cannot name one as the reason. Two functions help a view to explain it:

- `reciprocal_steer_forces()` also gives the acceleration the mover would have chosen alone. The difference is what the neighbors changed. This computes everything twice.
- `first_contact()` names the neighbor that it would touch first if both kept their velocity, with the time and both places. Ask it only for the movers you draw.

## Limits

The mover can go in any direction at once. A car cannot: vehicles with a turning circle need something else. Planning a route, dividing the traffic and resolving a deadlock remain the game's work. This method looks only a second or two ahead, and a crowd that it keeps apart can still stand still.

Three small tolerances decide when rounding counts. They are set for speeds around a few units per second. In a world of another size, use `ToleranceMode::relative` ([rounding guards](Engine-simulation-tolerances#rounding-guards)). Smaller is not better here: they widen the space the solver searches. With the relative velocity tolerance halved, i4sim's movers were cut short 18 % more often.

The code is in [avoidance.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/avoidance.h) and [avoidance.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/avoidance.cpp).
