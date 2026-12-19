# Comments of labs/i4sim/include/i4sim/simulation/detail/safety_stop.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/safety_stop.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The rounds in which SafetyStop::plan() cuts the moves of a tick until none changes, at most.
````

Before: `inline constexpr int most_pair_rounds = 16;`

## Line 13

````cpp
/// A cut travels one pair per round, so a queue of movers that all cut needs about as many rounds
````

Before: `inline constexpr int most_pair_rounds = 16;`

## Line 14

````cpp
/// as it is long; a mover still changing after the last round gets no move, which is always safe.
````

Before: `inline constexpr int most_pair_rounds = 16;`

## Line 17

````cpp
/// SAFETY STOP, a step of a mover's move in a motion tick: after every mover took its new
````

Before: `class SafetyStop {`

## Line 18

````cpp
/// velocity and before any moves, plan() cuts every move at once at the time of impact of each
````

Before: `class SafetyStop {`

## Line 19

````cpp
/// pair, so that no mover comes closer than a small gap to a neighbor or crosses a border, and
````

Before: `class SafetyStop {`

## Line 20

````cpp
/// run() applies the cut.
````

Before: `class SafetyStop {`

## Line 21

````cpp
///
````

Before: `class SafetyStop {`

## Line 22

````cpp
/// The mover brakes at once, harder than its force allows, and may slide along what it
````

Before: `class SafetyStop {`

## Line 23

````cpp
/// stopped short of. `safety_stop_on()` of the settings is its switch: with it off the
````

Before: `class SafetyStop {`

## Line 24

````cpp
/// step does nothing and says so (`MoverStep::safety_stopped` stays false). It keeps the
````

Before: `class SafetyStop {`

## Line 25

````cpp
/// counters of the run and, per mover, when it last stopped it, so a stop that goes on over
````

Before: `class SafetyStop {`

## Line 26

````cpp
/// consecutive ticks counts once.
````

Before: `class SafetyStop {`

## Line 29

````cpp
/// Applies plan()'s cut to mover `step.mover`'s move of this tick, its velocity and the
````

Before: `void run(MoverStep &step);`

## Line 30

````cpp
/// leftover of its earlier moves; a mover plan() did not see moves uncut. Counts every cut, one of
````

Before: `void run(MoverStep &step);`

## Line 31

````cpp
/// more than `PerTickSettings::negligible_cut` also as a stop tick, and logs a
````

Before: `void run(MoverStep &step);`

## Line 32

````cpp
/// `safety_stop` event when a stop starts.
````

Before: `void run(MoverStep &step);`

## Line 34

````cpp
/// Before any mover of `steps` moves: the cut
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 35

````cpp
/// move of every one at once, from the positions at the start of the tick and every mover's
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 36

````cpp
/// wanted move, its velocity plus the leftover of earlier moves. Each pair of a mover and a
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 37

````cpp
/// neighbor is cut at the time of impact of its relative move (`kinetra::box_pair_time_of_impact`),
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 38

````cpp
/// both movers, and each border as a fixed box; a mover combines its cuts by the smallest
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 39

````cpp
/// share per axis, and where that cuts it, takes the farthest of that and its move along each
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 40

````cpp
/// axis alone, each cut so (the corner rule). A mover that moves away from its partner on the
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 41

````cpp
/// axis of impact keeps its move, and the partner closing in is cut against where it ends the
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 42

````cpp
/// step; rounds that cut every pair whole follow. That repeats in rounds, each on the last
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 43

````cpp
/// round's moves, until no move changes, which leaves every pair clear and no mover order
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 44

````cpp
/// deciding anything. A box that rounding put a hair inside another on one axis counts as
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 45

````cpp
/// leaving it only once it is out to touching (`kinetra::FlushExit::at_touch`). A mover still
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 46

````cpp
/// changing after `most_pair_rounds` gets no move, as does every mover that then would not
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 47

````cpp
/// be clear of it. A mover that does not step in this tick stands. The run() of each step
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 48

````cpp
/// then applies its cut; the steps' surroundings (`MoverStep::around`) must still be valid.
````

Before: `void plan(MotionTick &tick, std::span<const MoverStep> steps);`

## Line 51

````cpp
/// Stops that started, over the whole run: a mover stopped in consecutive ticks counts
````

Before: `std::uint64_t stops() const { return stops_; }`

## Line 52

````cpp
/// once; each stop is a tick in which steering would have let it touch.
````

Before: `std::uint64_t stops() const { return stops_; }`

## Line 54

````cpp
/// Ticks summed over every mover that the safety stop shortened.
````

Before: `std::uint64_t stop_ticks() const { return stop_ticks_; }`

## Line 56

````cpp
/// Every cut, over the whole run: mover-ticks in which the safety stop shortened the move
````

Before: `std::uint64_t cuts() const { return cuts_; }`

## Line 57

````cpp
/// by any amount, also by `PerTickSettings::negligible_cut` or less, which `stops()` and
````

Before: `std::uint64_t cuts() const { return cuts_; }`

## Line 58

````cpp
/// `stop_ticks()` leave out. Each is a tick in which steering would have let the mover
````

Before: `std::uint64_t cuts() const { return cuts_; }`

## Line 59

````cpp
/// touch, or come closer than the gap. `cuts() - negligible_cuts() == stop_ticks()`.
````

Before: `std::uint64_t cuts() const { return cuts_; }`

## Line 61

````cpp
/// The cuts of at most `PerTickSettings::negligible_cut`: a mover flush with its neighbor
````

Before: `std::uint64_t negligible_cuts() const { return negligible_cuts_; }`

## Line 62

````cpp
/// or a border, which rounding puts a hair inside the gap.
````

Before: `std::uint64_t negligible_cuts() const { return negligible_cuts_; }`

## Line 64

````cpp
/// Of the stop ticks, those that a border cut, where the move lost the most to a border
````

Before: `std::uint64_t border_stop_ticks() const { return border_stop_ticks_; }`

## Line 65

````cpp
/// (the rest a neighbor cut, or the last rounds stood still: a pair), and those that
````

Before: `std::uint64_t border_stop_ticks() const { return border_stop_ticks_; }`

## Line 66

````cpp
/// followed a solve of the mover's reciprocal avoidance that was infeasible in the same tick
````

Before: `std::uint64_t border_stop_ticks() const { return border_stop_ticks_; }`

## Line 67

````cpp
/// (`MoverStep::infeasible`), whatever cut them: the causes of #245's baseline.
````

Before: `std::uint64_t border_stop_ticks() const { return border_stop_ticks_; }`

## Line 71

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 72

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 79

````cpp
/// Per mover, the last tick in which the safety stop shortened its move, plus one; zero
````

Before: `std::vector<std::uint64_t> stopped_until_;`

## Line 80

````cpp
/// before the first.
````

Before: `std::vector<std::uint64_t> stopped_until_;`

## Line 82

````cpp
/// From plan(), by mover index: the cut move, what last shortened it (a neighbor, or the
````

Before: `std::vector<Vec2> planned_, next_;`

## Line 83

````cpp
/// fleet's size plus a border index), and whether plan() cut it in this tick. `pairs_` holds
````

Before: `std::vector<Vec2> planned_, next_;`

## Line 84

````cpp
/// each stepping mover's partners, `next_` and `changed_` a round's results; all kept from tick
````

Before: `std::vector<Vec2> planned_, next_;`

## Line 85

````cpp
/// to tick for their storage.
````

Before: `std::vector<Vec2> planned_, next_;`

## Line 92

````cpp
// namespace i4sim::detail
````
