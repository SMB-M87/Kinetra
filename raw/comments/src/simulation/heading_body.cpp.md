# Comments of src/simulation/heading_body.cpp

Raw material, not published: the comments removed from `src/simulation/heading_body.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 27

````cpp
// namespace
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 35

````cpp
// The implicit (backward Euler) form of a first-order lag: a weighted mean of the current
````

Before: `const float asked = std::clamp(command.turn, -rate, rate);`

## Line 36

````cpp
// and the asked turn, so it lands between them at every dt, where the explicit form would
````

Before: `const float asked = std::clamp(command.turn, -rate, rate);`

## Line 37

````cpp
// overshoot once dt exceeds the turn time. The clamp after it holds a body whose limits
````

Before: `const float asked = std::clamp(command.turn, -rate, rate);`

## Line 38

````cpp
// shrank below its present spin.
````

Before: `const float asked = std::clamp(command.turn, -rate, rate);`

## Line 45

````cpp
// A step along the tangent and back onto the unit circle: a square root instead of a sine
````

Before: `next.heading = normalized(body.heading + perpendicular(body.heading) * (next.angular_velocity * dt));`

## Line 46

````cpp
// and cosine, so the heading rounds the same on every C library.
````

Before: `next.heading = normalized(body.heading + perpendicular(body.heading) * (next.angular_velocity * dt));`

## Line 48

````cpp
// Drag per axis of the new frame, implicitly: v' (1 + k dt) = v + a dt. Stable at every dt,
````

Before: `const Vec2 side = perpendicular(next.heading);`

## Line 49

````cpp
// with thrust / forward_drag as its fixed point, and a part without thrust only shrinks,
````

Before: `const Vec2 side = perpendicular(next.heading);`

## Line 50

````cpp
// where an exact decay would need an exponential. In floats a step stops changing v once
````

Before: `const Vec2 side = perpendicular(next.heading);`

## Line 51

````cpp
// its change, k dt times the gap to the top speed, falls under half a float step of v: the
````

Before: `const Vec2 side = perpendicular(next.heading);`

## Line 52

````cpp
// speed ends within 1 + 1 / (k dt) float steps of it (any form of the step does).
````

Before: `const Vec2 side = perpendicular(next.heading);`

## Line 61

````cpp
// namespace kinetra
````
