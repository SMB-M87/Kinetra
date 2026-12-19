# Comments of labs/dotio/tests/include/dotio/testing/worlds.h

Raw material, not published: the comments removed from `labs/dotio/tests/include/dotio/testing/worlds.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Worlds that Dotio's suites build by hand, and the one place where they read or set an
````

Before: `namespace dotio::testing {`

## Line 16

````cpp
/// enemy's AI state and wake an enemy by writing its fields. The class split changes these
````

Before: `namespace dotio::testing {`

## Line 17

````cpp
/// helpers, not every case (https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-dotio-classes).
````

Before: `namespace dotio::testing {`

## Line 20

````cpp
/// The AI states of an enemy as the suites name them, in the order of EnemyStates.
````

Before: `enum class AiState { wander, attack, pursue, recover, kamikaze };`

## Line 23

````cpp
/// The state `enemy` is in.
````

Before: `inline AiState state_of(const Enemy &enemy) {`

## Line 31

````cpp
/// The name of `state`, in lower case.
````

Before: `inline const char *name(AiState state) {`

## Line 48

````cpp
/// Puts `enemy` in `state`, without running it: a new visit of that state.
````

Before: `inline void enter(Enemy &enemy, AiState state) {`

## Line 65

````cpp
/// Counts `cycles` cooldowns spent without sight in the pursuit of `enemy`, which must be
````

Before: `inline void count_pursuit_cycles(Enemy &enemy, int cycles) {`

## Line 66

````cpp
/// pursuing. Throws std::logic_error otherwise.
````

Before: `inline void count_pursuit_cycles(Enemy &enemy, int cycles) {`

## Line 74

````cpp
/// The cooldowns `enemy`, which must be pursuing, spent without sight in this pursuit.
````

Before: `inline int pursuit_cycles(const Enemy &enemy) {`

## Line 75

````cpp
/// Throws std::logic_error otherwise.
````

Before: `inline int pursuit_cycles(const Enemy &enemy) {`

## Line 83

````cpp
/// The shelter search that found nothing which `enemy` remembers, if any, whatever state it
````

Before: `inline const std::optional<ShelterSearch> &failed_shelter(const Enemy &enemy) {`

## Line 84

````cpp
/// is in.
````

Before: `inline const std::optional<ShelterSearch> &failed_shelter(const Enemy &enemy) {`

## Line 89

````cpp
/// Whether the pursuit of `enemy`, which must be pursuing, has used all its cycles. Throws
````

Before: `inline bool pursuit_exhausted(Enemy &enemy) {`

## Line 90

````cpp
/// std::logic_error otherwise.
````

Before: `inline bool pursuit_exhausted(Enemy &enemy) {`

## Line 98

````cpp
/// One update of the movement of `enemy`'s current state, alone: no passing approach and no
````

Before: `inline void move_by_state(Enemy &enemy, float delta = 1) {`

## Line 99

````cpp
/// separation, as Enemy::update() would add.
````

Before: `inline void move_by_state(Enemy &enemy, float delta = 1) {`

## Line 104

````cpp
/// One decision of `enemy`'s current state, alone: no cooldown, contact or sight, as
````

Before: `inline void decide_by_state(Enemy &enemy) {`

## Line 105

````cpp
/// Enemy::tick() would add.
````

Before: `inline void decide_by_state(Enemy &enemy) {`

## Line 110

````cpp
/// Turns `grid` into an empty arena with a one-cell wall along its border.
````

Before: `inline void open_map(Grid &grid) {`

## Line 118

````cpp
/// Opens the cells from (row, column) through (last_row, last_column), both included.
````

Before: `inline void carve(Grid &grid, int row, int column, int last_row, int last_column) {`

## Line 125

````cpp
/// Center of a cell in legacy pixels.
````

Before: `inline kinetra::Vec2 cell_center(int row, int column) {`

## Line 130

````cpp
/// A small easy world on an open arena: player and Ghost at (550, 550) without cooldown,
````

Before: `inline std::unique_ptr<Simulation> fixture() {`

## Line 131

````cpp
/// and one wandering enemy in slot 0 at (850, 550) aimed at the player.
````

Before: `inline std::unique_ptr<Simulation> fixture() {`

## Line 143

````cpp
/// A seeded Medium world whose grid is all wall but the cell (150, 150), where the player
````

Before: `inline std::unique_ptr<Simulation> walled_world(std::uint32_t seed = 42) {`

## Line 144

````cpp
/// stands sealed in, so it sees no enemy and every enemy keeps wandering. The pool is
````

Before: `inline std::unique_ptr<Simulation> walled_world(std::uint32_t seed = 42) {`

## Line 145

````cpp
/// dormant; a case carves its floor and wakes the enemies it needs.
````

Before: `inline std::unique_ptr<Simulation> walled_world(std::uint32_t seed = 42) {`

## Line 155

````cpp
/// Wakes pool slot `slot` of `world`: active, not frozen, at rest at `position`. Its state,
````

Before: `inline Enemy &wake(Simulation &world, std::size_t slot, kinetra::Vec2 position) {`

## Line 156

````cpp
/// route and heading stay as they were.
````

Before: `inline Enemy &wake(Simulation &world, std::size_t slot, kinetra::Vec2 position) {`

## Line 166

````cpp
/// The 20 Hz decision tick of every active enemy that is not frozen, as the application
````

Before: `inline void decision_tick(Simulation &world) {`

## Line 167

````cpp
/// runs it before every third update, after the pursuit group's search (#248).
````

Before: `inline void decision_tick(Simulation &world) {`

## Line 175

````cpp
/// One 60 Hz update of the enemies as dotio::GameTick runs it: the passing step, then their
````

Before: `inline void enemy_update(Simulation &world, float delta = 1, bool invulnerable = false) {`

## Line 176

````cpp
/// movement over `delta` updates. `invulnerable` is the invulnerable debug mode.
````

Before: `inline void enemy_update(Simulation &world, float delta = 1, bool invulnerable = false) {`

## Line 182

````cpp
/// Runs `updates` 60 Hz enemy updates the way the application does: the decision tick
````

Before: `inline void run(Simulation &world, int updates, int first = 0) {`

## Line 183

````cpp
/// before every third one. `first` continues an earlier run. The player, props and
````

Before: `inline void run(Simulation &world, int updates, int first = 0) {`

## Line 184

````cpp
/// projectiles do not move.
````

Before: `inline void run(Simulation &world, int updates, int first = 0) {`

## Line 193

````cpp
// namespace dotio::testing
````
