# Comments of labs/dotio/include/dotio/presentation/sound.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/sound.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
// Dotio's sound moments (labs/dotio/README.md, "Sound"; SMB-M87/Kinetra-Lab#828): the session
````

Before: `#include "dotio/ai/state.h"`

## Line 4

````cpp
// reads its world after the ticks of a frame, compares it with what it saw the frame before, and
````

Before: `#include "dotio/ai/state.h"`

## Line 5

````cpp
// queues an effect from Kinetra's palette for each moment. It only reads the simulation, so a
````

Before: `#include "dotio/ai/state.h"`

## Line 6

````cpp
// run with sound reaches the same state as one without.
````

Before: `#include "dotio/ai/state.h"`

## Line 20

````cpp
/// What the session saw of its world in the last frame, to tell this frame's moments.
````

Before: `class SoundMoments {`

## Line 23

````cpp
/// Health and mana the player regenerates per tick (Player::health, Player::mana); a frame
````

Before: `static constexpr float health_regeneration = 0.01f, mana_regeneration = 0.1f;`

## Line 24

````cpp
/// that runs many ticks, at a high UPS, expects that much more.
````

Before: `static constexpr float health_regeneration = 0.01f, mana_regeneration = 0.1f;`

## Line 26

````cpp
/// Health below the frame's expected value that counts as a hit: an arrow takes 10, a
````

Before: `static constexpr float hit_loss = 1.0f;`

## Line 27

````cpp
/// kamikaze 30.
````

Before: `static constexpr float hit_loss = 1.0f;`

## Line 29

````cpp
/// Mana above the frame's expected value that counts as a catch (+20, +40 from a recovering
````

Before: `static constexpr float catch_gain = 5.0f;`

## Line 30

````cpp
/// enemy), even with a shot's 10 spent in the same frame.
````

Before: `static constexpr float catch_gain = 5.0f;`

## Line 32

````cpp
/// Frame seconds after a warning before the next can sound, so a swarm does not beep on.
````

Before: `static constexpr double warning_gap = 2.0;`

## Line 35

````cpp
/// Compares `simulation`, after a frame that ran `ticks` ticks, with the last call and queues
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 36

````cpp
/// on `cues`: death() when the player died (the round ended in AfterDeath::wait, or the world
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 37

````cpp
/// reset in restart; the reset that continue_round() makes is silent), else hit() when health is
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 38

````cpp
/// below what `ticks` of regeneration leave and pickup() at 0.8 when mana is above it; and
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 39

````cpp
/// warning() at 0.8 when more enemies are kamikaze than before, frozen ones included so that
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 40

````cpp
/// one coming back into the active area beeps not, at most once per warning_gap of
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 41

````cpp
/// `elapsed` frame seconds. The first call only looks. Reads, never writes.
````

Before: `void observe(Simulation &simulation, std::uint64_t ticks, double elapsed, kinetra_lab::SoundCues &cues) {`

## Line 86

````cpp
// namespace dotio
````
