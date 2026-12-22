# Making sounds without sound files

A click, a hit, a pickup: Kinetra plays them without a single sound file. Each sound is described by a few numbers and computed while it plays. That leaves nothing to record, to license or to ship, and a sound can be tested like any other code.

## Table of contents

- [Playing a sound](#playing-a-sound)
- [Making your own](#making-your-own)
- [Settings](#settings)
- [How it is mixed](#how-it-is-mixed)
- [Adding to it](#adding-to-it)
- [Limits](#limits)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Playing a sound

```cpp
runtime.audio().play(sounds::hit(), 0.8f);
```

There are five ready-made sounds for moments that every game has: `click`, `hit`, `pickup`, `death` and `warning`. The menus have their own set, `sounds::ui`, with `click`, `hover`, `start` and `error`: short, soft thumps that stay below the sounds of the game.

**Play sounds where you draw, never in the simulation.** The simulation reports that something was hit; the part that shows it decides how that sounds. So a run is the same with and without a sound device, and nothing ever waits for sound.

A computer without a sound device is no problem. The device opens at the first sound that can be heard. If that fails, `available()` becomes false, `error()` says why, and the program goes on in silence.

## Making your own

A `SoundEffect` ([sound.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/sound.h)) is up to eight tones together. A tone needs three choices.

**The wave** is its character: a sine is round, a square sounds like an old game console, a triangle and a saw lie in between, and noise is a hiss. The pitch can slide from one frequency to another. A falling pitch sounds like a thump, a rising one like a reward.

**The shape in time:** it rises during `attack`, stays at its volume during `hold` and fades during `release`. The fade can be a straight line, which suits short blips. Or it can fall fast at first and then slower, as a struck object does. A knock or a bell needs the second.

**A filter**, if you like. A `lowpass` makes a harsh wave softer, a `highpass` thinner. A `bandpass` keeps only what lies around one frequency and turns a burst of noise into a tick.

Keep an effect as a constant in your application. Volumes run from 0 to 1, lengths up to 10 seconds; what lies outside is brought back to the nearest value.

## Settings

An application keeps a `SoundSettings` for the whole run and hands it to `audio().apply(settings)` after every change:

- `on`: sound on or off. On by default.
- `volume`: for everything, from 0 to 1. The default is 0.3.
- `ui`: the sounds of the menus. On by default. There is no row for it in the settings; an application that wants silent menus switches it off itself.

The rows SOUND and VOLUME are [ready-made](Engine-launcher-overlays-settings#rows-every-application-shares).

## How it is mixed

The `SoundMixer` adds up all sounds that play at the moment, sample by sample. It knows no sound device. A test can therefore compute a sound and compare every sample, and the same calls always give the same samples, noise included.

At most 16 sounds play at once. One more replaces the oldest. Switching sound off mutes the running ones but lets them run on, so that half a sound does not suddenly come back later.

The system asks for new samples about every 11 milliseconds, on a thread of its own. Why not pass them along with each frame? Because a slow frame would then be heard as a gap in the sound. Moving a window can hold up the frames; the sound goes on.

This means that the mixer may do nothing that takes unknown time. It takes no memory and has a fixed upper limit of work per sample. Keep it that way when you extend it.

## Adding to it

- **A new ready-made sound** is a function in `sounds::`, shorter than 1.5 seconds, with its name in the palette case of [sound_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/sound_tests.cpp).
- **A new wave, fade or filter** gets its value in the enum, its branch in `SoundMixer::next_sample()` and a test. Choose the default so that all existing sounds stay as they are.
- **To listen to the menu sounds**, set `KINETRA_SOUND_WAV_DIR` and run the suite: it writes them as WAV files.

## Limits

- Use `audio()` on the main thread only. The mixer itself is not safe for two threads; `Audio` guards it with the device's lock.
- Videos made with the capture tool have no sound of the game.
