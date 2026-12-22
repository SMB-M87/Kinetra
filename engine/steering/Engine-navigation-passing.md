# Agreeing on a side when two movers meet

Two movers drive toward each other in the same lane. Dodging at the last moment looks clumsy, and in a narrow place it fails. It goes better when they agree beforehand: you keep left, I keep left, and we both know where the other will be. This page explains how the engine makes such an agreement, watches over it, and ends it.

## Table of contents

- [An agreement in two steps](#an-agreement-in-two-steps)
- [What the game does](#what-the-game-does)
- [Who gets which lane](#who-gets-which-lane)
- [Third movers](#third-movers)
- [How it ends](#how-it-ends)
- [Settings](#settings)
- [The parts on their own](#the-parts-on-their-own)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## An agreement in two steps

Each mover gets an *entry* and an *exit*, a lane beside the middle line. First both drive to their entries, each on its own side. When both have arrived, they cross to their exits, past each other. Then the agreement ends and each follows its own route again.

```mermaid
stateDiagram-v2
    [*] --> Approach: agreement formed
    Approach --> Cross: both at their entry
    Cross --> [*]: both at their exit
    Approach --> Waiting: a third one crosses
    Cross --> Waiting: a third one crosses
    Waiting --> Approach: lane clear again
    Waiting --> Cross: lane clear again
    Approach --> [*]: failed
    Cross --> [*]: failed
```

*Takeaway:* the two never wait for each other while crossing; waiting is only for a third mover.

`PassingCoordinator` does this for all movers of a game. Demo, Dotio and i4sim use it.

## What the game does

In each step the game passes all its movers: body, direction, destination and a state. `step()` returns what happened: agreements formed, crossing or ended. For a mover in an agreement the game then steers to `target(mover)`, and not along its route.

```mermaid
sequenceDiagram
    participant G as Game
    participant C as PassingCoordinator
    G->>C: step(all movers)
    C->>C: check running agreements:<br/>wait, go on or end
    C->>G: may this mover drive this line?
    G-->>C: yes or no, from its own map
    C->>C: form new agreements
    C-->>G: what formed, crossed and ended
    G->>C: target(mover)
    C-->>G: the point to drive to
```

*Takeaway:* the coordinator knows movers but no walls; the game answers for its own map, line by line.

The state tells what a mover may take part in:

- **free**: it follows its own route and may join. It needs a direction for that.
- **busy**: something else controls it. If it was in an agreement, that ends.
- **standing**: it stands still for now, and blocks any lane that it stands on.
- **absent**: it does not exist, like an empty place in a pool. The numbers of the others stay the same.

A mover is known by its place in the list. If you renumber them, call `clear()` first. If a place gets a new occupant, call `cancel()` for the old one.

## Who gets which lane

The coordinator goes through the movers in the order of the list, and looks for each who drives at it and will meet it, the soonest first. It looks far enough ahead for two lane changes. "At each other" is meant loosely: up to about 37 degrees off a straight line.

For each pair there are six candidates: left or right, and for each side three ways to shift the lanes along. The order is fixed. The first candidate that survives all checks becomes the agreement: the game approves the lines, no third mover is in the way, and no older agreement has reserved the space. If there is not enough room between the two to change lanes, or if a lane would run past a destination, that candidate is dropped.

Each shape counts as the box around it. In an agreement neither of the two gives way to the other.

## Third movers

An agreement cannot shut out the rest of the world. In each step a guard looks at the bodies ahead in each lane:

- Somebody **stands** in the lane: the agreement has failed.
- Somebody drives **toward us** in the lane, faster than a quarter of the top speed: failed as well.
- Somebody **crosses**: we wait at the point where we can just stop, and drive on when the lane has been clear for `resume_steps`.

The guard looks as far as the mover can get within its horizon, plus the distance to brake. Waiting at the braking point matters: closer by, the mover would have to brake harder than it can, and overshoot.

An agreement gives way to everybody who is in none, and to older agreements.

## How it ends

| Outcome | Meaning |
| --- | --- |
| `completed` | Both reached their exits |
| `unavailable` | One of the two is no longer free |
| `obstructed` | Somebody stands or drives in the lane, or a wait took too long |
| `no_progress` | They did not get closer to their targets for too long |
| `cancelled` | The game stopped it |

After a failure the same pair may not try again for `retry_steps`. Otherwise it would form the same hopeless agreement in every step. After a success there is no such delay: the next one may already be coming.

After an agreement ends, plan the route again. The mover is no longer where its old route expected it.

## Settings

All values of `PassingCoordination` come from the game; there are no defaults. Times are in steps and speeds in world units per step. `progress_distance` is a distance and not a speed, so it still holds when you make your step finer.

`step()` checks everything before it changes anything. The body of an absent mover must be valid too, and a direction must have length one or zero. The same input always gives the same result.

If your world has a moving origin, move the coordinator along with `translate()` ([moving the origin](Engine-navigation-state)).

## The parts on their own

A game that wants its own procedure can use the pieces: `passing_conflict_time()` tells whether and when two boxes will meet, `passing_lane_candidates()` gives the six lanes, and `PassingLaneGuard` watches one lane. They are in [passing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing.h); the coordinator is in [passing_coordinator.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/passing_coordinator.h). Decisions [0016](https://github.com/SMB-M87/Kinetra/wiki/2026-11-26-decision-0016-predictive-passing) and [0017](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0017-passing-coordinator) tell why it works this way.
