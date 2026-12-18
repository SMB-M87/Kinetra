# Comments of include/kinetra/simulation/traffic.h

Raw material, not published: the comments removed from `include/kinetra/simulation/traffic.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Result of one TrafficGate::update().
````

Before: `struct TrafficAdmission {`

## Line 15

````cpp
/// The agent allowed into the zone: the single physical occupant, the persisting grant,
````

Before: `std::optional<std::uint64_t> agent;`

## Line 16

````cpp
/// or the oldest eligible request. Empty when nobody may enter.
````

Before: `std::optional<std::uint64_t> agent;`

## Line 18

````cpp
/// Requesting agents other than the admitted one.
````

Before: `std::size_t waiting{};`

## Line 20

````cpp
/// True when more than one agent physically occupies the zone; nobody is admitted then.
````

Before: `bool occupied_conflict{};`

## Line 24

````cpp
/// Exclusive, occupancy-aware FIFO admission for one caller-defined conflict zone.
````

Before: `class TrafficGate {`

## Line 25

````cpp
/// Update once per control step with complete request/physical-occupancy snapshots.
````

Before: `class TrafficGate {`

## Line 26

````cpp
/// Newly requesting IDs join in sorted order; persistent eligible requests retain priority.
````

Before: `class TrafficGate {`

## Line 27

````cpp
/// Physical occupants block new admission even after cancelling their request.
````

Before: `class TrafficGate {`

## Line 28

````cpp
/// Multiple occupants receive no admission, but callers must allow them to leave.
````

Before: `class TrafficGate {`

## Line 29

````cpp
/// No timeout revokes an approaching grant: callers must cancel only when they can
````

Before: `class TrafficGate {`

## Line 30

````cpp
/// safely stop outside. Fair progress requires each admitted agent to clear the zone.
````

Before: `class TrafficGate {`

## Line 31

````cpp
/// Geometry, braking, zone selection and multi-zone deadlock prevention stay external.
````

Before: `class TrafficGate {`

## Line 34

````cpp
/// Updates the queue from the snapshots and returns the admission; every request is
````

Before: `TrafficAdmission update(std::span<const std::uint64_t> requests,`

## Line 35

````cpp
/// eligible. Throws std::invalid_argument, before changing state, when a snapshot
````

Before: `TrafficAdmission update(std::span<const std::uint64_t> requests,`

## Line 36

````cpp
/// contains duplicate IDs.
````

Before: `TrafficAdmission update(std::span<const std::uint64_t> requests,`

## Line 39

````cpp
/// Temporarily ineligible requests retain their FIFO tickets. New admission
````

Before: `TrafficAdmission update(std::span<const std::uint64_t> requests, std::span<const std::uint64_t> occupants,`

## Line 40

````cpp
/// selects the oldest eligible request; an existing grant is never revoked.
````

Before: `TrafficAdmission update(std::span<const std::uint64_t> requests, std::span<const std::uint64_t> occupants,`

## Line 41

````cpp
/// ineligible must contain unique IDs from requests. Invalid input leaves state intact.
````

Before: `TrafficAdmission update(std::span<const std::uint64_t> requests, std::span<const std::uint64_t> occupants,`

## Line 44

````cpp
/// Forgets the queue and the grant, for example when the policy is disabled or
````

Before: `void clear();`

## Line 45

````cpp
/// replaced. Does not move anything.
````

Before: `void clear();`

## Line 48

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 49

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 51

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 52

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 59

````cpp
// namespace kinetra
````
