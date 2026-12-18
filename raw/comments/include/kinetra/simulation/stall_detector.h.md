# Comments of include/kinetra/simulation/stall_detector.h

Raw material, not published: the comments removed from `include/kinetra/simulation/stall_detector.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// What a mover is to the stall detector in one step.
````

Before: `enum class StallMoverState {`

## Line 17

````cpp
/// Follows a route of its own, which the caller wants watched: the detector observes it,
````

Before: `observed,`

## Line 18

````cpp
/// and to others it is a moving neighbor that can be an opposing or a pushing mover.
````

Before: `observed,`

## Line 20

````cpp
/// Moves under another control (a wait, a passing plan, a temporary trip): not observed,
````

Before: `busy,`

## Line 21

````cpp
/// and its episode ends. To others a moving neighbor, never an opposing one.
````

Before: `busy,`

## Line 23

````cpp
/// Stands still for now, such as a parked or held mover: not observed, and to others a
````

Before: `standing,`

## Line 24

````cpp
/// stationary blocker when it stands on their leg.
````

Before: `standing,`

## Line 26

````cpp
/// Does not exist in this step, such as an empty slot of a pool: not observed and no
````

Before: `absent,`

## Line 27

````cpp
/// neighbor. Its observation starts afresh when the index is next observed. A movers span
````

Before: `absent,`

## Line 28

````cpp
/// shorter than the last step's ends the episodes of the indices it leaves out.
````

Before: `absent,`

## Line 32

````cpp
/// One mover as the detector sees it after a step. Lengths are in world units and
````

Before: `struct StallMover {`

## Line 33

````cpp
/// velocities in world units per step, as the caller chooses them.
````

Before: `struct StallMover {`

## Line 35

````cpp
/// The mover's body, valid by its type, also for an absent mover, as the target and
````

Before: `ValidBody body;`

## Line 36

````cpp
/// destination must be finite. Its footprint is the axis-aligned box around its bounds,
````

Before: `ValidBody body;`

## Line 37

````cpp
/// centered on its position. A caller whose movers only move from step to step keeps
````

Before: `ValidBody body;`

## Line 38

````cpp
/// last step's entries and updates each with ValidBody::move_to(), which checks only the
````

Before: `ValidBody body;`

## Line 39

````cpp
/// motion, instead of validating every body anew.
````

Before: `ValidBody body;`

## Line 41

````cpp
/// The point the mover heads for now, such as the next waypoint of its route. Its leg
````

Before: `Vec2 target;`

## Line 42

````cpp
/// runs from the body's position to this point.
````

Before: `Vec2 target;`

## Line 44

````cpp
/// The final goal of the trip; a changed goal starts a new observation.
````

Before: `Vec2 destination;`

## Line 46

````cpp
/// Consecutive steps without progress along the trip, as the caller measures progress:
````

Before: `std::uint64_t no_progress{};`

## Line 47

````cpp
/// zero after a step with progress. A count that does not grow starts a new observation.
````

Before: `std::uint64_t no_progress{};`

## Line 49

````cpp
/// Its part in this step.
````

Before: `StallMoverState state{StallMoverState::observed};`

## Line 53

````cpp
/// What the detector reads of a mover in every step: whether it watches the mover, whether
````

Before: `struct StallProgress {`

## Line 54

````cpp
/// the mover's observation restarts and where it moved. The rest of a mover, its body and
````

Before: `struct StallProgress {`

## Line 55

````cpp
/// target, matters only to the diagnosis at the onset of an episode, which
````

Before: `struct StallProgress {`

## Line 56

````cpp
/// StallDetector::observe() asks for then. observe() rejects a nonfinite position or
````

Before: `struct StallProgress {`

## Line 57

````cpp
/// destination and a state outside StallMoverState.
````

Before: `struct StallProgress {`

## Line 59

````cpp
/// The mover's position, in world units: the position of its body. Finite.
````

Before: `Vec2 position;`

## Line 61

````cpp
/// The final goal of the trip, as StallMover::destination. Finite.
````

Before: `Vec2 destination;`

## Line 63

````cpp
/// Consecutive steps without progress, as StallMover::no_progress.
````

Before: `std::uint64_t no_progress{};`

## Line 65

````cpp
/// Its part in this step, as StallMover::state.
````

Before: `StallMoverState state{StallMoverState::observed};`

## Line 69

````cpp
/// The movers of a step in full, in the order of its StallProgress span, for the diagnosis
````

Before: `using StallMovers = std::function<std::span<const StallMover>()>;`

## Line 70

````cpp
/// of an episode that starts. The span must stay valid until StallDetector::observe()
````

Before: `using StallMovers = std::function<std::span<const StallMover>()>;`

## Line 71

````cpp
/// returns.
````

Before: `using StallMovers = std::function<std::span<const StallMover>()>;`

## Line 74

````cpp
/// Tuning of a StallDetector, in world units and steps. There are no defaults.
````

Before: `struct StallObservation {`

## Line 76

````cpp
/// Observed steps without progress after which an episode starts. Positive.
````

Before: `std::uint64_t threshold_steps;`

## Line 78

````cpp
/// A displacement that counts as a move along an axis, a reversal or a sideways
````

Before: `float excursion;`

## Line 79

````cpp
/// excursion. Positive.
````

Before: `float excursion;`

## Line 81

````cpp
/// Reversals of at least `excursion` that make an episode oscillating. Positive.
````

Before: `unsigned oscillation_reversals;`

## Line 83

````cpp
/// Distance beyond twice the mover's half diagonal over which its leg is checked for
````

Before: `float lookahead;`

## Line 84

````cpp
/// blockers: what it can cover before it reacts and stops. Nonnegative.
````

Before: `float lookahead;`

## Line 86

````cpp
/// Added to the mover's half extents when its leg is swept. Nonnegative.
````

Before: `Vec2 clearance;`

## Line 88

````cpp
/// Speed along a leg at or below which a mover makes no headway, for opposing movers,
````

Before: `float stop_speed;`

## Line 89

````cpp
/// and the backward speed above which a mover is pushed back. Positive.
````

Before: `float stop_speed;`

## Line 91

````cpp
/// Cosine of the angle between two legs below which the movers oppose each other, in
````

Before: `float opposing_cosine;`

## Line 92

````cpp
/// (-1, 0).
````

Before: `float opposing_cosine;`

## Line 94

````cpp
/// A pushing neighbor lies within this many times the length of the two half extents
````

Before: `float pushing_reach;`

## Line 95

````cpp
/// combined. Positive.
````

Before: `float pushing_reach;`

## Line 97

````cpp
/// Cosine of the angle off the mover's leg within which a pushing neighbor lies ahead,
````

Before: `float ahead_cosine;`

## Line 98

````cpp
/// in [0, 1).
````

Before: `float ahead_cosine;`

## Line 102

````cpp
/// Why the detector thinks a mover stalls, from the evidence at the onset of the episode.
````

Before: `enum class StallReason {`

## Line 104

````cpp
/// A standing mover lies on the mover's leg within reach; `blocker` names it.
````

Before: `stationary_blocker,`

## Line 106

````cpp
/// An observed mover blocks the leg, and the mover blocks its leg in turn, on opposed
````

Before: `opposing_mover,`

## Line 107

````cpp
/// legs, and neither makes headway; `blocker` names it.
````

Before: `opposing_mover,`

## Line 109

````cpp
/// The mover moves back along its leg while a moving neighbor ahead, within reach,
````

Before: `pushed_back,`

## Line 110

````cpp
/// drives toward it: it is pushed away from its target; `blocker` names the neighbor.
````

Before: `pushed_back,`

## Line 112

````cpp
/// The mover reversed at least `oscillation_reversals` times.
````

Before: `oscillating,`

## Line 114

````cpp
/// None of the above applied.
````

Before: `unknown,`

## Line 118

````cpp
/// The diagnosis of one episode, made when it starts and kept until it ends.
````

Before: `struct StallDiagnosis {`

## Line 120

````cpp
/// The `now` of the step in which the episode started.
````

Before: `std::uint64_t detected_at{};`

## Line 123

````cpp
/// Mover index of a stationary blocker, an opposing mover or a pushing neighbor.
````

Before: `std::optional<std::size_t> blocker{};`

## Line 127

````cpp
/// A change of one mover's episode.
````

Before: `struct StallEvent {`

## Line 130

````cpp
/// The episode started; its diagnosis is set.
````

Before: `started,`

## Line 132

````cpp
/// The episode ended: progress resumed, the goal changed, or the mover is no longer
````

Before: `ended,`

## Line 133

````cpp
/// observed. The diagnosis is the one made at the start.
````

Before: `ended,`

## Line 141

````cpp
/// Throws std::invalid_argument for settings outside their documented ranges, or for a mover
````

Before: `void validate(const StallObservation &settings, std::span<const StallMover> movers);`

## Line 142

````cpp
/// with a nonfinite target or destination or a state outside StallMoverState: what
````

Before: `void validate(const StallObservation &settings, std::span<const StallMover> movers);`

## Line 143

````cpp
/// RightOfWay::step() rejects, and StallDetector::observe() of the movers in full. Bodies are
````

Before: `void validate(const StallObservation &settings, std::span<const StallMover> movers);`

## Line 144

````cpp
/// valid by their type.
````

Before: `void validate(const StallObservation &settings, std::span<const StallMover> movers);`

## Line 147

````cpp
/// The first neighbor, in mover order, that pushes `movers[index]` back: the mover moves back
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 148

````cpp
/// along its leg faster than `stop_speed`, and the neighbor, neither standing nor absent, lies
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 149

````cpp
/// ahead within `ahead_cosine` of the leg, within `pushing_reach` times the length of the two
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 150

````cpp
/// half extents combined, and drives toward the mover faster than `stop_speed`. Nothing when
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 151

````cpp
/// the mover does not back away or no neighbor pushes. The detector's `pushed_back` reason
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 152

````cpp
/// uses this test. Throws as validate() does, and std::out_of_range for an `index` outside
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 153

````cpp
/// `movers`.
````

Before: `std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 157

````cpp
/// The first observed neighbor, in mover order, that opposes `movers[index]` head-on: each
````

Before: `std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 158

````cpp
/// blocks the other's leg within reach, their legs point against each other (the cosine of the
````

Before: `std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 159

````cpp
/// angle between them is below `opposing_cosine`), and neither moves along its own leg faster
````

Before: `std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 160

````cpp
/// than `stop_speed`. Nothing when no neighbor opposes it. The detector's `opposing_mover`
````

Before: `std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 161

````cpp
/// reason uses this test, after a standing blocker on the leg. Throws as validate() does, and
````

Before: `std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 162

````cpp
/// std::out_of_range for an `index` outside `movers`.
````

Before: `std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,`

## Line 166

````cpp
/// The unit direction in which `movers[yielder]` clears the leg of `movers[holder]`, for a
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 167

````cpp
/// head-on pair whose holder has the right of way: across the holder's leg to the side the
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 168

````cpp
/// yielder lies on, and back along the leg, away from the holder, as much. A yielder on the
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 169

````cpp
/// leg's axis steps to its right as it faces the holder, the side on which avoid_collisions()
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 170

````cpp
/// passes. Nothing once the yielder no longer blocks the holder's leg within reach (as for
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 171

````cpp
/// `opposing_mover`), for a holder at its target, or for one mover given twice. Throws as
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 172

````cpp
/// validate() does, and std::out_of_range for an index outside `movers`.
````

Before: `std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,`

## Line 176

````cpp
/// pushing_neighbor() for every mover at once, validating once: entry `i` names the neighbor
````

Before: `std::vector<std::optional<std::size_t>> pushing_neighbors(std::span<const StallMover> movers,`

## Line 177

````cpp
/// pushing `movers[i]` back, if any. Throws as validate() does.
````

Before: `std::vector<std::optional<std::size_t>> pushing_neighbors(std::span<const StallMover> movers,`

## Line 181

````cpp
/// Watches movers that follow routes and reports sustained lack of progress as episodes,
````

Before: `class StallDetector {`

## Line 182

````cpp
/// each with the evidence at its onset: a stationary blocker or an opposing mover on its
````

Before: `class StallDetector {`

## Line 183

````cpp
/// leg, a neighbor pushing it back, oscillation, or nothing found.
````

Before: `class StallDetector {`

## Line 184

````cpp
///
````

Before: `class StallDetector {`

## Line 185

````cpp
/// The caller measures progress; the detector observes the motion while the progress count
````

Before: `class StallDetector {`

## Line 186

````cpp
/// grows. An observation of a mover starts afresh when it is not observed, has no progress
````

Before: `class StallDetector {`

## Line 187

````cpp
/// count, its goal changes or its count does not grow. Within an observation the detector
````

Before: `class StallDetector {`

## Line 188

````cpp
/// sets an axis once the mover has moved `excursion`, counts a reversal when it backs up
````

Before: `class StallDetector {`

## Line 189

````cpp
/// `excursion` from its farthest point along the axis, and takes a new axis after a sideways
````

Before: `class StallDetector {`

## Line 190

````cpp
/// excursion. After `threshold_steps` observed steps an episode starts with a diagnosis; it
````

Before: `class StallDetector {`

## Line 191

````cpp
/// ends when the observation restarts.
````

Before: `class StallDetector {`

## Line 192

````cpp
///
````

Before: `class StallDetector {`

## Line 193

````cpp
/// Mover indices are positions in the span of a step; a caller with a pool marks empty
````

Before: `class StallDetector {`

## Line 194

````cpp
/// slots absent. Results are deterministic for the same inputs. Not thread-safe.
````

Before: `class StallDetector {`

## Line 197

````cpp
/// Observes the movers after a step at the caller's clock value `now`, from their
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 198

````cpp
/// `progress`, and returns the episodes that ended or started: first those of movers
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 199

````cpp
/// beyond a shorter span than the last step's, which end, then the others in mover
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 200

````cpp
/// order. Only in a step in which an episode starts it calls `movers`, once, for the
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 201

````cpp
/// movers in full, whose bodies, targets and states the diagnosis reads: as many as
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 202

````cpp
/// `progress`, each with the position of its body, destination, progress count and state
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 203

````cpp
/// of its progress entry. Throws std::invalid_argument before changing anything for
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 204

````cpp
/// invalid settings, for progress with a nonfinite position or destination or a state
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 205

````cpp
/// outside StallMoverState, for an empty `movers`, and for movers that validate() rejects
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 206

````cpp
/// or that do not match the progress; an exception from `movers` passes through, also
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 207

````cpp
/// before anything changes.
````

Before: `std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,`

## Line 210

````cpp
/// Observes movers that the caller has in full: the progress of `movers`, and `movers`
````

Before: `std::vector<StallEvent> observe(std::span<const StallMover> movers, const StallObservation &settings,`

## Line 211

````cpp
/// for the diagnosis. Throws std::invalid_argument before changing anything for what
````

Before: `std::vector<StallEvent> observe(std::span<const StallMover> movers, const StallObservation &settings,`

## Line 212

````cpp
/// validate() rejects, also in a step in which no episode starts.
````

Before: `std::vector<StallEvent> observe(std::span<const StallMover> movers, const StallObservation &settings,`

## Line 215

````cpp
/// The diagnosis of `mover`'s active episode, if it has one.
````

Before: `std::optional<StallDiagnosis> episode(std::size_t mover) const;`

## Line 217

````cpp
/// Ends every observation without events, so a caller that renumbers its movers starts
````

Before: `void clear() { tracks_.clear(); }`

## Line 218

````cpp
/// afresh.
````

Before: `void clear() { tracks_.clear(); }`

## Line 221

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 222

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 224

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 225

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 229

````cpp
/// Observes progress and settings that observe() accepted, with the movers in full when
````

Before: `std::vector<StallEvent> advance(std::span<const StallProgress> progress,`

## Line 230

````cpp
/// an episode starts in this step and an empty span otherwise.
````

Before: `std::vector<StallEvent> advance(std::span<const StallProgress> progress,`

## Line 234

````cpp
/// The observation of one mover.
````

Before: `struct Track {`

## Line 236

````cpp
/// Whether an observed step anchored the track; until then the goal and anchor
````

Before: `bool started{};`

## Line 237

````cpp
/// mean nothing.
````

Before: `bool started{};`

## Line 240

````cpp
/// Reference point and axis of the current excursion; the axis is zero until the
````

Before: `Vec2 anchor{}, axis{};`

## Line 241

````cpp
/// mover has moved `excursion` from the anchor.
````

Before: `Vec2 anchor{}, axis{};`

## Line 243

````cpp
/// Farthest displacement from the anchor along the axis.
````

Before: `float forward_peak{};`

## Line 248

````cpp
/// Whether a step with `mover`, which the detector watches, starts the observation
````

Before: `bool restarts(const StallProgress &mover) const;`

## Line 249

````cpp
/// afresh.
````

Before: `bool restarts(const StallProgress &mover) const;`

## Line 251

````cpp
/// Whether a step with `mover` starts an episode.
````

Before: `bool starts_episode(const StallProgress &mover, std::uint64_t threshold_steps) const;`

## Line 256

````cpp
/// The progress of the movers given in full, refilled by every such step.
````

Before: `std::vector<StallProgress> progress_;`

## Line 259

````cpp
// namespace kinetra
````
