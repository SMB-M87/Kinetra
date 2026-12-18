# Comments of include/kinetra/simulation/clock.h

Raw material, not published: the comments removed from `include/kinetra/simulation/clock.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Fixed update clock with a bounded backlog. Long stalls are deliberately dropped
````

Before: `class FixedClock {`

## Line 15

````cpp
/// to keep input responsive; interpolation() is the remaining fraction of a tick.
````

Before: `class FixedClock {`

## Line 18

````cpp
/// `step`: seconds per tick. `max_steps`: the largest number of ticks one advance() may
````

Before: `explicit FixedClock(double step = 1.0 / 120, int max_steps = 16) : step_(step), max_steps_(max_steps) {`

## Line 19

````cpp
/// return; a longer backlog is dropped. Throws std::invalid_argument unless both are
````

Before: `explicit FixedClock(double step = 1.0 / 120, int max_steps = 16) : step_(step), max_steps_(max_steps) {`

## Line 20

````cpp
/// positive and finite.
````

Before: `explicit FixedClock(double step = 1.0 / 120, int max_steps = 16) : step_(step), max_steps_(max_steps) {`

## Line 25

````cpp
/// Adds `elapsed` seconds and returns how many whole ticks to run now, at most
````

Before: `int advance(double elapsed) {`

## Line 26

````cpp
/// `max_steps`. Throws std::invalid_argument for negative or nonfinite time.
````

Before: `int advance(double elapsed) {`

## Line 35

````cpp
/// Seconds per tick.
````

Before: `double step() const { return step_; }`

## Line 37

````cpp
/// Fraction of the next tick already accumulated, in [0, 1).
````

Before: `double interpolation() const { return accumulator_ / step_; }`

## Line 40

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 41

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 43

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 44

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 52

````cpp
/// A tick rate in ticks per wall-clock second, for a simulation whose tick has a fixed length
````

Before: `class TickClock {`

## Line 53

````cpp
/// in simulated time: the rate changes how fast the simulation runs, not what it computes.
````

Before: `class TickClock {`

## Line 54

````cpp
///
````

Before: `class TickClock {`

## Line 55

````cpp
/// advance() turns elapsed wall-clock seconds into the whole ticks now due, at most a limit
````

Before: `class TickClock {`

## Line 56

````cpp
/// the caller chooses, typically from a TickBudget; ticks owed beyond the limit are dropped,
````

Before: `class TickClock {`

## Line 57

````cpp
/// so a rate that the processor cannot reach slows the simulation down instead of freezing
````

Before: `class TickClock {`

## Line 58

````cpp
/// the window. The time is kept in ticks, not seconds, so a million ticks per second loses
````

Before: `class TickClock {`

## Line 59

````cpp
/// no precision to a tiny step. Headless and deterministic: it reads no clock of its own.
````

Before: `class TickClock {`

## Line 62

````cpp
/// `rate`: ticks per second. Throws std::invalid_argument unless it is finite and
````

Before: `explicit TickClock(double rate) { this->rate(rate); }`

## Line 63

````cpp
/// positive.
````

Before: `explicit TickClock(double rate) { this->rate(rate); }`

## Line 65

````cpp
/// Ticks per second.
````

Before: `double rate() const { return rate_; }`

## Line 67

````cpp
/// Sets the ticks per second and drops the fraction of a tick accumulated so far, so
````

Before: `void rate(double rate) {`

## Line 68

````cpp
/// interpolation() starts from the last tick again. Throws std::invalid_argument unless
````

Before: `void rate(double rate) {`

## Line 69

````cpp
/// `rate` is finite and positive.
````

Before: `void rate(double rate) {`

## Line 76

````cpp
/// Adds `elapsed` seconds and returns how many whole ticks to run now, at most `limit`;
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit) {`

## Line 77

````cpp
/// the rest of a longer backlog is dropped, except the fraction of the next tick. Throws
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit) {`

## Line 78

````cpp
/// std::invalid_argument for negative or non-finite time.
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit) {`

## Line 83

````cpp
// A sum of exact frame times, such as 1/120 s at 120 ticks per second, can land a hair
````

Before: `const double whole = std::floor(owed_ + 1e-9);`

## Line 84

````cpp
// below a whole tick; the tolerance runs that tick now, as FixedClock does.
````

Before: `const double whole = std::floor(owed_ + 1e-9);`

## Line 86

````cpp
// Whatever the limit cuts off is dropped: only the fraction of the next tick stays.
````

Before: `owed_ = std::max(0.0, owed_ - whole);`

## Line 90

````cpp
/// Fraction of the next tick already accumulated, in [0, 1).
````

Before: `double interpolation() const { return std::min(owed_, 1.0 - 1e-12); }`

## Line 93

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 94

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 96

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 97

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 104

````cpp
/// What one frame does with a run that the user can pause.
````

Before: `enum class RunMode {`

## Line 106

````cpp
///< The ticks now due at the rate run.
````

Before: `paused,`

## Line 107

````cpp
///< No tick runs and no time passes, so a resume does not replay the pause.
````

Before: `single_tick,`

## Line 108

````cpp
///< Exactly one tick runs, whatever time passed; the run counts as paused.
````

Before: `};`

## Line 111

````cpp
/// A TickClock for a run that the user can pause, step by one tick and set to a rate: how
````

Before: `class RunClock {`

## Line 112

````cpp
/// many ticks a frame runs, whether drawing may blend toward the next tick, and when the
````

Before: `class RunClock {`

## Line 113

````cpp
/// poses that drawing remembers are from before a pause.
````

Before: `class RunClock {`

## Line 114

````cpp
///
````

Before: `class RunClock {`

## Line 115

````cpp
/// advance() takes what the frame does as a RunMode, so the caller keeps its own pause state,
````

Before: `class RunClock {`

## Line 116

````cpp
/// be it a flag or a run state with more values. While the run does not run, no time passes:
````

Before: `class RunClock {`

## Line 117

````cpp
/// the fraction of the next tick stays as the last running frame left it. Headless and
````

Before: `class RunClock {`

## Line 118

````cpp
/// deterministic: it reads no clock of its own.
````

Before: `class RunClock {`

## Line 121

````cpp
/// `rate`: ticks per second. Throws std::invalid_argument unless it is finite and
````

Before: `explicit RunClock(double rate) : clock_(rate) {}`

## Line 122

````cpp
/// positive.
````

Before: `explicit RunClock(double rate) : clock_(rate) {}`

## Line 124

````cpp
/// Ticks per second.
````

Before: `double rate() const { return clock_.rate(); }`

## Line 126

````cpp
/// Sets the ticks per second and starts from the last tick, also when `rate` is the rate
````

Before: `void rate(double rate) { clock_.rate(rate); }`

## Line 127

````cpp
/// in effect (TickClock::rate). Throws std::invalid_argument unless `rate` is finite and
````

Before: `void rate(double rate) { clock_.rate(rate); }`

## Line 128

````cpp
/// positive.
````

Before: `void rate(double rate) { clock_.rate(rate); }`

## Line 130

````cpp
/// Sets the ticks per second when `rate` differs from the rate in effect and changes
````

Before: `void follow_rate(double rate) {`

## Line 131

````cpp
/// nothing otherwise, for a caller that passes its setting in every frame. Throws as
````

Before: `void follow_rate(double rate) {`

## Line 132

````cpp
/// rate() does.
````

Before: `void follow_rate(double rate) {`

## Line 137

````cpp
/// The ticks to run in this frame. `running`: the ticks now due after `elapsed` more
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit, RunMode mode) {`

## Line 138

````cpp
/// seconds, at most `limit`, as TickClock::advance() counts them. `paused`: none.
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit, RunMode mode) {`

## Line 139

````cpp
/// `single_tick`: one, whatever `elapsed` and `limit` are. Throws std::invalid_argument
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit, RunMode mode) {`

## Line 140

````cpp
/// for negative or non-finite time, in every mode and before anything changes.
````

Before: `std::uint64_t advance(double elapsed, std::uint64_t limit, RunMode mode) {`

## Line 149

````cpp
/// The ticks the last advance() returned; zero before the first.
````

Before: `std::uint64_t ticks() const { return ticks_; }`

## Line 151

````cpp
/// Whether the last advance() was the first that ran after one that did not, or the
````

Before: `bool resumed() const { return resumed_; }`

## Line 152

````cpp
/// first of all. Poses remembered from before it belong to another moment: a caller that
````

Before: `bool resumed() const { return resumed_; }`

## Line 153

````cpp
/// blends between two ticks starts again from the current state.
````

Before: `bool resumed() const { return resumed_; }`

## Line 155

````cpp
/// How far drawing blends from the state before the last tick to the state after it:
````

Before: `double interpolation() const { return ran_ ? clock_.interpolation() : 1.0; }`

## Line 156

````cpp
/// the fraction of the next tick already accumulated, in [0, 1), when the last advance()
````

Before: `double interpolation() const { return ran_ ? clock_.interpolation() : 1.0; }`

## Line 157

````cpp
/// ran, and one otherwise, so a paused or single-stepped frame shows the exact state.
````

Before: `double interpolation() const { return ran_ ? clock_.interpolation() : 1.0; }`

## Line 160

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 161

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 163

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 164

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 173

````cpp
/// The whole ticks that `seconds` last at `ticks_per_second`: `round(seconds *
````

Before: `[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {`

## Line 174

````cpp
/// ticks_per_second)`, and at least one, so a rule given in seconds never shrinks to no
````

Before: `[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {`

## Line 175

````cpp
/// ticks at a low rate. A count too large for 64 bits, or not a number, gives the largest
````

Before: `[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {`

## Line 176

````cpp
/// count: a duration that never ends in a run. A negative duration or rate gives one tick.
````

Before: `[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {`

## Line 177

````cpp
/// Never throws.
````

Before: `[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {`

## Line 180

````cpp
// llround is undefined past its range; the comparison is also false for NaN.
````

Before: `if (!(ticks < 9e18))`

## Line 186

````cpp
/// How many ticks fit in a share of wall-clock time, from what earlier ticks cost.
````

Before: `class TickBudget {`

## Line 187

````cpp
///
````

Before: `class TickBudget {`

## Line 188

````cpp
/// The caller times its ticks and record()s them; ticks() divides a budget by the average
````

Before: `class TickBudget {`

## Line 189

````cpp
/// cost per tick. A dearer tick raises the average at once, so a simulation that grows busier
````

Before: `class TickBudget {`

## Line 190

````cpp
/// (a larger blueprint, a crowd) gets fewer ticks from the next frame on and the frame rate
````

Before: `class TickBudget {`

## Line 191

````cpp
/// holds; a cheaper one lowers it over a few frames, so one quick frame does not invite a
````

Before: `class TickBudget {`

## Line 192

````cpp
/// slow one. Before the first record it
````

Before: `class TickBudget {`

## Line 193

````cpp
/// allows `first` ticks, a guess that the first measurement corrects. Headless: the caller
````

Before: `class TickBudget {`

## Line 194

````cpp
/// supplies the time.
````

Before: `class TickBudget {`

## Line 197

````cpp
/// `first`: ticks allowed before any measurement. Throws std::invalid_argument for zero.
````

Before: `explicit TickBudget(std::uint64_t first = 64) : first_(first) {`

## Line 202

````cpp
/// Remembers that `ticks` ticks took `seconds`. Ignores zero ticks. Throws
````

Before: `void record(std::uint64_t ticks, double seconds) {`

## Line 203

````cpp
/// std::invalid_argument for negative or non-finite time.
````

Before: `void record(std::uint64_t ticks, double seconds) {`

## Line 210

````cpp
// Up at once: following a dearer tick slowly would let the next frames run several
````

Before: `cost_ = cost_ > 0 && cost < cost_ ? cost_ + (cost - cost_) * 0.25 : cost;`

## Line 211

````cpp
// times their budget. Down by a quarter, so a frame of cheap ticks does not let the
````

Before: `cost_ = cost_ > 0 && cost < cost_ ? cost_ + (cost - cost_) * 0.25 : cost;`

## Line 212

````cpp
// next one overrun.
````

Before: `cost_ = cost_ > 0 && cost < cost_ ? cost_ + (cost - cost_) * 0.25 : cost;`

## Line 215

````cpp
/// The ticks that fit in `seconds`, at least one, so the simulation never stops. Throws
````

Before: `std::uint64_t ticks(double seconds) const {`

## Line 216

````cpp
/// std::invalid_argument for negative or non-finite time.
````

Before: `std::uint64_t ticks(double seconds) const {`

## Line 222

````cpp
// Capped far above any rate a frame can run, so the conversion cannot overflow.
````

Before: `return std::max<std::uint64_t>(1, static_cast<std::uint64_t>(std::min(seconds / cost_, 1e12)));`

## Line 225

````cpp
/// The average seconds per tick; zero before the first record.
````

Before: `double cost() const { return cost_; }`

## Line 233

````cpp
// namespace kinetra
````
