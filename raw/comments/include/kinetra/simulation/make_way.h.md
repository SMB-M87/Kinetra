# Comments of include/kinetra/simulation/make_way.h

Raw material, not published: the comments removed from `include/kinetra/simulation/make_way.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Limits for a make-way request. Step counts and the search limit must be positive.
````

Before: `struct MakeWaySettings {`

## Line 15

````cpp
/// Steps before a trip times out and starts checking for a return.
````

Before: `std::uint64_t timeout_steps;`

## Line 17

````cpp
/// Minimum steps between unsuccessful searches in the same episode.
````

Before: `std::uint64_t retry_steps;`

## Line 19

````cpp
/// Maximum number of searches in the same episode.
````

Before: `unsigned max_searches;`

## Line 21

````cpp
/// A standing blocker closer to home than this distance has returned.
````

Before: `float home_tolerance;`

## Line 25

````cpp
/// Application motion state, with an operator hold taking priority.
````

Before: `enum class MakeWayMotion { idle, moving, held, unreachable };`

## Line 28

````cpp
/// State of one mover in the application's world units.
````

Before: `struct MakeWayMover {`

## Line 32

````cpp
/// The yielding mover's reserved return position.
````

Before: `Vec2 home;`

## Line 35

````cpp
/// Whether its current goal still belongs to MakeWay.
````

Before: `bool yielding;`

## Line 39

````cpp
/// A neighbor in the way of a stalled mover. Even if it cannot yield, an alternate
````

Before: `struct MakeWayBlocker {`

## Line 40

````cpp
/// route for the stalled mover may still be possible.
````

Before: `struct MakeWayBlocker {`

## Line 43

````cpp
/// Whether the application permits assigning a temporary route to this neighbor.
````

Before: `bool can_yield;`

## Line 47

````cpp
/// A hypothetical substitute position for a blocker when checking a beneficiary's route.
````

Before: `struct MakeWayRelocation {`

## Line 53

````cpp
/// The application may apply different clearance rules to each route purpose.
````

Before: `enum class MakeWayRoute { beneficiary, yielding };`

## Line 55

````cpp
/// Why an active request ended.
````

Before: `enum class MakeWayEnd {`

## Line 57

````cpp
/// The beneficiary has cleared the space it needed.
````

Before: `cleared,`

## Line 59

````cpp
/// The policy or one of the participants withdrew from the request.
````

Before: `cancelled,`

## Line 61

````cpp
/// The beneficiary still needed space when the deadline passed.
````

Before: `timed_out,`

## Line 63

````cpp
/// The checked yielding route became unavailable.
````

Before: `obstructed,`

## Line 67

````cpp
/// An outcome is emitted once per trip. It can precede the actual return home.
````

Before: `struct MakeWayEvent {`

## Line 73

````cpp
/// Present only for an ended request.
````

Before: `std::optional<MakeWayEnd> outcome;`

## Line 77

````cpp
/// World policy and commands used by MakeWay during one step. Queries read live state
````

Before: `class MakeWayWorld {`

## Line 78

````cpp
/// so an earlier command in the same step can affect a later request. Do not reenter
````

Before: `class MakeWayWorld {`

## Line 79

````cpp
/// MakeWay from a callback. Paths and positions use the same world units throughout.
````

Before: `class MakeWayWorld {`

## Line 84

````cpp
/// The live state of a mover. Index is less than the count passed to step().
````

Before: `virtual MakeWayMover mover(std::size_t index) const = 0;`

## Line 86

````cpp
/// Start step of the current stall episode, or no episode.
````

Before: `virtual std::optional<std::uint64_t> stall(std::size_t beneficiary) const = 0;`

## Line 88

````cpp
/// The neighbor blocking the beneficiary, or no blocker.
````

Before: `virtual std::optional<MakeWayBlocker> blocker(std::size_t beneficiary) const = 0;`

## Line 90

````cpp
/// Possible refuge positions, in application order for equally distant candidates.
````

Before: `virtual std::vector<Vec2> refuges(std::size_t blocker) const = 0;`

## Line 92

````cpp
/// A checked route ending at target, or an empty route if unavailable.
````

Before: `virtual std::vector<Vec2> route(std::size_t mover, Vec2 target, MakeWayRoute purpose,`

## Line 95

````cpp
/// Whether returning to the reserved home would block the beneficiary's route.
````

Before: `virtual bool needs_home(std::size_t beneficiary, std::size_t blocker) const = 0;`

## Line 97

````cpp
/// Whether a live policy or reservation invalidates the yielding mover's route.
````

Before: `virtual bool route_forbidden(std::size_t blocker) const = 0;`

## Line 99

````cpp
/// Whether a stationary obstacle now obstructs the yielding mover's route.
````

Before: `virtual bool route_obstructed(std::size_t blocker) const = 0;`

## Line 101

````cpp
/// Installs a nonempty route. Update mover() to reflect the command before returning.
````

Before: `virtual void assign(std::size_t mover, std::vector<Vec2> route, MakeWayRoute purpose) = 0;`

## Line 103

````cpp
/// Starts braking a yielding mover in place without releasing its temporary goal.
````

Before: `virtual void brake(std::size_t blocker) = 0;`

## Line 105

````cpp
/// Releases a yielding mover that is standing at home.
````

Before: `virtual void returned(std::size_t blocker) = 0;`

## Line 107

````cpp
/// Reports a transition synchronously, in the order it happened.
````

Before: `virtual void event(MakeWayEvent event) = 0;`

## Line 111

````cpp
/// Coordinates temporary yielding for existing stall episodes. A request tries an
````

Before: `class MakeWay {`

## Line 112

````cpp
/// alternate route before moving a neighbor to the nearest checked refuge. Trips
````

Before: `class MakeWay {`

## Line 113

````cpp
/// end when cleared, cancelled, obstructed or timed out, then return by a checked
````

Before: `class MakeWay {`

## Line 114

````cpp
/// route as the world permits. Existing trips advance before new requests, each in
````

Before: `class MakeWay {`

## Line 115

````cpp
/// mover order. Disabling the policy stops new requests and lets existing trips return.
````

Before: `class MakeWay {`

## Line 116

````cpp
///
````

Before: `class MakeWay {`

## Line 117

````cpp
/// Indices identify the same movers across steps. Call clear() before reusing IDs
````

Before: `class MakeWay {`

## Line 118

````cpp
/// or resetting the caller's clock. Concurrent calls require external synchronization.
````

Before: `class MakeWay {`

## Line 121

````cpp
/// Advances the lifecycle at the caller's monotonically increasing step index.
````

Before: `void step(MakeWayWorld &world, std::size_t count, std::uint64_t now, bool enabled,`

## Line 122

````cpp
/// Indices left out by a smaller count cancel their requests. Callback views and
````

Before: `void step(MakeWayWorld &world, std::size_t count, std::uint64_t now, bool enabled,`

## Line 123

````cpp
/// results are used only during this call. Throws std::invalid_argument before
````

Before: `void step(MakeWayWorld &world, std::size_t count, std::uint64_t now, bool enabled,`

## Line 124

````cpp
/// any state change for invalid settings.
````

Before: `void step(MakeWayWorld &world, std::size_t count, std::uint64_t now, bool enabled,`

## Line 127

````cpp
/// Forget all trips and searches. The caller resets any goal it assigned from them.
````

Before: `void clear();`

## Line 130

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 131

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 133

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 134

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 165

````cpp
// namespace kinetra
````
