# Comments of labs/i4sim/src/simulation/safety_stop.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/safety_stop.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The constants below are in millimeters at length scale 1 (`PerTickSettings::scaled`).
````

Before: `constexpr float safety_gap_mm = 0.05f;`

## Line 17

````cpp
/// SAFETY STOP keeps a mover this far, in millimeters, from every neighbor: more than the
````

Before: `constexpr float safety_gap_mm = 0.05f;`

## Line 18

````cpp
/// rounding of a position on the largest floor, so a stopped pair never counts as touching.
````

Before: `constexpr float safety_gap_mm = 0.05f;`

## Line 21

````cpp
/// Shortens `move` to `cut` on each axis where `cut`, a share of `move` in [0, 1] from
````

Before: `void shorten(Vec2 &move, Vec2 cut, std::size_t blocker, std::array<std::optional<std::size_t>, 2> &by) {`

## Line 22

````cpp
/// kinetra::box_pair_time_of_impact(), is shorter: a mover cut by several pairs keeps the
````

Before: `void shorten(Vec2 &move, Vec2 cut, std::size_t blocker, std::array<std::optional<std::size_t>, 2> &by) {`

## Line 23

````cpp
/// smallest share per axis. Sets that axis's entry of `by` to `blocker` where it shortened it.
````

Before: `void shorten(Vec2 &move, Vec2 cut, std::size_t blocker, std::array<std::optional<std::size_t>, 2> &by) {`

## Line 35

````cpp
/// The cuts of one round of SafetyStop::plan(), on the last round's moves.
````

Before: `struct PairCuts {`

## Line 38

````cpp
/// The last round's move of every mover; a mover that does not step this tick has none. A
````

Before: `const std::vector<Vec2> &moves;`

## Line 39

````cpp
/// reference to the vector, which plan() swaps with the round's result, not to its storage.
````

Before: `const std::vector<Vec2> &moves;`

## Line 41

````cpp
/// Per mover that steps, every mover it pairs with: its neighbors, and every mover that
````

Before: `std::span<const std::vector<std::size_t>> pairs;`

## Line 42

````cpp
/// steps and has it as a neighbor.
````

Before: `std::span<const std::vector<std::size_t>> pairs;`

## Line 45

````cpp
/// Whether a mover that moves away from its partner on the axis of impact keeps its move,
````

Before: `bool receding_keeps{};`

## Line 46

````cpp
/// while the partner closing in on it is cut against where it ends the step. plan() turns it
````

Before: `bool receding_keeps{};`

## Line 47

````cpp
/// off for its last rounds.
````

Before: `bool receding_keeps{};`

## Line 50

````cpp
/// Mover `i`'s `move` cut by every pair it is in, each partner moving by its last round's
````

Before: `Vec2 cut(const Surroundings &around, std::size_t i, Vec2 move, std::optional<std::size_t> &by) const {`

## Line 51

````cpp
/// move, and by every border within reach as a fixed box: the smallest share per axis. Where
````

Before: `Vec2 cut(const Surroundings &around, std::size_t i, Vec2 move, std::optional<std::size_t> &by) const {`

## Line 52

````cpp
/// it cuts, `by` names what cut the axis the move lost the most on.
````

Before: `Vec2 cut(const Surroundings &around, std::size_t i, Vec2 move, std::optional<std::size_t> &by) const {`

## Line 60

````cpp
// A pair farther apart than its relative move and the gap on either axis cannot meet in
````

Before: `const float reach = std::max(std::abs(relative_move.x), std::abs(relative_move.y)) + gap;`

## Line 61

````cpp
// this tick; most are, so the test skips them first.
````

Before: `const float reach = std::max(std::abs(relative_move.x), std::abs(relative_move.y)) + gap;`

## Line 65

````cpp
// Kinetra derives the flush from both centers and the extent. A box that rounding put a
````

Before: `const auto pair =`

## Line 66

````cpp
// hair inside the other on one axis counts as leaving it only once it is out to
````

Before: `const auto pair =`

## Line 67

````cpp
// touching, so it cannot move into it on the other axis meanwhile.
````

Before: `const auto pair =`

## Line 71

````cpp
// The pair cut stops a leader that a faster follower closes in on, though it moves
````

Before: `const int axis = pair.a.x != move.x ? 0 : 1;`

## Line 72

````cpp
// away. Along the axis of impact the gap changes linearly in the step, so the
````

Before: `const int axis = pair.a.x != move.x ? 0 : 1;`

## Line 73

````cpp
// follower stopped short of where the leader ends the step never comes closer on
````

Before: `const int axis = pair.a.x != move.x ? 0 : 1;`

## Line 74

````cpp
// that axis; the last rounds check the pair as a whole.
````

Before: `const int axis = pair.a.x != move.x ? 0 : 1;`

## Line 100

````cpp
// What stopped the mover is what cut the axis it lost the most on, not a hair on the other,
````

Before: `if (result != move)`

## Line 101

````cpp
// as a wall that a sliding mover steers a hair into.
````

Before: `if (result != move)`

## Line 107

````cpp
/// Mover `i`'s move of the next round: its last move cut. Where that cuts it, the corner rule
````

Before: `Vec2 next(const Surroundings &around, std::size_t i, std::optional<std::size_t> &by) const {`

## Line 108

````cpp
/// applies: a cut on one axis can come only from the component on the other,
````

Before: `Vec2 next(const Surroundings &around, std::size_t i, std::optional<std::size_t> &by) const {`

## Line 109

````cpp
/// which another obstacle cuts away, as for a mover flush against a wall that steers a hair
````

Before: `Vec2 next(const Surroundings &around, std::size_t i, std::optional<std::size_t> &by) const {`

## Line 110

````cpp
/// into it toward the corner of the next border. Of the cut move and the move along each axis
````

Before: `Vec2 next(const Surroundings &around, std::size_t i, std::optional<std::size_t> &by) const {`

## Line 111

````cpp
/// alone, each cut, the one that goes farthest in the last move's direction wins.
````

Before: `Vec2 next(const Surroundings &around, std::size_t i, std::optional<std::size_t> &by) const {`

## Line 131

````cpp
// namespace
````

Before: `void SafetyStop::plan(MotionTick &tick, std::span<const MoverStep> steps) {`

## Line 146

````cpp
// Every pair is cut from both sides, also where one mover's neighbors leave the other out:
````

Before: `for (const auto &step : steps)`

## Line 147

````cpp
// each round then ends with both movers of every pair at their shared time of impact.
````

Before: `for (const auto &step : steps)`

## Line 161

````cpp
// Each round reads only the last round's moves, so no mover order decides, and every move
````

Before: `const auto cut_all = [&] {`

## Line 162

````cpp
// only shrinks. The pair cut is a fixed point (kinetra::box_pair_time_of_impact()), so a round
````

Before: `const auto cut_all = [&] {`

## Line 163

````cpp
// that changes nothing ends with every pair and every border clear.
````

Before: `const auto cut_all = [&] {`

## Line 174

````cpp
// A receding mover keeps its move: rounds first cut only the movers that close in; the
````

Before: `cuts.receding_keeps = true;`

## Line 175

````cpp
// rounds after them check every pair as a whole, which keeps the guarantee.
````

Before: `cuts.receding_keeps = true;`

## Line 190

````cpp
// A mover still changing stands, and so does every mover that then would be cut, until none
````

Before: `while (true) {`

## Line 191

````cpp
// would: a mover without a move cuts nothing of its own, so this ends, at the latest with
````

Before: `while (true) {`

## Line 192

````cpp
// every mover standing, which is clear from a clear start.
````

Before: `while (true) {`

## Line 210

````cpp
// plan() cut every mover that steps this tick; one it did not see moves uncut.
````

Before: `if (i >= has_plan_.size() || !has_plan_[i])`

## Line 214

````cpp
// The move as the mover makes it next, with what earlier moves left over.
````

Before: `const Vec2 wanted = m.body.velocity + tracking.carry;`

## Line 220

````cpp
// A stop that went on in the last tick continues; one after a free tick starts.
````

Before: `if (stopped_until_[i] != goals.tick) {`

## Line 242

````cpp
// The mover brakes at once, harder than its force allows, as a safety stop does. The
````

Before: `if (move != wanted) {`

## Line 243

````cpp
// cut move is the whole move: nothing is left over for the next one.
````

Before: `if (move != wanted) {`

## Line 249

````cpp
// namespace i4sim::detail
````
