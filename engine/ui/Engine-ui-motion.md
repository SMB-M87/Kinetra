# Motion helpers: slide, shake, flash and pulse

A game feels alive when a hit shakes the screen, a pickup glows and a panel slides open. The same effects can make a player sick, or run at a different speed on another computer. Kinetra's motion helpers avoid both: they run on real time, look the same at every frame rate, and all obey calm mode.

## Table of contents

- [How every effect works](#how-every-effect-works)
- [Sliding and following](#sliding-and-following)
- [Shaking and flashing](#shaking-and-flashing)
- [Pulses and popping text](#pulses-and-popping-text)
- [Three named strengths](#three-named-strengths)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## How every effect works

You own the effect as a value, start it when something happens, move it forward each frame by the seconds that passed, and ask it what to draw.

```cpp
Shake shake(seed, feedback_neutral.shake_offset, feedback_neutral.shake_fade_seconds);
shake.add(feedback_neutral.shake_trauma);        // the player is hit
shake.advance(real_seconds);                     // every frame
const ScopedShake shaken(runtime, shake);        // around the drawing of the world
```

Three rules hold for all of them:

- **They use the time of the frame, not of the simulation.** The outcome of a run never depends on an effect, and a paused game can still fade out a panel.
- **The frame rate makes no difference.** One step of 0.1 second ends where ten steps of 0.01 second end.
- **They ask how much they may move at the moment you draw.** You pass the theme's `Motion`, so calm mode switched on during an effect takes hold in the next frame.

Under calm mode an event still has to be visible. Each effect therefore has a steady form: while `highlighted(motion)` is true you draw something that stands still, such as an outline. All of them live in [motion.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/motion.h) and need no window.

## Sliding and following

**A transition** goes from 0 to 1 and back, for a panel that opens and closes. `Transition` has `open()`, `close()` and `toggle()`; `progress()` tells where it stands. Turned around halfway, it runs back from there instead of jumping. Put the progress through an easing curve, such as `ease_out_cubic`, to make it start fast and land softly.

**A follower** lets a shown number chase a real one, for a bar that slides to its new value. `Follower` covers half the way in its half-life. It never shoots past its target, also when the target changes while it is moving. `snap(value)` sets it without movement.

Under calm mode both arrive at once.

## Shaking and flashing

**Shake** works with *trauma*, a number from 0 to 1. A hit adds some, and it fades by itself. The screen moves by trauma times itself, so a small hit is barely noticeable and several in a row are violent. `offset(motion)` gives the movement. The noise comes from a seed, so the same seed shakes the same way on every platform.

**Flash** also guards the player. More than three flashes in one second can trigger a seizure; the web accessibility guideline WCAG 2.2 draws the same line. `trigger(motion)` therefore says whether this flash may show, and refuses one that comes within a third of a second after the last. A refused flash shows its steady highlight instead, so no event goes unnoticed.

## Pulses and popping text

**Pulse** is for something that happens at a point: a pickup, an order done. The body swells a little and a ring spreads around it. `scale(motion)` is for the body, `ring_scale(motion)` for the ring.

**TextPop** is for words at a moment, such as "WAVE CLEARED". The text starts large and lands at its normal size while it fades in, then stands still until you call `stop()`. Text elsewhere never moves: a pop is something you start, not a property of a text style.

[Particles](Engine-ui-particles) are the fifth kind of effect, and that page also shows how each effect is drawn.

## Three named strengths

How hard should a hit shake? Instead of every application guessing, there are three sets of numbers that belong together. They are called `FeedbackStrength`:

| Strength | Shake: offset, trauma, fade | Flash: length, opacity | Pulse: length, growth, ring | Text pop: length, from |
| --- | --- | --- | --- | --- |
| `feedback_tight` | 4, 0.5, 0.6 s | 0.10 s, 25% | 0.25 s, +12%, 1.6× | 0.20 s, 1.15× |
| `feedback_neutral` | 8, 0.6, 0.6 s | 0.18 s, 40% | 0.40 s, +25%, 2.2× | 0.30 s, 1.4× |
| `feedback_playful` | 14, 0.8, 0.6 s | 0.28 s, 60% | 0.60 s, +45%, 3× | 0.45 s, 2× |

*Takeaway:* pick one strength for your application and take every number from it, so that all its effects feel like one hand made them.

A strength is a look, not a rule of a game. That is why it lives in the engine.

## Limits

- A length must be finite and not negative; for a pulse, a text pop, a flash and the fade of a shake it must be above zero. Otherwise the constructor throws `std::invalid_argument`.
- A flash may last at most a third of a second, the shortest time between two flashes.
- A ring or a starting size below 1 is refused, as is a negative growth.
- A frame time that is negative or not a number counts as zero. Scales are kept in a sane range too: a shake at most 1, a transition at most 4 times as long.
- None of these may be used from two threads at once.
