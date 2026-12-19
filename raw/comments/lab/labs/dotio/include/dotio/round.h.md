# Comments of labs/dotio/include/dotio/round.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/round.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// The end of a Dotio round: what killed the player, the round's numbers and whether it counts
````

Before: `namespace dotio {`

## Line 11

````cpp
/// for the record. Headless; Simulation::end_round() fills it at the player's death.
````

Before: `namespace dotio {`

## Line 14

````cpp
/// What a Simulation does when the player's health reaches zero.
````

Before: `enum class AfterDeath {`

## Line 16

````cpp
/// Starts the next round at once, at the point of the tick where the player died: what
````

Before: `restart,`

## Line 17

````cpp
/// every run without a person uses (the bench, Evo's teacher, the captures, the tour).
````

Before: `restart,`

## Line 19

````cpp
/// Ends the round and waits for Simulation::continue_round(): the player is inert while the
````

Before: `wait,`

## Line 20

````cpp
/// world runs on (the dying ticks). Dotio's interactive session.
````

Before: `wait,`

## Line 24

````cpp
/// What took the player's last health.
````

Before: `enum class DeathCause {`

## Line 30

````cpp
/// The end of one round, recorded at the player's death.
````

Before: `struct RoundEnd {`

## Line 32

````cpp
/// How many samples health_trace holds: 5 simulated seconds at 10 a second.
````

Before: `static constexpr std::size_t trace_samples = 50;`

## Line 35

````cpp
/// Difficulty, simulated seconds survived, kills (enemies the player's bolts killed in the
````

Before: `RoundNumbers numbers;`

## Line 36

````cpp
/// round, without the cap of Player::kills) and the speed of the fastest bolt shot in the
````

Before: `RoundNumbers numbers;`

## Line 37

````cpp
/// round, in legacy pixels per update.
````

Before: `RoundNumbers numbers;`

## Line 40

````cpp
/// Unit direction from the player toward where the hit came from, in legacy coordinates (+Y
````

Before: `kinetra::Vec2 from{};`

## Line 41

````cpp
/// down): against the arrow's velocity, or toward the kamikaze's center. Zero when the two
````

Before: `kinetra::Vec2 from{};`

## Line 42

````cpp
/// stood on the same point.
````

Before: `kinetra::Vec2 from{};`

## Line 44

````cpp
/// The player's health as a share of its maximum over the round's last 5 simulated seconds,
````

Before: `std::array<float, trace_samples> health_trace{};`

## Line 45

````cpp
/// oldest first, every tenth of a second; the last sample is the death, at 0. A round
````

Before: `std::array<float, trace_samples> health_trace{};`

## Line 46

````cpp
/// shorter than that is padded at the front with 1, the full health it started with.
````

Before: `std::array<float, trace_samples> health_trace{};`

## Line 48

````cpp
/// INVULNERABLE was on in at least one tick of the round.
````

Before: `bool invulnerable_used{};`

## Line 50

````cpp
/// The balance (Simulation::settings() or enemy_tuning()) differed from its difficulty's
````

Before: `bool balance_changed{};`

## Line 51

````cpp
/// preset in at least one tick of the round: debug tuning or an edited balance.
````

Before: `bool balance_changed{};`

## Line 54

````cpp
/// Whether the logic lets the round count for the record: no INVULNERABLE and the preset
````

Before: `[[nodiscard]] bool counts() const { return !invulnerable_used && !balance_changed; }`

## Line 55

````cpp
/// balance throughout. The session adds its own conditions (the run's speed).
````

Before: `[[nodiscard]] bool counts() const { return !invulnerable_used && !balance_changed; }`

## Line 59

````cpp
// namespace dotio
````
