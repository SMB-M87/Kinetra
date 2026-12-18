# Comments of labs/dotio/include/dotio/ai/state.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/ai/state.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The color an enemy and its debug drawings have in each AI state; the PATHS parts of the
````

Before: `namespace state_color {`

## Line 17

````cpp
/// debug menu show them as swatches. Safe for everyone (SMB-M87/Kinetra-Lab#501): Okabe-Ito's
````

Before: `namespace state_color {`

## Line 18

````cpp
/// sky blue, yellow, vermilion and bluish green, and a deep violet for kamikaze, at least
````

Before: `namespace state_color {`

## Line 19

````cpp
/// kinetra::distinct_distance apart under normal, protan, deutan and tritan vision
````

Before: `namespace state_color {`

## Line 20

````cpp
/// (palette_tests).
````

Before: `namespace state_color {`

## Line 24

````cpp
/// The maze's floor, which the world is cleared to, and the ink of the state glyphs
````

Before: `inline constexpr kinetra::Color floor{0, 0, 0};`

## Line 25

````cpp
/// (StateGlyph), so a glyph reads as a hole in the body.
````

Before: `inline constexpr kinetra::Color floor{0, 0, 0};`

## Line 27

````cpp
/// Every state's color, in the order of the states: wander, pursue, attack, recover, kamikaze.
````

Before: `inline constexpr std::array all{wander, pursue, attack, recover, kamikaze};`

## Line 29

````cpp
// namespace state_color
````

Before: `enum class StateGlyph {`

## Line 31

````cpp
/// The glyph an enemy shows inside its body in each AI state, the second cue beside its color
````

Before: `enum class StateGlyph {`

## Line 32

````cpp
/// (SMB-M87/Kinetra-Lab#501, the user's pick of 2026-12-11): it tells the states apart at any
````

Before: `enum class StateGlyph {`

## Line 33

````cpp
/// color vision.
````

Before: `enum class StateGlyph {`

## Line 35

````cpp
/// WANDER: a wave.
````

Before: `wave,`

## Line 37

````cpp
/// PURSUE: a chevron pointing right.
````

Before: `chevron,`

## Line 39

````cpp
/// ATTACK: a cross.
````

Before: `cross,`

## Line 41

````cpp
/// RECOVER: a plus.
````

Before: `plus,`

## Line 43

````cpp
/// KAMIKAZE: an exclamation mark.
````

Before: `exclamation,`

## Line 47

````cpp
/// What the debug views and the movement read per state: its label, its color, its glyph and
````

Before: `struct EnemyStateTraits {`

## Line 48

````cpp
/// the force of EnemyTuning it moves with. Every state type names its own as `traits`.
````

Before: `struct EnemyStateTraits {`

## Line 50

````cpp
/// Upper case, as the AI labels and the inspector show it.
````

Before: `const char *label;`

## Line 57

````cpp
/// What a recovering enemy's last shelter search that found nothing was given. A search that
````

Before: `struct ShelterSearch {`

## Line 58

````cpp
/// finds nothing settles every cell it may enter, which takes milliseconds, so it is not
````

Before: `struct ShelterSearch {`

## Line 59

````cpp
/// repeated while the enemy's cell, the player's cell, the fear, the walls and the enemy's
````

Before: `struct ShelterSearch {`

## Line 60

````cpp
/// spawn are the same: the state counts it as failed again, at a decision's cost.
````

Before: `struct ShelterSearch {`

## Line 68

````cpp
// The AI states of an enemy, one type each. A state has a movement, execute(), run every
````

Before: `struct Wander {`

## Line 69

````cpp
// update, which accelerates the enemy, and a decision, decide(), run at every decision tick,
````

Before: `struct Wander {`

## Line 70

````cpp
// which fires, plans routes and may enter the next state (Enemy::enter). An object of a state
````

Before: `struct Wander {`

## Line 71

````cpp
// type holds the data of one visit to the state, so entering a state starts that data afresh;
````

Before: `struct Wander {`

## Line 72

````cpp
// what a state keeps beyond a visit it declares as its `Memory` (kinetra::StateWithMemory).
````

Before: `struct Wander {`

## Line 73

````cpp
// The enemy passed to execute() and decide() must be the one in that state.
````

Before: `struct Wander {`

## Line 75

````cpp
/// Roams until the player comes into sight, then attacks. EnemyTuning::wander chooses how:
````

Before: `struct Wander {`

## Line 76

````cpp
/// by steering along Enemy::wander_heading (wander.h), or along a route (plan_route) to a
````

Before: `struct Wander {`

## Line 77

````cpp
/// random free cell at most five cells away.
````

Before: `struct Wander {`

## Line 85

````cpp
/// Holds a fear-dependent distance from a visible player and shoots ahead of it. Loses sight:
````

Before: `struct Attack {`

## Line 86

````cpp
/// pursue; out of ammunition: recover; close, warrior fear and midway ammunition at one hit
````

Before: `struct Attack {`

## Line 87

````cpp
/// left (fuzzy rule): kamikaze.
````

Before: `struct Attack {`

## Line 95

````cpp
/// Follows a route to the player after losing sight of it, replanned when the player leaves
````

Before: `struct Pursue {`

## Line 96

````cpp
/// the route's last cell; in the pursuit group (#248), through its Enemy::pursuit_goal. Sight:
````

Before: `struct Pursue {`

## Line 97

````cpp
/// attack; DifficultySettings::pursuit_cycles cooldowns without sight: wander. Recovers
````

Before: `struct Pursue {`

## Line 98

````cpp
/// ammunition above six.
````

Before: `struct Pursue {`

## Line 102

````cpp
/// Cooldowns spent in this pursuit without sight; a new pursuit starts at zero.
````

Before: `int cycles_used{};`

## Line 104

````cpp
/// Whether this pursuit has used all the cycles of `settings`.
````

Before: `bool exhausted(const DifficultySettings &settings) const {`

## Line 112

````cpp
/// Out of ammunition, runs to a shelter out of the player's sight (plan_shelter) and reloads
````

Before: `struct Recover {`

## Line 113

````cpp
/// two arrows per cooldown while unseen. Reloaded: pursue with a new, lower fear. No shelter
````

Before: `struct Recover {`

## Line 114

````cpp
/// at one hit left: kamikaze.
````

Before: `struct Recover {`

## Line 118

````cpp
/// What outlives a visit: the last shelter search that found nothing, if any. A search
````

Before: `struct Memory {`

## Line 119

````cpp
/// with the same inputs is not repeated (ShelterSearch), also not by a later visit.
````

Before: `struct Memory {`

## Line 128

````cpp
/// Runs straight at a visible player, or along a route to a hidden one (through its
````

Before: `struct Kamikaze {`

## Line 129

````cpp
/// Enemy::pursuit_goal in the pursuit group, #248), shoots what it has left, and explodes on
````

Before: `struct Kamikaze {`

## Line 130

````cpp
/// contact. Has no way out.
````

Before: `struct Kamikaze {`

## Line 138

````cpp
/// The current AI state of an enemy, out of the five, with Recover's memory kept between its
````

Before: `using EnemyStates = kinetra::StateMachine<Wander, Attack, Pursue, Recover, Kamikaze>;`

## Line 139

````cpp
/// visits. A new machine is in Wander.
````

Before: `using EnemyStates = kinetra::StateMachine<Wander, Attack, Pursue, Recover, Kamikaze>;`

## Line 141

````cpp
// namespace dotio
````
