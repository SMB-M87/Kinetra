# Comments of labs/i4sim/src/simulation/per_tick_settings.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/per_tick_settings.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
// The conversions run in double and round once to float: 400 / 200, 24,000 / 200² and
````

Before: `float speed_per_step(const MotionSettings &settings) {`

## Line 12

````cpp
// 0.16 * 200 then give the floats 2, 0.6 and 32 that the factory used before the physical
````

Before: `float speed_per_step(const MotionSettings &settings) {`

## Line 13

````cpp
// time step, where float arithmetic would give 31.999999 for the horizon.
````

Before: `float speed_per_step(const MotionSettings &settings) {`

## Line 27

````cpp
// namespace i4sim
````

Before: `namespace i4sim::detail {`

## Line 45

````cpp
// A distance: the speed in millimeters per second times seconds.
````

Before: `.passing_progress = float(settings.speed * passing_progress_seconds),`

## Line 72

````cpp
// namespace i4sim::detail
````
