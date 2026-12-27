# Calculating with vectors, angles and aim

Everything in a simulated world has a place, a direction and a speed, and all three are pairs of numbers. This page describes the small functions that calculate with those pairs, from the length of a route to the point where an archer must aim to hit a moving target. Most are ordinary school geometry. The interesting part is where ordinary code would go slightly wrong.

## Table of contents

- [Points and directions](#points-and-directions)
- [Angles](#angles)
- [Boxes and routes](#boxes-and-routes)
- [Tiny moves that disappear](#tiny-moves-that-disappear)
- [Aiming at something that moves](#aiming-at-something-that-moves)
- [How high a rise still goes](#how-high-a-rise-still-goes)
- [Which side of a line](#which-side-of-a-line)

[Math and physics](Engine-math-physics) · [Documentation index](Home)

## Points and directions

A `Vec2` holds an x and a y, and stands for a position, a velocity or a direction. It lives in [math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h) with the usual operations: adding, scaling, dot and cross product, length, distance, rotation.

A `Vec2` checks nothing. An infinity or a NaN travels on through the calculation, and the function at the edge of a mechanism calls `finite()` when it needs real numbers. Two vectors are equal only when they are exactly equal. That is right for a value that was copied or replayed, such as a position that must not have moved. For two results that may round differently, compare with a tolerance.

Two edge cases have a fixed answer. The direction of a zero vector, `normalized({0, 0})`, is zero. The distance to a segment without length is the distance to its point.

To turn several vectors by the same angle, make one `Rotation`: it computes the sine and cosine once and keeps them.

The functions on this page are flat. Vectors of three numbers serve [the camera that looks at an angle](Engine-ui-camera-views#from-the-world-to-the-screen), [solid shapes in 3D](Engine-math-physics-solids) and [turning in 3D](Engine-math-physics-turning).

## Angles

An angle that keeps turning grows without end, and a large float has little precision left for the part that matters. `wrapped_angle` brings it back between −π and π exactly, so it stays as precise as a fresh one. An odd multiple of π may come out at either end of that range. For the turns you write most, `half_turn` is π and `quarter_turn` is half of that.

`lerp_angle` blends two angles along the shorter way around, and does not wrap its result. `lerp` blends two points or two numbers and does not clamp its parameter: ask for 1.5 and you go past the end. For two numbers, 0 and 1 give exactly the first and the second.

For `sin`, `cos`, `exp`, `atan2` and `asin`, simulation code uses Kinetra's own versions and never the `std::` ones on floats. The standard ones differ in the last bit between platforms, and one bit is enough to change a long run. [Same seed, same run](Engine-simulation-determinism) explains how they work and which compiler flags break them.

A screen counts Y downward and the world counts it upward; `flip_y` is the mirror between the two.

## Boxes and routes

An `Aabb` is a box whose sides follow the axes, given by its lowest and highest corner. It is valid when the lowest really is the lowest on both axes, and nothing checks that for you. Boxes that touch count as overlapping. `expanded` moves the sides outward; with a negative margin it shrinks the box, and past the middle that leaves an invalid one. `merged` gives the box around two others.

`polyline_length` adds up the legs of a route, and `loop_length` adds the way back to the start as well. Both are zero when there is nothing to add.

`polyline_within` cuts a route off where it first leaves a circle around its start. Use it to draw a body's planned route without scribbling outside the body. A route that comes back into the circle later is not followed. Because the result is a center line, pass the radius of the body less half the line's width.

## Tiny moves that disappear

A float has about seven digits. A body at position 100,000 that moves 0.001 per step does not move at all: the sum rounds back to where it was, however often you repeat it. Slow bodies far from the origin simply freeze.

`advance(position, move, carry)` solves this. It adds the move and keeps what rounding threw away in `carry`, to be added the next time. The moves then add up to within one float step of their exact sum. Keep one carry per position, start it at zero, and clear it when you put the position somewhere else yourself.

## Aiming at something that moves

An archer who aims at where a runner *is* always misses. Two functions answer where to aim instead.

`intercept_time` gives the first moment at which a projectile of a given speed can meet a target that keeps its velocity. The aim point is then the target's offset plus its velocity times that moment. The answer is empty when the target cannot be reached, for example because it runs away faster than the projectile flies. When both are about equally fast, the usual formula divides by almost zero, so within a tolerance the caller chooses (in squared speed) a simpler equation takes over. How far ahead an enemy is *allowed* to aim is a rule of the game, not of this function.

`lead_angle` gives the same lead as an angle, from the two speeds and the angle at which the target moves. It uses Kinetra's own sine and arcsine, so a recorded game that aims with it plays back the same everywhere.

## How high a rise still goes

A ball thrown upward slows down evenly until it hangs still for a moment, and that is its highest point. `peak_height` tells where that will be while the ball is still rising, from its height, its upward speed and its deceleration. For a body that only gravity slows, the deceleration is the strength of gravity as a positive number. From 1 m, rising at 2 m/s and slowing by 4 m/s², it reaches 1.5 m.

The answer is `height + rising_speed² / (2 × deceleration)`. A point that rests or falls is at its peak already, so its own height comes back.

The deceleration must be finite and above zero, because without one the rise never ends. Any other value throws `std::invalid_argument`, even when the point falls, so a wrong setting shows at once. A NaN in the height or the speed comes back as NaN.

## Which side of a line

Many geometric decisions come down to one question: does point C lie left or right of the line from A to B? With floats, a point almost on the line can get the wrong answer. `orient2d` gives the answer that exact arithmetic would give for the same floats. Swapping two points negates it exactly, and a coordinate that is not finite gives an unspecified sign. [Tolerances and exact signs](Engine-simulation-tolerances) tells where Kinetra uses it and how you switch it on.
