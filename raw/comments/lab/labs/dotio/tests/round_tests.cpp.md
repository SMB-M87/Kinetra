# Comments of labs/dotio/tests/round_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/round_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The end of a round at the player's death (#476 step 1): AfterDeath::wait keeps the round over
````

Before: `#include "dotio/frame/tick.h"`

## Line 2

````cpp
// with an inert player until continue_round(), and RoundEnd records the round. The restart mode's
````

Before: `#include "dotio/frame/tick.h"`

## Line 3

````cpp
// bit-for-bit equality with the old reset is the fingerprint case "a seeded run with deaths
````

Before: `#include "dotio/frame/tick.h"`

## Line 4

````cpp
// reproduces its recorded characterization in the restart mode" in dotio_tests.cpp.
````

Before: `#include "dotio/frame/tick.h"`

## Line 25

````cpp
/// An easy world on an open arena, the player at rest in the middle of the resident window (so
````

Before: `std::unique_ptr<Simulation> arena(AfterDeath mode) {`

## Line 26

````cpp
/// a game tick does not stream it) and four dormant enemies far away, ending rounds by `mode`.
````

Before: `std::unique_ptr<Simulation> arena(AfterDeath mode) {`

## Line 45

````cpp
/// Lets `seconds` of the round pass through Simulation::stream_enemies(), then opens the arena
````

Before: `void survive(Simulation &world, float seconds) {`

## Line 46

````cpp
/// again, which the residency of the stream had walled in from its seed's terrain.
````

Before: `void survive(Simulation &world, float seconds) {`

## Line 52

````cpp
/// Shoots an arrow at the player from `distance` legacy pixels in direction `side`, which
````

Before: `void shoot_arrow_at_player(Simulation &world, kinetra::Vec2 side, float distance = 100) {`

## Line 53

````cpp
/// reaches it within the update.
````

Before: `void shoot_arrow_at_player(Simulation &world, kinetra::Vec2 side, float distance = 100) {`

## Line 59

````cpp
/// Runs `ticks` game ticks with `input`, aiming at `aim`.
````

Before: `void run_ticks(Simulation &world, const dotio::TickInput &input, int ticks, kinetra::Vec2 aim = {}) {`

## Line 75

````cpp
/// Wakes a kamikaze in `slot` touching the player from direction `side`, and lets it decide.
````

Before: `void bump_kamikaze(Simulation &world, std::size_t slot, kinetra::Vec2 side) {`

## Line 86

````cpp
// namespace
````

Before: `TEST_CASE("in the wait mode an arrow's lethal hit ends the round and the dying player is inert") {`

## Line 109

````cpp
// The dying ticks: input moves and shoots nothing, another arrow and a kamikaze do no harm,
````

Before: `shoot_arrow_at_player(*world, {0, 1});`

## Line 110

````cpp
// health does not regenerate and the round's time stands.
````

Before: `shoot_arrow_at_player(*world, {0, 1});`

## Line 124

````cpp
// A bolt still in flight kills, but earns the dead player nothing.
````

Before: `auto &target = wake(*world, 1, died_at + kinetra::Vec2{300, 0});`

## Line 139

````cpp
// Continuing a round that runs does nothing.
````

Before: `world->continue_round();`

## Line 197

````cpp
// The bolt runs its five updates to the enemy.
````

Before: `for (int update = 0; update < 6 && enemy.is_active; ++update)`

## Line 203

````cpp
// The player's own shot at the capped kills: 6 + 10 * 101 / 100 legacy pixels per update.
````

Before: `player.mana = player.max_mana;`

## Line 222

````cpp
// Six seconds of ticks, the player standing while its health falls by a quarter a tick.
````

Before: `dotio::GameTick tick;`

## Line 239

````cpp
// Sample k of the round is taken in update 6k - 1 (counting from 0), after regeneration.
````

Before: `for (std::size_t i = 0; i + 1 < trace.size(); ++i) {`

## Line 246

````cpp
// A round shorter than five seconds starts at full health before its first sample.
````

Before: `world->continue_round();`

## Line 274

````cpp
// INVULNERABLE in one tick of the round, off again before the death.
````

Before: `world->continue_round();`

## Line 282

````cpp
// The next round counts again.
````

Before: `world->continue_round();`

## Line 286

````cpp
// A balance changed for one tick and restored, then the enemy tuning changed at the death.
````

Before: `world->continue_round();`
