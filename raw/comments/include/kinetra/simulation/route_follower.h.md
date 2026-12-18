# Comments of include/kinetra/simulation/route_follower.h

Raw material, not published: the comments removed from `include/kinetra/simulation/route_follower.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// A route planner as a RouteFollower calls it: `planner(position, goal)` returns the
````

Before: `template <class P>`

## Line 19

````cpp
/// waypoints after `position`, the last one where the route ends, or none when it finds no
````

Before: `template <class P>`

## Line 20

````cpp
/// route. `Navigation::path` and `WeightedGrid::path` behind a lambda are planners; so is an
````

Before: `template <class P>`

## Line 21

````cpp
/// application's own search.
````

Before: `template <class P>`

## Line 27

````cpp
/// A target policy as a RouteFollower calls it: `target(position, route)` erases the leading
````

Before: `template <class T>`

## Line 28

````cpp
/// waypoints of `route` that the mover has passed and returns the point to steer toward. It
````

Before: `template <class T>`

## Line 29

````cpp
/// decides whether waypoints in sight are skipped: route_target() over a Navigation or a
````

Before: `template <class T>`

## Line 30

````cpp
/// WeightedGrid behind a lambda skips them, a rule that passes a waypoint within a reach
````

Before: `template <class T>`

## Line 31

````cpp
/// does not. The follower calls it only with a route that has a waypoint left; the policy
````

Before: `template <class T>`

## Line 32

````cpp
/// may erase every waypoint, which leaves the follower heading for its goal without a route.
````

Before: `template <class T>`

## Line 38

````cpp
/// What a successful replan does to the goal of a RouteFollower.
````

Before: `enum class ReplanGoal {`

## Line 40

````cpp
/// The goal stays where it was, also when the new route ends elsewhere.
````

Before: `kept,`

## Line 42

````cpp
/// The goal moves to the last waypoint of the new route: where a planner that replaces
````

Before: `route_end,`

## Line 43

````cpp
/// an occupied goal says the trip now ends.
````

Before: `route_end,`

## Line 47

````cpp
/// What a replan that finds no route does to the route of a RouteFollower.
````

Before: `enum class FailedReplan {`

## Line 49

````cpp
/// The waypoints are dropped; the follower heads for its goal without a route, so
````

Before: `drops_route,`

## Line 50

````cpp
/// advance() returns the mover's own position until a later plan succeeds.
````

Before: `drops_route,`

## Line 52

````cpp
/// The waypoints stay, so the mover keeps following the route it had.
````

Before: `keeps_route,`

## Line 56

````cpp
/// Tuning of a RouteFollower. Lengths are in the world units of the positions it is given
````

Before: `struct RouteFollowerSettings {`

## Line 57

````cpp
/// and times in the unit of the `dt` it is advanced with, seconds or ticks alike. There are
````

Before: `struct RouteFollowerSettings {`

## Line 58

````cpp
/// no defaults.
````

Before: `struct RouteFollowerSettings {`

## Line 60

````cpp
/// Time between two plans of the same trip. Positive; infinity for a follower that
````

Before: `float replan_interval;`

## Line 61

````cpp
/// replans only when the caller asks (invalidate(), replan()).
````

Before: `float replan_interval;`

## Line 63

````cpp
/// Distance to the goal below which arrive() ends the trip. Nonnegative and finite;
````

Before: `float arrival_distance;`

## Line 64

````cpp
/// zero for a caller that decides arrival itself, as arrive() then never ends a trip.
````

Before: `float arrival_distance;`

## Line 66

````cpp
/// What a successful replan does to the goal.
````

Before: `ReplanGoal replan_goal;`

## Line 68

````cpp
/// What a failed replan does to the route.
````

Before: `FailedReplan failed_replan;`

## Line 72

````cpp
/// Keeps one mover's trip along a route: the goal, the waypoints still ahead, the time until
````

Before: `class RouteFollower {`

## Line 73

````cpp
/// the route is planned again, and the arrival. It holds no rule about where a mover goes
````

Before: `class RouteFollower {`

## Line 74

````cpp
/// or how it steers: the caller supplies the planner and the target policy with each call,
````

Before: `class RouteFollower {`

## Line 75

````cpp
/// and its own settings.
````

Before: `class RouteFollower {`

## Line 76

````cpp
///
````

Before: `class RouteFollower {`

## Line 77

````cpp
/// A follower either follows a trip or does not. While it follows it has a goal; its route
````

Before: `class RouteFollower {`

## Line 78

````cpp
/// may be empty then (no plan yet, a failed plan, or every waypoint passed). While it does
````

Before: `class RouteFollower {`

## Line 79

````cpp
/// not follow it has no goal and no route. Every plan that the follower makes or is given
````

Before: `class RouteFollower {`

## Line 80

````cpp
/// restarts the replan time at `replan_interval`; advance() counts it down by subtracting
````

Before: `class RouteFollower {`

## Line 81

````cpp
/// `dt`, and plans again once it is zero or less.
````

Before: `class RouteFollower {`

## Line 82

````cpp
///
````

Before: `class RouteFollower {`

## Line 83

````cpp
/// One tick of a mover is advance(), with arrive() before or after it as the caller's
````

Before: `class RouteFollower {`

## Line 84

````cpp
/// arrival rule wants: before it, a mover within reach of its goal plans and steers no more
````

Before: `class RouteFollower {`

## Line 85

````cpp
/// in that tick; after it, the mover still steers by the route in the tick it arrives.
````

Before: `class RouteFollower {`

## Line 86

````cpp
///
````

Before: `class RouteFollower {`

## Line 87

````cpp
/// Positions, goals and waypoints are finite points in one coordinate space of the caller.
````

Before: `class RouteFollower {`

## Line 88

````cpp
/// A function that throws std::invalid_argument does so before it changes anything; an
````

Before: `class RouteFollower {`

## Line 89

````cpp
/// exception from the planner passes through, also before anything changes. Results are
````

Before: `class RouteFollower {`

## Line 90

````cpp
/// deterministic for the same calls. A value type: a copy follows on independently. Not
````

Before: `class RouteFollower {`

## Line 91

````cpp
/// thread-safe.
````

Before: `class RouteFollower {`

## Line 94

````cpp
/// A follower that follows nothing. Throws std::invalid_argument for settings outside
````

Before: `explicit RouteFollower(RouteFollowerSettings settings) : settings_(settings) {`

## Line 95

````cpp
/// their documented ranges or enumerations.
````

Before: `explicit RouteFollower(RouteFollowerSettings settings) : settings_(settings) {`

## Line 106

````cpp
/// The settings the follower was made with.
````

Before: `const RouteFollowerSettings &settings() const { return settings_; }`

## Line 108

````cpp
/// Whether the follower has a goal.
````

Before: `bool following() const { return goal_.has_value(); }`

## Line 110

````cpp
/// The point the trip ends at; nothing while the follower follows nothing.
````

Before: `std::optional<Vec2> goal() const { return goal_; }`

## Line 112

````cpp
/// The waypoints still ahead, the next one first. Empty while the follower follows
````

Before: `std::span<const Vec2> route() const { return route_; }`

## Line 113

````cpp
/// nothing, and while it heads for its goal without a route.
````

Before: `std::span<const Vec2> route() const { return route_; }`

## Line 115

````cpp
/// Time until advance() plans the route again; zero or less means at the next advance().
````

Before: `float replan_in() const { return replan_in_; }`

## Line 116

````cpp
/// Meaningless while the follower follows nothing.
````

Before: `float replan_in() const { return replan_in_; }`

## Line 118

````cpp
/// Whether the follower follows a trip whose replan time has run out.
````

Before: `bool replan_due() const { return following() && replan_in_ <= 0; }`

## Line 121

````cpp
/// Starts a trip from `position` to `destination` with a plan made now. With a route,
````

Before: `template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {`

## Line 122

````cpp
/// the goal is its last waypoint, which is `destination` unless the planner replaced it,
````

Before: `template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {`

## Line 123

````cpp
/// the replan time restarts and the result is true. Without one the follower follows
````

Before: `template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {`

## Line 124

````cpp
/// nothing, whatever it followed before, and the result is false. Throws
````

Before: `template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {`

## Line 125

````cpp
/// std::invalid_argument for a nonfinite `position` or `destination`, or a planned
````

Before: `template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {`

## Line 126

````cpp
/// waypoint that is not finite.
````

Before: `template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {`

## Line 135

````cpp
/// Starts a trip along a route the caller planned: the goal is its last waypoint and the
````

Before: `void follow(std::vector<Vec2> route) {`

## Line 136

````cpp
/// replan time restarts. An empty `route` stops the follower. Throws
````

Before: `void follow(std::vector<Vec2> route) {`

## Line 137

````cpp
/// std::invalid_argument for a waypoint that is not finite.
````

Before: `void follow(std::vector<Vec2> route) {`

## Line 148

````cpp
/// Starts a trip to `goal` without planning it yet: the next advance() with a planner
````

Before: `void head_for(Vec2 goal) {`

## Line 149

````cpp
/// plans it. The waypoints of an earlier trip stay until then, so what the caller draws
````

Before: `void head_for(Vec2 goal) {`

## Line 150

````cpp
/// does not blink, and stay beyond it when that plan fails and failed plans keep the
````

Before: `void head_for(Vec2 goal) {`

## Line 151

````cpp
/// route. Throws std::invalid_argument for a nonfinite `goal`.
````

Before: `void head_for(Vec2 goal) {`

## Line 157

````cpp
/// Ends the trip: no goal and no route.
````

Before: `void stop() {`

## Line 162

````cpp
/// Drops the waypoints and keeps the goal and the replan time, for a mover that is set
````

Before: `void drop_route() { route_.clear(); }`

## Line 163

````cpp
/// aside for a while; invalidate() then brings the route back at the next advance().
````

Before: `void drop_route() { route_.clear(); }`

## Line 165

````cpp
/// Makes the next advance() with a planner plan the route again, for example after the
````

Before: `void invalidate() {`

## Line 166

````cpp
/// obstacles changed. Does nothing while the follower follows nothing.
````

Before: `void invalidate() {`

## Line 171

````cpp
/// Moves the goal and every waypoint by `offset`, for a caller whose origin moved (a
````

Before: `void translate(Vec2 offset) {`

## Line 172

````cpp
/// floating origin). following(), replan_in() and the settings stay; a follower that
````

Before: `void translate(Vec2 offset) {`

## Line 173

````cpp
/// follows nothing stays as it is. Each point becomes `point + offset`, rounded once, so
````

Before: `void translate(Vec2 offset) {`

## Line 174

````cpp
/// a sum that is a float is exact. A component of `offset` that is exactly zero (either
````

Before: `void translate(Vec2 offset) {`

## Line 175

````cpp
/// sign) leaves that coordinate of every point alone, bit for bit, so a zero offset changes
````

Before: `void translate(Vec2 offset) {`

## Line 176

````cpp
/// nothing, not even a −0.
````

Before: `void translate(Vec2 offset) {`

## Line 177

````cpp
///
````

Before: `void translate(Vec2 offset) {`

## Line 178

````cpp
/// When every moved point is exact, the follower afterwards, advanced or replanned with
````

Before: `void translate(Vec2 offset) {`

## Line 179

````cpp
/// positions in the moved frame and a planner and policy that work in it, behaves bit for
````

Before: `void translate(Vec2 offset) {`

## Line 180

````cpp
/// bit as a follower that was given everything in that frame from the start, with the
````

Before: `void translate(Vec2 offset) {`

## Line 181

````cpp
/// same replan timing. A sum beyond the range of float becomes infinite; the caller keeps
````

Before: `void translate(Vec2 offset) {`

## Line 182

````cpp
/// its world within range. Throws std::invalid_argument for a nonfinite `offset`, before
````

Before: `void translate(Vec2 offset) {`

## Line 183

````cpp
/// changing anything; nothing else throws.
````

Before: `void translate(Vec2 offset) {`

## Line 195

````cpp
/// Plans the route again now, from `position` to the goal, whatever the replan time, and
````

Before: `template <RoutePlanner Planner> bool replan(Vec2 position, Planner &&planner) {`

## Line 196

````cpp
/// restarts that time. Returns whether the planner found a route; RouteFollowerSettings
````

Before: `template <RoutePlanner Planner> bool replan(Vec2 position, Planner &&planner) {`

## Line 197

````cpp
/// says what either outcome does to the goal and the route. Returns false without
````

Before: `template <RoutePlanner Planner> bool replan(Vec2 position, Planner &&planner) {`

## Line 198

````cpp
/// calling the planner while the follower follows nothing. Throws std::invalid_argument
````

Before: `template <RoutePlanner Planner> bool replan(Vec2 position, Planner &&planner) {`

## Line 199

````cpp
/// for a nonfinite `position` or a planned waypoint that is not finite.
````

Before: `template <RoutePlanner Planner> bool replan(Vec2 position, Planner &&planner) {`

## Line 218

````cpp
/// Ends the trip when `position` lies closer to the goal than `arrival_distance`, and
````

Before: `bool arrive(Vec2 position) {`

## Line 219

````cpp
/// returns whether it did. False while the follower follows nothing. A caller that needs
````

Before: `bool arrive(Vec2 position) {`

## Line 220

````cpp
/// the point it arrived at reads goal() first. Throws std::invalid_argument for a
````

Before: `bool arrive(Vec2 position) {`

## Line 221

````cpp
/// nonfinite `position`.
````

Before: `bool arrive(Vec2 position) {`

## Line 230

````cpp
/// One step of the trip for a mover at `position`, `dt` later than the last one: counts
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 231

````cpp
/// the replan time down, plans the route again from `position` when that time has run
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 232

````cpp
/// out, and returns the point to steer toward. That point is what `target` returns for
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 233

````cpp
/// the route, which it shortens by the waypoints passed, or `position` itself while the
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 234

````cpp
/// route is empty. Returns `position` and does nothing else while the follower follows
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 235

````cpp
/// nothing. Throws std::invalid_argument for a nonfinite `position`, a `dt` that is
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 236

````cpp
/// negative or not finite, or a planned waypoint that is not finite.
````

Before: `template <RoutePlanner Planner, RouteTargetPolicy Target>`

## Line 242

````cpp
// The time is committed only after the plan, so a planner that throws changes nothing.
````

Before: `const float remaining = replan_in_ - dt;`

## Line 250

````cpp
/// As advance() with a planner, but never plans: the replan time counts down, and the
````

Before: `template <RouteTargetPolicy Target> Vec2 advance(Vec2 position, float dt, Target &&target) {`

## Line 251

````cpp
/// caller plans with replan() when replan_due() and its own condition hold. For a mover
````

Before: `template <RouteTargetPolicy Target> Vec2 advance(Vec2 position, float dt, Target &&target) {`

## Line 252

````cpp
/// that replans only once it is blocked, or whose trip another mechanism controls.
````

Before: `template <RouteTargetPolicy Target> Vec2 advance(Vec2 position, float dt, Target &&target) {`

## Line 261

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 262

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 264

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 265

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 269

````cpp
/// `point` moved by `offset` in one addition per axis. An axis whose offset is zero keeps
````

Before: `static Vec2 moved(Vec2 point, Vec2 offset) {`

## Line 270

````cpp
/// its bits: -0 + 0 is +0, and a rebase along one axis must not change the other.
````

Before: `static Vec2 moved(Vec2 point, Vec2 offset) {`

## Line 298

````cpp
// namespace kinetra
````
