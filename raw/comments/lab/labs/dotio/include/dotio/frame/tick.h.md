# Comments of labs/dotio/include/dotio/frame/tick.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/frame/tick.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// What one game tick takes from the frame's commands.
````

Before: `struct TickInput {`

## Line 14

````cpp
/// The player's heading in legacy coordinates (+Y down), at most unit length; zero stands.
````

Before: `kinetra::Vec2 heading{};`

## Line 16

````cpp
/// Fire a bolt at the aim this tick.
````

Before: `bool shoot{};`

## Line 18

````cpp
/// The invulnerable debug mode: Debug Mode with INVULNERABLE.
````

Before: `bool invulnerable{};`

## Line 22

````cpp
/// What the systems of one game tick work on, and what they tell the caller: made anew for
````

Before: `struct TickContext {`

## Line 23

````cpp
/// every tick. The references must outlive the run.
````

Before: `struct TickContext {`

## Line 27

````cpp
/// The aim in legacy pixels of the window; StreamWindow moves it when the window streams.
````

Before: `kinetra::Vec2 &aim;`

## Line 29

````cpp
/// Whether the enemies decided in this tick; Decide sets it.
````

Before: `bool decided{};`

## Line 33

````cpp
// The systems of a game tick, in the order GameTick runs them. Each is one part of the tick
````

Before: `struct MovePlayer {`

## Line 34

````cpp
// on a TickContext and keeps no state of its own.
````

Before: `struct MovePlayer {`

## Line 36

````cpp
/// The player takes the input's heading and moves one update; not while the round is over
````

Before: `struct MovePlayer {`

## Line 37

````cpp
/// (Simulation::round_over()).
````

Before: `struct MovePlayer {`

## Line 41

````cpp
/// The window streams around the player, and the aim follows it.
````

Before: `struct StreamWindow {`

## Line 45

````cpp
/// The player is pushed out of the walls.
````

Before: `struct ConstrainPlayer {`

## Line 49

````cpp
/// The player fires a bolt at the aim when the input asks for it, while the round runs.
````

Before: `struct ShootBolt {`

## Line 53

````cpp
/// The decision of every active enemy that is not frozen (Enemy::tick): contact, sight and
````

Before: `struct Decide {`

## Line 54

````cpp
/// the decision of its AI state, after the pursuit group's search (Simulation::plan_pursuits).
````

Before: `struct Decide {`

## Line 55

````cpp
/// GameTick runs it every third tick, 20 Hz.
````

Before: `struct Decide {`

## Line 59

````cpp
/// PASSING: the enemies' passing step of the update, before they move
````

Before: `struct PassEnemies {`

## Line 60

````cpp
/// (Simulation::pass_enemies). The PASSING setting is its switch: while it is off, the step
````

Before: `struct PassEnemies {`

## Line 61

````cpp
/// only forgets the passing events of the last update.
````

Before: `struct PassEnemies {`

## Line 65

````cpp
/// One update of the enemies: movement, separation and walls.
````

Before: `struct MoveEnemies {`

## Line 69

````cpp
/// One update of the crates and their contacts.
````

Before: `struct MoveCrates {`

## Line 73

````cpp
/// One update of the bolts and their hits.
````

Before: `struct MoveBolts {`

## Line 77

````cpp
/// One update of the arrows and their hits.
````

Before: `struct MoveArrows {`

## Line 81

````cpp
/// The player's health and mana are clamped to their maximum, after the rewards of contact
````

Before: `struct ClampPlayer {`

## Line 82

````cpp
/// kills and projectile kills; then the tick ends for the round's numbers
````

Before: `struct ClampPlayer {`

## Line 83

````cpp
/// (Simulation::finish_tick()).
````

Before: `struct ClampPlayer {`

## Line 88

````cpp
/// One game tick of Dotio, at 60 Hz, as a kinetra::Pipeline: the player moves, the window
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 89

````cpp
/// streams around it, the player is pushed out of the walls and shoots, every third tick the
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 90

````cpp
/// enemies decide (20 Hz), the enemies pass each other, and then the enemies, the crates, the
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 91

````cpp
/// bolts and the arrows move, in that order; the player's health and mana are clamped last.
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 92

````cpp
///
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 93

````cpp
/// It holds the count to the enemies' next decision, so one GameTick runs one game. Run it
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 94

````cpp
/// with a new TickContext per tick; TickContext::decided says whether the enemies decided.
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 95

````cpp
/// Every system is on unless the debug menu's SYSTEMS rows switch one off (game_systems):
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 96

````cpp
/// every recorded result is a run of all of them.
````

Before: `using GameTick = kinetra::Pipeline<TickContext, MovePlayer, StreamWindow, ConstrainPlayer, ShootBolt,`

## Line 101

````cpp
/// Every system of GameTick, in tick order, with the label the debug menu's SYSTEMS section
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, GameTick::size> game_systems{{`

## Line 102

````cpp
/// and the `systems off` line give it. Each may be switched off as a debug function: none
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, GameTick::size> game_systems{{`

## Line 103

````cpp
/// writes what a later system needs without a guard in its reader. PassEnemies has no row,
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, GameTick::size> game_systems{{`

## Line 104

````cpp
/// because the PASSING setting (ENEMIES) is its switch.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, GameTick::size> game_systems{{`

## Line 119

````cpp
/// The index of the enemies' decisions (Decide, in its Every) in GameTick, for a timing hook.
````

Before: `inline constexpr std::size_t decide_system = 4;`

## Line 123

````cpp
// namespace dotio
````
