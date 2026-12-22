# Priority steering for boxes in narrow lanes

Picture a factory floor: square movers, straight walls, narrow lanes. Here a circle around a mover wastes too much space. Priority steering works with the boxes themselves. It obeys the most urgent push and ignores the rest, and it keeps the mover out of the walls by braking in time. The page ends with a second, experimental way of steering for the same floor.

## Table of contents

- [Three pushes, one order](#three-pushes-one-order)
- [Looking ahead in steps](#looking-ahead-in-steps)
- [Braking for walls](#braking-for-walls)
- [Settings](#settings)
- [Tangent steering, an experiment](#tangent-steering-an-experiment)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Three pushes, one order

`priority_steer()` works on boxes that are not turned. It computes three pushes:

- **overlap**: two boxes touch or lie over each other, so push them apart;
- **predictive**: in the coming steps our paths would cross, so start to swerve now;
- **seek**: go to the target, and slow down before it.

```mermaid
flowchart TD
    Overlap{"Do we overlap?"} -->|yes| Apart["Push apart"]
    Overlap -->|no| Predict{"Will our paths cross?"}
    Predict -->|yes| Swerve["Swerve"]
    Predict -->|no| Seek["Toward the target"]
    Apart --> Walls["Limit the acceleration,<br/>then brake for walls"]
    Swerve --> Walls
    Seek --> Walls
```

*Takeaway:* only one of the three moves the box in any step; walls have the last word.

So a mover that overlaps another forgets its goal until they are apart. The pushes of several neighbors are added up within one kind.
All three come back in `SteeringForces`, beside the final acceleration, so a view can show why a mover turned. It also names the neighbor that it reacts to first. [Plain steering](Engine-navigation-steering) leaves such extras out unless you ask; here they are always there, and cost well under one percent.

`overlap_recovery()` gives the first push alone, for a game that steers in another way but still wants overlaps to end.

## Looking ahead in steps

The mover predicts its own path and that of a neighbor in `prediction_steps` steps of `prediction_step` each. It compares the two *paths*, not the moments: a place where I will be in step 3 and you in step 5 counts too. That is careful, and suits a floor where a mover may stand still for a while.

Only a neighbor close enough to be met within that time costs work. At most 1,024 steps are allowed (`longest_prediction_steps`). If your horizon is fixed in seconds, this limits how fine your time step can be: a horizon of 0.16 s allows 6,400 steps per second.

A mover that stands still predicts nothing: it has no path to compare. Leave the mover itself out of its neighbors.

## Braking for walls

`constrain_borders()` looks at the walls near the box and limits only the speed *toward* them. The mover must always be able to stop in time, counted from where it will be after the next step. What is left of its acceleration goes to sliding along the wall and on to the goal. The function works on any acceleration, so you can put it behind another steering as well.

Two details decide whether this feels right:

**A parked mover may touch a wall.** Only a mover that is *in* the wall gets pushed out, gently, and stronger the deeper it is. Otherwise a mover parked against a wall would never rest.

**Passing the end of a wall.** Beside the end of a wall two of its faces could count: the long one and the short one. The rule takes the face the mover would reach last, as an exact collision test does. So a mover can slide along one wall and past the corner where the next one begins. If it will not reach either face in the time it needs to brake from full speed, plus `border_lookahead`, the larger gap decides. Without that last part, a tiny leftover drift toward a far wall could keep a standing mover braked.

A mover squeezed between two walls gets the middle of the two limits. The result does not depend on the order in which you list the walls. In an overlap the walls promise a bounded push back, not that nothing touches.

## Settings

Nearly everything in `PrioritySteering` must come from the game, and be positive: speeds, distances and times mean something else on every floor. Four settings have a default:

| Setting | Default | Meaning |
| --- | --- | --- |
| `response_time` | 1 | The time in which it closes the gap to the speed it wants |
| `push_acceleration` | 1 | How hard one push is |
| `push_range` | 10 | Boxes that overlap with their centers closer than this are pushed harder, the more so the closer they are |
| `push_normal_distance` | 0.01 | Below this distance between the centers the push follows the contact instead of the line between them |

The first two are for a game whose step never changes. If the length of your step can change, convert them along with your speeds. Otherwise a finer step makes every push stronger. The last two are lengths: scale them when your world has other units.

Turned boxes, circles and invalid settings throw. For a point along a route, switch off the slowing down with the `arrival` argument.

## Tangent steering, an experiment

`tangent_steer()` came along from the original i4sim. It lets movers slide past each other along the tangent, with a spring between them. You pass a speed, a force and a horizon in steps; `TangentSteering` holds the fine tuning. It does not know walls, and it does not promise that movers stay apart. Use it to compare, not to build on.

It has the same limit of 1,024 steps, and like priority steering it always uses the simple form of the [time constant](Engine-navigation-steering#time-constant-and-parts).

The code is in [steering.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/steering.h). [Decision 0011](https://github.com/SMB-M87/Kinetra/wiki/2026-11-15-decision-0011-weighted-navigation-and-priority-steering) tells how it came into the engine.
