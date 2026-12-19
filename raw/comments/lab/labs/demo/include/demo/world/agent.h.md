# Comments of labs/demo/include/demo/world/agent.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/agent.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// Patrol entity driving a simulation-owned physics body, which it names by its stable
````

Before: `class Agent {`

## Line 22

````cpp
/// kinetra::BodyHandle. Seeded wander, commanded travel, route, visibility and replanning
````

Before: `class Agent {`

## Line 23

````cpp
/// share one lifecycle.
````

Before: `class Agent {`

## Line 24

````cpp
///
````

Before: `class Agent {`

## Line 25

````cpp
/// An agent wanders around its home until retarget() commands a goal. Commanded travel
````

Before: `class Agent {`

## Line 26

````cpp
/// always follows a planned route. Wandering either steers without a route or plans short
````

Before: `class Agent {`

## Line 27

````cpp
/// routes, as WanderTuning::mode says; both turn back beyond the home range. An agent that
````

Before: `class Agent {`

## Line 28

````cpp
/// holds on arrival stays where its commanded travel ends instead of wandering, until the
````

Before: `class Agent {`

## Line 29

````cpp
/// next retarget(); a Showcase uses it to send agents from stop to stop.
````

Before: `class Agent {`

## Line 30

````cpp
///
````

Before: `class Agent {`

## Line 31

````cpp
/// Commanded travel and each wander leg are a trip of a kinetra::RouteFollower: it keeps
````

Before: `class Agent {`

## Line 32

````cpp
/// the goal, the waypoints ahead, the replan time and the arrival, with the route planned
````

Before: `class Agent {`

## Line 33

````cpp
/// on the simulation's Navigation and followed by kinetra::route_target(). A trip is planned
````

Before: `class Agent {`

## Line 34

````cpp
/// again every two seconds, its goal moves to the end of every route found, a plan that
````

Before: `class Agent {`

## Line 35

````cpp
/// finds none drops the route, and an agent within 0.6 units of its goal arrives before it
````

Before: `class Agent {`

## Line 36

````cpp
/// steers in that tick. Holding, steering wander and a wander leg that could not be chosen
````

Before: `class Agent {`

## Line 37

````cpp
/// are no trip.
````

Before: `class Agent {`

## Line 38

````cpp
///
````

Before: `class Agent {`

## Line 39

````cpp
/// What the agent does is one state of a kinetra::StateMachine: Wandering, Travelling or
````

Before: `class Agent {`

## Line 40

````cpp
/// Holding. Whether it is awake is not part of it: an agent keeps its activity while it
````

Before: `class Agent {`

## Line 41

````cpp
/// sleeps and goes on with it when it wakes.
````

Before: `class Agent {`

## Line 44

````cpp
/// An agent driving world body `body`, wandering around `home`. Its random sequence is
````

Before: `Agent(kinetra::BodyHandle body, std::size_t mover, kinetra::Vec2 home, std::uint32_t seed = 0,`

## Line 45

````cpp
/// derived from `seed` and `mover`, its body's mover index when it was added
````

Before: `Agent(kinetra::BodyHandle body, std::size_t mover, kinetra::Vec2 home, std::uint32_t seed = 0,`

## Line 46

````cpp
/// (BodyStore::movers()), so agents of one simulation wander differently but repeatably.
````

Before: `Agent(kinetra::BodyHandle body, std::size_t mover, kinetra::Vec2 home, std::uint32_t seed = 0,`

## Line 47

````cpp
/// It starts dormant: update_visibility() wakes it. Its arrival distance, route lookahead
````

Before: `Agent(kinetra::BodyHandle body, std::size_t mover, kinetra::Vec2 home, std::uint32_t seed = 0,`

## Line 48

````cpp
/// and wander legs are times `length_scale`, the simulation's.
````

Before: `Agent(kinetra::BodyHandle body, std::size_t mover, kinetra::Vec2 home, std::uint32_t seed = 0,`

## Line 52

````cpp
/// Handle of the agent's body in the simulation's world; it names the body for the
````

Before: `kinetra::BodyHandle body() const { return body_; }`

## Line 53

````cpp
/// agent's whole life.
````

Before: `kinetra::BodyHandle body() const { return body_; }`

## Line 55

````cpp
/// Drives body `body` from now on: Simulation::arrange() replaces every body of the world,
````

Before: `void rebind(kinetra::BodyHandle body) { body_ = body; }`

## Line 56

````cpp
/// and each agent takes the new body at its old body's mover index.
````

Before: `void rebind(kinetra::BodyHandle body) { body_ = body; }`

## Line 58

````cpp
/// Where the agent was placed; the center of the range it wanders in.
````

Before: `kinetra::Vec2 home() const { return home_; }`

## Line 60

````cpp
/// The point the agent heads for: the goal of its trip (a commanded goal or the end of
````

Before: `kinetra::Vec2 goal() const { return trip_.following() ? *trip_.goal() : goal_; }`

## Line 61

````cpp
/// its wander route), the point it holds at, the point it steers at while it wanders
````

Before: `kinetra::Vec2 goal() const { return trip_.following() ? *trip_.goal() : goal_; }`

## Line 62

````cpp
/// without a route, or where it stood when it found no wander leg.
````

Before: `kinetra::Vec2 goal() const { return trip_.following() ? *trip_.goal() : goal_; }`

## Line 64

````cpp
/// Waypoints still ahead; empty outside a trip and while a trip has no route.
````

Before: `std::span<const kinetra::Vec2> route() const { return trip_.route(); }`

## Line 66

````cpp
/// Whether the agent is awake: its body overlapped the active view at the last
````

Before: `bool active() const { return active_; }`

## Line 67

````cpp
/// update_visibility(). Dormant agents neither steer nor take commands.
````

Before: `bool active() const { return active_; }`

## Line 69

````cpp
/// Simulated seconds until the trip's route is planned again; zero or less means at the
````

Before: `std::optional<float> replan_in() const {`

## Line 70

````cpp
/// next active tick. Nothing outside a trip, where no route is planned.
````

Before: `std::optional<float> replan_in() const {`

## Line 74

````cpp
/// Whether the agent wanders or holds, rather than travelling to a commanded goal.
````

Before: `bool wandering() const { return !activity_.is<Travelling>(); }`

## Line 76

````cpp
/// Whether the agent stands at the end of its commanded travel (hold_on_arrival()). A
````

Before: `bool holding() const { return activity_.is<Holding>(); }`

## Line 77

````cpp
/// holding agent also counts as wandering().
````

Before: `bool holding() const { return activity_.is<Holding>(); }`

## Line 79

````cpp
/// Whether the last active tick wandered by steering. Such an agent follows no route, so
````

Before: `bool steers_without_route() const { return steers_without_route_; }`

## Line 80

````cpp
/// only local avoidance keeps it clear of terrain, and there is no route to draw. False
````

Before: `bool steers_without_route() const { return steers_without_route_; }`

## Line 81

````cpp
/// during route wander and commanded travel, and for a dormant agent. It records the last
````

Before: `bool steers_without_route() const { return steers_without_route_; }`

## Line 82

````cpp
/// active tick, not the activity: after retarget() or hold_on_arrival() it stays as it
````

Before: `bool steers_without_route() const { return steers_without_route_; }`

## Line 83

````cpp
/// was until the next active tick.
````

Before: `bool steers_without_route() const { return steers_without_route_; }`

## Line 86

````cpp
/// Commands an awake agent to travel to `destination` for at most 20 active simulated
````

Before: `void retarget(kinetra::Vec2 destination);`

## Line 87

````cpp
/// seconds; a dormant agent ignores it, and so does every agent for a `destination`
````

Before: `void retarget(kinetra::Vec2 destination);`

## Line 88

````cpp
/// that is not finite. Keeps the displayed route until the next active tick computes a
````

Before: `void retarget(kinetra::Vec2 destination);`

## Line 89

````cpp
/// replacement. Ends a hold; travel commanded to a holding agent, or after
````

Before: `void retarget(kinetra::Vec2 destination);`

## Line 90

````cpp
/// hold_on_arrival(), ends in a hold again.
````

Before: `void retarget(kinetra::Vec2 destination);`

## Line 92

````cpp
/// From now on, commanded travel that ends, by arrival or by its time limit, leaves the
````

Before: `void hold_on_arrival();`

## Line 93

````cpp
/// agent holding: it steers at the point where the travel ended, without a route, until
````

Before: `void hold_on_arrival();`

## Line 94

````cpp
/// the next retarget(). An agent that wanders holds at once, at its goal(), which for a
````

Before: `void hold_on_arrival();`

## Line 95

````cpp
/// new agent is its home.
````

Before: `void hold_on_arrival();`

## Line 97

````cpp
/// Moves the point a holding agent holds at, and goal() with it, to `point`, as a formation
````

Before: `void hold_at(kinetra::Vec2 point);`

## Line 98

````cpp
/// slot that the agent tracks moves (#247, step 12); nothing for an agent that does not
````

Before: `void hold_at(kinetra::Vec2 point);`

## Line 99

````cpp
/// hold, and for a `point` that is not finite.
````

Before: `void hold_at(kinetra::Vec2 point);`

## Line 101

````cpp
/// Plans the route again at the next active tick, for example after terrain changed;
````

Before: `void invalidate_route();`

## Line 102

````cpp
/// an agent that found no wander leg tries again then.
````

Before: `void invalidate_route();`

## Line 104

````cpp
/// Plans the trip's route again at the next active tick, as invalidate_route() does,
````

Before: `void replan_off_route();`

## Line 105

````cpp
/// unless the trip's last plan is less than off_route_replan_seconds old: for an agent
````

Before: `void replan_off_route();`

## Line 106

````cpp
/// that avoidance pushed off its route, so that terrain blocks its way to the next
````

Before: `void replan_off_route();`

## Line 107

````cpp
/// waypoint (NavigateAgents), which may stay off it for several ticks.
````

Before: `void replan_off_route();`

## Line 109

````cpp
/// Shortest time between two plans of a trip that replan_off_route() starts: a quarter of
````

Before: `static constexpr float off_route_replan_seconds = 0.25f;`

## Line 110

````cpp
/// a second, so that an agent pressed off its route plans every few ticks, not every one.
````

Before: `static constexpr float off_route_replan_seconds = 0.25f;`

## Line 112

````cpp
/// Moves every point the agent holds by `offset`, for a simulation whose origin moved
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 113

````cpp
/// (Simulation::origin()): its home, the goal it reports, and its trip's goal and route
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 114

````cpp
/// (kinetra::RouteFollower::translate()). Its activity, timers and replan time stay. A
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 115

````cpp
/// zero component of `offset` changes nothing on its axis. Throws std::invalid_argument
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 116

````cpp
/// for a nonfinite offset, before changing anything.
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 118

````cpp
/// Wakes the agent when `body`, its own body, overlaps `view`, and puts it to sleep
````

Before: `void update_visibility(kinetra::Aabb view, const kinetra::Body &body);`

## Line 119

````cpp
/// otherwise. Falling asleep drops the route and keeps the activity, the goal and the
````

Before: `void update_visibility(kinetra::Aabb view, const kinetra::Body &body);`

## Line 120

````cpp
/// replan time; waking up replans the route.
````

Before: `void update_visibility(kinetra::Aabb view, const kinetra::Body &body);`

## Line 123

````cpp
/// Advance active patrol/replanning state and consume reached waypoints.
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 124

````cpp
/// Dormant agents preserve their activity, goals and timers but discard routes; failed
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 125

````cpp
/// plans target the current pose.
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 126

````cpp
///
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 127

````cpp
/// Returns the point to steer `body` toward during this tick of `dt` seconds. `tuning`
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 128

````cpp
/// must pass validate(); it may change between ticks, and a change of wander mode takes
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 129

````cpp
/// effect on the next wandering tick. Of the motion values only `max_speed` is read, to
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 130

````cpp
/// tell a body that makes no headway from one that travels. A steering wanderer's angle
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 131

````cpp
/// drifts once per reference_tick_seconds of ticks, whatever `dt`.
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body,`

## Line 134

````cpp
/// advance_navigation() whose trips plan and follow their routes as `planning` asks: over
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 135

````cpp
/// its navigation, smoothed and steered by its policy (#247).
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 138

````cpp
/// advance_navigation() whose commanded travel, given `guide`, steers along its flow field
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 139

````cpp
/// (#247, step 11): until the agent is within the guide's radius of its own goal or at the
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 140

````cpp
/// bottom of the field, and while the field has a direction where it stands, it heads the
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 141

````cpp
/// look-ahead of a route (2 units times `length_scale`) along that direction and plans no
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 142

````cpp
/// route; then it plans a route of its own, afresh when it leaves the field. An agent on the field steers
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 143

````cpp
/// without a route (steers_without_route()), so local avoidance meets the terrain.
````

Before: `kinetra::Vec2 advance_navigation(float dt, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 146

````cpp
/// Whether the last advance_navigation() steered along a flow field.
````

Before: `bool on_field() const { return on_field_; }`

## Line 148

````cpp
/// Ends the trip of commanded travel, or of a wander leg that has a route, when `body`
````

Before: `bool arrive(const kinetra::Body &body);`

## Line 149

````cpp
/// stands within the arrival distance of its goal: the agent then holds, or wanders on.
````

Before: `bool arrive(const kinetra::Body &body);`

## Line 150

````cpp
/// Returns whether it arrived. advance_navigation() calls it first; a caller may call it
````

Before: `bool arrive(const kinetra::Body &body);`

## Line 151

````cpp
/// after a move, so that an arrival counts at the state that reached it.
````

Before: `bool arrive(const kinetra::Body &body);`

## Line 155

````cpp
/// The agent wanders around its home, by steering or along short routes.
````

Before: `struct Wandering {`

## Line 157

````cpp
/// Simulated seconds until the next wander leg is chosen; a new visit starts at zero,
````

Before: `float leg_left{};`

## Line 158

````cpp
/// so a wanderer chooses its first leg at once.
````

Before: `float leg_left{};`

## Line 161

````cpp
/// The agent travels to a commanded goal, the goal of its trip.
````

Before: `struct Travelling {`

## Line 163

````cpp
/// Active simulated seconds the travel has left; at zero it ends where the agent stands.
````

Before: `float time_left{};`

## Line 165

````cpp
/// Whether the travel ends in a hold rather than in wander (hold_on_arrival()).
````

Before: `bool hold_after{};`

## Line 168

````cpp
/// The agent stands at the end of its commanded travel until the next retarget().
````

Before: `struct Holding {};`

## Line 170

````cpp
/// The agent's activity; a new agent wanders.
````

Before: `using Activity = kinetra::StateMachine<Wandering, Travelling, Holding>;`

## Line 173

````cpp
/// Wander without a route (Reynolds' wander behavior): aim at a point on a circle that
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 174

````cpp
/// lies `reach` ahead along the direction of travel. The point sits on the circle at the
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 175

````cpp
/// wander angle, which drifts by a seeded random amount every tick, so the course bends
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 176

````cpp
/// smoothly instead of jumping between goals. Beyond leash_start_fraction of the home
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 177

````cpp
/// range the direction is blended toward home, fully at the range. A stalled body has no
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 178

````cpp
/// direction of travel: it uses its stored heading and turns that on the spot. Returns
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 179

````cpp
/// the point and reports it as goal().
````

Before: `kinetra::Vec2 steer_wander(Wandering &wandering, float dt, const kinetra::Body &body,`

## Line 183

````cpp
/// Evolve a seeded heading through short reachable legs. Bounded steering
````

Before: `void choose_wander_goal(Wandering &wandering, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 184

````cpp
/// acceleration smooths changing targets into curves. Bounded attempts and retries
````

Before: `void choose_wander_goal(Wandering &wandering, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 185

````cpp
/// avoid spinning in enclosed terrain. Beyond the home range a leg starts toward home.
````

Before: `void choose_wander_goal(Wandering &wandering, const kinetra::Body &body, const RoutePlanning &planning,`

## Line 188

````cpp
/// Whether commanded travel that ends now, or the next one commanded, ends in a hold.
````

Before: `bool holds_on_arrival() const;`

## Line 190

````cpp
/// A seeded random value in [0, 1).
````

Before: `float unit() { return kinetra::uniform_unit(random_); }`

## Line 192

````cpp
/// Ends commanded travel: the agent holds at its goal when it holds on arrival, and
````

Before: `void end_travel();`

## Line 193

````cpp
/// wanders otherwise.
````

Before: `void end_travel();`

## Line 195

````cpp
/// Active simulated seconds a command lasts.
````

Before: `static constexpr float command_time_limit = 20;`

## Line 197

````cpp
/// Ends the trip, if any, for an agent that holds, steers or found no wander leg:
````

Before: `void leave_trip(kinetra::Vec2 goal);`

## Line 198

````cpp
/// goal() becomes `goal`.
````

Before: `void leave_trip(kinetra::Vec2 goal);`

## Line 200

````cpp
/// Simulated seconds between two plans of the same route.
````

Before: `static constexpr float replan_interval = 2;`

## Line 202

````cpp
/// Distance in world units to the goal of a trip below which the agent arrives.
````

Before: `static constexpr float arrival_distance = 0.6f;`

## Line 204

````cpp
/// The settings of every trip, as the class comment describes them.
````

Before: `static constexpr kinetra::RouteFollowerSettings trip_settings{replan_interval, arrival_distance,`

## Line 208

````cpp
/// One full turn in radians.
````

Before: `static constexpr float full_turn = 6.283185307f;`

## Line 210

````cpp
/// Share of the home range inside which steering wander is free; beyond it the agent
````

Before: `static constexpr float leash_start_fraction = 0.6f;`

## Line 211

````cpp
/// is pulled toward home, fully at the range itself.
````

Before: `static constexpr float leash_start_fraction = 0.6f;`

## Line 213

````cpp
/// Share of the top speed below which a steering wanderer counts as stalled: a free one
````

Before: `static constexpr float stall_speed_fraction = 0.3f;`

## Line 214

````cpp
/// travels at nearly top speed, so this slow it is blocked, and its velocity no longer
````

Before: `static constexpr float stall_speed_fraction = 0.3f;`

## Line 215

````cpp
/// says where it wants to go. A larger share frees agents sooner but weakens the pull
````

Before: `static constexpr float stall_speed_fraction = 0.3f;`

## Line 216

````cpp
/// toward home in a crowd, where everyone is slow.
````

Before: `static constexpr float stall_speed_fraction = 0.3f;`

## Line 218

````cpp
/// Radians per second by which a stalled steering wanderer turns its heading: half a
````

Before: `static constexpr float stall_turn_rate = 2;`

## Line 219

````cpp
/// turn in about 1.5 seconds, slower than a moving agent can turn.
````

Before: `static constexpr float stall_turn_rate = 2;`

## Line 221

````cpp
/// Seconds of being stalled after which the pull toward home has faded completely; it
````

Before: `static constexpr float stall_release = 1;`

## Line 222

````cpp
/// returns over the same time once the body travels again.
````

Before: `static constexpr float stall_release = 1;`

## Line 225

````cpp
/// `goal_`: the point goal() reports outside a trip.
````

Before: `kinetra::Vec2 home_, goal_;`

## Line 227

````cpp
/// The simulation's length scale.
````

Before: `float length_scale_;`

## Line 229

````cpp
/// Commanded travel or the current wander leg; follows nothing otherwise.
````

Before: `kinetra::RouteFollower trip_;`

## Line 233

````cpp
/// What steers_without_route() reports: a record of the last active tick.
````

Before: `bool steers_without_route_{};`

## Line 235

````cpp
/// Whether the last advance_navigation() steered along a flow field.
````

Before: `bool on_field_{};`

## Line 237

````cpp
/// `heading_`: direction in radians of the last wander leg, or of the last travel while
````

Before: `float heading_{}, wander_angle_{}, stalled_{};`

## Line 238

````cpp
/// steering. `wander_angle_`: where on the wander circle the agent aims, in radians
````

Before: `float heading_{}, wander_angle_{}, stalled_{};`

## Line 239

````cpp
/// relative to its direction of travel. `stalled_`: seconds a steering wanderer was
````

Before: `float heading_{}, wander_angle_{}, stalled_{};`

## Line 240

````cpp
/// recently stalled, between zero and stall_release.
````

Before: `float heading_{}, wander_angle_{}, stalled_{};`

## Line 242

````cpp
/// Seconds of steering wander not yet covered by a drift of the wander angle, below
````

Before: `double wander_drift_due_{};`

## Line 243

````cpp
/// reference_tick_seconds after every tick. In double, so that ticks that divide the
````

Before: `double wander_drift_due_{};`

## Line 244

````cpp
/// reference tick by a power of two add up to it exactly.
````

Before: `double wander_drift_due_{};`

## Line 249

````cpp
// namespace demo
````
