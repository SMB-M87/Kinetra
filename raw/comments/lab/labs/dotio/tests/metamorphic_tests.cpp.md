# Comments of labs/dotio/tests/metamorphic_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/metamorphic_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Metamorphic relations of Dotio on short scenarios (#243, step 11).
````

Before: `#include "dotio/navigation/route.h"`

## Line 2

````cpp
//
````

Before: `#include "dotio/navigation/route.h"`

## Line 3

````cpp
// Each case builds an authored arena, rooms carved into a grid of walls with the player standing
````

Before: `#include "dotio/navigation/route.h"`

## Line 4

````cpp
// out of sight in one of them, wakes enemies in pursuit at their starts, and runs the world
````

Before: `#include "dotio/navigation/route.h"`

## Line 5

````cpp
// update by update as the application does, the decision tick before every third update. The
````

Before: `#include "dotio/navigation/route.h"`

## Line 6

````cpp
// pursuers follow routes to the player and turn to attack when they see it. The case runs the
````

Before: `#include "dotio/navigation/route.h"`

## Line 7

````cpp
// arena as authored and transformed: turned by quarter turns about the grid's center, moved by
````

Before: `#include "dotio/navigation/route.h"`

## Line 8

````cpp
// whole cells, or with its enemies in other pool slots. The transformed arena is the same game,
````

Before: `#include "dotio/navigation/route.h"`

## Line 9

````cpp
// so the run must give the transformed outcome (the design's pursuit statistics, here per
````

Before: `#include "dotio/navigation/route.h"`

## Line 10

````cpp
// enemy): each enemy's sighting, the update at which it turns to attack, within 3 updates
````

Before: `#include "dotio/navigation/route.h"`

## Line 11

````cpp
// (0.05 s, the i4sim convergence checks' tolerance), the same passing plans and their ends, the
````

Before: `#include "dotio/navigation/route.h"`

## Line 12

````cpp
// same updates with contact, and the closest approach within 2 legacy pixels.
````

Before: `#include "dotio/navigation/route.h"`

## Line 13

````cpp
//
````

Before: `#include "dotio/navigation/route.h"`

## Line 14

````cpp
// Pursuit is deterministic; path wander is not: a path wanderer aims at a random point around
````

Before: `#include "dotio/navigation/route.h"`

## Line 15

````cpp
// its waypoint every update, 100 legacy pixels across and 40 high, from one stream drawn in pool
````

Before: `#include "dotio/navigation/route.h"`

## Line 16

````cpp
// order, so a turned or relabeled arena of wanderers is another game by its rule. One case
````

Before: `#include "dotio/navigation/route.h"`

## Line 17

````cpp
// shows that as a finding.
````

Before: `#include "dotio/navigation/route.h"`

## Line 18

````cpp
//
````

Before: `#include "dotio/navigation/route.h"`

## Line 19

````cpp
// A move of the arena by whole 16-cell steps is what a shift of the resident window does to
````

Before: `#include "dotio/navigation/route.h"`

## Line 20

````cpp
// every position an enemy sees (Simulation::stream_around_player() moves every object by the
````

Before: `#include "dotio/navigation/route.h"`

## Line 21

````cpp
// shift and regenerates the grid), so it stands for the design's window shift: an enemy sees
````

Before: `#include "dotio/navigation/route.h"`

## Line 22

````cpp
// window coordinates and the grid alone.
````

Before: `#include "dotio/navigation/route.h"`

## Line 23

````cpp
//
````

Before: `#include "dotio/navigation/route.h"`

## Line 24

````cpp
// A relation that fails beyond its tolerance is a finding; such a case is named `finding:` and
````

Before: `#include "dotio/navigation/route.h"`

## Line 25

````cpp
// marked should_fail, with the run that shows it, until a change fixes it. KINETRA_PRINT_GOLDEN=1
````

Before: `#include "dotio/navigation/route.h"`

## Line 26

````cpp
// prints each arena's sightings and closest approach, authored and transformed.
````

Before: `#include "dotio/navigation/route.h"`

## Line 53

````cpp
/// Updates within which an enemy's arrival must agree: 0.05 s at 60 updates per second.
````

Before: `constexpr int arrival_tolerance_updates = 3;`

## Line 55

````cpp
/// Legacy pixels within which the closest approach of two enemies must agree.
````

Before: `constexpr float approach_tolerance = 2;`

## Line 57

````cpp
/// Legacy pixels by which an enemy may leave its transformed authored position before the
````

Before: `constexpr float divergence = 1;`

## Line 58

````cpp
/// report names the update, for a reader who looks for where two runs part.
````

Before: `constexpr float divergence = 1;`

## Line 60

````cpp
/// A route enemy's distance from its goal within which a wanderer has arrived, as in the
````

Before: `constexpr float arrival = 70;`

## Line 61

````cpp
/// passing suite: a path wanderer passes a waypoint within two thirds of a cell and sways
````

Before: `constexpr float arrival = 70;`

## Line 62

````cpp
/// around it.
````

Before: `constexpr float arrival = 70;`

## Line 64

````cpp
/// The last row and column of the grid.
````

Before: `constexpr int last = Grid::rows - 1;`

## Line 68

````cpp
/// A grid cell.
````

Before: `struct Cell {`

## Line 73

````cpp
/// The cell at the grid's center: where the player of a wander arena stands sealed, away from
````

Before: `constexpr Cell center_cell{Grid::rows / 2, Grid::columns / 2};`

## Line 74

````cpp
/// every arena transformed.
````

Before: `constexpr Cell center_cell{Grid::rows / 2, Grid::columns / 2};`

## Line 77

````cpp
/// Cells from `first` through `last`, both included: a room.
````

Before: `struct Room {`

## Line 82

````cpp
/// One enemy's trip: its start and goal cells.
````

Before: `struct Trip {`

## Line 87

````cpp
/// An authored arena: its rooms, the player's cell, its enemies' trips, whether passing is
````

Before: `struct Arena {`

## Line 88

````cpp
/// on, and how many updates it runs. With a player, every enemy pursues it from its trip's
````

Before: `struct Arena {`

## Line 89

````cpp
/// start, and the trip's goal is unused; without one, the player stands sealed at the grid's
````

Before: `struct Arena {`

## Line 90

````cpp
/// center and every enemy wanders along a route to its goal.
````

Before: `struct Arena {`

## Line 98

````cpp
/// The path switches of #247: today's routes by default.
````

Before: `dotio::PathSettings paths{};`

## Line 102

````cpp
/// How an arena is transformed: turned clockwise as drawn (Y down) by quarter turns about the
````

Before: `struct Transform {`

## Line 103

````cpp
/// grid's center, then moved by whole cells; its enemies in reverse pool slots.
````

Before: `struct Transform {`

## Line 116

````cpp
/// A position in legacy pixels, transformed as its cell is: (x, y) goes to (W - y, x) per
````

Before: `Vec2 transformed(Vec2 point, const Transform &transform) {`

## Line 117

````cpp
/// quarter turn, W the grid's width.
````

Before: `Vec2 transformed(Vec2 point, const Transform &transform) {`

## Line 125

````cpp
/// What a run gives the comparison, per enemy of the authored arena.
````

Before: `struct Outcome : kinetra_lab::testing::PassingTally {`

## Line 127

````cpp
/// Per enemy, the first update after which a pursuer attacks, or a wanderer is within
````

Before: `std::vector<int> arrival_updates;`

## Line 128

````cpp
/// `arrival` of its goal; negative for one that never does.
````

Before: `std::vector<int> arrival_updates;`

## Line 130

````cpp
/// Updates until every enemy arrived, or the whole run: the closest approach, the contacts
````

Before: `int pursuit_updates{};`

## Line 131

````cpp
/// and the passing plans count over these. An attacker's later moves are another subject.
````

Before: `int pursuit_updates{};`

## Line 135

````cpp
/// Per update, every enemy's position, in the frame the run ran in.
````

Before: `std::vector<std::vector<Vec2>> positions;`

## Line 139

````cpp
/// Runs `arena` transformed by `transform`.
````

Before: `Outcome run(const Arena &arena, const Transform &transform) {`

## Line 149

````cpp
// Without a player in the arena, it stands sealed where no enemy sees it.
````

Before: `const auto player = arena.player ? transformed(*arena.player, transform) : center_cell;`

## Line 155

````cpp
// A pursuit must not give up before its enemy sees the player.
````

Before: `world->settings().pursuit_cycles = 1000;`

## Line 168

````cpp
// Each enemy's fear goes with it, not with its slot: it sets how far an attacker keeps
````

Before: `enemy.fear = std::lerp(dotio::Enemy::spawn_fear_min, dotio::Enemy::spawn_fear_max,`

## Line 169

````cpp
// off the player, and initialize() draws it per slot.
````

Before: `enemy.fear = std::lerp(dotio::Enemy::spawn_fear_min, dotio::Enemy::spawn_fear_max,`

## Line 223

````cpp
/// How far a transformed run gets from its authored run transformed alike: the largest
````

Before: `struct Parting {`

## Line 224

````cpp
/// distance of an enemy from its transformed authored position during the pursuit and in the
````

Before: `struct Parting {`

## Line 225

````cpp
/// three seconds after it, and the first update at which it exceeds `divergence`.
````

Before: `struct Parting {`

## Line 231

````cpp
/// Updates after the pursuit over which Parting::after looks: three seconds.
````

Before: `constexpr std::size_t after_updates = 180;`

## Line 258

````cpp
/// Requires of `arena` that its run transformed by `transform` gives its authored run, within
````

Before: `void check_relation(std::string_view name, const Arena &arena, const Transform &transform) {`

## Line 259

````cpp
/// the tolerances.
````

Before: `void check_relation(std::string_view name, const Arena &arena, const Transform &transform) {`

## Line 282

````cpp
// One enemy alone has no closest approach.
````

Before: `if (std::isfinite(base.closest))`

## Line 288

````cpp
/// The arena of the pursuits around corners: a start room, a corridor four cells wide down
````

Before: `std::vector<Room> corner_rooms() {`

## Line 289

````cpp
/// from it and a room at its end, where the player stands out of sight of the start room.
````

Before: `std::vector<Room> corner_rooms() {`

## Line 294

````cpp
/// One enemy pursues the player around two corners.
````

Before: `Arena pursuit_around_corners() {`

## Line 299

````cpp
/// Two enemies pursue the player around two corners, one behind the other.
````

Before: `Arena pursuit_in_column() {`

## Line 304

````cpp
/// Two enemies pursue the player from both ends of a corridor four cells wide into a niche
````

Before: `Arena pursuit_from_both_ends(bool passing = true) {`

## Line 305

````cpp
/// three cells wide off its middle, which bends to where the player stands, so they meet at
````

Before: `Arena pursuit_from_both_ends(bool passing = true) {`

## Line 306

````cpp
/// its mouth.
````

Before: `Arena pursuit_from_both_ends(bool passing = true) {`

## Line 315

````cpp
/// Two path wanderers head-on in an open room, passing in agreed lanes, as in the passing suite.
````

Before: `Arena wanderers_head_on() {`

## Line 323

````cpp
/// Checks `transform` on every pursuit arena, its enemies' routes smoothed and followed as
````

Before: `void check_every_arena(std::string_view name, const Transform &transform,`

## Line 324

````cpp
/// `paths` asks.
````

Before: `void check_every_arena(std::string_view name, const Transform &transform,`

## Line 334

````cpp
/// Dotio's choice of path smoothing (#247, step 6): fillets followed by pure pursuit.
````

Before: `constexpr dotio::PathSettings smoothed_paths{.smoothing = kinetra::PathSmoothing::fillet, .pursuit = true};`

## Line 336

````cpp
// namespace
````

Before: `TEST_CASE("the arena transforms turn about the grid's center and move by whole cells") {`

## Line 384

````cpp
// Wander::execute aims a path wanderer at a random point around its waypoint, 100 legacy
````

Before: `check_relation("quarter turn", wanderers_head_on(), {1});`

## Line 385

````cpp
// pixels across and 40 high, whatever its heading, and draws it every update from one
````

Before: `check_relation("quarter turn", wanderers_head_on(), {1});`

## Line 386

````cpp
// stream in pool order: the authored head-on room and its quarter turn part from the third
````

Before: `check_relation("quarter turn", wanderers_head_on(), {1});`

## Line 387

````cpp
// update on and end with other arrivals and contacts. A rule of the original game; whether
````

Before: `check_relation("quarter turn", wanderers_head_on(), {1});`

## Line 388

````cpp
// it stays is the user's decision.
````

Before: `check_relation("quarter turn", wanderers_head_on(), {1});`
