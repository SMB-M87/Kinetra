# From frame time to simulation ticks

A screen shows 60 pictures per second, or 144, or fewer when the computer is busy. A simulation must not care: the same run has to give the same result on every computer. So the time that passed is cut into equal steps, called *ticks*, and only whole ticks are computed. This page explains how that is counted and how the picture stays smooth.

## Table of contents

- [Counting ticks](#counting-ticks)
- [When the computer cannot keep up](#when-the-computer-cannot-keep-up)
- [All of it in one frame](#all-of-it-in-one-frame)
- [Smooth between two ticks](#smooth-between-two-ticks)
- [Rules in seconds](#rules-in-seconds)
- [Rules that repeat or last a while](#rules-that-repeat-or-last-a-while)
- [Counting per second](#counting-per-second)
- [Limits](#limits)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Counting ticks

Say a simulation runs at 200 ticks per second on a screen with 60 frames per second. Each frame then has room for three and a third ticks. The clock gives three, three, four, and keeps the remainder for the next frame. No time is lost and no tick is cut in half.

There are three clocks, all in [clock.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/clock.h). The application owns the one it uses:

- **`FixedClock`** is the simplest: a fixed step, 1/120 second unless you say otherwise.
- **`TickClock`** is for a rate that the user can change while it runs, up to a million ticks per second. It counts in ticks instead of seconds, so a tiny step loses no precision. A new rate goes on from the last tick.
- **`RunClock`** adds pausing. Each frame you tell it whether the run is `running`, `paused` or does a `single_tick`. Paused time does not pile up, so there is no jump when the run goes on.

A clock reads no time itself. You pass in the seconds, so a test can feed it exactly the times it wants.

## When the computer cannot keep up

After a hitch of two seconds, 400 ticks would be due at once. Computing them takes long, the next frame is late again, and it only gets worse. So every clock has a limit. What lies above it is dropped: the simulation then runs slower than real time for a moment, but the window keeps responding. `FixedClock` takes at most 16 ticks per frame.

For a rate that the user sets, a fixed limit does not work, because nobody knows beforehand what a tick costs. A `TickBudget` measures it:

```cpp
const auto limit = time.limit(budget.ticks(share_of_the_frame));
const auto ticks = clock.advance(elapsed, limit, time.mode());
```

`timed_ticks(budget, advance)` ([timing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/timing.h)) runs the ticks and records how long they took. The budget then says how many fit in the next frame, always at least one.

It believes bad news at once and good news slowly. When ticks get more expensive, the estimate jumps up immediately, because otherwise several frames in a row would be late. When they get cheaper, it falls by a quarter of the difference each time, since one cheap frame proves little. Before the first measurement it allows 64 ticks.

This measures the clock on the wall, so it only decides *when* ticks are computed, never what they compute.

## All of it in one frame

1. The host measures the real time since the previous frame.
2. The application asks its [`TimeControl`](Engine-runtime-time-control) whether the run is paused and how fast it goes.
3. The budget says how many ticks fit in the frame's share of time.
4. The clock says how many are due, up to that number.
5. The ticks run, and their cost goes into the budget.

## Smooth between two ticks

Three ticks in one frame and four in the next: drawn as it is, a body moves unevenly although its speed is constant. The cure is to draw it a little in the past.

`interpolation()` is how far the clock already is into the next tick, from 0 to 1. Keep each body's position before and after the last tick, and draw it at `lerp(before, after, interpolation())`. For an angle use `lerp_angle`, which takes the shorter way around. The picture then lags behind by less than one tick, which nobody sees.

Kinetra does not keep those two positions for you. Only the application knows what moves, and what *jumps*. A body that teleports must not glide through the wall on its way.

After a pause the positions you kept are old. `resumed()` is true in the first frame after it, so you can refresh them. While paused, `interpolation()` is 1: you see the exact state.

## Rules in seconds

"An enemy reloads after two seconds" has to become ticks. `ticks_in(seconds, ticks_per_second)` rounds to the nearest number, and never to zero, so a short rule does not vanish at a low rate. It never throws: a length that is far too long becomes a number that no run ever reaches.

## Rules that repeat or last a while

A gate opens at tick 10, stays open for 3 ticks, and does so again every 20 ticks. A `Schedule` ([schedule.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/schedule.h)) describes that as `{.first = 10, .every = 20, .lasting = 3}`. All its settings are in ticks, except `times`, which is a count:

- **`first`** is the tick of the first start.
- **`every`** is the interval between two starts. With 0 it happens once.
- **`times`** is how often it starts. With 0 it repeats without end.
- **`lasting`** is how long each occurrence runs. The gate is open at 10, 11 and 12. With 0 it starts but never runs, for something that only happens at a moment.

Four functions answer for any tick. `starts_at` says whether an occurrence starts there, and `running_at` whether one is running. `starts_up_to` counts the starts up to and including that tick, so an update of several ticks misses none. `ticks_to_next_start` gives the wait until the next start after that tick, never 0, and is empty when no start follows.

A schedule remembers nothing: each answer follows from the settings and the tick alone. After a jump, a rewind or a restored snapshot there is nothing to repair.

Call `validate` once when you read the settings, because the four functions do not check them. It throws `std::invalid_argument` for more than one time without an interval, and for an occurrence longer than its interval, since occurrences do not overlap. A setting of 0 seconds must become 0 ticks without `ticks_in`, which would make it 1.

## Counting per second

A `RateCounter` turns events into "so many per second" for the statistics. The number changes only every half second, so it can be read. Give it a longer window when few events come: in slow motion half a second may hold three or four ticks, and the rate then reads too low. `RateCounter{1}` counts over a full second.

## Limits

- Time that is negative or not finite throws `std::invalid_argument`, in every clock and every mode, before anything changes.
- An amount of time within a billionth of a whole tick counts as that tick. Otherwise adding up frames of exactly 1/120 second would sometimes come out just below it.
- A [snapshot](Work-workbench#fingerprints-and-snapshots) of a clock holds how far it is, not the rate or step with which it was made.
