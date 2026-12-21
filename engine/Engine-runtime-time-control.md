# Pause, step and slow motion

You see something odd in a simulation. You want to hold it, go forward one step at a time, and then look at it again in slow motion. The time control keeps track of what you asked for, and tells the clock in every frame what to do.

## Table of contents

- [Holding time](#holding-time)
- [Slow motion changes nothing else](#slow-motion-changes-nothing-else)
- [Pausing for a panel](#pausing-for-a-panel)
- [Slowing to a stop](#slowing-to-a-stop)
- [Steering from a program](#steering-from-a-program)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Holding time

A `TimeControl` ([time_control.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/time_control.h)) sits beside the application's [clock](Engine-runtime-clocks). The keys, the [buttons](Engine-ui-widgets#time-controls) and a program that steers from outside all change this one object. In every frame its answers go to the clock:

```cpp
clock.follow_rate(time.rate(base_rate));
time.ran(clock.advance(elapsed, time.limit(budget), time.mode()));
```

It reads no keys and no time itself, so a test can drive it.

**Pause.** `set_paused` or `toggle_pause`. When the run goes on, steps that were still waiting are forgotten.

**One step.** `request_step()` pauses the run if it was running and lets one tick through in the next frame. `request_steps(count)` queues more, one per frame, so you see each of them.

**Run to a moment.** `run_to(current, target)` runs at normal speed and pauses exactly at that tick. This helps when you know that something goes wrong at tick 4,000. It works only if you pass `limit()` to the clock and report back with `ran()`, as above. Without that it does not know when it has arrived.

**Slow motion.** `cycle_speed()` goes through normal speed, a half, a quarter and an eighth, and back.

## Slow motion changes nothing else

At a quarter of the speed there are a quarter as many ticks per second, but each tick is as long as always. So the run does *exactly* the same, only spread over four times as many frames. What you see in slow motion is what happened, not an approximation of it.

That is also why it never goes faster than normal. Whoever wants a faster run raises the application's own base rate.

## Pausing for a panel

When the settings panel opens, the game should stand still. When it closes, the game should go on, unless the player had already paused it. `ModalPause` ([modal_pause.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/modal_pause.h)) remembers that:

```cpp
time.set_paused(modal_pause.update(overlay_open, time.paused()));
```

Call it once per frame, after the panel's own update. It pauses when the panel opens and puts back what was before when it closes. It does not know which panel that is.

## Slowing to a stop

At the end of a round the action should not freeze from one frame to the next, but run out. A `Slowdown` ([slowdown.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/slowdown.h)) lets the speed fall from full to zero in a smooth curve over a time you choose. After that the picture stands still a moment longer before you show the [end screen](Engine-ui-end-screen).

- `start()` begins it, and `advance(real_seconds)` moves it on.
- `rate_factor()` is what you multiply the rate with.
- `frozen()` becomes true when the run stands still. Use the paused mode from then on, because a clock does not accept a rate of zero.
- `done()` says that the extra moment is over.

A slow-down of one second lets a third of a second of the run pass. In [calm mode](Engine-ui-theme#calm-mode) give it a length of zero: the run then stops at once.

When it starts and how long it takes is a decision of the game.

## Steering from a program

A program can pause, step and run to a tick as well, through the [control interface](Engine-control). When a person presses *step* while the program is in the middle of five steps, one step is left and the other steps are dropped. The program's answer still says five; the tick in it tells the truth.
