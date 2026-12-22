# Noticing that a mover is stuck

A mover that stands still is not always stuck. It may have arrived, be waiting its turn, or be held by the game. And a mover that is stuck does not always stand still: it may dance back and forth forever. This page explains how the engine tells the difference, how it finds the cause, and how it measures the time that movers lose.

## Table of contents

- [Two questions, two tools](#two-questions-two-tools)
- [When a mover counts as stuck](#when-a-mover-counts-as-stuck)
- [Five causes](#five-causes)
- [What to pass in each step](#what-to-pass-in-each-step)
- [Choosing the settings](#choosing-the-settings)
- [Measuring lost time](#measuring-lost-time)
- [When things change](#when-things-change)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Two questions, two tools

- **Is this mover stuck, and why?** `StallDetector` answers that for each mover, so the game can do something about it.
- **How much time is lost to waiting?** `ProgressWindows` answers that for a whole run, so that you can compare two versions of a game.

Neither moves anything. [Who goes first](Engine-navigation-traffic) describes what can be done about a stall.

## When a mover counts as stuck

The game counts for each mover how many steps it went without progress, and decides itself what progress is. The detector watches every mover with a count above zero. If that lasts `threshold_steps`, an *episode* starts: the mover is stuck. The detector looks for the cause at that moment and keeps it for the whole episode.

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Observing: a step without progress
    Observing --> Episode: long enough,<br/>the cause is recorded
    Observing --> Idle: progress again
    Episode --> Idle: progress again
```

*Takeaway:* an episode lasts exactly as long as the lack of progress, and keeps the diagnosis it began with.

An observation also starts afresh when the mover gets another goal. The start and the end of an episode come back as events.

While it watches, the detector counts how often the mover turns back. It notes in which direction the mover went away from its starting point. If the mover then comes back by more than `excursion`, that is one reversal. In this way it recognizes the dance.

## Five causes

The first one that fits is the diagnosis:

1. **A stationary blocker.** Somebody stands on the line to the next point.
2. **An opposing mover.** Two stand in each other's way, and neither makes headway along its own line. Moving sideways does not count as headway, since avoidance can keep a pair shuffling in place.
3. **Pushed back.** The mover goes backward while a neighbor ahead drives at it. This happens to a mover near its goal, when the route of another runs through that spot.
4. **Oscillating.** It turned back at least `oscillation_reversals` times.
5. **Unknown.** None of these.

The detector looks only at the part of the line that the mover can soon reach. Whoever stands further on may be gone by the time it gets there. For causes 1 to 3 the diagnosis also names the neighbor.

## What to pass in each step

For each mover the detector needs its body, the point it drives to now, its final goal, the count, and a state:

- **observed**: it follows its own route and is watched;
- **busy**: something else controls it, such as a [passing agreement](Engine-navigation-passing); it is not watched, but others can see it move;
- **standing**: it is parked, and can block others;
- **absent**: it is not there.

That is a lot of data for a crowd in which almost nobody is stuck. So there is a cheaper way. Pass only `StallProgress` for each mover (position, goal, count and state) and a function that returns the rest. The detector calls that function only in a step in which an episode starts. i4sim does it like this: working out the exact shapes is most of the cost, and it is almost never needed.

The two must describe the same movers, or the detector refuses them.

## Choosing the settings

`StallObservation` has no defaults, because each value depends on the size and speed of your movers. The most important ones:

- `threshold_steps`: how long before it counts. In steps, so convert it when your step changes.
- `excursion`: how far back and forth counts as a movement, and not as trembling.
- `stop_speed`: below it a mover makes no headway.
- `lookahead` and `clearance`: how far ahead, and how wide, the detector looks for a blocker.
- `opposing_cosine`, `ahead_cosine` and `pushing_reach`: how much head-on counts as head-on, and how near a pusher must be.

`pushing_neighbor()` and `opposing_neighbor()` do the tests for cause 2 and 3 on their own. The [right of way](Engine-navigation-traffic#right-of-way) uses the same ones.

## Measuring lost time

How long do movers wait in a run? The obvious way is to look at the speed in each step. That fails: a mover that trembles has a speed, and how much depends on the size of the step.

`ProgressWindows` looks at the *displacement* instead. It cuts time into windows, of 0.1 seconds in i4sim. A window counts as waiting when the mover wanted to get somewhere all that time, kept the same destination, and ended within a small distance of where it began, 1 mm in i4sim. So trembling is waiting, at 200 steps per second just as at 3,200.

You get the number of windows per mover, the current unbroken wait of a mover, and the total over all in seconds.

Three things to know:

- **A wait shorter than a window is not seen**, and neither is one that starts halfway through a window until the next one opens.
- **Pass the time as `tick / rate`**, not as a sum of small steps. Rounding errors add up, and a boundary would end up in another tick. A time within a billionth of a window from a boundary counts as on it.
- **A list that becomes shorter** ends the measurement of the movers that fell off. If one comes back it starts at zero, but the total keeps what was counted.

## When things change

`clear()` forgets everything; use it when you renumber your movers. With the detector, the episodes then end without events.

If your world has a moving origin, neither tool can be moved along. [Moving the origin](Engine-navigation-state#what-cannot-be-moved) tells what happens then.

The code is in [stall_detector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/stall_detector.h) and [progress_windows.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/progress_windows.h). [Decision 0018](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0018-stall-remedies-in-the-engine) tells why this belongs to the engine, and the [design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation#the-waiting-measure) explains the measure of waiting.
