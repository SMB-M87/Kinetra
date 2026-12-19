# Comments of labs/dotio/include/dotio/ai/wander.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/ai/wander.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
// Steering wander: how an enemy roams in its WANDER state under WanderMode::steering.
````

Before: `inline constexpr float wander_drift_limit_rad = 0.35f;`

## Line 11

````cpp
// It follows Enemy::wander_heading, which drifts at random on every decision tick, and turns
````

Before: `inline constexpr float wander_drift_limit_rad = 0.35f;`

## Line 12

````cpp
// away from walls that its three feelers touch on every update. No path is planned.
````

Before: `inline constexpr float wander_drift_limit_rad = 0.35f;`

## Line 13

````cpp
// Angles are radians in legacy coordinates: a heading h points along (cos h, sin h), and
````

Before: `inline constexpr float wander_drift_limit_rad = 0.35f;`

## Line 14

````cpp
// because +Y points down the screen, a positive turn is clockwise on screen.
````

Before: `inline constexpr float wander_drift_limit_rad = 0.35f;`

## Line 16

````cpp
/// Largest drift of the wander heading per decision tick (20 Hz), to either side, in radians.
````

Before: `inline constexpr float wander_drift_limit_rad = 0.35f;`

## Line 18

````cpp
/// Length of the forward feeler in grid cells; it reaches 0.7 cells beyond the enemy's body.
````

Before: `inline constexpr float wander_forward_feeler_cells = 0.9f;`

## Line 20

````cpp
/// Length of each side feeler in grid cells.
````

Before: `inline constexpr float wander_side_feeler_cells = 0.6f;`

## Line 22

````cpp
/// Angle between the wander heading and each side feeler, in radians.
````

Before: `inline constexpr float wander_side_feeler_angle_rad = 0.6f;`

## Line 24

````cpp
/// Turn away from a single blocked side feeler, in radians per update at the 60 Hz step.
````

Before: `inline constexpr float wander_side_turn_rad_per_update = 0.15f;`

## Line 25

````cpp
/// Three updates turn further than one decision tick can drift, so drift cannot hold an
````

Before: `inline constexpr float wander_side_turn_rad_per_update = 0.15f;`

## Line 26

````cpp
/// enemy against a wall.
````

Before: `inline constexpr float wander_side_turn_rad_per_update = 0.15f;`

## Line 28

````cpp
/// Turns tried in this order when the forward feeler is blocked, each to the enemy's
````

Before: `inline constexpr std::array<float, 3> wander_fan_rad{0.8f, 1.6f, 2.4f};`

## Line 29

````cpp
/// preferred side first and then to the other, in radians. A half turn comes last.
````

Before: `inline constexpr std::array<float, 3> wander_fan_rad{0.8f, 1.6f, 2.4f};`

## Line 32

````cpp
/// Positions in the array wander_feelers() returns: the forward feeler, and the side feelers
````

Before: `inline constexpr std::size_t wander_forward_feeler = 0, wander_positive_feeler = 1,`

## Line 33

````cpp
/// at the heading plus and minus wander_side_feeler_angle_rad.
````

Before: `inline constexpr std::size_t wander_forward_feeler = 0, wander_positive_feeler = 1,`

## Line 37

````cpp
/// The three feelers steering wander tests for `enemy`, as segments in legacy coordinates.
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 38

````cpp
///
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 39

````cpp
/// Each starts at the enemy's position and follows its wander heading; the order is given by
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 40

````cpp
/// wander_forward_feeler, wander_positive_feeler and wander_negative_feeler. A feeler is
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 41

````cpp
/// blocked when its world's Grid::is_intersecting_any_cell reports a hit for it. steer_wander() tests exactly
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 42

````cpp
/// these segments, so a drawing of them shows what the logic sees. Reads the enemy's
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 43

````cpp
/// position and heading and Grid::cell_size; changes nothing.
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy);`

## Line 46

````cpp
/// Gives `enemy` a random wander heading and preferred turning side from its world's
````

Before: `void randomize_wander(Enemy &enemy);`

## Line 47

````cpp
/// Simulation::wander_random(). Enemy::initialize() and Enemy::reset() call it; the enemy must
````

Before: `void randomize_wander(Enemy &enemy);`

## Line 48

````cpp
/// belong to a world.
````

Before: `void randomize_wander(Enemy &enemy);`

## Line 51

````cpp
/// Decision tick of steering wander: turns the heading of `enemy` by a random amount within
````

Before: `void drift_wander_heading(Enemy &enemy);`

## Line 52

````cpp
/// wander_drift_limit_rad, drawn from its world's Simulation::wander_random().
````

Before: `void drift_wander_heading(Enemy &enemy);`

## Line 55

````cpp
/// Update of steering wander for `enemy` over `delta` updates (1 at the 60 Hz step).
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 56

````cpp
///
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 57

````cpp
/// A blocked forward feeler turns the heading to the first free direction of wander_fan_rad
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 58

````cpp
/// and then a half turn, and makes the side that was free the preferred one; when every
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 59

````cpp
/// direction is blocked the heading stays. Otherwise one blocked side feeler turns the
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 60

````cpp
/// heading away from it and prefers that side; two blocked side feelers change nothing.
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 61

````cpp
/// The enemy then gains speed along its heading: EnemyTuning::wander_force scaled by `delta`
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 62

````cpp
/// and DifficultySettings::movement_multiplier. Stops Enemy::route.
````

Before: `void steer_wander(Enemy &enemy, float delta);`

## Line 64

````cpp
// namespace dotio
````
