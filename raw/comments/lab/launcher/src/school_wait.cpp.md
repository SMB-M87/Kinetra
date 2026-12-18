# Comments of launcher/src/school_wait.cpp

Raw material, not published: the comments removed from `launcher/src/school_wait.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The longest the schools take before the first pupil leaves, in seconds: about 2 s in a
````

Before: `#ifdef NDEBUG`

## Line 17

````cpp
/// Release build and half a minute in a Debug build (SMB-M87/Kinetra-Lab#550), with room.
````

Before: `#ifdef NDEBUG`

## Line 23

````cpp
/// The wait panel's width, in panel pixels.
````

Before: `constexpr float panel_width = 230;`

## Line 25

````cpp
/// Frames a school without a thread (evo::school::Start::on_wait) draws before it runs and
````

Before: `constexpr int frames_before_hold = 2;`

## Line 26

````cpp
/// the page holds: the browser shows a drawn frame only once the frame's callback returned.
````

Before: `constexpr int frames_before_hold = 2;`

## Line 28

````cpp
// namespace
````

Before: `SchoolWait::SchoolWait(evo::school::SchoolRun::Job job, std::size_t pupils, std::string schools, Found found)`

## Line 47

````cpp
// Without a thread the schools run here, once the wait was on screen.
````

Before: `if (run_->start() == evo::school::Start::on_wait && frames_ >= frames_before_hold)`

## Line 72

````cpp
// The world's first frame: no time passed in it yet.
````

Before: `world_->advance(0, input, camera);`

## Line 92

````cpp
// Without a thread the page holds on this frame while the schools run, so it says so
````

Before: `const bool holds = run_->start() == evo::school::Start::on_wait;`

## Line 93

````cpp
// instead of counting.
````

Before: `const bool holds = run_->start() == evo::school::Start::on_wait;`

## Line 107

````cpp
// The progress bar: a pupil per step, filled as they leave school.
````

Before: `const float track = panel.size.x - 2 * padding;`

## Line 140

````cpp
// A bound that passed grows, so the wait never promises what it cannot keep.
````

Before: `const int waited = static_cast<int>(std::clamp(seconds, 0.0, 1e6));`

## Line 165

````cpp
// namespace launcher
````
