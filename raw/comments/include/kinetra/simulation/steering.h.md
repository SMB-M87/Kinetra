# Comments of include/kinetra/simulation/steering.h

Raw material, not published: the comments removed from `include/kinetra/simulation/steering.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// How steer() looks ahead and what its avoidance aims for once an obstacle lies ahead.
````

Before: `enum class SteerAvoidance {`

## Line 16

````cpp
/// Looks ahead along the agent's velocity, or along the desired one at or below
````

Before: `escape,`

## Line 17

````cpp
/// `Steering::travel_speed`, and on a hit aims for an escape velocity at `max_speed`, away
````

Before: `escape,`

## Line 18

````cpp
/// from the obstacle and past it, in place of seek and separation. The default, and the
````

Before: `escape,`

## Line 19

````cpp
/// behavior from before the setting existed. It switches on and off at the edge of its ray
````

Before: `escape,`

## Line 20

````cpp
/// test: when one update changes the velocity by more than the approach needs to clear the
````

Before: `escape,`

## Line 21

````cpp
/// widened bounds, the velocity overshoots that edge, seek turns it back, and the agent
````

Before: `escape,`

## Line 22

````cpp
/// chatters at a step that a finer one would resolve into a slide along the edge.
````

Before: `escape,`

## Line 24

````cpp
/// The escape, with no update carrying the velocity across the edge of a look ahead. On a hit
````

Before: `bounded_escape,`

## Line 25

````cpp
/// the escape's acceleration is cut to the share at which the velocity after the update just
````

Before: `bounded_escape,`

## Line 26

````cpp
/// stops meeting the met obstacle's widened bounds within `lookahead`, plus the part of the
````

Before: `bounded_escape,`

## Line 27

````cpp
/// rest that speeds it up along the edge of that look ahead. Without a hit, seek and
````

Before: `bounded_escape,`

## Line 28

````cpp
/// separation are cut to the share at which the velocity after the update would first meet
````

Before: `bounded_escape,`

## Line 29

````cpp
/// any obstacle's look ahead, plus the part of the rest along that edge. On or inside an
````

Before: `bounded_escape,`

## Line 30

````cpp
/// obstacle's widened bounds, where every look ahead meets them, an update only loses the part
````

Before: `bounded_escape,`

## Line 31

````cpp
/// that would close in on their nearest face, and the escape there passes on the side the
````

Before: `bounded_escape,`

## Line 32

````cpp
/// agent moves along, else on the side of the target, else the other side where that one is
````

Before: `bounded_escape,`

## Line 33

````cpp
/// closed; the agent stands only where neighbors close every way out. An obstacle that the
````

Before: `bounded_escape,`

## Line 34

````cpp
/// look ahead along the desired velocity meets while the agent's own does not blocks the goal:
````

Before: `bounded_escape,`

## Line 35

````cpp
/// the agent goes around it along the face it lies in front of, at `max_speed`. A standing one
````

Before: `bounded_escape,`

## Line 36

````cpp
/// that look ahead meets no sooner than the agent reaches its target blocks nothing. An obstacle
````

Before: `bounded_escape,`

## Line 37

````cpp
/// whose widened bounds hold the target is not passed where the target is where the trip ends
````

Before: `bounded_escape,`

## Line 38

````cpp
/// (Steering::final_target, the default); a waypoint there is moved to just past their edge
````

Before: `bounded_escape,`

## Line 39

````cpp
/// first. Where it is not passed, from outside them the agent stands at
````

Before: `bounded_escape,`

## Line 40

````cpp
/// their edge, its velocity relaxing to zero within `max_acceleration`, unless steer() is given
````

Before: `bounded_escape,`

## Line 41

````cpp
/// the goal of that obstacle, a neighbor that may move, and the agent lies in its lane: within
````

Before: `bounded_escape,`

## Line 42

````cpp
/// the widened bounds swept from it toward its goal, ahead of it and short of that goal, which
````

Before: `bounded_escape,`

## Line 43

````cpp
/// lies outside the agent's widened bounds, with no wall across the way to the agent; where each
````

Before: `bounded_escape,`

## Line 44

````cpp
/// one's goal lies within the other's widened bounds, the smaller by bounding radius, on equal
````

Before: `bounded_escape,`

## Line 45

````cpp
/// radii the one that gives way by position, and the other too unless it sees that one move out
````

Before: `bounded_escape,`

## Line 46

````cpp
/// of its way faster than `travel_speed`; a step begun is carried on out of the lane. The agent
````

Before: `bounded_escape,`

## Line 47

````cpp
/// then steps out of that lane, at most at `max_speed` and slow enough to stop where it leaves it:
````

Before: `bounded_escape,`

## Line 48

````cpp
/// across it to the nearer side, or the other where a wall or another neighbor closes that one,
````

Before: `bounded_escape,`

## Line 49

````cpp
/// else ahead along it first, toward the neighbor's goal, to where a side opens, the shortest
````

Before: `bounded_escape,`

## Line 50

````cpp
/// lead first. Once out it stands, also while it moves faster than `travel_speed`, and that
````

Before: `bounded_escape,`

## Line 51

````cpp
/// neighbor comes before any other the agent's own look ahead meets; where no way out is open,
````

Before: `bounded_escape,`

## Line 52

````cpp
/// it stands. On the middle of the lane, the agent
````

Before: `bounded_escape,`

## Line 53

````cpp
/// that gives way by position takes the side of the lexicographically smaller direction. Against
````

Before: `bounded_escape,`

## Line 54

````cpp
/// an obstacle that is not Motion::fixed, every test uses the agent's velocity plus twice the
````

Before: `bounded_escape,`

## Line 55

````cpp
/// update's change, so that two agents that steer each take half of a correction; within its
````

Before: `bounded_escape,`

## Line 56

````cpp
/// widened bounds, only where both close in on each other, and else the agent takes the whole
````

Before: `bounded_escape,`

## Line 57

````cpp
/// correction. Within the widened bounds of a neighbor that drives away from an agent that
````

Before: `bounded_escape,`

## Line 58

````cpp
/// does not move away from it, so that the gap grows, no update accelerates the agent toward
````

Before: `bounded_escape,`

## Line 59

````cpp
/// that neighbor or lets the gap shrink, and where that neighbor is the one met the agent
````

Before: `bounded_escape,`

## Line 60

````cpp
/// follows seek and separation, less what would close the gap, instead of the escape. The velocity
````

Before: `bounded_escape,`

## Line 61

````cpp
/// then ends an update at the edge from either side and slides along it, as the escape does at
````

Before: `bounded_escape,`

## Line 62

````cpp
/// a fine step, instead of overshooting it and turning back each few updates. The velocity
````

Before: `bounded_escape,`

## Line 63

````cpp
/// after an update is the agent's plus the acceleration over `Steering::step`, capped at
````

Before: `bounded_escape,`

## Line 64

````cpp
/// `max_speed` as integrate_velocity() caps it, so `step` must be positive.
````

Before: `bounded_escape,`

## Line 65

````cpp
///
````

Before: `bounded_escape,`

## Line 66

````cpp
/// A side is closed where a neighbor closes it, or where one of the walls given to steer()
````

Before: `bounded_escape,`

## Line 67

````cpp
/// ends it before the agent passes the end of the face: a corridor too narrow for two closes
````

Before: `bounded_escape,`

## Line 68

````cpp
/// both. A wall only decides that, with no clearance and no push: an agent flush along a wall
````

Before: `bounded_escape,`

## Line 69

````cpp
/// and clear of every obstacle steers as without it. The escape takes the other side where the
````

Before: `bounded_escape,`

## Line 70

````cpp
/// chosen one is closed; where every side is closed, the agent backs off instead of standing:
````

Before: `bounded_escape,`

## Line 71

````cpp
/// the way it came, against its desired velocity, else against its own velocity, else straight
````

Before: `bounded_escape,`

## Line 72

````cpp
/// away less the part along the neighbor's heading, else against that heading, the first that
````

Before: `bounded_escape,`

## Line 73

````cpp
/// no wall or other obstacle closes within twice its bounding radius, and straight away from the
````

Before: `bounded_escape,`

## Line 74

````cpp
/// obstacle where all are closed. None of the first four heads toward the neighbor or along its
````

Before: `bounded_escape,`

## Line 75

````cpp
/// heading, the direction of its velocity above `travel_speed`. Against a neighbor that moves faster
````

Before: `bounded_escape,`

## Line 76

````cpp
/// than `travel_speed`, which may be closed in the same way, only one gives way: the one that
````

Before: `bounded_escape,`

## Line 77

````cpp
/// can back off where only one can, judged from the two bodies and the walls, else the one
````

Before: `bounded_escape,`

## Line 78

````cpp
/// whose position is lexicographically smaller, x before y, then velocity x before y; the other
````

Before: `bounded_escape,`

## Line 79

````cpp
/// keeps to its goal without closing in on it. Both decide this from the same two bodies and
````

Before: `bounded_escape,`

## Line 80

````cpp
/// walls, whichever steers first. Without walls, steer() sees none: a caller that keeps its agents
````

Before: `bounded_escape,`

## Line 81

````cpp
/// off borders on its own may see one stop the way the escape takes.
````

Before: `bounded_escape,`

## Line 85

````cpp
/// Tuning of steer(), in world units and seconds, or in another time unit when every value
````

Before: `struct Steering {`

## Line 86

````cpp
/// with a time in it uses that one. Every value must be finite and nonnegative,
````

Before: `struct Steering {`

## Line 87

````cpp
/// `response_time` positive, `slow_radius` larger than `stop_radius`, `tolerances` a known
````

Before: `struct Steering {`

## Line 88

````cpp
/// ToleranceMode, `relaxation` a known Relaxation, `avoidance` a known SteerAvoidance and, with
````

Before: `struct Steering {`

## Line 89

````cpp
/// Relaxation::exact or SteerAvoidance::bounded_escape, `step` positive.
````

Before: `struct Steering {`

## Line 91

````cpp
/// Top speed (units per second) and acceleration cap (units per second squared).
````

Before: `float max_speed{5}, max_acceleration{12};`

## Line 93

````cpp
/// `response_time`: seconds to reach the desired velocity, the time constant with which
````

Before: `float response_time{0.25f}, slow_radius{3}, stop_radius{0.15f};`

## Line 94

````cpp
/// seek and avoidance close the gap to the velocity they want (`relaxation`). Arrival slows
````

Before: `float response_time{0.25f}, slow_radius{3}, stop_radius{0.15f};`

## Line 95

````cpp
/// down linearly from `slow_radius` and reaches zero speed at `stop_radius` (both in world
````

Before: `float response_time{0.25f}, slow_radius{3}, stop_radius{0.15f};`

## Line 96

````cpp
/// units).
````

Before: `float response_time{0.25f}, slow_radius{3}, stop_radius{0.15f};`

## Line 98

````cpp
/// How seek and avoidance close the gap to the velocity they want over `response_time`:
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 99

````cpp
/// the gap over `response_time`, the default, or integrated exactly over the update
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 100

````cpp
/// `step`, the gap over relaxation_time(`response_time`, `step`, Relaxation::exact), before
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 101

````cpp
/// `max_acceleration` caps it. Exact keeps a `response_time` as short as the step from
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 102

````cpp
/// closing the whole gap in one update, which the continuous model does not do.
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 104

````cpp
/// The update over which the caller applies steer()'s acceleration, in the time unit of
````

Before: `float step{};`

## Line 105

````cpp
/// `response_time` (1 for a caller whose time unit is its update). Read only with
````

Before: `float step{};`

## Line 106

````cpp
/// Relaxation::exact and SteerAvoidance::bounded_escape, where it must be positive, and to end
````

Before: `float step{};`

## Line 107

````cpp
/// a subnormal velocity at zero; reciprocal_steer() takes its `dt` instead.
````

Before: `float step{};`

## Line 109

````cpp
/// `lookahead`: prediction horizon in seconds. `clearance`: extra gap kept from
````

Before: `float lookahead{1}, clearance{0.3f};`

## Line 110

````cpp
/// obstacles, in world units.
````

Before: `float lookahead{1}, clearance{0.3f};`

## Line 112

````cpp
/// Optional personal space; zero keeps separation disabled.
````

Before: `float separation_radius{}, separation_weight{1};`

## Line 114

````cpp
/// Use the exact Minkowski box for pairs of axis-aligned boxes.
````

Before: `bool rectangular_clearance{};`

## Line 116

````cpp
/// Speed, in the units of `max_speed`, above which avoidance looks ahead along the agent's
````

Before: `float travel_speed{0.2f};`

## Line 117

````cpp
/// velocity; at or below it, along the velocity the agent wants, so an agent that stands
````

Before: `float travel_speed{0.2f};`

## Line 118

````cpp
/// or creeps still sees what lies between it and its target. A speed and not a share of
````

Before: `float travel_speed{0.2f};`

## Line 119

````cpp
/// `max_speed`: a caller whose time unit is a step converts it with its other speeds, or a
````

Before: `float travel_speed{0.2f};`

## Line 120

````cpp
/// finer step would move it up the speed range.
````

Before: `float travel_speed{0.2f};`

## Line 122

````cpp
/// Speed, in the units of `max_speed`, below which the velocity avoidance looks ahead along
````

Before: `float min_avoidance_speed{0.00001f};`

## Line 123

````cpp
/// counts as standing still: steer() then skips avoidance and returns seek and separation.
````

Before: `float min_avoidance_speed{0.00001f};`

## Line 124

````cpp
/// A rounding guard: with ToleranceMode::relative it is 16 float epsilons times the larger
````

Before: `float min_avoidance_speed{0.00001f};`

## Line 125

````cpp
/// of `max_speed` and the agent's speed, and a speed at or below it stands still.
````

Before: `float min_avoidance_speed{0.00001f};`

## Line 127

````cpp
/// Speed, in the units of `max_speed`, below which a component of the velocity relative to
````

Before: `float parallel_speed{0.000001f};`

## Line 128

````cpp
/// an obstacle, along one of its axes, counts as parallel to that axis in the look ahead.
````

Before: `float parallel_speed{0.000001f};`

## Line 129

````cpp
/// A rounding guard: with ToleranceMode::relative it is 1 float epsilon times the larger
````

Before: `float parallel_speed{0.000001f};`

## Line 130

````cpp
/// of the two speeds the relative velocity is taken between, and a component at or below
````

Before: `float parallel_speed{0.000001f};`

## Line 131

````cpp
/// it counts as parallel.
````

Before: `float parallel_speed{0.000001f};`

## Line 133

````cpp
/// How the two rounding guards above are sized: from their fields, the default, or
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 134

````cpp
/// relative to the speeds they compare, which ignores the fields.
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 136

````cpp
/// How avoidance reaches its escape velocity: at once, the default, or cut at the edge of
````

Before: `SteerAvoidance avoidance{SteerAvoidance::escape};`

## Line 137

````cpp
/// the look ahead in each update (SteerAvoidance).
````

Before: `SteerAvoidance avoidance{SteerAvoidance::escape};`

## Line 139

````cpp
/// Whether the target given to steer() is where the agent's trip ends, the default, or a
````

Before: `bool final_target{true};`

## Line 140

````cpp
/// waypoint on the way to it. Read only with SteerAvoidance::bounded_escape. A trip's end
````

Before: `bool final_target{true};`

## Line 141

````cpp
/// within an obstacle's widened bounds is not passed: the agent stands at their edge or steps
````

Before: `bool final_target{true};`

## Line 142

````cpp
/// out of a neighbor's way (SteerAvoidance::bounded_escape). A waypoint there is passed by:
````

Before: `bool final_target{true};`

## Line 143

````cpp
/// steer() moves it across a face of the bounds that hold it to just past their edge, the
````

Before: `bool final_target{true};`

## Line 144

````cpp
/// nearest point the agent can reach, and steers for that point as for any target, around
````

Before: `bool final_target{true};`

## Line 145

````cpp
/// the obstacle where it blocks the way. Of the faces of every bounds that hold it, the point
````

Before: `bool final_target{true};`

## Line 146

````cpp
/// clear of every obstacle's bounds with the shortest move is taken, on an equal move the
````

Before: `bool final_target{true};`

## Line 147

````cpp
/// lexicographically smaller point, x before y; where none is clear, the shortest move. The
````

Before: `bool final_target{true};`

## Line 148

````cpp
/// caller's route then passes the waypoint from there, as a route_target() that sees the next
````

Before: `bool final_target{true};`

## Line 149

````cpp
/// waypoint does, or one that passes a waypoint within a reach at least as deep as the waypoint
````

Before: `bool final_target{true};`

## Line 150

````cpp
/// lies within the bounds.
````

Before: `bool final_target{true};`

## Line 154

````cpp
/// Returns bounded acceleration, not a position change. Arrival reduces desired speed
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 155

````cpp
/// inside slow_radius; avoidance predicts a swept circle against nearby obstacle bounds and
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 156

````cpp
/// responds to the obstacle it meets first as `Steering::avoidance` says.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 157

````cpp
/// Supply neighbors from a SpatialGrid query; boxes use expanded local-space bounds.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 158

````cpp
/// rectangular_clearance uses summed half extents for axis-aligned box pairs only;
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 159

````cpp
/// rotated boxes and all other shape pairs retain the conservative circular envelope.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 160

````cpp
/// This is local steering, not path planning; concave traps can require waypoints.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 161

````cpp
///
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 162

````cpp
/// Leave `agent` itself out of `obstacles`: it would be avoided like any other body.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 163

````cpp
/// With SteerAvoidance::bounded_escape and Steering::final_target false, `target` is a waypoint on
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 164

````cpp
/// the way, and one within an obstacle's widened bounds is moved to just past their edge first;
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 165

````cpp
/// SteerForces::desired then aims for that point. With SteerAvoidance::bounded_escape, steer()
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 166

````cpp
/// takes `obstacles`, with their `goals`, in one order fixed by their fields, position first, x
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 167

````cpp
/// before y, whatever order the caller passes: every order of the same obstacles gives the same
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 168

````cpp
/// result, bit for bit. SteerAvoidance::escape takes them in the order given.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 169

````cpp
/// `walls` are segments of any direction that SteerAvoidance::bounded_escape reads only to tell
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 170

````cpp
/// which way past an obstacle is closed; SteerAvoidance::escape ignores them, and no wall is ever
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 171

````cpp
/// avoided, kept clear of or pushed away from. `goals` is empty, where no obstacle's goal is known,
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 172

````cpp
/// or holds one per obstacle, in their order: where that obstacle heads, its own target as its
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 173

````cpp
/// steer() takes it, or its position for one that heads nowhere. SteerAvoidance::bounded_escape
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 174

````cpp
/// reads them only to step out of the way of a neighbor whose widened bounds hold the agent's goal
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 175

````cpp
/// and whose way to its own goal runs through the agent; SteerAvoidance::escape ignores them, and
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 176

````cpp
/// without them the agent waits at the edge of those bounds as before. With a positive
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 177

````cpp
/// Steering::step, an acceleration that would leave a component of the agent's velocity subnormal
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 178

````cpp
/// after the update ends it at zero instead. Throws
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 179

````cpp
/// std::invalid_argument for an invalid body, a nonfinite target, wall end or goal, `goals` neither
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 180

````cpp
/// empty nor as long as `obstacles`, or settings outside the ranges documented on Steering.
````

Before: `Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},`

## Line 183

````cpp
/// steer() for bodies validated already: the same result, and the same exceptions for the
````

Before: `Vec2 steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,`

## Line 184

````cpp
/// target, walls, goals and settings, without validating `agent` or `obstacles` again.
````

Before: `Vec2 steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,`

## Line 189

````cpp
/// The parts of steer(), for diagnostics and debug drawing, in the order steer() applies them.
````

Before: `struct SteerForces {`

## Line 191

````cpp
/// `seek`: arrival toward the target, capped at `max_acceleration`. `separation`: the push
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 192

````cpp
/// away from neighbors within `separation_radius`, before the cap; zero without one.
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 193

````cpp
/// `avoidance`: when an obstacle lies ahead within `lookahead`, the acceleration toward the
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 194

````cpp
/// escape velocity that replaces seek and separation, with SteerAvoidance::bounded_escape
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 195

````cpp
/// cut at the edge of the look ahead, around an obstacle that blocks the goal, out of the way of
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 196

````cpp
/// a neighbor that holds the goal and heads through the agent, or, where every side is closed,
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 197

````cpp
/// the back off or the goal of the one that does not give way; zero
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 198

````cpp
/// otherwise. `acceleration`: what steer() returns; with SteerAvoidance::bounded_escape and
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 199

````cpp
/// no obstacle ahead, seek and separation cut so that the update keeps the velocity clear of
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 200

````cpp
/// every obstacle's look ahead.
````

Before: `Vec2 seek{}, separation{}, avoidance{}, acceleration{};`

## Line 202

````cpp
/// The velocity seek aims for: toward the target at `max_speed`, slowed down inside
````

Before: `Vec2 desired{};`

## Line 203

````cpp
/// `slow_radius` and zero within `stop_radius`; what the agent wants without obstacles.
````

Before: `Vec2 desired{};`

## Line 205

````cpp
/// The obstacle whose nearest hit within `lookahead` decides `avoidance`, the first in
````

Before: `std::optional<Encounter> encounter;`

## Line 206

````cpp
/// `obstacles` on a tie, in the fixed order steer() takes them in under
````

Before: `std::optional<Encounter> encounter;`

## Line 207

````cpp
/// SteerAvoidance::bounded_escape; empty when no obstacle lies ahead. `neighbor` is the index in
````

Before: `std::optional<Encounter> encounter;`

## Line 208

````cpp
/// `obstacles` as the caller passed them. Its time is the hit time,
````

Before: `std::optional<Encounter> encounter;`

## Line 209

````cpp
/// and its positions are the agent's along the velocity steer() looks ahead with, under
````

Before: `std::optional<Encounter> encounter;`

## Line 210

````cpp
/// SteerAvoidance::bounded_escape around an obstacle that blocks the goal the desired one,
````

Before: `std::optional<Encounter> encounter;`

## Line 211

````cpp
/// and the obstacle's along its own velocity, or where it stands when it is fixed, at that
````

Before: `std::optional<Encounter> encounter;`

## Line 212

````cpp
/// time: where their expanded bounds first touch.
````

Before: `std::optional<Encounter> encounter;`

## Line 215

````cpp
/// steer() with its parts: `acceleration` equals steer() bit for bit, with the same
````

Before: `SteerForces steer_forces(const Body &agent, Vec2 target, std::span<const Body> obstacles,`

## Line 216

````cpp
/// exceptions. A caller that draws or inspects the parts calls this instead of steer().
````

Before: `SteerForces steer_forces(const Body &agent, Vec2 target, std::span<const Body> obstacles,`

## Line 220

````cpp
/// steer_forces() for bodies validated already, without validating them again.
````

Before: `SteerForces steer_forces(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,`

## Line 225

````cpp
/// Which velocity reciprocal_steer() asks avoid_collisions() to keep closest to: the agent's
````

Before: `enum class PreferredVelocity {`

## Line 226

````cpp
/// velocity plus steer()'s seek acceleration over a time this names.
````

Before: `enum class PreferredVelocity {`

## Line 228

````cpp
/// Over `Steering::response_time`: the velocity seek reaches in one response time, which
````

Before: `response_time,`

## Line 229

````cpp
/// is seek's desired velocity unless `max_acceleration` holds it back. The default.
````

Before: `response_time,`

## Line 231

````cpp
/// Over one update, `dt`: the velocity after the next update of seek alone.
````

Before: `update,`

## Line 235

````cpp
/// steer()'s arrival as the preferred velocity of avoid_collisions(): the agent seeks
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 236

````cpp
/// `target` as steer() does without obstacles, and reciprocal avoidance keeps the velocity
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 237

````cpp
/// that seek prefers (`preferred`) clear of `neighbors`. Returns avoid_collisions()' result,
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 238

````cpp
/// bit for bit what calling steer() with no obstacles and then avoid_collisions() with
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 239

````cpp
/// `agent.velocity + seek × time` gives, where `time` is the one `preferred` names. Seek relaxes
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 240

````cpp
/// over `dt`: with Relaxation::exact, `steering.step` is not read, and the identity holds for a
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 241

````cpp
/// steer() whose `step` is `dt`.
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 242

````cpp
///
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 243

````cpp
/// `agent` is the agent's envelope as avoid_collisions() takes it; seek reads only its
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 244

````cpp
/// position and velocity. `steering` sets seek: `max_speed`, `max_acceleration`,
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 245

````cpp
/// `response_time`, `slow_radius` and `stop_radius`. Its avoidance (`lookahead`,
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 246

````cpp
/// `clearance`, separation, `rectangular_clearance`, `travel_speed` and `avoidance`) takes no
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 247

````cpp
/// part, as avoid_collisions() replaces it, but is validated as steer() validates it. The
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 248

````cpp
/// argument `avoidance` sets the limits, horizon, clearance and passing preference of the
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 249

````cpp
/// avoidance; the two settings are separate, and a caller that wants one speed and
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 250

````cpp
/// acceleration limit gives both the same values. `dt`, every time in both settings and every
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 251

````cpp
/// velocity use one time unit. The neighbor to draw as the reason for the avoidance is
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 252

````cpp
/// first_contact()'s.
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 253

````cpp
///
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 254

````cpp
/// Throws std::invalid_argument for a target or `steering` that steer() rejects, for what
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 255

````cpp
/// avoid_collisions() rejects, and for an unknown PreferredVelocity value.
````

Before: `AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,`

## Line 261

````cpp
/// The parts of reciprocal_steer(), for diagnostics and debug drawing.
````

Before: `struct ReciprocalSteerForces {`

## Line 263

````cpp
/// `desired`: the velocity seek aims for, as SteerForces::desired. `seek`: steer()'s
````

Before: `Vec2 desired{}, seek{}, preferred{};`

## Line 264

````cpp
/// acceleration toward it, capped at `max_acceleration`. `preferred`: the velocity
````

Before: `Vec2 desired{}, seek{}, preferred{};`

## Line 265

````cpp
/// avoid_collisions() keeps closest to, the agent's velocity plus `seek` over the time
````

Before: `Vec2 desired{}, seek{}, preferred{};`

## Line 266

````cpp
/// that PreferredVelocity names.
````

Before: `Vec2 desired{}, seek{}, preferred{};`

## Line 268

````cpp
/// The acceleration avoid_collisions() chooses toward `preferred` with no neighbor: what
````

Before: `Vec2 alone{};`

## Line 269

````cpp
/// the agent does alone within the avoidance's limits. `result.acceleration - alone` is
````

Before: `Vec2 alone{};`

## Line 270

````cpp
/// what the neighbors changed.
````

Before: `Vec2 alone{};`

## Line 272

````cpp
/// What reciprocal_steer() returns, bit for bit.
````

Before: `AvoidanceResult result;`

## Line 275

````cpp
/// reciprocal_steer() with its parts: `result` equals reciprocal_steer() bit for bit, with
````

Before: `ReciprocalSteerForces reciprocal_steer_forces(const AvoidanceAgent &agent, Vec2 target,`

## Line 276

````cpp
/// the same exceptions. A caller that draws or records the parts calls this instead; it
````

Before: `ReciprocalSteerForces reciprocal_steer_forces(const AvoidanceAgent &agent, Vec2 target,`

## Line 277

````cpp
/// costs a second avoid_collisions() without neighbors, for `alone`.
````

Before: `ReciprocalSteerForces reciprocal_steer_forces(const AvoidanceAgent &agent, Vec2 target,`

## Line 283

````cpp
// namespace kinetra
````

Before: `namespace kinetra {`

## Line 286

````cpp
/// The longest prediction that priority_steer() and tangent_steer() accept, in caller time
````

Before: `inline constexpr int longest_prediction_steps = 1024;`

## Line 287

````cpp
/// units (steps). A caller with a fixed horizon in seconds needs `horizon × steps per second`
````

Before: `inline constexpr int longest_prediction_steps = 1024;`

## Line 288

````cpp
/// steps, so this bounds how fine its step can be: 1024 steps of a 0.16-second horizon are
````

Before: `inline constexpr int longest_prediction_steps = 1024;`

## Line 289

````cpp
/// 6400 steps per second. A neighbor costs prediction work only when it is near enough to
````

Before: `inline constexpr int longest_prediction_steps = 1024;`

## Line 290

````cpp
/// meet the agent within the horizon, and then in proportion to the steps.
````

Before: `inline constexpr int longest_prediction_steps = 1024;`

## Line 293

````cpp
/// Axis-aligned rectangular steering, expressed in caller-selected time units.
````

Before: `struct PrioritySteering {`

## Line 294

````cpp
/// Returns bounded acceleration; integration remains the caller's responsibility.
````

Before: `struct PrioritySteering {`

## Line 295

````cpp
///
````

Before: `struct PrioritySteering {`

## Line 296

````cpp
/// Every float must be finite and positive, and `prediction_steps` lie in
````

Before: `struct PrioritySteering {`

## Line 297

````cpp
/// [0, `longest_prediction_steps`].
````

Before: `struct PrioritySteering {`

## Line 298

````cpp
/// Supply tuning for the caller's distance and time scales. A caller that changes its time
````

Before: `struct PrioritySteering {`

## Line 299

````cpp
/// unit, as one whose unit is a step of adjustable length, converts every value with a time
````

Before: `struct PrioritySteering {`

## Line 300

````cpp
/// in it, `response_time` and `push_acceleration` included; their defaults of 1 are the
````

Before: `struct PrioritySteering {`

## Line 301

````cpp
/// values of a caller whose step never changes.
````

Before: `struct PrioritySteering {`

## Line 303

````cpp
/// Speed per time unit and acceleration per squared time unit. Seek slows down
````

Before: `float max_speed{}, max_acceleration{}, arrival_radius{};`

## Line 304

````cpp
/// inside `arrival_radius` when arrival is enabled.
````

Before: `float max_speed{}, max_acceleration{}, arrival_radius{};`

## Line 306

````cpp
/// Wall tuning: `border_distance` and `border_strength` shape the recovery from
````

Before: `float border_distance{}, border_strength{}, border_lookahead{};`

## Line 307

````cpp
/// penetration, `border_lookahead` damps the approach speed toward a wall.
````

Before: `float border_distance{}, border_strength{}, border_lookahead{};`

## Line 309

````cpp
/// Number of future steps compared when predicting a collision with a neighbor.
````

Before: `int prediction_steps{};`

## Line 311

````cpp
/// `prediction_step`: time units per predicted step. `safety_multiplier`: scale on the
````

Before: `float prediction_step{}, safety_multiplier{};`

## Line 312

````cpp
/// summed half extents that counts as a predicted collision.
````

Before: `float prediction_step{}, safety_multiplier{};`

## Line 314

````cpp
/// Time units in which seek closes the gap between the agent's velocity and the one it
````

Before: `float response_time{1};`

## Line 315

````cpp
/// wants: seek is that gap divided by this, capped at `max_acceleration`. 1, the default,
````

Before: `float response_time{1};`

## Line 316

````cpp
/// closes it within one integration step.
````

Before: `float response_time{1};`

## Line 318

````cpp
/// Acceleration of one full push, per squared time unit: the predictive force is this
````

Before: `float push_acceleration{1};`

## Line 319

````cpp
/// times the mean direction away from the predicted collisions, and the collision force
````

Before: `float push_acceleration{1};`

## Line 320

````cpp
/// out of a neighbor at least this, growing as the centers come within `push_range`.
````

Before: `float push_acceleration{1};`

## Line 322

````cpp
/// Distance between centers, in world units, within which the collision force out of a
````

Before: `float push_range{10};`

## Line 323

````cpp
/// neighbor grows: it is `push_acceleration` times the larger of 1 and this over the
````

Before: `float push_range{10};`

## Line 324

````cpp
/// distance.
````

Before: `float push_range{10};`

## Line 326

````cpp
/// Distance between centers, in world units, at or below which the collision force pushes
````

Before: `float push_normal_distance{0.01f};`

## Line 327

````cpp
/// along the contact normal instead of away from the neighbor's center.
````

Before: `float push_normal_distance{0.01f};`

## Line 330

````cpp
/// The forces priority_steer() considered, for diagnostics and debug drawing.
````

Before: `struct SteeringForces {`

## Line 332

````cpp
/// `border`: correction applied by constrain_borders(). `collision`: overlap recovery.
````

Before: `Vec2 border{}, collision{}, predictive{}, seek{}, acceleration{};`

## Line 333

````cpp
/// `predictive`: average push away from predicted collisions. `seek`: arrival toward the
````

Before: `Vec2 border{}, collision{}, predictive{}, seek{}, acceleration{};`

## Line 334

````cpp
/// target. `acceleration`: the final capped and border-constrained result.
````

Before: `Vec2 border{}, collision{}, predictive{}, seek{}, acceleration{};`

## Line 336

````cpp
/// The velocity seek aims for: toward the target at `max_speed`, slowed down inside
````

Before: `Vec2 desired{};`

## Line 337

````cpp
/// `arrival_radius` with arrival; what the agent wants without neighbors.
````

Before: `Vec2 desired{};`

## Line 339

````cpp
/// Of the neighbors that `predictive` pushes away from, the one predicted to overlap
````

Before: `std::optional<Encounter> encounter;`

## Line 340

````cpp
/// soonest: the smallest agent step `i` of a first overlapping pair of steps `(i, j)`,
````

Before: `std::optional<Encounter> encounter;`

## Line 341

````cpp
/// the first in `neighbors` on a tie. Its time is `i × prediction_step`, the agent is at
````

Before: `std::optional<Encounter> encounter;`

## Line 342

````cpp
/// its step `i` and the neighbor at its step `j`, which may be another instant: the
````

Before: `std::optional<Encounter> encounter;`

## Line 343

````cpp
/// prediction compares the paths, not the same moments. Empty without a prediction.
````

Before: `std::optional<Encounter> encounter;`

## Line 347

````cpp
/// Writes every field of `forces` to `out` (state_text.h).
````

Before: `void store_state(StateWriter &out, const SteeringForces &forces);`

## Line 349

````cpp
/// Reads what store_state() wrote into `forces`. Throws std::runtime_error for text it did not
````

Before: `void restore_state(StateReader &in, SteeringForces &forces);`

## Line 350

````cpp
/// write.
````

Before: `void restore_state(StateReader &in, SteeringForces &forces);`

## Line 353

````cpp
/// Constrain next-step normal velocity near borders while retaining tangential steering.
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 354

````cpp
/// Uses caller-selected time units with one integration step per call. Overlaps receive
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 355

````cpp
/// bounded recovery; borders have no passive repulsion at rest outside their surface.
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 356

````cpp
/// Beside the end of a segment, the face the agent would reach last at its current
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 357

````cpp
/// velocity constrains it, so an agent sliding flush along one wall passes the end of
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 358

````cpp
/// another that meets it at a convex corner. A face counts as reached only within
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 359

````cpp
/// `max_speed / max_acceleration + border_lookahead` time units; when neither face is,
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 360

````cpp
/// the one with the larger gap constrains the agent, so a residual drift toward a face far
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 361

````cpp
/// away cannot brake a move along the other.
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 362

````cpp
///
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 363

````cpp
/// `agent` must be an unrotated box. Throws std::invalid_argument for another body, a
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 364

````cpp
/// nonfinite acceleration, a border that is not horizontal or vertical, or settings
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 365

````cpp
/// outside the ranges documented on PrioritySteering.
````

Before: `Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 368

````cpp
/// constrain_borders() for an agent validated already: the same result and exceptions,
````

Before: `Vec2 constrain_borders(const ValidBody &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 369

````cpp
/// without validating `agent` again.
````

Before: `Vec2 constrain_borders(const ValidBody &agent, Vec2 acceleration, std::span<const Segment> borders,`

## Line 372

````cpp
/// Priority: existing overlaps, then predicted collisions, then arrival; borders
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 373

````cpp
/// constrain the result. border reports the applied acceleration correction.
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 374

````cpp
/// Neighbors exclude the agent. Borders must be horizontal or vertical segments.
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 375

````cpp
///
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 376

````cpp
/// `agent` and every neighbor must be unrotated boxes. With `arrival` false the agent
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 377

````cpp
/// keeps full speed at the target, for intermediate waypoints. Throws
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 378

````cpp
/// std::invalid_argument for unsupported bodies, a nonfinite target or invalid settings.
````

Before: `SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,`

## Line 382

````cpp
/// priority_steer() for bodies validated already: the same forces and exceptions, without
````

Before: `SteeringForces priority_steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> neighbors,`

## Line 383

````cpp
/// validating `agent` or `neighbors` again.
````

Before: `SteeringForces priority_steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> neighbors,`

## Line 387

````cpp
/// The `collision` force of priority_steer() alone, bit for bit: the push out of every
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 388

````cpp
/// neighbor that `agent` penetrates, summed in the order of `neighbors`, for
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 389

````cpp
/// `PrioritySteering::push_acceleration`, `push_range` and `push_normal_distance` equal to the
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 390

````cpp
/// arguments of those names. A caller that uses no other force of priority_steer(), as one
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 391

````cpp
/// that steers with steer() and only recovers overlaps this way, skips the prediction, seek
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 392

````cpp
/// and border work. Throws std::invalid_argument when `agent` or a neighbor is not an
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 393

````cpp
/// unrotated box, or an argument is not finite and positive.
````

Before: `Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,`

## Line 396

````cpp
// namespace kinetra
````

Before: `namespace kinetra {`

## Line 399

````cpp
/// The tuning of tangent_steer() in world units. A caller that scales a scene by a power of
````

Before: `struct TangentSteering {`

## Line 400

````cpp
/// two scales `push_gain` by its inverse and the lengths with it.
````

Before: `struct TangentSteering {`

## Line 402

````cpp
/// Push per world unit of the gap by which the agent lies inside a neighbor's tangent
````

Before: `float push_gain{0.1f};`

## Line 403

````cpp
/// circle: the push, added to the unit direction toward the target, is this times that
````

Before: `float push_gain{0.1f};`

## Line 404

````cpp
/// gap, weighted by the agent's heading.
````

Before: `float push_gain{0.1f};`

## Line 406

````cpp
/// Distance in world units below which a neighbor's center, or the tangent point, counts
````

Before: `float degenerate_distance{0.00001f};`

## Line 407

````cpp
/// as coincident with the agent's center, and the neighbor is skipped. A rounding guard:
````

Before: `float degenerate_distance{0.00001f};`

## Line 408

````cpp
/// with ToleranceMode::relative it is 64 float epsilons times the largest coordinate of both
````

Before: `float degenerate_distance{0.00001f};`

## Line 409

````cpp
/// centers and their summed bounding radii, and a distance at or below it is coincident.
````

Before: `float degenerate_distance{0.00001f};`

## Line 411

````cpp
/// Least radius in world units within which the agent slows down with `arrival`; the radius
````

Before: `float min_slow_radius{0.01f};`

## Line 412

````cpp
/// is otherwise 0.9 times its bounding radius.
````

Before: `float min_slow_radius{0.01f};`

## Line 414

````cpp
/// How `degenerate_distance` is sized: from its field, the default, or relative to the
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 415

````cpp
/// positions it compares, which ignores the field. `push_gain` and `min_slow_radius` are
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 416

````cpp
/// model thresholds and count in both modes.
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 420

````cpp
/// Experimental tangent/spring avoidance translated from i4sim RVODeadlock.
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 421

````cpp
/// Returns acceleration only; this is not a collision-free velocity solver.
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 422

````cpp
///
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 423

````cpp
/// Neighbors within `horizon` steps of travel push the agent along the tangent of their
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 424

````cpp
/// enclosing circle. `max_speed` and `max_force` are per caller time unit; with `arrival`
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 425

````cpp
/// the agent slows down near the target. The result is the gap between the agent's velocity
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 426

````cpp
/// and the one it wants, divided by `response_time` time units and capped at `max_force`: 1,
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 427

````cpp
/// the default, closes it within one integration step; `settings` holds the tuning in world
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 428

````cpp
/// units. Throws std::invalid_argument for a nonfinite target, nonpositive limits or response
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 429

````cpp
/// time, a horizon above `longest_prediction_steps`, or a nonfinite or negative field of
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 430

````cpp
/// `settings` or an unknown ToleranceMode.
````

Before: `Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,`

## Line 434

````cpp
// namespace kinetra
````
