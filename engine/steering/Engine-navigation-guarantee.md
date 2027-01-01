# Guaranteed avoidance: always able to stop in time

Ordinary avoidance does its best. In a crowd that is too dense it picks the least bad velocity, and movers may touch. Sometimes that is not good enough: on a factory floor a touch is an accident. The guaranteed mode keeps movers apart by a simple idea. Nobody may drive so fast that they could no longer stop in time.

## Table of contents

- [The idea](#the-idea)
- [When the promise holds](#when-the-promise-holds)
- [Pairs that brake together](#pairs-that-brake-together)
- [Hard and soft](#hard-and-soft)
- [Shapes and settings](#shapes-and-settings)
- [Reading the result](#reading-the-result)
- [What it does not promise](#what-it-does-not-promise)
- [Breaking it on purpose](#breaking-it-on-purpose)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## The idea

Switch it on with `AvoidanceGuarantee::hard` in the settings of [`avoid_collisions`](Engine-navigation-avoidance). Nothing changes in how you call it. The mover still looks for the velocity closest to its wish, but now some velocities are out of the question.

Every mover can brake. If all start to brake now, each comes to rest somewhere, and the path to that spot is its *braking trajectory*. The rule is that these trajectories must stay apart, by at least the clearance, after every update. A velocity that would break this is forbidden.

That is enough for a proof. As long as the rule holds now, braking is always allowed, and braking keeps it true in the next update. So there is always at least one safe choice, however dense the crowd.

```mermaid
flowchart LR
    Snapshot["Everyone where<br/>they are now"] --> Split["Per pair: a line<br/>between the two"]
    Split --> Room["Each stays on its side,<br/>braking included"]
    Room --> Best["Choose the best velocity<br/>within that"]
    Best --> Check{"Really inside?"}
    Check -->|yes| Go["Move"]
    Check -->|no| Slide["Give up speed toward<br/>what is too close"] --> Again{"Inside now?"}
    Again -->|yes| Go
    Again -->|no| Slower["Slow down until it is"] --> Go
```

*Takeaway:* the safe answer, braking, always exists, and every other answer has to prove itself against it.

## When the promise holds

The promise is that a pair that starts at least the clearance apart stays so, at every step size and every speed. It holds under these conditions, and the game must see to them:

- **Everybody who cooperates runs it**, on the same snapshot, with the same `dt`, clearance, limits, braking and `displacement`.
- **Each mover gets all neighbors it could meet.** `guarantee_bounds()` gives a box around everything a body can reach in one update and in braking after it. Two bodies whose boxes do not touch can ignore each other. `SweptNeighbors` finds the pairs. With weak braking or a high speed that box can be far larger than your world; it stays finite, but a `SpatialGrid` you ask about it must be made to [answer such an area](Engine-math-physics-broad-phase#a-grid-of-boxes).
- **Braking does not get weaker under way.** A mover that could just stop in time no longer can once you lower `braking_deceleration`. The update still runs, but such a pair may touch, and your game's own contacts have to hold them.
- **Movers move as announced**, and do not turn during the step.
- **Everything else is fixed or keeps its velocity** during the update.

`displacement` tells how your game moves a body. The default, `end_velocity`, moves it by its new velocity times `dt`. `World::step` cuts a step in two and lets a braking body travel a little further, so with a `World` you must choose `world_step`. This is not a detail. Computed with the wrong one, pairs crept together a bit in every braking step.

## Pairs that brake together

Take two movers in a row, driving equally fast. The careful rule would be: the one behind must be able to stop before the place where the other is *now*. Then the gap has to be large, and it grows with the square of the speed.

But the one in front does not vanish; it brakes as well. So the guarantee compares the two at the same moments: after one update, after two, and so on until they stand. If they are apart each time, all is well. At the speed of Demo's swarm, 4 units per second, a follower then needs about 1.02 units from center to center instead of 1.65. The slots of that swarm lie 1.06 apart, so they fit only because of this.

The line between a pair is drawn where their shapes are closest. Both compute it from the body with the lower id, so they get the same line to the last bit. Each may use half of the room between them.

A body that does not cooperate may simply drive on. Against that one the mover stays clear of its whole possible path, and gives all the room itself. A wall is such a body, at rest.

## Hard and soft

There are now two kinds of constraint. The *hard* ones come from the rule above and are never broken. The *soft* ones are those of ordinary avoidance, which look further ahead and make the crowd flow. If they conflict, only the soft ones give in. `feasible` and `violation` speak of the soft ones only.

For speed the solver treats a hard constraint as a straight line, although it is really curved. That is why the result is checked afterwards against the real one, with the same rounding as your update.

If it fails, slowing down as a whole would be safe but clumsy: a mover pressed at an angle against a wall would lose its speed *along* the wall too, and stand still where it could slide. So the solver first tightens only the constraints that were broken and solves again, at most three times. The mover gives up speed toward the wall and keeps the speed along it. Each answer must pass the same check. If none does, the mover slows down in the direction of braking until it fits.

Some bodies should only be hard. Terrain beside a route is an example: the mover must not touch it, but it should not shy away from it either. Set `hard_only` on such a neighbor.

## Shapes and settings

With the guarantee a mover may also be a convex polygon of 3 to 32 corners. The hard constraints use the exact shape; the soft ones the circle around it. The corners are not copied, so your list must live as long as the call.

`braking_deceleration` says how hard movers brake. By default that is `max_acceleration`, and it cannot be more. A lower value gives calmer driving and longer gaps.

The guarantee always computes signs without rounding, whatever `predicates` says ([exact predicates](Engine-simulation-tolerances#exact-predicates)).

## Reading the result

- `unguarded` counts the pairs that were already too close when the step began. The promise does not hold for them; ordinary avoidance moves them apart.
- `bound_by` names every neighbor whose hard constraint holds the mover back, each once, in order of id. Use this one to find out who waits for whom. A neighbor holds the mover when the mover wants to go toward it, or when it would move differently without that neighbor. Two walls that only together stop a mover are both named. A wall it slides along freely, or a neighbor that closed up behind it, is left out.
- `binding` names only the neighbor with the tightest hard constraint, which can be the one behind. It can be empty while `bound_by` is not, when the mover had to slow down after the check.

Both are empty in the ordinary mode. A neighbor appears only once its hard constraint is reached; the soft one may have slowed the mover down long before that.

## What it does not promise

Movers stay apart, but they may stand. A crowd that is stuck stays stuck, safely. A mover can also stand still in a corridor that only just fits it. For a crowd that is stuck there are [stall detection](Engine-navigation-stalls) and [rules about who goes first](Engine-navigation-traffic).

It costs about 25 % more work per call than ordinary avoidance, measured on a crowd of 48 among walls.

With `world_step` the gap can dip a little within a step, between its two halves. That dip, at most `max_acceleration × dt² / 4`, is included, and so is the rounding of coordinates.

## Breaking it on purpose

A test that never fails proves little. `AvoidanceSettings::mutation` therefore holds two ways to break the guarantee: leave out the tightest hard constraint, or let the hard ones give in like the soft ones. The tests of Kinetra-Lab must fail with either. They live in the engine because the faults sit deep inside the function, and a copy for testing would prove something about the copy. Leave the setting at `none` in a game.

The reasoning and the measurements are in the [design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#guaranteed-reciprocal-avoidance). The code is in [avoidance_guarantee.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/avoidance_guarantee.cpp).
