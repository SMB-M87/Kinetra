# Comments of labs/i4sim/include/i4sim/simulation/events.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/events.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// What a recorded simulation event reports.
````

Before: `enum class EventKind {`

## Line 14

````cpp
/// Two movers accepted a predictive passing plan and head for their entry targets.
````

Before: `passing_formed,`

## Line 16

````cpp
/// Both participants reached their entry targets; they now head for their exit targets.
````

Before: `passing_crossing,`

## Line 18

````cpp
/// A passing plan was removed; `PassingEnd` says why.
````

Before: `passing_ended,`

## Line 20

````cpp
/// A mover started touching another mover or a border.
````

Before: `contact,`

## Line 22

````cpp
/// A mover began a sustained period without route progress.
````

Before: `stall_started,`

## Line 24

````cpp
/// A previously reported stall ended because progress resumed or observation reset.
````

Before: `stall_ended,`

## Line 26

````cpp
/// A parked mover started a trip to a checked refuge.
````

Before: `make_way_started,`

## Line 28

````cpp
/// The policy could not find a checked way past a parked mover.
````

Before: `make_way_unavailable,`

## Line 30

````cpp
/// The request ended and the yielding mover can return when a route clears.
````

Before: `make_way_ended,`

## Line 32

````cpp
/// A stalled mover that a neighbor pushed back, or that stood head-on with one, got the
````

Before: `right_of_way_granted,`

## Line 33

````cpp
/// right of way; the second mover is that neighbor.
````

Before: `right_of_way_granted,`

## Line 35

````cpp
/// The right of way ended: its window passed, the mover left its route or the policy
````

Before: `right_of_way_ended,`

## Line 36

````cpp
/// was turned off.
````

Before: `right_of_way_ended,`

## Line 38

````cpp
/// SAFETY STOP shortened a mover's move, which would otherwise have come closer than the
````

Before: `safety_stop,`

## Line 39

````cpp
/// safety gap to the second mover, or for `border` to the border `Simulation::floor_plan().borders()`
````

Before: `safety_stop,`

## Line 40

````cpp
/// names; recorded when a stop starts, after a tick without one. Without a blocker, as
````

Before: `safety_stop,`

## Line 41

````cpp
/// when a move kept turning, the second entry repeats the mover.
````

Before: `safety_stop,`

## Line 45

````cpp
/// Evidence available when the detector observed the start of a stall: Kinetra's reasons
````

Before: `using StallReason = kinetra::StallReason;`

## Line 46

````cpp
/// (a stationary blocker, an opposing mover, a neighbor pushing the mover back, oscillation,
````

Before: `using StallReason = kinetra::StallReason;`

## Line 47

````cpp
/// or none found).
````

Before: `using StallReason = kinetra::StallReason;`

## Line 50

````cpp
/// Diagnosis at the onset of one observed stall episode: the tick at which sustained lack of
````

Before: `using StallDetails = kinetra::StallDiagnosis;`

## Line 51

````cpp
/// progress was first reported, the reason, and the index into Simulation::fleet().movers of a
````

Before: `using StallDetails = kinetra::StallDiagnosis;`

## Line 52

````cpp
/// stationary blocker, an opposing mover or a pushing neighbor.
````

Before: `using StallDetails = kinetra::StallDiagnosis;`

## Line 55

````cpp
/// Why a passing plan was removed. When several reasons apply in the same tick, the
````

Before: `enum class PassingEnd {`

## Line 56

````cpp
/// simulation records the first it finds: `disabled`; then for each participant in
````

Before: `enum class PassingEnd {`

## Line 57

````cpp
/// turn `participant_stopped`, `participant_held`, `traffic_control`; then
````

Before: `enum class PassingEnd {`

## Line 58

````cpp
/// `obstructed`; then `no_progress`; and only when none applies, `completed`. `goal_changed` is recorded
````

Before: `enum class PassingEnd {`

## Line 59

````cpp
/// immediately when a participant receives a goal, and `disabled` when a motion change
````

Before: `enum class PassingEnd {`

## Line 60

````cpp
/// turns passing off.
````

Before: `enum class PassingEnd {`

## Line 62

````cpp
/// Both participants reached their exit targets after crossing.
````

Before: `completed,`

## Line 64

````cpp
/// Predictive passing is off or the steering profile does not support it.
````

Before: `disabled,`

## Line 65

````cpp
/// `Simulation::configure_motion` records it at once when a change turns passing off.
````

Before: `disabled,`

## Line 67

````cpp
/// A participant has no active route any more.
````

Before: `participant_stopped,`

## Line 69

````cpp
/// A participant was held with `Simulation::toggle_mover`.
````

Before: `participant_held,`

## Line 71

````cpp
/// Corridor recovery took control of a participant.
````

Before: `traffic_control,`

## Line 73

````cpp
/// The summed distance of both participants to their targets did not shrink for
````

Before: `no_progress,`

## Line 74

````cpp
/// 240 ticks.
````

Before: `no_progress,`

## Line 76

````cpp
/// A participant received a goal: a manual command, a scheduling or parking
````

Before: `goal_changed,`

## Line 77

````cpp
/// decision, or a PLANNER change (path planning or heatmap) that plans every route
````

Before: `goal_changed,`

## Line 78

````cpp
/// again.
````

Before: `goal_changed,`

## Line 80

````cpp
/// A mover that stands still (idle, unreachable or held) is on a participant's
````

Before: `obstructed,`

## Line 81

````cpp
/// remaining lane, another mover drives toward a participant along its lane, or a
````

Before: `obstructed,`

## Line 82

````cpp
/// participant waited 240 ticks for a mover to leave its lane ahead.
````

Before: `obstructed,`

## Line 86

````cpp
/// Why an active make-way request stopped.
````

Before: `enum class MakeWayEnd {`

## Line 88

````cpp
/// The beneficiary cleared the space it needed.
````

Before: `cleared,`

## Line 90

````cpp
/// The beneficiary changed goals, was held, or the operator disabled the policy.
````

Before: `cancelled,`

## Line 92

````cpp
/// The trip exceeded its time limit before clearing the space.
````

Before: `timed_out,`

## Line 94

````cpp
/// The checked path to the refuge no longer clears an obstruction.
````

Before: `obstructed,`

## Line 98

````cpp
/// One entry of the simulation event log (see `Simulation::record_events`).
````

Before: `struct SimulationEvent {`

## Line 99

````cpp
///
````

Before: `struct SimulationEvent {`

## Line 100

````cpp
/// Fields that do not apply to `kind` keep their default value. Positions are in
````

Before: `struct SimulationEvent {`

## Line 101

````cpp
/// millimeters in blueprint coordinates. Recording an event never changes a decision.
````

Before: `struct SimulationEvent {`

## Line 103

````cpp
/// Value of `Simulation::ticks()` when the event was recorded: the running tick, or
````

Before: `std::uint64_t tick{};`

## Line 104

````cpp
/// the last completed tick for a command given between ticks.
````

Before: `std::uint64_t tick{};`

## Line 107

````cpp
/// Passing plan the event belongs to; ids start at 1 and are unique per simulation.
````

Before: `std::uint64_t plan{};`

## Line 108

````cpp
/// 0 for events outside a passing plan.
````

Before: `std::uint64_t plan{};`

## Line 110

````cpp
/// Passing: the two participants. Contact: the two movers, or for a border contact
````

Before: `std::array<std::size_t, 2> movers{};`

## Line 111

````cpp
/// the mover and the index into `Simulation::floor_plan().borders()`. Stall: first entry is the
````

Before: `std::array<std::size_t, 2> movers{};`

## Line 112

````cpp
/// affected mover and the second entry is unused. MAKE WAY uses both mover indices.
````

Before: `std::array<std::size_t, 2> movers{};`

## Line 114

````cpp
/// `passing_formed`: the entry and exit target of each participant, in the order
````

Before: `std::array<kinetra::Vec2, 2> entry{}, exit{};`

## Line 115

````cpp
/// of `movers`.
````

Before: `std::array<kinetra::Vec2, 2> entry{}, exit{};`

## Line 117

````cpp
/// `passing_ended`: why the plan was removed; empty for every other kind.
````

Before: `std::optional<PassingEnd> end{};`

## Line 119

````cpp
/// `contact` and `safety_stop`: true when the second participant is a border, not a mover.
````

Before: `bool border{};`

## Line 121

````cpp
/// `contact`: true when a participant was in a passing plan in that tick.
````

Before: `bool passing{};`

## Line 123

````cpp
/// Stall events carry the onset diagnosis, including when the episode ends.
````

Before: `std::optional<StallDetails> stall{};`

## Line 125

````cpp
/// Outcome for `make_way_ended` events.
````

Before: `std::optional<MakeWayEnd> make_way_end{};`

## Line 129

````cpp
/// Stable lower-case name of `kind`, for logs, CSV columns and test output.
````

Before: `constexpr std::string_view name(EventKind kind) {`

## Line 160

````cpp
/// Stable lower-case name of a make-way outcome for event export.
````

Before: `constexpr std::string_view name(MakeWayEnd outcome) {`

## Line 175

````cpp
/// Stable lower-case name of the diagnosis for event logs.
````

Before: `constexpr std::string_view name(StallReason reason) {`

## Line 192

````cpp
/// Stable lower-case name of `end`, for logs, CSV columns and test output.
````

Before: `constexpr std::string_view name(PassingEnd end) {`

## Line 214

````cpp
// namespace i4sim
````
