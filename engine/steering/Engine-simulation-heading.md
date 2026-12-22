# Steering a body that must turn first

A fish does not swim sideways. To go somewhere else it has to turn first, and while it turns it drifts on a little in its old direction. This page describes a small model for things that move like that: they push forward, turn at a limited rate, and slip less sideways than forward.

## Table of contents

- [What it can do](#what-it-can-do)
- [One step](#one-step)
- [Choosing the numbers](#choosing-the-numbers)
- [Why it is computed this way](#why-it-is-computed-this-way)

[Simulation](Engine-simulation) · [Documentation index](Home)

## What it can do

A `HeadingBody` in [heading_body.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/heading_body.h) has a velocity, a direction it faces, and a turning speed. In every step you give it two wishes: how hard to push forward, and how fast to turn. A negative push goes backward. The creatures of the lab Evo can move this way.

Facing and moving are two different things here. A body can face north and still slide east for a while, as a car does on ice.

It is not the `Body` of the [physics](Engine-math-physics-bodies). That one collides and has a shape; this one only moves. If the body also has to bump into things, you put the two together yourself.

## One step

`step_heading_body` does three things, in this order:

1. **The turning speed follows the wish**, with a delay. It never goes past what you asked for and never above the maximum.
2. **The body turns** by that speed.
3. **The velocity changes.** It is split in a part along the new direction and a part across it. The push acts on the forward part, and drag slows down each part by its own amount.

## Choosing the numbers

- **Forward drag** sets the top speed: the push divided by the drag. Without forward drag there is no top speed.
- **Side drag** decides how much it slips. Make it much larger than the forward drag and the body behaves as if it has a keel: it goes where it points. In a steady turn it then follows a circle with a radius of its speed divided by its turning rate.
- **Turn time** is the delay with which the turning speed follows. Zero means at once.
- **Turn rate** is the fastest it can turn. Ask for an infinite turn and it turns as fast as it can that way.

All units are yours, as long as you use one length and one time throughout. Angles are in radians, counterclockwise positive.

## Why it is computed this way

**It stays stable at any step.** The simple way to compute drag, "subtract drag times speed", goes wrong with a large step: it subtracts more than there is and the body shoots backward. Here the new speed is the old one *divided* by something greater than one. So a body without a push only slows down, and the top speed is reached without a separate limit.

**There is no angle in it.** The direction is kept as an arrow of length one, not as a number of degrees. Turning it then takes no sine or cosine, only a square root. That matters because sine and cosine differ in the last bit between platforms, and a square root does not. The same creature therefore swims the same path everywhere ([same seed, same run](Engine-simulation-determinism)).

A step of zero seconds returns the body unchanged. A negative step, numbers that are not finite, a direction of length zero and negative limits throw `std::invalid_argument`. Only the wished turn may be infinite.
