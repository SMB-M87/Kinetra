# The simulation library: the half that computes

This is the half of Kinetra that computes. It moves bodies, lets them collide, finds routes, keeps agents out of each other's way and can think a few moves ahead in a game. It never opens a window. So a game can use it, but a test or an experiment that plays a thousand rounds overnight can too.

## Table of contents

- [What it does for you](#what-it-does-for-you)
- [Bodies and collisions](#bodies-and-collisions)
- [Finding a way together](#finding-a-way-together)
- [Creatures, plants and large worlds](#creatures-plants-and-large-worlds)
- [Thinking ahead](#thinking-ahead)
- [Building a tick](#building-a-tick)
- [Diagnostics of a paused simulation](#diagnostics-of-a-paused-simulation)
- [Same seed, same run](#same-seed-same-run)
- [Scales and rounding](#scales-and-rounding)
- [Finding, changing and testing](#finding-changing-and-testing)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: *moving* [routing a box](Engine-simulation-box-routes) · [planning in space and time](Engine-simulation-reservations) · [dividing work and deadlocks](Engine-simulation-fleet) · [a body that must turn](Engine-simulation-heading) · [points near each other](Engine-simulation-neighbors) · [cells and chunks](Engine-simulation-cells) · [lines in a grid](Engine-simulation-ridge-lines); *thinking* [searching a game](Engine-simulation-game-search) · [searching over several frames](Engine-simulation-game-search-slices) · [Monte Carlo](Engine-simulation-monte-carlo) · [the pursuit game](Engine-simulation-pursuit) · [solving a game backwards](Engine-simulation-retrograde); *running* [building a tick](Engine-simulation-tick) · [a paused simulation](Engine-simulation-diagnostics) · [same seed, same run](Engine-simulation-determinism) · [scaling a scene](Engine-simulation-scaling) · [tolerances and exact signs](Engine-simulation-tolerances) · [rules and open points](Engine-simulation-rules) · [where to find a mechanism](Engine-simulation-map) · [tests](Engine-simulation-tests)

## What it does for you

Picture a crowd of people in a building. Each wants to go somewhere. Each needs a route around the walls, has to step aside for others, and must not walk through anyone. All of that is here, and it goes round and round:

```mermaid
flowchart LR
    Plan["find a route"] --> Steer["steer along it,<br/>avoid others"]
    Steer --> Move["move, and collide"]
    Move --> Look["see who is near<br/>and who is stuck"]
    Look --> Plan
```

*Takeaway:* you decide where each agent wants to go; the simulation offers a tool for every step on the way.

It offers tools, no rules. Where an agent wants to go, when it gives up and what a collision costs is decided by the game ([who decides what](Engine-architecture#responsibility-map)). You need not take everything, either: Evo uses the grids and the turning creatures but not the physics world, and i4sim moves its boxes itself.

One round of that circle is a *tick*. You decide how long a tick is and when it happens. In code this half is the library `Kinetra::Simulation`, and it needs nothing but standard C++.

## Bodies and collisions

A body has a shape, a place and a speed. A world moves many of them at once and makes sure that a fast ball does not jump through a thin wall. All of that is in [math and physics](Engine-math-physics), including the units and the everyday calculations with vectors and angles.

## Finding a way together

[Navigation](Engine-navigation) finds routes, follows them, steers around others and sorts out who goes first when two meet in a corridor. Three subjects next to it have a page here:

- A route on a map does not know about other boxes on the floor. [Routing a box around boxes](Engine-simulation-box-routes) bends it around them.
- Two routes can both be fine, and still cross at the same moment. [Planning in space and time](Engine-simulation-reservations) also plans *when*.
- With a fleet you want to know who takes which job, and whether four vehicles are waiting for each other in a circle: [dividing work and finding deadlocks](Engine-simulation-fleet).

## Creatures, plants and large worlds

Evo's creatures cannot walk sideways; they [have to turn first](Engine-simulation-heading). They look for [others nearby](Engine-simulation-neighbors), and that also shows which of them form a group. The plants they eat are an amount per square of ground, which spreads without a grain being lost. And a world too large to hold is made in pieces around the camera. Those last two are in [cells and chunks](Engine-simulation-cells). Squares that are used more than others can be [turned into smooth lines](Engine-simulation-ridge-lines), to show paths on a map.

## Thinking ahead

For a game with turns the computer can look ahead: if I do this, what does the other do? [Searching a game](Engine-simulation-game-search) tries everything up to a certain depth. [Monte Carlo tree search](Engine-simulation-monte-carlo) plays samples when there is too much to try. Dotio's hunters use this to cut you off instead of merely running after you: that is [the pursuit game](Engine-simulation-pursuit). And a game that is small enough can be [solved completely](Engine-simulation-retrograde), which shows how good the hunters really are.

## Building a tick

Decide, steer, move, collide: in which order, and who sees what? [Building a tick](Engine-simulation-tick) describes a list of steps that you can read in one place, and the small parts that go with it: moods of an agent, a list of what happened, and the difference between "touches" and "has just hit".

## Diagnostics of a paused simulation

Pause, click on an agent, and see which forces push it. That is harder than it sounds, because a paused simulation computes nothing. Kinetra keeps what the last tick looked at and repeats only the calculation, without moving anything. [Looking at a paused simulation](Engine-simulation-diagnostics) shows how, and what it costs.

## Same seed, same run

The same start gives the same run, to the last bit, on every platform that Kinetra is tested on. That makes faults repeatable and tests sharp. It also asks something of you: no standard sine, no standard random distributions, no `-ffast-math`. [Same seed, same run](Engine-simulation-determinism) gives the full list and the reasons.

## Scales and rounding

Kinetra does not know whether you count in meters or in millimeters. But some defaults do suit bodies of about one unit.

- [Scaling a scene](Engine-simulation-scaling) lists which settings you have to scale along.
- [Tolerances and exact signs](Engine-simulation-tolerances) explains how the program decides whether two numbers are equal, and how you prevent rounding from choosing the wrong side of a line.

## Finding, changing and testing

- [Where to find a mechanism](Engine-simulation-map): which file does what, by question.
- [Rules and open points](Engine-simulation-rules): what holds everywhere, what to think of when you change something, and what does not work yet.
- [Simulation tests](Engine-simulation-tests): which test guards what.
