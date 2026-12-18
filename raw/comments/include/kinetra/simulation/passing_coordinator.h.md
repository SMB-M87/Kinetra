# Comments of include/kinetra/simulation/passing_coordinator.h

Raw material, not published: the comments removed from `include/kinetra/simulation/passing_coordinator.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// What a mover is to the coordinator in one step: whether it may join or keep a plan, and
````

Before: `enum class PassingMoverState {`

## Line 20

````cpp
/// what kind of obstacle it is to the plans of others.
````

Before: `enum class PassingMoverState {`

## Line 22

````cpp
/// Follows a route of its own: joins a plan when its heading is not zero, and keeps one.
````

Before: `free,`

## Line 23

````cpp
/// To other plans a moving obstacle that the priority rule may let them ignore.
````

Before: `free,`

## Line 25

````cpp
/// Moves under another control (its goal changed, another solver or the player drives
````

Before: `busy,`

## Line 26

````cpp
/// it): joins no plan and ends its own as PassingOutcome::unavailable. A moving obstacle,
````

Before: `busy,`

## Line 27

````cpp
/// as `free`.
````

Before: `busy,`

## Line 29

````cpp
/// Stands still for now, such as a parked, held or sleeping mover: joins no plan and ends
````

Before: `standing,`

## Line 30

````cpp
/// its own as PassingOutcome::unavailable. Blocks a remaining leg it stands on whatever
````

Before: `standing,`

## Line 31

````cpp
/// the priority.
````

Before: `standing,`

## Line 33

````cpp
/// Does not exist in this step, such as an empty slot of a pool: no obstacle, joins no
````

Before: `absent,`

## Line 34

````cpp
/// plan and ends its own as PassingOutcome::unavailable. It loses any retry delay, so the
````

Before: `absent,`

## Line 35

````cpp
/// next occupant of its index starts afresh. A caller with a pool keeps its indices
````

Before: `absent,`

## Line 36

````cpp
/// stable this way.
````

Before: `absent,`

## Line 40

````cpp
/// One mover as a PassingCoordinator sees it at the start of a step. The caller's time unit
````

Before: `struct PassingMover {`

## Line 41

````cpp
/// is one step: velocities are in world units per step.
````

Before: `struct PassingMover {`

## Line 43

````cpp
/// The mover's body; it must pass validate(), also for an absent mover. Of it the
````

Before: `Body body;`

## Line 44

````cpp
/// coordinator uses its bounds() and velocity: any supported shape takes part through its
````

Before: `Body body;`

## Line 45

````cpp
/// footprint, the axis-aligned box around its bounds centered on its position.
````

Before: `Body body;`

## Line 47

````cpp
/// Direction of the mover's route at its position, of length one or zero; zero when it
````

Before: `Vec2 heading;`

## Line 48

````cpp
/// follows none. Only a free mover with a heading joins a new plan.
````

Before: `Vec2 heading;`

## Line 50

````cpp
/// Final goal of the trip in world coordinates; a lane exit keeps room before it.
````

Before: `Vec2 destination;`

## Line 52

````cpp
/// Its part in this step.
````

Before: `PassingMoverState state{PassingMoverState::free};`

## Line 56

````cpp
/// Tuning of a PassingCoordinator, in world units and steps. The caller chooses the scale;
````

Before: `struct PassingCoordination {`

## Line 57

````cpp
/// there are no defaults.
````

Before: `struct PassingCoordination {`

## Line 59

````cpp
/// Lane geometry, as passing_lane_candidates() takes it. `margins.gap` is also the gap
````

Before: `PassingMargins margins;`

## Line 60

````cpp
/// of the conflict test.
````

Before: `PassingMargins margins;`

## Line 62

````cpp
/// Speed and acceleration limits per step, the horizon in steps over which conflicts are
````

Before: `PassingPrediction prediction;`

## Line 63

````cpp
/// predicted, and the sample interval of the lane guard.
````

Before: `PassingPrediction prediction;`

## Line 65

````cpp
/// Added to each participant's half extents in the lane sweeps and the guard.
````

Before: `Vec2 clearance;`

## Line 67

````cpp
/// A participant within this distance of its target and slower than `stop_speed`
````

Before: `float arrival_distance;`

## Line 68

````cpp
/// counts as arrived there. Positive.
````

Before: `float arrival_distance;`

## Line 70

````cpp
/// Speed per step below which an arriving participant counts as standing. Positive.
````

Before: `float stop_speed;`

## Line 72

````cpp
/// Steps the lane ahead of a waiting participant must stay clear before it drives on.
````

Before: `std::uint64_t resume_steps;`

## Line 74

````cpp
/// Longest wait, and longest stretch without progress toward the targets, before a plan
````

Before: `std::uint64_t timeout_steps;`

## Line 75

````cpp
/// ends. Positive.
````

Before: `std::uint64_t timeout_steps;`

## Line 77

````cpp
/// Steps after a plan that did not complete before its participants may join another.
````

Before: `std::uint64_t retry_steps;`

## Line 79

````cpp
/// How far, in world units, the summed distance of a plan's participants to their targets
````

Before: `float progress_distance;`

## Line 80

````cpp
/// must fall below its best value so far to count as progress; less does not reset the
````

Before: `float progress_distance;`

## Line 81

````cpp
/// progress timeout. Positive. A distance and not a share of the speed per step, so that
````

Before: `float progress_distance;`

## Line 82

````cpp
/// a caller with a finer step keeps the same threshold.
````

Before: `float progress_distance;`

## Line 86

````cpp
/// Why a plan ended.
````

Before: `enum class PassingOutcome {`

## Line 88

````cpp
/// Both participants reached their exits.
````

Before: `completed,`

## Line 90

````cpp
/// A participant was no longer free (busy, standing or absent) or left the movers of a step.
````

Before: `unavailable,`

## Line 92

````cpp
/// A stationary mover stands on a remaining leg, an oncoming one drives into the lane,
````

Before: `obstructed,`

## Line 93

````cpp
/// or a wait lasted `timeout_steps`.
````

Before: `obstructed,`

## Line 95

````cpp
/// The summed distance to the targets did not shrink by `progress_distance` for
````

Before: `no_progress,`

## Line 96

````cpp
/// `timeout_steps`.
````

Before: `no_progress,`

## Line 98

````cpp
/// The caller ended it with cancel() or clear().
````

Before: `cancelled,`

## Line 102

````cpp
/// What happened to a plan in a step.
````

Before: `enum class PassingEventKind {`

## Line 104

````cpp
/// Two movers agreed on a plan; its lanes are set.
````

Before: `formed,`

## Line 106

````cpp
/// Both participants reached their entries and start traversing.
````

Before: `crossing,`

## Line 108

````cpp
/// The plan ended; its outcome is set.
````

Before: `ended,`

## Line 112

````cpp
/// One change of a plan, in the order in which the coordinator made them.
````

Before: `struct PassingEvent {`

## Line 115

````cpp
/// The plan's id: 1 for the first plan of a coordinator, increasing.
````

Before: `std::uint64_t plan;`

## Line 117

````cpp
/// Mover indices of the participants, in the order of their lanes.
````

Before: `std::array<std::size_t, 2> movers;`

## Line 119

````cpp
/// The agreed lanes, one per participant.
````

Before: `PassingLanes lanes;`

## Line 121

````cpp
/// For PassingEventKind::ended, why the plan ended.
````

Before: `std::optional<PassingOutcome> outcome;`

## Line 125

````cpp
/// The point a participant heads for during this step.
````

Before: `struct PassingTarget {`

## Line 127

````cpp
/// Its braking point while it waits, otherwise its entry and, once crossing, its exit.
````

Before: `Vec2 point;`

## Line 129

````cpp
/// Whether it waits for a mover with priority to leave its lane.
````

Before: `bool waiting;`

## Line 133

````cpp
/// The state of one active plan, for drawing and inspection.
````

Before: `struct PassingPlanState {`

## Line 135

````cpp
/// The plan's id, as PassingEvent::plan names it.
````

Before: `std::uint64_t id;`

## Line 137

````cpp
/// Mover indices of the participants, in the order of `lanes`.
````

Before: `std::array<std::size_t, 2> movers;`

## Line 139

````cpp
/// The agreed lanes, one per participant.
````

Before: `PassingLanes lanes;`

## Line 141

````cpp
/// Both participants reached their entries.
````

Before: `bool crossing;`

## Line 143

````cpp
/// Per participant, whether it waits.
````

Before: `std::array<bool, 2> waiting;`

## Line 147

````cpp
/// Checks that a participant may sweep its footprint, half extents `half_extents` with the
````

Before: `using PassingLaneCheck = std::function<bool(std::size_t mover, Vec2 from, Vec2 to, Vec2 half_extents)>;`

## Line 148

````cpp
/// clearance included, along one leg from `from` to `to` through the caller's world:
````

Before: `using PassingLaneCheck = std::function<bool(std::size_t mover, Vec2 from, Vec2 to, Vec2 half_extents)>;`

## Line 149

````cpp
/// terrain, walls, zones. Other movers and the space of other plans are checked by the
````

Before: `using PassingLaneCheck = std::function<bool(std::size_t mover, Vec2 from, Vec2 to, Vec2 half_extents)>;`

## Line 150

````cpp
/// coordinator. `mover` is the participant's index. An empty function approves every leg.
````

Before: `using PassingLaneCheck = std::function<bool(std::size_t mover, Vec2 from, Vec2 to, Vec2 half_extents)>;`

## Line 153

````cpp
/// Coordinates head-on passing between movers that follow routes. Two movers whose route
````

Before: `class PassingCoordinator {`

## Line 154

````cpp
/// headings will bring them into contact agree on a pair of side lanes; each drives to its
````

Before: `class PassingCoordinator {`

## Line 155

````cpp
/// entry, and once both stand there, they cross to their exits. The coordinator owns the
````

Before: `class PassingCoordinator {`

## Line 156

````cpp
/// plans and their timing; the caller steers each participant to target() and replans its
````

Before: `class PassingCoordinator {`

## Line 157

````cpp
/// route after the plan ends.
````

Before: `class PassingCoordinator {`

## Line 158

````cpp
///
````

Before: `class PassingCoordinator {`

## Line 159

````cpp
/// In every step it guards each plan against the movers ahead of each participant on its
````

Before: `class PassingCoordinator {`

## Line 160

````cpp
/// remaining legs (PassingLaneGuard). A participant waits at its braking point while a
````

Before: `class PassingCoordinator {`

## Line 161

````cpp
/// mover with priority is predicted to enter its lane ahead, and resumes after the lane
````

Before: `class PassingCoordinator {`

## Line 162

````cpp
/// stayed clear for `resume_steps`. A plan yields to movers in no plan and to the
````

Before: `class PassingCoordinator {`

## Line 163

````cpp
/// participants of older plans. It ends when a participant is no longer free, when it is
````

Before: `class PassingCoordinator {`

## Line 164

````cpp
/// obstructed, when it makes no progress, or when both participants reached their exits.
````

Before: `class PassingCoordinator {`

## Line 165

````cpp
/// Plans never share swept space.
````

Before: `class PassingCoordinator {`

## Line 166

````cpp
///
````

Before: `class PassingCoordinator {`

## Line 167

````cpp
/// Mover indices are positions in the span of a step. A caller that renumbers its movers
````

Before: `class PassingCoordinator {`

## Line 168

````cpp
/// calls clear() first; one with a pool of slots marks empty slots absent, and cancels a
````

Before: `class PassingCoordinator {`

## Line 169

````cpp
/// slot's plan when a new occupant takes it between two steps. Results are deterministic for
````

Before: `class PassingCoordinator {`

## Line 170

````cpp
/// the same inputs. Not thread-safe.
````

Before: `class PassingCoordinator {`

## Line 173

````cpp
/// Advances the plans by one step, then forms new ones among `movers`. Returns the
````

Before: `std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,`

## Line 174

````cpp
/// events of the step in order: ended and crossing plans first, then formed ones.
````

Before: `std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,`

## Line 175

````cpp
/// `lanes_clear` decides each leg of a candidate against the world. Throws
````

Before: `std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,`

## Line 176

````cpp
/// std::invalid_argument before changing anything for invalid settings, or for a mover
````

Before: `std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,`

## Line 177

````cpp
/// with an invalid body, a nonfinite destination, a heading of a length other than zero or
````

Before: `std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,`

## Line 178

````cpp
/// one, or a state outside PassingMoverState; nothing after that check throws.
````

Before: `std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,`

## Line 181

````cpp
/// Ends the plan of `mover`, if any, as PassingOutcome::cancelled and returns its event.
````

Before: `std::vector<PassingEvent> cancel(std::size_t mover);`

## Line 182

````cpp
/// Its participants, and `mover` in any case, may join a new plan at once.
````

Before: `std::vector<PassingEvent> cancel(std::size_t mover);`

## Line 184

````cpp
/// Ends every plan as PassingOutcome::cancelled, in plan order, and returns the events.
````

Before: `std::vector<PassingEvent> clear();`

## Line 185

````cpp
/// Every retry delay ends too, so a caller that renumbers its movers starts afresh.
````

Before: `std::vector<PassingEvent> clear();`

## Line 187

````cpp
/// Moves every point the coordinator keeps by `offset`, for a caller whose origin moved
````

Before: `void translate(Vec2 offset);`

## Line 188

````cpp
/// (a floating origin): each lane's entry and exit, the reserved space and each
````

Before: `void translate(Vec2 offset);`

## Line 189

````cpp
/// participant's braking point. Everything else stays: plan ids, mover indices, the
````

Before: `void translate(Vec2 offset);`

## Line 190

````cpp
/// waits and progress counters, the retry delays and the step count. Ends no plan and
````

Before: `void translate(Vec2 offset);`

## Line 191

````cpp
/// reports no event.
````

Before: `void translate(Vec2 offset);`

## Line 192

````cpp
///
````

Before: `void translate(Vec2 offset);`

## Line 193

````cpp
/// Each point becomes `point + offset`, rounded once, so a sum that is a float is exact.
````

Before: `void translate(Vec2 offset);`

## Line 194

````cpp
/// A component of `offset` that is exactly zero (either sign) leaves that coordinate of
````

Before: `void translate(Vec2 offset);`

## Line 195

````cpp
/// every point alone, bit for bit, so a zero offset changes nothing, not even a −0. Translation
````

Before: `void translate(Vec2 offset);`

## Line 196

````cpp
/// commutes with step(): when the caller passes its movers from the next step() on in the
````

Before: `void translate(Vec2 offset);`

## Line 197

````cpp
/// moved frame (position and destination plus `offset`; heading and velocity unchanged)
````

Before: `void translate(Vec2 offset);`

## Line 198

````cpp
/// and every moved value is exact, the coordinator holds what one that ran in the moved
````

Before: `void translate(Vec2 offset);`

## Line 199

````cpp
/// frame from the start holds, so every later event, target() and plans() is that
````

Before: `void translate(Vec2 offset);`

## Line 200

````cpp
/// coordinator's bit for bit. Exact means that each sum is a float and that the points
````

Before: `void translate(Vec2 offset);`

## Line 201

````cpp
/// such a coordinator computed are this one's plus `offset`, as on a grid coarse enough
````

Before: `void translate(Vec2 offset);`

## Line 202

````cpp
/// that no coordinate rounds in either frame. A sum beyond the range of float becomes
````

Before: `void translate(Vec2 offset);`

## Line 203

````cpp
/// infinite; the caller keeps its world within range.
````

Before: `void translate(Vec2 offset);`

## Line 204

````cpp
///
````

Before: `void translate(Vec2 offset);`

## Line 205

````cpp
/// Throws std::invalid_argument for a nonfinite `offset`, before changing anything;
````

Before: `void translate(Vec2 offset);`

## Line 206

````cpp
/// nothing else throws.
````

Before: `void translate(Vec2 offset);`

## Line 209

````cpp
/// The point `mover` heads for in its plan, if it takes part in one.
````

Before: `std::optional<PassingTarget> target(std::size_t mover) const;`

## Line 211

````cpp
/// The active plans, oldest first.
````

Before: `std::vector<PassingPlanState> plans() const;`

## Line 213

````cpp
/// Number of active plans.
````

Before: `std::size_t size() const { return plans_.size(); }`

## Line 216

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 217

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 219

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 220

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 224

````cpp
/// The footprints of the movers that are not absent in a spatial index.
````

Before: `struct Neighbors {`

## Line 228

````cpp
/// Bounds and mover index of each indexed footprint.
````

Before: `std::vector<Aabb> boxes;`

## Line 231

````cpp
/// False when a footprint lies too far from the origin for the grid's coordinates.
````

Before: `bool use_grid;`

## Line 234

````cpp
/// Mover indices whose footprints overlap `area`, ascending. An area wider than the
````

Before: `std::vector<std::size_t> query(Aabb area) const;`

## Line 235

````cpp
/// grid answers cheaply is scanned box by box, so no query throws.
````

Before: `std::vector<std::size_t> query(Aabb area) const;`

## Line 242

````cpp
/// Swept areas of both participants' legs, reserved against other plans.
````

Before: `std::vector<Aabb> space;`

## Line 245

````cpp
/// Least summed distance to the current targets, and the step it was reached.
````

Before: `float best_remaining{};`

## Line 249

````cpp
/// Per participant: step its wait began, and the last step a mover with priority
````

Before: `std::array<std::uint64_t, 2> waiting_since{}, intruded_at{};`

## Line 250

````cpp
/// was predicted in its lane ahead.
````

Before: `std::array<std::uint64_t, 2> waiting_since{}, intruded_at{};`

## Line 252

````cpp
/// Per participant: where it stops while it waits.
````

Before: `std::array<Vec2, 2> hold{};`

## Line 256

````cpp
/// Per mover: first step at which it may join a new plan.
````

Before: `std::vector<std::uint64_t> retry_;`

## Line 275

````cpp
/// Removes plan `index` with `outcome`; a failed plan keeps its participants out of new
````

Before: `void end(std::size_t index, PassingOutcome outcome, std::uint64_t retry_steps,`

## Line 276

````cpp
/// plans for `retry_steps`.
````

Before: `void end(std::size_t index, PassingOutcome outcome, std::uint64_t retry_steps,`

## Line 280

````cpp
// namespace kinetra
````
