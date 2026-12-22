# Rounding errors, tolerances and exact signs

A computer that calculates with floats is almost right, all the time. Usually that is fine. It goes wrong when a decision hangs on it: are these two points the same, is this one left or right of the line? This page describes the two tools Kinetra has for that, and when you should switch them on.

## Table of contents

- [Two kinds of small numbers](#two-kinds-of-small-numbers)
- [Rounding guards](#rounding-guards)
- [Exact predicates](#exact-predicates)
- [Where exact signs are used](#where-exact-signs-are-used)
- [Why neither is the default](#why-neither-is-the-default)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Two kinds of small numbers

The settings are full of small numbers, and they look alike. But there are two kinds.

A **model threshold** says something about your world. "Two crates may overlap by 0.001" or "a ball slower than 0.5 does not bounce". You choose it, and another value gives another, equally valid world.

A **rounding guard** says nothing about the world. It only answers: are these two computed values really different, or is that just rounding? There is no choice in that, only a right size. And that size depends on how large the numbers are.

## Rounding guards

How large is the rounding? A float has about seven digits. Around 1 its error is about 0.0000001. Around 100,000 it is about 0.01. A fixed guard of 0.000001 is therefore fine in a small scene, and useless in a large one, where rounding alone already exceeds it.

Every settings type with guards has a field `tolerances`:

- `ToleranceMode::absolute`, the default, takes the guards from their fields. If your scene has another size, [you scale them yourself](Engine-simulation-scaling).
- `ToleranceMode::relative` computes each guard from the numbers being compared and ignores the fields. A guard is then a fixed number of rounding steps of the largest of those numbers. It scales along by itself.

For a scene of about one unit both decide the same, because the number of steps was chosen that way. Demo and i4sim use `relative`. Take it for anything new, and certainly when you count in millimeters.

One guard was chosen with more care: the velocity tolerance of avoidance. The result really depends on its size there. A smaller one made i4sim's movers measurably worse.

The guards are the last four [contact settings](Engine-math-physics-contacts#contact-settings), the three tolerances in `AvoidanceSettings`, the two smallest speeds in `Steering`, the degenerate distance of `TangentSteering`, and the `flush` of the [box moves](Engine-math-physics-box-moves#choosing-gap-and-flush). All other thresholds are model thresholds, and those you always choose yourself.

## Exact predicates

Some questions have only two answers. Does C lie left or right of the line through A and B? Do these two segments cross? Does this polygon bend the same way at each corner? The computer calculates a number and looks at its sign. When the point lies almost on the line, that number is almost zero, and rounding can turn plus into minus.

For a *distance*, such an error is harmless: it is off by a hair. For a *side* it is not: it is completely wrong. An agent then passes a pillar on the wrong side, or two shapes that touch are reported as apart.

`Predicates::exact` gives the sign you would get by calculating with unlimited digits, for the floats you put in. That sounds slow, but it is not. First it calculates normally, in double, and checks whether the result is far enough from zero to be sure. Only when it is not does it start the long calculation. In a crowd of 48 circles that costs about 1 percent.

`Predicates::filtered`, the default, takes the normal calculation, with a rounding guard where there is one.

Only signs become exact. Distances, depths and speeds stay ordinary floats.

## Where exact signs are used

| Where | How you set it | What is decided |
| --- | --- | --- |
| Avoiding each other | `AvoidanceSettings::predicates` | On which side a velocity lies of what a neighbor allows, and on which side you pass |
| Checking a polygon | `validate(body, Predicates::exact)` | Whether it is convex at each corner |
| Planning a route | The constructor of `Navigation` | Whether a move crosses the side of a box |
| Following a route on a grid | `GridRouteOptions::predicates` | Whether a point lies on the straight line |
| [Distance and overlap](Engine-math-physics-shapes) | `GeometrySettings::predicates` | Whether two shapes overlap |

[Guaranteed avoidance](Engine-navigation-guarantee) always decides exactly, whatever you set. `World::step` has no setting for it: the time of impact of turning bodies in a step is always `filtered`.

The basic function is [`orient2d`](Engine-math-physics-vectors#which-side-of-a-line). It needs normal rounding, so [the same compiler flags](Engine-simulation-determinism#what-breaks-it) that break a repeatable run break it as well.

## Why neither is the default

Both settings give the better answer. But they also change results, if only by a bit, and there are programs with recorded results. So the default stays what it always did, and each program switches when it is ready to. The designs for [tolerances](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-numerical-foundation#d7-the-tolerance-policy) and [exact signs](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-geometry-guarantee#d4-exact-predicates) plan for one behavior in the end.
