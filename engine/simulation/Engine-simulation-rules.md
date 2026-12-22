# The simulation library's rules and open points

The parts of the simulation are very different, but they keep to the same few rules. If you know those, a new part holds few surprises. This page lists them, tells what to think of when you change something, and says honestly what does not work yet.

## Table of contents

- [Rules that hold everywhere](#rules-that-hold-everywhere)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Open points](#open-points)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Rules that hold everywhere

**No window, ever.** Nothing here knows about drawing, keys or sound. A test in CI builds this half without the other one, so a mistake against this rule does not go unnoticed.

**Wrong input stops you at once.** Every public function checks what it gets and throws before it changes anything. So you never have to clean up a half-finished change. A plan that is refused leaves the previous one in place. A few very cheap geometric functions do not check; the [bodies page](Engine-math-physics-bodies#what-is-refused) names them.

**What you pass in is copied.** A `World` and a `Navigation` keep copies of the bodies you give them. Changing yours afterward does nothing. The one exception is `CollisionGrid`: it only looks at your table of cells, so that table has to stay alive.

**You own the time.** No function here looks at a clock. You decide when a tick happens and how long it is. Steering proposes a velocity or an acceleration, and moving is up to you.

**You own the choices.** The world puts no body to sleep. A deadlock is found, not solved. The search does not know when you want to give up. These are rules of a game, and they belong there.

## Invariants and contracts

Three agreements are kept by tests and are easy to break by accident:

- **The same seed gives the same run.** No global state that changes, no random generator of our own, no `std::` sine. [The full list](Engine-simulation-determinism#what-breaks-it).
- **A new option changes nothing until you ask for it.** Its default is the behavior from before, to the bit. That is why some defaults are not the best choice for a new program. For something new, look at `ToleranceMode::relative`, `Relaxation::exact`, `Predicates::exact`, `RotationalSweep::on`, `FlushExit::at_touch` and `AvoidanceGuarantee::hard`.
- **A world can shift its origin.** In a very large world a program sometimes moves everything back toward zero to stay precise. The world itself needs nothing for that; you move its bodies. The parts that remember places, `PassingCoordinator` and `RouteFollower`, have a `translate` for it ([moving the origin](Engine-navigation#moving-the-origin)).

## Changing this module

- **A new shape.** Add it to `collide`, the sweeps, `validate`, `bounds`, the other size functions, and `Navigation::clear_body`. Add tests in `polygon_tests.cpp` and `translation_sweep_tests.cpp`. Programs that switch over all shapes will no longer compile cleanly, so mention it in the *Decisions* of the pull request.
- **A constant of the solver**, such as the number of passes. Put the reason on the wiki page, not in a comment, because own source holds none. Run `kinetra_moving_contacts`, `kinetra_sweeps` and `kinetra_behavior`, and Lab's full level, since Demo runs on a `World`.
- **An option for steering or avoidance.** Give it a default that keeps today's behavior, name its unit here, and test both values.
- **A time constant.** Divide by `relaxation_time()`, so that [exact relaxation](Engine-math-physics-integration#time-constants-at-the-step) covers it, and add a case to `convergence_tests.cpp`.
- **A number with a length in it.** Make it a setting and [scale it in the tests](Engine-simulation-scaling#how-it-is-tested).

One trap: the two planners disagree about touching. For `Navigation` a circle that touches a wall is blocked, for `WeightedGrid` a box that touches is free. Do not make them equal without looking at every program that uses them.

## Open points

**About collisions**

- **Turning boxes can tunnel** as long as the rotational sweep is off, which is the default ([turning bodies](Engine-math-physics-step#turning-bodies)). The plan is to make the sweep the only behavior in the end.
- **A world step cannot be told to decide exactly.** With the rotational sweep on, it takes the signs for turning bodies the ordinary, `filtered` way. There is no setting for it.
- **The switches are temporary.** Relative tolerances and exact signs are also meant to become the only behavior; the fields for the fixed guards then disappear ([tolerances](Engine-simulation-tolerances#why-neither-is-the-default)).
- **A polygon is a box to a route planner.** `Navigation` goes around the tilted box that surrounds a polygon, and `steer` works with widened bounds as well. Both are safe, but an agent keeps more distance than it needs.
- **There is no complete ray query for a scene.** You can follow a line past one circle or through a grid of cells, not through a whole world at once.

**About steering**

- **Guaranteed avoidance has conditions.** It holds for bodies that keep their angle and move as they said they would. A body that turns within the update, or a stranger that suddenly changes its velocity, falls outside it. Demo and i4sim can switch the guarantee on, but have it off by default. The [geometry plan](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#plan-in-pull-requests) holds the remaining steps.
- **A collision elsewhere can shift a body by a rounding.** It cuts the step of the whole world in other pieces than the guarantee reckoned with. A small extra margin covers that for one update, but the check on the final velocity does not see it.
- **Guaranteed avoidance is a bit too careful.** It reckons with the highest speed an agent could have. Near a neighbor it therefore slows down more than needed. Solving twice would help, at the price of the extra time.
- **`tangent_steer` is an experiment.** It does not promise to avoid anything, and you have to find its settings yourself.
- **There are four steering functions with different inputs**, and they overlap. One shared way to describe how an agent moves does not exist yet.
- **Far from the origin, footprints are imprecise.** Passing, stall detection and right of way measure a body as the difference of two positions. At x = 100,000 a half width of 0.3 reads as 0.297. Measuring the body at the origin would solve it, but changes every result by a rounding, so it waits for a change of its own.

**About the tests**

- **Three thresholds have no scene in which they alone decide**: the two floors of the contact settings and the parallel speed of steering ([how scaling is tested](Engine-simulation-scaling#how-it-is-tested)).
