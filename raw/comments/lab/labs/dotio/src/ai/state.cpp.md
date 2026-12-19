# Comments of labs/dotio/src/ai/state.cpp

Raw material, not published: the comments removed from `labs/dotio/src/ai/state.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Distance at which an enemy passes a waypoint, in grid cells: it turns toward the next one
````

Before: `constexpr float waypoint_reach_cells = 0.666f;`

## Line 18

````cpp
/// before it reaches the cell center, so it keeps moving.
````

Before: `constexpr float waypoint_reach_cells = 0.666f;`

## Line 20

````cpp
/// Distance at which a recovering enemy passes the last waypoint of its shelter route, in
````

Before: `constexpr float shelter_reach_cells = 0.1f;`

## Line 21

````cpp
/// grid cells: it hides at the shelter's center.
````

Before: `constexpr float shelter_reach_cells = 0.1f;`

## Line 23

````cpp
/// Look-ahead of pure pursuit along a route, in grid cells, when EnemyTuning::paths asks for
````

Before: `constexpr float pursuit_lookahead_cells = 1;`

## Line 24

````cpp
/// it (#247).
````

Before: `constexpr float pursuit_lookahead_cells = 1;`

## Line 27

````cpp
/// The point `enemy` steers toward on its route `delta` updates after the last one, or
````

Before: `std::optional<kinetra::Vec2> steering_point(Enemy &enemy, float reach, float delta) {`

## Line 28

````cpp
/// nothing while it follows no trip. A waypoint closer than `reach` legacy pixels is passed
````

Before: `std::optional<kinetra::Vec2> steering_point(Enemy &enemy, float reach, float delta) {`

## Line 29

````cpp
/// and the next one taken (PassWithin); after the last one is passed, the trip ends and the
````

Before: `std::optional<kinetra::Vec2> steering_point(Enemy &enemy, float reach, float delta) {`

## Line 30

````cpp
/// enemy still steers toward that waypoint for this update. An enemy at a nonfinite position
````

Before: `std::optional<kinetra::Vec2> steering_point(Enemy &enemy, float reach, float delta) {`

## Line 31

````cpp
/// steers nowhere, so it cannot stop the game.
````

Before: `std::optional<kinetra::Vec2> steering_point(Enemy &enemy, float reach, float delta) {`

## Line 44

````cpp
/// Accelerates `enemy` toward `point` by `force` legacy pixels per update, over `delta`
````

Before: `void accelerate_toward(Enemy &enemy, kinetra::Vec2 point, float force, float delta) {`

## Line 45

````cpp
/// updates and scaled by the difficulty's movement multiplier, as every state does.
````

Before: `void accelerate_toward(Enemy &enemy, kinetra::Vec2 point, float force, float delta) {`

## Line 54

````cpp
/// Velocity of an arrow that `enemy` fires at its target: `arrow_speed` long, aimed at the
````

Before: `kinetra::Vec2 aimed_arrow(const Enemy &enemy, float arrow_speed, float prediction) {`

## Line 55

````cpp
/// target and led by `prediction` times the lead angle of the target's motion.
````

Before: `kinetra::Vec2 aimed_arrow(const Enemy &enemy, float arrow_speed, float prediction) {`

## Line 65

````cpp
/// Plans a new route when the enemy follows none, its route ends in another cell than the
````

Before: `void follow_target(Enemy &enemy) {`

## Line 66

````cpp
/// player's (the player moved since the route was planned), or, in the pursuit group (#248), it
````

Before: `void follow_target(Enemy &enemy) {`

## Line 67

````cpp
/// leads through another cell than Enemy::pursuit_goal's: the route to the player, or in the
````

Before: `void follow_target(Enemy &enemy) {`

## Line 68

````cpp
/// group a route to the goal that goes on to the player, so the enemy keeps its pace through the
````

Before: `void follow_target(Enemy &enemy) {`

## Line 69

````cpp
/// goal instead of stopping there. An enemy that leaves the group keeps its route while it still
````

Before: `void follow_target(Enemy &enemy) {`

## Line 70

````cpp
/// ends at the player. A failed plan keeps the old route, as the original game did.
````

Before: `void follow_target(Enemy &enemy) {`

## Line 81

````cpp
// plan_route() gives the waypoints after its start, so the goal is not repeated.
````

Before: `const auto rest = plan_route(grid, *enemy.pursuit_goal, enemy.target);`

## Line 90

````cpp
// namespace
````

Before: `void Wander::execute(Enemy &enemy, const float delta) const {`

## Line 100

````cpp
// The original game aims at a random point around the waypoint, wider than tall, every
````

Before: `const float angle =`

## Line 101

````cpp
// update, so path wanderers sway along their route.
````

Before: `const float angle =`

## Line 149

````cpp
// Kamikaze is a last-health behavior; fuzzy combat rules still choose when to commit.
````

Before: `if (enemy.hits_remaining == 1 &&`

## Line 201

````cpp
// The last waypoint is the shelter itself: the enemy goes all the way to its center.
````

Before: `const float reach =`

## Line 222

````cpp
// Seen without a shelter to go to, or caught near the player: look for a (new) shelter.
````

Before: `const bool seen_without_route = enemy.line_of_sight && !enemy.route.following();`

## Line 236

````cpp
// A search that found nothing is repeated only when one of its cells, the fear, the walls
````

Before: `if (memory.failed_shelter != search) {`

## Line 237

````cpp
// or the spawn changed. Sight is tested from the player's exact position, so a step within
````

Before: `if (memory.failed_shelter != search) {`

## Line 238

````cpp
// its cell could hide a cell that was in sight; that shelter waits for the next cell change.
````

Before: `if (memory.failed_shelter != search) {`

## Line 277

````cpp
// namespace dotio
````
