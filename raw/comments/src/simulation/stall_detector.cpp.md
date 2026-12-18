# Comments of src/simulation/stall_detector.cpp

Raw material, not published: the comments removed from `src/simulation/stall_detector.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````cpp
/// Whether the detector watches the mover in this step: it follows its own route and has
````

Before: `bool watched(const StallProgress &mover) {`

## Line 24

````cpp
/// gone at least a step without progress.
````

Before: `bool watched(const StallProgress &mover) {`

## Line 29

````cpp
/// Throws unless `movers` are the movers of `progress` in full.
````

Before: `void check_movers(std::span<const StallMover> movers, std::span<const StallProgress> progress) {`

## Line 57

````cpp
/// A mover's footprint with its leg and heading, for the diagnosis.
````

Before: `struct Leg {`

## Line 63

````cpp
/// Whether `other` lies ahead of `mover` on the part of its leg it can cover before it
````

Before: `bool blocks_leg(const Leg &mover, const Body &other, const StallObservation &settings) {`

## Line 64

````cpp
/// reacts and stops. A neighbor on a later leg may have left by the time the mover gets
````

Before: `bool blocks_leg(const Leg &mover, const Body &other, const StallObservation &settings) {`

## Line 65

````cpp
/// there, so only the leg within reach counts.
````

Before: `bool blocks_leg(const Leg &mover, const Body &other, const StallObservation &settings) {`

## Line 76

````cpp
/// The first neighbor, in mover order, pushing `movers[index]` back. A mover near its goal
````

Before: `std::optional<std::size_t> pushing(std::span<const Leg> legs, std::span<const StallMover> movers,`

## Line 77

````cpp
/// can be pushed away from it by a neighbor whose route runs through its place: both creep
````

Before: `std::optional<std::size_t> pushing(std::span<const Leg> legs, std::span<const StallMover> movers,`

## Line 78

````cpp
/// along, so neither stands nor opposes the other.
````

Before: `std::optional<std::size_t> pushing(std::span<const Leg> legs, std::span<const StallMover> movers,`

## Line 102

````cpp
/// Footprints, legs and headings of `movers`, which validate() accepted.
````

Before: `std::vector<Leg> legs_of(std::span<const StallMover> movers) {`

## Line 113

````cpp
/// Whether `mover` and `other` oppose each other head-on: each blocks the other's leg, their
````

Before: `bool opposes(const Leg &mover, const Leg &other, const StallObservation &settings) {`

## Line 114

````cpp
/// legs point against each other, and neither makes headway along its own.
````

Before: `bool opposes(const Leg &mover, const Leg &other, const StallObservation &settings) {`

## Line 116

````cpp
// Reciprocal avoidance can keep a pair moving sideways in place. Judge speed along
````

Before: `return std::abs(dot(mover.body.velocity, mover.heading)) <= settings.stop_speed &&`

## Line 117

````cpp
// each leg to tell that from making headway.
````

Before: `return std::abs(dot(mover.body.velocity, mover.heading)) <= settings.stop_speed &&`

## Line 124

````cpp
/// The first observed neighbor, in mover order, opposing `movers[index]` head-on.
````

Before: `std::optional<std::size_t> opposing(std::span<const Leg> legs, std::span<const StallMover> movers,`

## Line 137

````cpp
// A standing blocker on the leg comes first, wherever it lies in mover order.
````

Before: `for (std::size_t i = 0; i < legs.size(); ++i)`

## Line 150

````cpp
// namespace
````

Before: `void validate(const StallObservation &settings, std::span<const StallMover> movers) {`

## Line 154

````cpp
// The bodies are ValidBody values: validated when they were made or moved, so a step
````

Before: `for (const auto &mover : movers) {`

## Line 155

````cpp
// checks only what a mover adds to its body.
````

Before: `for (const auto &mover : movers) {`

## Line 192

````cpp
// On the leg's axis the yielder steps to its right as it faces the holder: the side on
````

Before: `const auto across = perpendicular(leg.heading);`

## Line 193

````cpp
// which avoid_collisions() passes. Backing off as well gives it room to turn aside, where a
````

Before: `const auto across = perpendicular(leg.heading);`

## Line 194

````cpp
// step straight across stopped against a third mover or a wall more often (design:
````

Before: `const auto across = perpendicular(leg.heading);`

## Line 195

````cpp
// Kinetra-Lab's head-on standstills).
````

Before: `const auto across = perpendicular(leg.heading);`

## Line 212

````cpp
// A caller can restart its progress count and count the next step at once, with the
````

Before: `return !started || goal != mover.destination || mover.no_progress <= last_no_progress;`

## Line 213

````cpp
// goal unchanged; a count that does not grow is a new observation.
````

Before: `return !started || goal != mover.destination || mover.no_progress <= last_no_progress;`

## Line 220

````cpp
// A restarted observation counts this step as its first.
````

Before: `if (restarts(mover))`

## Line 239

````cpp
// Measure backtracking from the turning point, including motion that straddles the
````

Before: `if (forward_peak - forward >= excursion) {`

## Line 240

````cpp
// anchor without getting far from it on either side.
````

Before: `if (forward_peak - forward >= excursion) {`

## Line 248

````cpp
// Keep the sideways reference independent of small advances along the axis, so a
````

Before: `const auto sideways = delta - axis * forward;`

## Line 249

````cpp
// sustained sideways excursion can set a new axis.
````

Before: `const auto sideways = delta - axis * forward;`

## Line 262

````cpp
// One pass checks the progress and looks for a mover whose episode starts in this step.
````

Before: `bool finite_values = true, states = true, onset = false;`

## Line 263

````cpp
// Only a new episode reads the movers in full, and almost every step starts none: ask for
````

Before: `bool finite_values = true, states = true, onset = false;`

## Line 264

````cpp
// them only in a step that does, and before any track changes, so that a rejected or
````

Before: `bool finite_values = true, states = true, onset = false;`

## Line 265

````cpp
// failing call leaves the detector as it was.
````

Before: `bool finite_values = true, states = true, onset = false;`

## Line 298

````cpp
// The movers are at hand and valid: no search for an onset, and no check against them.
````

Before: `return advance(progress_, movers, settings, now);`

## Line 305

````cpp
// Computing every mover's footprint is most of the cost of a diagnosis, so the legs wait
````

Before: `std::vector<Leg> legs;`

## Line 306

````cpp
// until the first one.
````

Before: `std::vector<Leg> legs;`

## Line 309

````cpp
// Movers beyond the span are gone: their episodes end, and an index that comes back
````

Before: `for (std::size_t i = progress.size(); i < tracks_.size(); ++i)`

## Line 310

````cpp
// starts afresh.
````

Before: `for (std::size_t i = progress.size(); i < tracks_.size(); ++i)`

## Line 319

````cpp
// A track that never started holds no episode and nothing a later step reads: the
````

Before: `if (!watching && !track.started)`

## Line 320

````cpp
// step that next watches the mover starts it afresh.
````

Before: `if (!watching && !track.started)`

## Line 327

````cpp
// A step without observation leaves the track unstarted, so the next observed
````

Before: `track.started = watching;`

## Line 328

````cpp
// step anchors it at the mover, whatever its goal.
````

Before: `track.started = watching;`

## Line 338

````cpp
// observe() asked for the movers because Track::starts_episode() found this
````

Before: `if (movers.size() != progress.size())`

## Line 339

````cpp
// onset; a rule changed in one place and not the other would index past them.
````

Before: `if (movers.size() != progress.size())`

## Line 356

````cpp
// namespace kinetra
````
