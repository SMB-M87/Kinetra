# Comments of labs/demo/tests/include/demo/testing/scenes.h

Raw material, not published: the comments removed from `labs/demo/tests/include/demo/testing/scenes.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// What Demo's suites share: the tick, the session's camera, the bodies and the arena of a
````

Before: `namespace demo::testing {`

## Line 22

````cpp
/// hand-built scene, the overlap between movers and the comparison with a recorded line.
````

Before: `namespace demo::testing {`

## Line 23

````cpp
/// The class split changes these helpers, not every case
````

Before: `namespace demo::testing {`

## Line 24

````cpp
/// (https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#demo).
````

Before: `namespace demo::testing {`

## Line 27

````cpp
/// The Demo's fixed tick in seconds, for Simulation::update().
````

Before: `inline constexpr float tick = float(tick_seconds);`

## Line 29

````cpp
/// Elapsed time of one frame in seconds that runs exactly one tick at the real-time UPS,
````

Before: `inline constexpr double frame_seconds = tick_seconds;`

## Line 30

````cpp
/// for Application::advance().
````

Before: `inline constexpr double frame_seconds = tick_seconds;`

## Line 32

````cpp
/// Largest allowed overlap between two moving bodies, in world units: contact correction
````

Before: `inline constexpr float max_penetration = 0.01f;`

## Line 33

````cpp
/// leaves about 0.001, more means the bodies ran into each other.
````

Before: `inline constexpr float max_penetration = 0.01f;`

## Line 35

````cpp
/// Navigation area of the authored scenarios, in world units; arena() uses the same.
````

Before: `inline constexpr kinetra::Aabb arena_area{{-22, -14}, {22, 14}};`

## Line 38

````cpp
/// The camera of a new Demo session in a 1280 by 800 window.
````

Before: `inline kinetra::Camera2D session_camera() {`

## Line 46

````cpp
/// A fixed box of the given half extents: a wall.
````

Before: `inline kinetra::Body wall(kinetra::Vec2 position, kinetra::Vec2 half_extents) {`

## Line 56

````cpp
/// A controlled disc without friction: the player or an agent. The default radius is an
````

Before: `inline kinetra::Body mover(kinetra::Vec2 position, float radius = 0.45f) {`

## Line 57

````cpp
/// agent's, in world units.
````

Before: `inline kinetra::Body mover(kinetra::Vec2 position, float radius = 0.45f) {`

## Line 67

````cpp
/// A scene in the authored arena: the frame walls of the fixed scenarios with `inner`
````

Before: `inline Simulation arena(const std::vector<kinetra::Vec2> &starts, std::vector<kinetra::Body> inner = {},`

## Line 68

````cpp
/// walls inside them, the player of `player_radius` in a corner as mover 0, and one awake
````

Before: `inline Simulation arena(const std::vector<kinetra::Vec2> &starts, std::vector<kinetra::Body> inner = {},`

## Line 69

````cpp
/// agent at each of `starts`, agent i on mover i + 1. It starts from Gravity, the one
````

Before: `inline Simulation arena(const std::vector<kinetra::Vec2> &starts, std::vector<kinetra::Body> inner = {},`

## Line 70

````cpp
/// authored scenario without agents; the agents hold no showcase and wander until commanded.
````

Before: `inline Simulation arena(const std::vector<kinetra::Vec2> &starts, std::vector<kinetra::Body> inner = {},`

## Line 85

````cpp
/// Where the body of agent `agent` (an index into the population's agents) is.
````

Before: `inline kinetra::Vec2 position(const Simulation &scene, std::size_t agent) {`

## Line 90

````cpp
/// Where the player's body is.
````

Before: `inline kinetra::Vec2 player_position(const Simulation &scene) {`

## Line 95

````cpp
/// Largest overlap between two moving bodies of the scene right now, in world units; zero
````

Before: `inline float deepest_overlap(const Simulation &scene) {`

## Line 96

````cpp
/// when none touch.
````

Before: `inline float deepest_overlap(const Simulation &scene) {`

## Line 108

````cpp
/// The overlap check of require_crowd_invariants() is quadratic in the number of moving
````

Before: `inline constexpr int overlap_interval_frames = 20;`

## Line 109

````cpp
/// bodies, so it runs every this many frames.
````

Before: `inline constexpr int overlap_interval_frames = 20;`

## Line 112

````cpp
/// Requires the crowd invariants of `scene` after frame `frame` of a run: an intact
````

Before: `inline void require_crowd_invariants(const Simulation &scene, int frame) {`

## Line 113

````cpp
/// swept-event budget, finite motion, a population within its cap, every agent on a moving
````

Before: `inline void require_crowd_invariants(const Simulation &scene, int frame) {`

## Line 114

````cpp
/// body of its own that is not the player's, and, every overlap_interval_frames frames, no
````

Before: `inline void require_crowd_invariants(const Simulation &scene, int frame) {`

## Line 115

````cpp
/// two moving bodies deeper into each other than max_penetration. The first violation stops
````

Before: `inline void require_crowd_invariants(const Simulation &scene, int frame) {`

## Line 116

````cpp
/// the case, because later frames build on the broken state.
````

Before: `inline void require_crowd_invariants(const Simulation &scene, int frame) {`

## Line 140

````cpp
/// Adds the motion of every moving body of `scene` to `fingerprint`, in mover order.
````

Before: `inline void add_motion(kinetra::Fingerprint &fingerprint, const Simulation &scene) {`

## Line 151

````cpp
/// True when KINETRA_PRINT_GOLDEN=1 asks for the current recorded lines.
````

Before: `inline bool print_golden() {`

## Line 157

````cpp
/// Compares the line `actual` of the run `name` with the recorded `expected`; a mismatch
````

Before: `inline void check_recorded(std::string_view name, const std::string &actual, const std::string &expected) {`

## Line 158

````cpp
/// shows both. With KINETRA_PRINT_GOLDEN=1 it also prints `actual`, for a deliberate update.
````

Before: `inline void check_recorded(std::string_view name, const std::string &actual, const std::string &expected) {`

## Line 165

````cpp
// namespace demo::testing
````
