# Comments of include/kinetra/simulation/right_of_way.h

Raw material, not published: the comments removed from `include/kinetra/simulation/right_of_way.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Tuning of a RightOfWay, in steps. There are no defaults.
````

Before: `struct RightOfWaySettings {`

## Line 16

````cpp
/// Steps a mover keeps the right of way once it has it. Positive.
````

Before: `std::uint64_t window_steps;`

## Line 20

````cpp
/// A right of way that a mover holds: the neighbor it stalled against, which avoids it alone
````

Before: `struct RightOfWayGrant {`

## Line 21

````cpp
/// while it holds it, and why.
````

Before: `struct RightOfWayGrant {`

## Line 24

````cpp
/// StallReason::pushed_back or StallReason::opposing_mover. For a head-on pair the caller
````

Before: `StallReason reason;`

## Line 25

````cpp
/// can steer the neighbor along clearing_direction() until it has cleared the holder's leg.
````

Before: `StallReason reason;`

## Line 29

````cpp
/// A change of one mover's right of way.
````

Before: `struct RightOfWayEvent {`

## Line 32

````cpp
/// The mover got the right of way; `neighbor` names the neighbor it stalls against.
````

Before: `granted,`

## Line 34

````cpp
/// Its window passed, or it was no longer observed.
````

Before: `ended,`

## Line 39

````cpp
/// For `granted`, the neighbor that pushes the mover back or opposes it head-on.
````

Before: `std::optional<std::size_t> neighbor;`

## Line 41

````cpp
/// For `granted`, why: StallReason::pushed_back or StallReason::opposing_mover.
````

Before: `std::optional<StallReason> reason;`

## Line 45

````cpp
/// A temporary motion fallback for a mover that a neighbor keeps from its goal: a stalled mover
````

Before: `class RightOfWay {`

## Line 46

````cpp
/// that a neighbor drives back, or one of two that stand head-on, gets the right of way for a
````

Before: `class RightOfWay {`

## Line 47

````cpp
/// fixed window. While it has it, the caller keeps steering it at its target and tells its other
````

Before: `class RightOfWay {`

## Line 48

````cpp
/// movers not to count on it to make room, so the neighbor avoids it alone.
````

Before: `class RightOfWay {`

## Line 49

````cpp
///
````

Before: `class RightOfWay {`

## Line 50

````cpp
/// Each step the caller passes the movers as for StallDetector. An observed mover whose steps
````

Before: `class RightOfWay {`

## Line 51

````cpp
/// without progress reach `StallObservation::threshold_steps` gets the right of way until
````

Before: `class RightOfWay {`

## Line 52

````cpp
/// `window_steps` steps later when pushing_neighbor() finds it pushed back, or else when
````

Before: `class RightOfWay {`

## Line 53

````cpp
/// opposing_neighbor() finds a neighbor opposing it head-on: of such a pair, the first to reach
````

Before: `class RightOfWay {`

## Line 54

````cpp
/// the threshold, and the first in mover order when both do in one step. It loses it earlier
````

Before: `class RightOfWay {`

## Line 55

````cpp
/// when its goal changes, or when it is no longer observed: it arrived, stopped, changed to
````

Before: `class RightOfWay {`

## Line 56

````cpp
/// another control or is absent. After the window a pushed mover gets a new one at once if it is
````

Before: `class RightOfWay {`

## Line 57

````cpp
/// still stalled and pushed back; a head-on pair takes turns, the holder getting none in the step
````

Before: `class RightOfWay {`

## Line 58

````cpp
/// its window passes, so its neighbor can get the next. The neighbor a right of way names never
````

Before: `class RightOfWay {`

## Line 59

````cpp
/// holds one itself: a mover gets none while the neighbor it stalls against holds one, or while
````

Before: `class RightOfWay {`

## Line 60

````cpp
/// a right of way names it, so a holder and its neighbor never each wait for the other to make
````

Before: `class RightOfWay {`

## Line 61

````cpp
/// room. clearing_direction() tells the caller how a head-on holder's neighbor makes room.
````

Before: `class RightOfWay {`

## Line 62

````cpp
/// The fallback measures no progress itself and changes no motion; the caller applies it.
````

Before: `class RightOfWay {`

## Line 63

````cpp
///
````

Before: `class RightOfWay {`

## Line 64

````cpp
/// Mover indices are positions in the span of a step; a span shorter than the last step's ends
````

Before: `class RightOfWay {`

## Line 65

````cpp
/// the right of way of the indices it leaves out. Results are deterministic for the same inputs.
````

Before: `class RightOfWay {`

## Line 66

````cpp
/// Not thread-safe.
````

Before: `class RightOfWay {`

## Line 69

````cpp
/// Ends the rights of way whose window passed, whose mover's goal changed or whose mover is
````

Before: `std::vector<RightOfWayEvent> step(std::span<const StallMover> movers, const StallObservation &observation,`

## Line 70

````cpp
/// no longer observed, then grants new ones, at the caller's clock value `now`; returns the
````

Before: `std::vector<RightOfWayEvent> step(std::span<const StallMover> movers, const StallObservation &observation,`

## Line 71

````cpp
/// events in that order, each part in mover order. Throws std::invalid_argument before changing anything
````

Before: `std::vector<RightOfWayEvent> step(std::span<const StallMover> movers, const StallObservation &observation,`

## Line 72

````cpp
/// for a zero window or for what validate() rejects.
````

Before: `std::vector<RightOfWayEvent> step(std::span<const StallMover> movers, const StallObservation &observation,`

## Line 75

````cpp
/// The neighbor `mover`'s right of way names and why it was granted, if it has one after
````

Before: `std::optional<RightOfWayGrant> grant(std::size_t mover) const;`

## Line 76

````cpp
/// the last step.
````

Before: `std::optional<RightOfWayGrant> grant(std::size_t mover) const;`

## Line 78

````cpp
/// Whether `mover` has the right of way after the last step.
````

Before: `bool granted(std::size_t mover) const { return mover < grants_.size() && grants_[mover].has_value(); }`

## Line 80

````cpp
/// Ends every right of way without events, so a caller that renumbers its movers starts
````

Before: `void clear() { grants_.clear(); }`

## Line 81

````cpp
/// afresh.
````

Before: `void clear() { grants_.clear(); }`

## Line 84

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 85

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 87

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 88

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 92

````cpp
/// A right of way: the step at which it ends, the goal of the trip it was granted for, and
````

Before: `struct Grant {`

## Line 93

````cpp
/// the neighbor the mover stalled against with the reason.
````

Before: `struct Grant {`

## Line 99

````cpp
/// Per mover, its right of way, if it has one.
````

Before: `std::vector<std::optional<Grant>> grants_;`

## Line 102

````cpp
// namespace kinetra
````
