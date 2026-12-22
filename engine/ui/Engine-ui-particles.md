# Particles for explosions and other effects

An explosion is a handful of small squares that fly apart, slow down and fade. Kinetra keeps and moves those squares for you. This page explains how to set them off, why they look the same on every computer, and how to draw them and the other effects.

## Table of contents

- [A burst of particles](#a-burst-of-particles)
- [Decoration only](#decoration-only)
- [Drawing the effects](#drawing-the-effects)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## A burst of particles

You describe one effect as a `Burst`: where it starts, how many particles, how fast and how long they live, their size and color. Each particle gets a direction drawn evenly around the circle, and a speed and a life somewhere between your limits. A burst that says nothing else has 16 particles that live 0.4 to 0.8 seconds. Units are your own: use world units for an effect in the world.

A `ParticleField` ([particles.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/particles.h)) holds all particles of an application. `emit(burst, motion)` adds a burst and `advance(seconds)` moves everything, with optional gravity and drag. When a particle has lived its life it is gone.

The field has a fixed size, 512 by default and at most 4,096. When it is full, the oldest particles make room. So a wild scene can never make the field grow without end and slow the game down.

Which seconds you pass is a choice. For an effect in a menu, use real time. For one in the world, use real time multiplied by the speed of the run, so that an explosion slows down along with slow motion.

## Decoration only

Particles stay outside the simulation. Nothing in the world reads them, so a run gives exactly the same result with particles on, off or calm, and a test holds that.

They are repeatable too. The field has its own random generator with its own seed and avoids the parts of the standard library that differ between platforms. The same seed and the same frame times give the same particles, bit for bit, on Linux, Windows and in the browser. One exception: a build for a processor that multiplies and adds in one step, such as `x86-64-v3` or arm64, rounds differently and gives other bits.

The number of particles follows the theme's `particle_scale`. Under [calm mode](Engine-ui-theme#calm-mode) that is zero, and `emit` adds nothing.

## Drawing the effects

The effects themselves need no window. The functions that draw them are in [effects.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/effects.h) and use the colors and the motion of the window's theme:

- **Particles:** `draw_particles(renderer, field)` draws each as a square that fades with its age.
- **Shake:** `ScopedShake` moves the camera while it exists and puts it back when it ends. Make one around the drawing of the world and leave it out around the menus, so they stay still.
- **Flash:** `draw_flash` fills a rectangle with a color that fades.
- **Pulse:** `draw_pulse_ring` draws the spreading ring around a point in the world. The body is yours to draw, larger by `pulse.scale(motion)`.
- **Popping text:** `draw_text_pop` draws text centered on a point of the screen. It keeps the text within the window, also at its largest.

Each knows its steady form under calm mode: a border instead of the flash, a still ring instead of the pulse, an outline around the text. They all use one line width, `highlight_width(theme)`, so they look related. The outline of small text is thinner than that, because the font holds only so much room around a letter; and without the [normal font](Engine-ui-drawing#when-the-font-cannot-be-used) there is no outline at all.

## Limits

- The constructor of a field throws `std::invalid_argument` for a size outside 1 to 4,096, for negative drag and for gravity that is not finite.
- `emit` throws it for a negative number of particles, for limits in the wrong order, and for a life that is not above zero.
- A frame time that is not positive moves nothing.
- The field may be used by one thread at a time.
