# Comments of labs/i4sim/include/i4sim/simulation/model.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/model.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The i4sim data model: the motion settings and the movers, producers and products that
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// `Simulation` and its components hold, and the outcomes of its commands. Plain data and the
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 4

````cpp
// free functions over it; the components include this header, and callers reach the data
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 5

````cpp
// through `Simulation` and its views.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 20

````cpp
/// How movers steer around each other and the walls.
````

Before: `enum class SteeringProfile {`

## Line 22

````cpp
/// Priority steering followed by Kinetra's seek-and-avoid steering; the default.
````

Before: `improved,`

## Line 24

````cpp
/// Priority steering alone, as in the original factory.
````

Before: `original,`

## Line 26

````cpp
/// Tangent steering around predicted conflicts; experimental.
````

Before: `experimental_rvo,`

## Line 28

````cpp
/// Kinetra's reciprocal avoidance with rectangular envelopes.
````

Before: `reciprocal,`

## Line 31

````cpp
/// The profile label shared by the debug menu and inspector.
````

Before: `const char *profile_name(SteeringProfile profile);`

## Line 33

````cpp
/// Whether `profile` can run predictive passing. The other profiles ignore
````

Before: `constexpr bool supports_predictive_passing(SteeringProfile profile) {`

## Line 34

````cpp
/// `MotionSettings::predictive_passing`.
````

Before: `constexpr bool supports_predictive_passing(SteeringProfile profile) {`

## Line 38

````cpp
/// Whether `profile` can run RIGHT OF WAY. Only Improved's steering and Reciprocal's avoidance
````

Before: `constexpr bool supports_right_of_way(SteeringProfile profile) {`

## Line 39

````cpp
/// read the fixed body a right of way marks, so the other profiles ignore
````

Before: `constexpr bool supports_right_of_way(SteeringProfile profile) {`

## Line 40

````cpp
/// `MotionSettings::right_of_way`.
````

Before: `constexpr bool supports_right_of_way(SteeringProfile profile) {`

## Line 44

````cpp
/// Longest prediction horizon `Simulation::configure_motion` accepts, in steps: the limit of
````

Before: `inline constexpr int longest_horizon_steps = kinetra::longest_prediction_steps;`

## Line 45

````cpp
/// Kinetra's priority and tangent steering, 1024. In seconds it is this divided by
````

Before: `inline constexpr int longest_horizon_steps = kinetra::longest_prediction_steps;`

## Line 46

````cpp
/// `MotionSettings::steps_per_second`: 5.12 s at the default 200, and the default 0.16 s
````

Before: `inline constexpr int longest_horizon_steps = kinetra::longest_prediction_steps;`

## Line 47

````cpp
/// horizon runs at up to 6,400 steps per second.
````

Before: `inline constexpr int longest_horizon_steps = kinetra::longest_prediction_steps;`

## Line 49

````cpp
/// Fewest and most steps per simulated second `Simulation::configure_motion` accepts.
````

Before: `inline constexpr unsigned fewest_steps_per_second = 1, most_steps_per_second = 100000;`

## Line 51

````cpp
/// The switches of a behavior change under study, each off by default so that a run keeps
````

Before: `struct NumericsSettings {};`

## Line 52

````cpp
/// today's results while a bench variant's `numerics` object turns it on (#244, D10). Set only by
````

Before: `struct NumericsSettings {};`

## Line 53

````cpp
/// such an object, never by a blueprint or scenario. The numerical foundation's switches were
````

Before: `struct NumericsSettings {};`

## Line 54

````cpp
/// turned on and removed in its last step; none is open now, and the bench adapter refuses every
````

Before: `struct NumericsSettings {};`

## Line 55

````cpp
/// property of the object.
````

Before: `struct NumericsSettings {};`

## Line 57

````cpp
/// The switches of geometry and avoidance with a guarantee (#245): one flag per step of its plan
````

Before: `struct GeometrySettings {`

## Line 58

````cpp
/// that changes i4sim, each off by default so that a run keeps today's results bit for bit,
````

Before: `struct GeometrySettings {`

## Line 59

````cpp
/// until the plan's last step turns every one on, removes it and records once. Set only by a
````

Before: `struct GeometrySettings {`

## Line 60

````cpp
/// bench variant's `geometry` object, never by a blueprint or scenario; no debug row shows it.
````

Before: `struct GeometrySettings {`

## Line 62

````cpp
/// Step 3 (D4): signs are decided exactly (kinetra::Predicates::exact): which side of a
````

Before: `bool exact_predicates{};`

## Line 63

````cpp
/// half-plane Reciprocal's avoidance finds a candidate velocity on and which tangent a pair
````

Before: `bool exact_predicates{};`

## Line 64

````cpp
/// takes, and which way two segments cross in the Navigation route of route recovery. Off:
````

Before: `bool exact_predicates{};`

## Line 65

````cpp
/// as they round (kinetra::Predicates::filtered).
````

Before: `bool exact_predicates{};`

## Line 67

````cpp
/// Step 6 (D1 A, D2 A, D6): Reciprocal's avoidance keeps movers apart by construction
````

Before: `bool guaranteed_avoidance{};`

## Line 68

````cpp
/// (kinetra::AvoidanceGuarantee::hard), and SAFETY STOP is off whatever
````

Before: `bool guaranteed_avoidance{};`

## Line 69

````cpp
/// `MotionSettings::safety_stop` says: a contact it misses is counted, not cut. Moving movers
````

Before: `bool guaranteed_avoidance{};`

## Line 70

````cpp
/// cooperate; parked, held, junction- and corridor-waiting movers and a right-of-way holder
````

Before: `bool guaranteed_avoidance{};`

## Line 71

````cpp
/// are noncooperative, as for the ORCA planes; the borders are fixed boxes with hard
````

Before: `bool guaranteed_avoidance{};`

## Line 72

````cpp
/// constraints only, which keep a mover the clearance from a border as from another mover,
````

Before: `bool guaranteed_avoidance{};`

## Line 73

````cpp
/// where SAFETY STOP let it come within its border gap; the border step and the stop lines
````

Before: `bool guaranteed_avoidance{};`

## Line 74

````cpp
/// shape the velocity avoidance prefers, no longer its result. Only under
````

Before: `bool guaranteed_avoidance{};`

## Line 75

````cpp
/// SteeringProfile::reciprocal; the other profiles ignore it. Off: ORCA planes with the minimax
````

Before: `bool guaranteed_avoidance{};`

## Line 76

````cpp
/// relaxation, and SAFETY STOP as its setting says.
````

Before: `bool guaranteed_avoidance{};`

## Line 78

````cpp
/// Step 9: a deliberate fault in the guarantee (kinetra::GuaranteeMutation), for the mutation
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 79

````cpp
/// check that shows the guarantee gate fails when the guarantee breaks. Only with
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 80

````cpp
/// `guaranteed_avoidance`, which it leaves on, SAFETY STOP off among it. Never for a run that
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 81

````cpp
/// measures the factory: kinetra::GuaranteeMutation::none, the default, is the guarantee.
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 85

````cpp
/// Motion and traffic settings of a simulation; see `Simulation::configure_motion`.
````

Before: `struct MotionSettings {`

## Line 87

````cpp
/// How movers steer; Improved by default.
````

Before: `SteeringProfile profile{SteeringProfile::improved};`

## Line 89

````cpp
/// Movers follow an A* route over the grid cells. Off, each mover steers straight at
````

Before: `bool path_planning{true};`

## Line 90

````cpp
/// its goal and only local steering and the borders keep it on the floor; a goal still
````

Before: `bool path_planning{true};`

## Line 91

````cpp
/// needs a grid route to be accepted. Suits open floors: steering alone cannot leave a
````

Before: `bool path_planning{true};`

## Line 92

````cpp
/// concave pocket.
````

Before: `bool path_planning{true};`

## Line 94

````cpp
/// Route costs grow where movers stand, so A* routes around crowds.
````

Before: `bool heatmap{true};`

## Line 96

````cpp
/// Route recovery: movers that make no progress get a Navigation route around blocked
````

Before: `bool route_recovery{};`

## Line 97

````cpp
/// cells and movers. The scenario and sweep field `recovery` and the RECOVERY row.
````

Before: `bool route_recovery{};`

## Line 99

````cpp
/// Movers returning to park wait at a staging place while their parking place lies on
````

Before: `bool parking_traffic{};`

## Line 100

````cpp
/// another mover's route.
````

Before: `bool parking_traffic{};`

## Line 102

````cpp
/// Junctions admit one mover at a time.
````

Before: `bool junction_traffic{};`

## Line 104

````cpp
/// Single-cell corridors admit one direction at a time and recover head-on standstills.
````

Before: `bool corridor_traffic{};`

## Line 106

````cpp
/// Oncoming movers on the open floor agree on side lanes (Improved and Reciprocal only).
````

Before: `bool predictive_passing{};`

## Line 108

````cpp
/// Maximum speed in millimeters per second, maximum acceleration in millimeters per
````

Before: `double speed{400}, acceleration_limit{24000}, horizon{0.16};`

## Line 109

````cpp
/// second squared, and prediction horizon in seconds: 2 mm, 0.6 mm and 32 steps at the
````

Before: `double speed{400}, acceleration_limit{24000}, horizon{0.16};`

## Line 110

````cpp
/// default step. In `double`, so that the default step converts them exactly. The acceleration
````

Before: `double speed{400}, acceleration_limit{24000}, horizon{0.16};`

## Line 111

````cpp
/// limit is `force` in a scenario or sweep file and the FORCE row of the debug menu.
````

Before: `double speed{400}, acceleration_limit{24000}, horizon{0.16};`

## Line 113

````cpp
/// Steps per simulated second: one step lasts `1 / steps_per_second` seconds. Every
````

Before: `unsigned steps_per_second{200};`

## Line 114

````cpp
/// duration of the simulation (stalls, waits, retries, processing) is in seconds and
````

Before: `unsigned steps_per_second{200};`

## Line 115

````cpp
/// counts `round(seconds * steps_per_second)` steps, at least one. In
````

Before: `unsigned steps_per_second{200};`

## Line 116

````cpp
/// `fewest_steps_per_second..most_steps_per_second`, with the horizon at most
````

Before: `unsigned steps_per_second{200};`

## Line 117

````cpp
/// `longest_horizon_steps` steps.
````

Before: `unsigned steps_per_second{200};`

## Line 119

````cpp
/// Gives a parked blocker a temporary refuge if that opens a checked route.
````

Before: `bool make_way{};`

## Line 121

````cpp
/// A mover that already carries a product, stands at its holding place, and whose product
````

Before: `bool departure_check{};`

## Line 122

````cpp
/// heads its producer queue, leaves only along a route checked against stationary movers,
````

Before: `bool departure_check{};`

## Line 123

````cpp
/// as a newly allocated mover does. This holds for a queued product and for one
````

Before: `bool departure_check{};`

## Line 124

````cpp
/// rescheduled away from a processing place. Without such a route it stays and tries
````

Before: `bool departure_check{};`

## Line 125

````cpp
/// again every step, for at most 6 seconds; then it departs as without the
````

Before: `bool departure_check{};`

## Line 126

````cpp
/// check. Without the check, such a mover also takes a checked route when there is one,
````

Before: `bool departure_check{};`

## Line 127

````cpp
/// and the plain route at once when there is none. A mover still driving to its holding
````

Before: `bool departure_check{};`

## Line 128

````cpp
/// place, or leaving a processing place, takes the plain route.
````

Before: `bool departure_check{};`

## Line 130

````cpp
/// A mover that stalls because a neighbor drives it back from its goal, or one of two that
````

Before: `bool right_of_way{};`

## Line 131

````cpp
/// stall head-on, gets the right of way for 2.4 seconds: it keeps steering at its goal and
````

Before: `bool right_of_way{};`

## Line 132

````cpp
/// the others no longer count on it to make room; a head-on neighbor steps aside and back
````

Before: `bool right_of_way{};`

## Line 133

````cpp
/// off its leg. See `Coordination::right_of_way`. Only under the profiles of
````

Before: `bool right_of_way{};`

## Line 134

````cpp
/// `supports_right_of_way`.
````

Before: `bool right_of_way{};`

## Line 136

````cpp
/// SAFETY STOP: just before a mover moves, its move is cut short where it would come
````

Before: `bool safety_stop{true};`

## Line 137

````cpp
/// within 0.05 mm of another mover, where that one stands now, or of a border, whatever
````

Before: `bool safety_stop{true};`

## Line 138

````cpp
/// steering chose; the mover brakes at once. Movers then never touch, under every
````

Before: `bool safety_stop{true};`

## Line 139

````cpp
/// profile, unless they start touching. On by default; `Simulation::motion().safety_stops()`
````

Before: `bool safety_stop{true};`

## Line 140

````cpp
/// counts how often steering needed it. Guaranteed avoidance turns it off
````

Before: `bool safety_stop{true};`

## Line 141

````cpp
/// (`safety_stop_on()`).
````

Before: `bool safety_stop{true};`

## Line 143

````cpp
/// The numerical foundation's switches, every one off by default.
````

Before: `NumericsSettings numerics;`

## Line 145

````cpp
/// The switches of geometry and avoidance with a guarantee, every one off by default.
````

Before: `GeometrySettings geometry;`

## Line 148

````cpp
/// Whether `settings` steer under guaranteed avoidance: Reciprocal with
````

Before: `constexpr bool guaranteed_avoidance(const MotionSettings &settings) {`

## Line 149

````cpp
/// `GeometrySettings::guaranteed_avoidance` on.
````

Before: `constexpr bool guaranteed_avoidance(const MotionSettings &settings) {`

## Line 153

````cpp
/// Whether SAFETY STOP cuts the moves under `settings`: its setting, unless guaranteed avoidance
````

Before: `constexpr bool safety_stop_on(const MotionSettings &settings) {`

## Line 154

````cpp
/// takes its place (#245, D6).
````

Before: `constexpr bool safety_stop_on(const MotionSettings &settings) {`

## Line 158

````cpp
/// Top speed of `settings` in millimeters per step, the unit of a mover's `body.velocity`.
````

Before: `float speed_per_step(const MotionSettings &settings);`

## Line 160

````cpp
/// Acceleration limit of `settings` in millimeters per step squared, the unit of a mover's
````

Before: `float acceleration_limit_per_step(const MotionSettings &settings);`

## Line 161

````cpp
/// `body.acceleration`.
````

Before: `float acceleration_limit_per_step(const MotionSettings &settings);`

## Line 163

````cpp
/// Prediction horizon of `settings` in steps.
````

Before: `float horizon_steps(const MotionSettings &settings);`

## Line 165

````cpp
/// Steps that `seconds` last at the step of `settings`: `round(seconds * steps_per_second)`,
````

Before: `std::uint64_t steps_in(double seconds, const MotionSettings &settings);`

## Line 166

````cpp
/// at least one, and the largest count for a duration too long to count (or not a number).
````

Before: `std::uint64_t steps_in(double seconds, const MotionSettings &settings);`

## Line 168

````cpp
/// The two products of the original factory.
````

Before: `enum class ProductKind { trimmer, personalized };`

## Line 170

````cpp
/// Where a product is in its recipe.
````

Before: `enum class ProductState {`

## Line 172

````cpp
/// Needs a producer for its next step, or a mover.
````

Before: `waiting,`

## Line 174

````cpp
/// On its mover, on the way to the producer.
````

Before: `transporting,`

## Line 176

````cpp
/// At the producer, waiting to become the head of its queue.
````

Before: `queued,`

## Line 178

````cpp
/// Being processed.
````

Before: `processing,`

## Line 180

````cpp
/// Recipe done; the product leaves the open products at the end of the tick.
````

Before: `completed,`

## Line 183

````cpp
/// The interactions that make a product of `kind`, in order. The span views static storage,
````

Before: `std::span<const Interaction> recipe(ProductKind kind);`

## Line 184

````cpp
/// so asking for a recipe every tick allocates nothing.
````

Before: `std::span<const Interaction> recipe(ProductKind kind);`

## Line 186

````cpp
/// Where a mover is in reaching its goal.
````

Before: `enum class MoverLifecycle {`

## Line 188

````cpp
/// No active goal: the mover arrived, or never had a goal.
````

Before: `idle,`

## Line 190

````cpp
/// The mover follows a route to `Mover::destination`.
````

Before: `moving,`

## Line 192

````cpp
/// The last goal had no route; the mover stays until it gets a new goal.
````

Before: `unreachable,`

## Line 195

````cpp
/// Who chose a mover's current goal.
````

Before: `enum class GoalKind {`

## Line 197

````cpp
/// The factory: production, parking, or none yet.
````

Before: `automatic,`

## Line 199

````cpp
/// An operator command (`Simulation::move_to`). The factory does not allocate the mover
````

Before: `manual,`

## Line 200

````cpp
/// until it arrives; a new goal on the way keeps it manual.
````

Before: `manual,`

## Line 202

````cpp
/// Parking traffic: the mover waits at a staging place because its own parking place
````

Before: `parking_staging,`

## Line 203

````cpp
/// lies on another mover's route. Survives arrival; any new goal replaces it.
````

Before: `parking_staging,`

## Line 205

````cpp
/// Temporary trip to a refuge or back to reserved parking.
````

Before: `making_way,`

## Line 208

````cpp
/// What traffic coordination decided for a mover in the last tick. Several fields can be
````

Before: `struct Coordination {`

## Line 209

````cpp
/// true at once; all are false again at the start of the next coordination.
````

Before: `struct Coordination {`

## Line 211

````cpp
/// Stopped before a junction that admitted another mover.
````

Before: `bool junction_waiting{};`

## Line 213

````cpp
/// Waiting, before a junction or corridor, because its exit space is not free.
````

Before: `bool exit_waiting{};`

## Line 215

````cpp
/// Stopped before a corridor, or held by corridor recovery.
````

Before: `bool corridor_waiting{};`

## Line 217

````cpp
/// Backing out of a corridor to a refuge during corridor recovery.
````

Before: `bool corridor_retreating{};`

## Line 219

````cpp
/// Following the temporary targets of a predictive passing plan.
````

Before: `bool passing{};`

## Line 221

````cpp
/// Holding the right of way after a neighbor pushed it back from its goal, or stood
````

Before: `bool right_of_way{};`

## Line 222

````cpp
/// head-on with it (RIGHT OF WAY).
````

Before: `bool right_of_way{};`

## Line 225

````cpp
/// The settings of every mover's kinetra::RouteFollower (`Mover::route`). The simulation
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 226

````cpp
/// decides when a mover plans and when it arrives: it plans after sustained lack of progress,
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 227

````cpp
/// by its own counters, and starts a trip with `follow(route)` only for a route it found, so
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 228

````cpp
/// a failed plan keeps the route; it ends the trip itself when the mover arrives. So the
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 229

````cpp
/// follower never plans (an infinite replan interval) and never ends a trip (an arrival
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 230

````cpp
/// distance of zero), and the replan policies only say what the simulation does.
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 237

````cpp
/// One transport mover: its definition, physical state, goal and statistics. Positions are
````

Before: `struct Mover {`

## Line 238

````cpp
/// in millimeters, velocities in millimeters per step and accelerations in millimeters per
````

Before: `struct Mover {`

## Line 239

````cpp
/// step squared (`speed_per_step`); the tick counts are counts of steps. Only Simulation
````

Before: `struct Mover {`

## Line 240

````cpp
/// changes a mover.
````

Before: `struct Mover {`

## Line 242

````cpp
/// The blueprint entry: id, model and start corner.
````

Before: `MoverDefinition definition;`

## Line 244

````cpp
/// The physical box: center, half extents, velocity and acceleration.
````

Before: `kinetra::Body body;`

## Line 246

````cpp
/// Center at the start of the last tick, in millimeters; drawing blends it with
````

Before: `Vec2 previous_position;`

## Line 247

````cpp
/// `body.position` by Simulation::interpolation(). Never read by the simulation.
````

Before: `Vec2 previous_position;`

## Line 249

````cpp
/// Center of the mover's own parking place, from the blueprint, and of its current goal.
````

Before: `Vec2 parking, destination;`

## Line 251

````cpp
/// Where the mover is in reaching `destination`.
````

Before: `MoverLifecycle lifecycle{MoverLifecycle::idle};`

## Line 253

````cpp
/// Who chose `destination`.
````

Before: `GoalKind goal_source{GoalKind::automatic};`

## Line 255

````cpp
/// Held by the operator (`Simulation::toggle_mover`): the mover stands still and keeps
````

Before: `bool operator_held{};`

## Line 256

````cpp
/// its goal and product.
````

Before: `bool operator_held{};`

## Line 258

````cpp
/// Product the mover carries, by id.
````

Before: `std::optional<std::uint64_t> product;`

## Line 260

````cpp
/// The trip along the route to `destination`: `route.route()` holds the waypoints still
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 261

````cpp
/// ahead, the next one first, and the last one is the destination, or within
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 262

````cpp
/// `same_point_mm` of it after a recovery detour. It follows a trip exactly while the
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 263

````cpp
/// mover is `moving()`, and passes waypoints by i4sim's rule (`PassWithinReach`) once a
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 264

````cpp
/// tick, before the mover steers.
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 266

````cpp
/// Steering components of the last tick, for debug drawing and the inspector. While
````

Before: `kinetra::SteeringForces forces;`

## Line 267

````cpp
/// Simulation::diagnose_forces() is off, only the parts that move the mover are filled:
````

Before: `kinetra::SteeringForces forces;`

## Line 268

````cpp
/// all of them under Original; `collision`, `border` and `acceleration` under the other
````

Before: `kinetra::SteeringForces forces;`

## Line 269

````cpp
/// profiles, and `seek` and `predictive` too under Reciprocal; the rest are zero.
````

Before: `kinetra::SteeringForces forces;`

## Line 271

````cpp
/// Ticks without a product, ticks with one, producer interactions served, and ticks
````

Before: `std::uint64_t idle_ticks{}, transport_ticks{}, interactions{}, collision_ticks{};`

## Line 272

````cpp
/// spent touching another mover or a border.
````

Before: `std::uint64_t idle_ticks{}, transport_ticks{}, interactions{}, collision_ticks{};`

## Line 274

````cpp
/// Distance travelled, in millimeters.
````

Before: `double distance{};`

## Line 276

````cpp
/// The route came from route recovery (Navigation around blocked cells and movers).
````

Before: `bool detour{};`

## Line 279

````cpp
/// Touched another mover or a border in the last tick.
````

Before: `bool contacting{};`

## Line 281

````cpp
/// True while the mover follows a route.
````

Before: `bool moving() const { return lifecycle == MoverLifecycle::moving; }`

## Line 284

````cpp
/// Summary of a mover's state for the HUD, in the order Simulation reports it.
````

Before: `enum class MoverStatus { held, corridor_retreat, passing_detour, unreachable, allocated, available };`

## Line 286

````cpp
/// The first status that applies to `mover`: held, then corridor retreat, passing detour,
````

Before: `MoverStatus mover_status(const Mover &mover);`

## Line 287

````cpp
/// unreachable, allocated to a product, and otherwise available for a manual goal.
````

Before: `MoverStatus mover_status(const Mover &mover);`

## Line 289

````cpp
/// Why Simulation::move_to or shuttle refused a manual goal, in the order they are checked.
````

Before: `enum class GoalRejection {`

## Line 291

````cpp
/// The operator holds the mover.
````

Before: `held,`

## Line 293

````cpp
/// The mover carries a product.
````

Before: `carrying,`

## Line 295

````cpp
/// The destination lies in a blocked cell or off the floor.
````

Before: `blocked,`

## Line 297

````cpp
/// The mover's footprint fits nowhere in the destination's cell.
````

Before: `no_room,`

## Line 299

````cpp
/// No route for the mover's footprint leads from where it stands to the destination.
````

Before: `unreachable,`

## Line 302

````cpp
/// Outcome of a manual goal: accepted, or the reason it was refused. True when accepted.
````

Before: `struct GoalResult {`

## Line 304

````cpp
/// Empty when the goal was accepted.
````

Before: `std::optional<GoalRejection> rejection;`

## Line 308

````cpp
/// One producer (robot or manual station) and its queue.
````

Before: `struct Producer {`

## Line 310

````cpp
/// The blueprint entry: id, model, position and processing corner.
````

Before: `ProducerDefinition definition;`

## Line 312

````cpp
/// Blocked by the operator (`Simulation::toggle_producer`): it accepts no product and
````

Before: `bool blocked{};`

## Line 313

````cpp
/// pauses its processing.
````

Before: `bool blocked{};`

## Line 315

````cpp
/// Products assigned to this producer, by id; the head is processed next. A vector, not
````

Before: `std::vector<std::uint64_t> queue;`

## Line 316

````cpp
/// a deque: production reads the size of every supporting producer's queue when it looks
````

Before: `std::vector<std::uint64_t> queue;`

## Line 317

````cpp
/// for a waiting product's producer, which a deque computes from its blocks, and a queue
````

Before: `std::vector<std::uint64_t> queue;`

## Line 318

````cpp
/// holds no more than the open products, which `Simulation::add_product` keeps to the
````

Before: `std::vector<std::uint64_t> queue;`

## Line 319

````cpp
/// number of movers.
````

Before: `std::vector<std::uint64_t> queue;`

## Line 321

````cpp
/// Product being processed, by id.
````

Before: `std::optional<std::uint64_t> product;`

## Line 323

````cpp
/// Ticks left of the current interaction.
````

Before: `unsigned remaining{};`

## Line 325

````cpp
/// Interactions done, ticks spent processing, and ticks with an empty queue.
````

Before: `std::uint64_t interactions{}, processing_ticks{}, idle_ticks{};`

## Line 328

````cpp
/// One product and its progress through its recipe.
````

Before: `struct Product {`

## Line 330

````cpp
/// Unique per simulation, from 1.
````

Before: `std::uint64_t id{};`

## Line 334

````cpp
/// Index of the next recipe interaction.
````

Before: `std::size_t step{};`

## Line 336

````cpp
/// Indices of the mover carrying it and of its current producer.
````

Before: `std::optional<std::size_t> mover, producer;`

## Line 338

````cpp
/// Tick it was opened and tick it completed, and ticks spent in transport and processing.
````

Before: `std::uint64_t created{}, finished{}, transport_ticks{}, processing_ticks{};`

## Line 340

````cpp
/// Distance its mover travelled while carrying it, in millimeters.
````

Before: `double distance{};`

## Line 343

````cpp
/// A mover's active predictive passing plan.
````

Before: `struct PassingDetails {`

## Line 345

````cpp
/// Plan ID and index of the other participant in the fleet.
````

Before: `std::uint64_t id;`

## Line 348

````cpp
/// Whether the movers have reached their lane entries, and whether this mover is yielding.
````

Before: `bool crossing, waiting;`

## Line 350

````cpp
/// This mover's current target in millimeters.
````

Before: `Vec2 target;`

## Line 353

````cpp
// namespace i4sim
````
