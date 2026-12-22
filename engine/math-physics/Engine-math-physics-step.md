# What happens in one physics step

Sixty or a hundred times per second a world is asked to move on a little. In that short time balls fly, crates slide, and some of them hit each other halfway. This page follows one such step from beginning to end, and shows how it keeps a fast ball from jumping through a thin wall.

## Table of contents

- [Why simply moving is not enough](#why-simply-moving-is-not-enough)
- [Physics update flow](#physics-update-flow)
- [Sweeps inside a step](#sweeps-inside-a-step)
- [When there is too much to do](#when-there-is-too-much-to-do)
- [Turning bodies](#turning-bodies)
- [What a step asks from you](#what-a-step-asks-from-you)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## Why simply moving is not enough

The obvious way to simulate a ball is to move it, look whether it now overlaps something, and push it out. That works until the ball is fast and the wall is thin:

```text
   before the step          wall          after the step
        ( o )  - - - - - - - || - - - - - - - ( o )
```

At neither moment does the ball touch the wall, so nothing is noticed. The ball has *tunnelled*. The cure is to look at the whole way the ball travels, not at its end point. That is called a *sweep*.

## Physics update flow

`World::step(dt)` cuts the step in two equal halves, called substeps. In each half three things happen:

1. **Speed up.** Gravity and each body's acceleration change its velocity.
2. **Move and collide.** All bodies travel along one shared timeline. The world finds the first moment at which two of them meet, moves everyone to that moment, lets the two bounce, and searches again.
3. **Tidy up.** What still overlaps is pushed apart, in six passes.

```mermaid
flowchart TD
    Validate["Check dt, gravity, settings and every body"] --> Freeze["Sleeping bodies become fixed"]
    Freeze --> Forces["Substep: gravity and acceleration act on velocity"]
    Forces --> Sweep["Sweep: move all to the earliest contact, resolve it, repeat"]
    Sweep --> Query["Correction pass: find overlapping pairs again"]
    Query --> Correct["Bounce, rub and push each pair apart"]
    Correct --> Passes{"Six passes done?"}
    Passes -->|no| Query
    Passes -->|yes| Substeps{"Both substeps done?"}
    Substeps -->|no| Forces
    Substeps -->|yes| Thaw["Sleeping bodies get their saved state back"]
```

*Takeaway:* each half of a step changes the speeds once, moves everyone along one timeline, and then repairs what still overlaps.

**Why one timeline for all?** You could handle each pair at its own moment of impact. But then a third body can slip through a pair that has not been handled yet.

**Why search again in every pass?** Pushing one pair apart can push one of them into a third. Only a later pass can find that. Within a pass the pairs are handled in the order of the bodies, and each sees the corrections made before it.

Fixed bodies do not move during a step, so the world keeps a separate index of them and rebuilds it only when one was changed, added or removed. That is why a large map of walls is cheap.

## Sweeps inside a step

A sweep only counts a meeting where the two bodies really approach each other. A crate that rests on the floor touches it at every moment; treating each of those as a collision would fill the step with thousands of events that take no time. Such resting contacts go to the correction passes. The tolerance for "resting" is at most `penetration_slop` and at most one percent of the thinner shape, so it can never hide a real impact on something thin.

The speed that counts is the speed *at the point of contact*, with turning included. A spinning ball can drift toward a wall while its surface moves away from it. A sweep that only saw the drift would report the same contact again and again, the bounce would change nothing, and the step would never get further.

When two contacts happen at exactly the same moment, the pair with the lower index goes first. They are not solved together.

## When there is too much to do

A ball in a corner that closes on it can bounce endlessly. Each substep therefore has a budget: eight events for every moving body. When it runs out, *all* bodies lose the rest of their travel for that substep, but keep their velocity. They stand a little further back than they should. That is a deliberate choice: arriving late is better than ending up behind a wall.

`sweep_budget_exhausted()` tells you afterward whether it happened. `candidate_pairs()` tells how many pairs were tested closely in the last step, which is a measure of cost, not a count of different pairs.

## Turning bodies

**By default, boxes and polygons that turn are not swept.** A box that spins, or that got a spin from an earlier hit, can still pass through a thin wall. A spinning circle is no problem, because turning does not change its outline.

Set `World::rotational_sweep` to `RotationalSweep::on` and turning shapes are swept too, with the [time of impact](Engine-math-physics-shapes#time-of-impact) of two turning bodies. Scenes without a turning box or polygon give the same result to the bit either way. The default stays `off` so that existing results do not change.

A turning pair that touches and then parts at that point is searched again for a next contact. Without that, a thin box turning fast would touch with one end and swing its other end through the wall.

## What a step asks from you

- Give it a fixed step above 0 and at most 0.1 seconds. Any other value, invalid gravity or settings, or an invalid body throws `std::invalid_argument` before anything moves. A step that varies with the frame rate gives a different result on every computer.
- Gravity acts on every body that is not fixed. An acceleration stays until you change it.
- A fixed body with an absurd size is noticed only while the step runs, when the index of walls is rebuilt. Sleeping bodies get their state back also then.
- The world pushes overlaps apart, but does not promise to untangle a heap of bodies you placed inside each other. There are no joints and no robust stacking: a contact is one point, not a surface.
- The correction and bounce thresholds sit in `contact_settings` ([contact settings](Engine-math-physics-contacts#contact-settings)).

The code is `World::step` in [physics.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/simulation/physics.cpp).
