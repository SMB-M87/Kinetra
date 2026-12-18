#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <concepts>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;

/// A route planner as a RouteFollower calls it: `planner(position, goal)` returns the
/// waypoints after `position`, the last one where the route ends, or none when it finds no
/// route. `Navigation::path` and `WeightedGrid::path` behind a lambda are planners; so is an
/// application's own search.
template <class P>
concept RoutePlanner = requires(P &planner, Vec2 position, Vec2 goal) {
    { planner(position, goal) } -> std::convertible_to<std::vector<Vec2>>;
};

/// A target policy as a RouteFollower calls it: `target(position, route)` erases the leading
/// waypoints of `route` that the mover has passed and returns the point to steer toward. It
/// decides whether waypoints in sight are skipped: route_target() over a Navigation or a
/// WeightedGrid behind a lambda skips them, a rule that passes a waypoint within a reach
/// does not. The follower calls it only with a route that has a waypoint left; the policy
/// may erase every waypoint, which leaves the follower heading for its goal without a route.
template <class T>
concept RouteTargetPolicy = requires(T &target, Vec2 position, std::vector<Vec2> &route) {
    { target(position, route) } -> std::convertible_to<Vec2>;
};

/// What a successful replan does to the goal of a RouteFollower.
enum class ReplanGoal {
    /// The goal stays where it was, also when the new route ends elsewhere.
    kept,
    /// The goal moves to the last waypoint of the new route: where a planner that replaces
    /// an occupied goal says the trip now ends.
    route_end,
};

/// What a replan that finds no route does to the route of a RouteFollower.
enum class FailedReplan {
    /// The waypoints are dropped; the follower heads for its goal without a route, so
    /// advance() returns the mover's own position until a later plan succeeds.
    drops_route,
    /// The waypoints stay, so the mover keeps following the route it had.
    keeps_route,
};

/// Tuning of a RouteFollower. Lengths are in the world units of the positions it is given
/// and times in the unit of the `dt` it is advanced with, seconds or ticks alike. There are
/// no defaults.
struct RouteFollowerSettings {
    /// Time between two plans of the same trip. Positive; infinity for a follower that
    /// replans only when the caller asks (invalidate(), replan()).
    float replan_interval;
    /// Distance to the goal below which arrive() ends the trip. Nonnegative and finite;
    /// zero for a caller that decides arrival itself, as arrive() then never ends a trip.
    float arrival_distance;
    /// What a successful replan does to the goal.
    ReplanGoal replan_goal;
    /// What a failed replan does to the route.
    FailedReplan failed_replan;
};

/// Keeps one mover's trip along a route: the goal, the waypoints still ahead, the time until
/// the route is planned again, and the arrival. It holds no rule about where a mover goes
/// or how it steers: the caller supplies the planner and the target policy with each call,
/// and its own settings.
///
/// A follower either follows a trip or does not. While it follows it has a goal; its route
/// may be empty then (no plan yet, a failed plan, or every waypoint passed). While it does
/// not follow it has no goal and no route. Every plan that the follower makes or is given
/// restarts the replan time at `replan_interval`; advance() counts it down by subtracting
/// `dt`, and plans again once it is zero or less.
///
/// One tick of a mover is advance(), with arrive() before or after it as the caller's
/// arrival rule wants: before it, a mover within reach of its goal plans and steers no more
/// in that tick; after it, the mover still steers by the route in the tick it arrives.
///
/// Positions, goals and waypoints are finite points in one coordinate space of the caller.
/// A function that throws std::invalid_argument does so before it changes anything; an
/// exception from the planner passes through, also before anything changes. Results are
/// deterministic for the same calls. A value type: a copy follows on independently. Not
/// thread-safe.
class RouteFollower {
  public:
    /// A follower that follows nothing. Throws std::invalid_argument for settings outside
    /// their documented ranges or enumerations.
    explicit RouteFollower(RouteFollowerSettings settings) : settings_(settings) {
        if (!(settings.replan_interval > 0) || !std::isfinite(settings.arrival_distance) ||
            settings.arrival_distance < 0 ||
            (settings.replan_goal != ReplanGoal::kept && settings.replan_goal != ReplanGoal::route_end) ||
            (settings.failed_replan != FailedReplan::drops_route &&
             settings.failed_replan != FailedReplan::keeps_route))
            throw std::invalid_argument("Route follower requires a positive replan interval, a finite, "
                                        "nonnegative arrival distance and known replan policies");
    }

    /// The settings the follower was made with.
    const RouteFollowerSettings &settings() const { return settings_; }
    /// Whether the follower has a goal.
    bool following() const { return goal_.has_value(); }
    /// The point the trip ends at; nothing while the follower follows nothing.
    std::optional<Vec2> goal() const { return goal_; }
    /// The waypoints still ahead, the next one first. Empty while the follower follows
    /// nothing, and while it heads for its goal without a route.
    std::span<const Vec2> route() const { return route_; }
    /// Time until advance() plans the route again; zero or less means at the next advance().
    /// Meaningless while the follower follows nothing.
    float replan_in() const { return replan_in_; }
    /// Whether the follower follows a trip whose replan time has run out.
    bool replan_due() const { return following() && replan_in_ <= 0; }

    /// Starts a trip from `position` to `destination` with a plan made now. With a route,
    /// the goal is its last waypoint, which is `destination` unless the planner replaced it,
    /// the replan time restarts and the result is true. Without one the follower follows
    /// nothing, whatever it followed before, and the result is false. Throws
    /// std::invalid_argument for a nonfinite `position` or `destination`, or a planned
    /// waypoint that is not finite.
    template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {
        require_finite(position);
        require_finite(destination);
        std::vector<Vec2> route = planner(position, destination);
        require_finite(route);
        follow(std::move(route));
        return following();
    }
    /// Starts a trip along a route the caller planned: the goal is its last waypoint and the
    /// replan time restarts. An empty `route` stops the follower. Throws
    /// std::invalid_argument for a waypoint that is not finite.
    void follow(std::vector<Vec2> route) {
        require_finite(route);
        if (route.empty()) {
            stop();
            return;
        }
        goal_ = route.back();
        route_ = std::move(route);
        replan_in_ = settings_.replan_interval;
    }
    /// Starts a trip to `goal` without planning it yet: the next advance() with a planner
    /// plans it. The waypoints of an earlier trip stay until then, so what the caller draws
    /// does not blink, and stay beyond it when that plan fails and failed plans keep the
    /// route. Throws std::invalid_argument for a nonfinite `goal`.
    void head_for(Vec2 goal) {
        require_finite(goal);
        goal_ = goal;
        replan_in_ = 0;
    }
    /// Ends the trip: no goal and no route.
    void stop() {
        goal_.reset();
        route_.clear();
    }
    /// Drops the waypoints and keeps the goal and the replan time, for a mover that is set
    /// aside for a while; invalidate() then brings the route back at the next advance().
    void drop_route() { route_.clear(); }
    /// Makes the next advance() with a planner plan the route again, for example after the
    /// obstacles changed. Does nothing while the follower follows nothing.
    void invalidate() {
        if (following())
            replan_in_ = 0;
    }
    /// Moves the goal and every waypoint by `offset`, for a caller whose origin moved (a
    /// floating origin). following(), replan_in() and the settings stay; a follower that
    /// follows nothing stays as it is. Each point becomes `point + offset`, rounded once, so
    /// a sum that is a float is exact. A component of `offset` that is exactly zero (either
    /// sign) leaves that coordinate of every point alone, bit for bit, so a zero offset changes
    /// nothing, not even a −0.
    ///
    /// When every moved point is exact, the follower afterwards, advanced or replanned with
    /// positions in the moved frame and a planner and policy that work in it, behaves bit for
    /// bit as a follower that was given everything in that frame from the start, with the
    /// same replan timing. A sum beyond the range of float becomes infinite; the caller keeps
    /// its world within range. Throws std::invalid_argument for a nonfinite `offset`, before
    /// changing anything; nothing else throws.
    void translate(Vec2 offset) {
        if (!finite(offset))
            throw std::invalid_argument("Route follower requires a finite offset");
        if (offset.x == 0 && offset.y == 0)
            return;
        if (goal_)
            *goal_ = moved(*goal_, offset);
        for (auto &waypoint : route_)
            waypoint = moved(waypoint, offset);
    }

    /// Plans the route again now, from `position` to the goal, whatever the replan time, and
    /// restarts that time. Returns whether the planner found a route; RouteFollowerSettings
    /// says what either outcome does to the goal and the route. Returns false without
    /// calling the planner while the follower follows nothing. Throws std::invalid_argument
    /// for a nonfinite `position` or a planned waypoint that is not finite.
    template <RoutePlanner Planner> bool replan(Vec2 position, Planner &&planner) {
        require_finite(position);
        if (!following())
            return false;
        std::vector<Vec2> route = planner(position, *goal_);
        require_finite(route);
        replan_in_ = settings_.replan_interval;
        if (route.empty()) {
            if (settings_.failed_replan == FailedReplan::drops_route)
                route_.clear();
            return false;
        }
        if (settings_.replan_goal == ReplanGoal::route_end)
            goal_ = route.back();
        route_ = std::move(route);
        return true;
    }

    /// Ends the trip when `position` lies closer to the goal than `arrival_distance`, and
    /// returns whether it did. False while the follower follows nothing. A caller that needs
    /// the point it arrived at reads goal() first. Throws std::invalid_argument for a
    /// nonfinite `position`.
    bool arrive(Vec2 position) {
        require_finite(position);
        if (!following() || !(distance(*goal_, position) < settings_.arrival_distance))
            return false;
        stop();
        return true;
    }

    /// One step of the trip for a mover at `position`, `dt` later than the last one: counts
    /// the replan time down, plans the route again from `position` when that time has run
    /// out, and returns the point to steer toward. That point is what `target` returns for
    /// the route, which it shortens by the waypoints passed, or `position` itself while the
    /// route is empty. Returns `position` and does nothing else while the follower follows
    /// nothing. Throws std::invalid_argument for a nonfinite `position`, a `dt` that is
    /// negative or not finite, or a planned waypoint that is not finite.
    template <RoutePlanner Planner, RouteTargetPolicy Target>
    Vec2 advance(Vec2 position, float dt, Planner &&planner, Target &&target) {
        require_step(position, dt);
        if (!following())
            return position;
        // The time is committed only after the plan, so a planner that throws changes nothing.
        const float remaining = replan_in_ - dt;
        if (remaining <= 0)
            replan(position, planner);
        else
            replan_in_ = remaining;
        return steering_point(position, target);
    }
    /// As advance() with a planner, but never plans: the replan time counts down, and the
    /// caller plans with replan() when replan_due() and its own condition hold. For a mover
    /// that replans only once it is blocked, or whose trip another mechanism controls.
    template <RouteTargetPolicy Target> Vec2 advance(Vec2 position, float dt, Target &&target) {
        require_step(position, dt);
        if (!following())
            return position;
        replan_in_ -= dt;
        return steering_point(position, target);
    }

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    /// `point` moved by `offset` in one addition per axis. An axis whose offset is zero keeps
    /// its bits: -0 + 0 is +0, and a rebase along one axis must not change the other.
    static Vec2 moved(Vec2 point, Vec2 offset) {
        return {offset.x == 0 ? point.x : point.x + offset.x, offset.y == 0 ? point.y : point.y + offset.y};
    }
    static void require_finite(Vec2 point) {
        if (!finite(point))
            throw std::invalid_argument("Route follower requires finite positions and goals");
    }
    static void require_finite(std::span<const Vec2> route) {
        for (const Vec2 waypoint : route)
            if (!finite(waypoint))
                throw std::invalid_argument("Route follower requires finite waypoints");
    }
    static void require_step(Vec2 position, float dt) {
        require_finite(position);
        if (!std::isfinite(dt) || dt < 0)
            throw std::invalid_argument("Route follower requires a finite, nonnegative time step");
    }
    template <class Target> Vec2 steering_point(Vec2 position, Target &target) {
        return route_.empty() ? position : Vec2(target(position, route_));
    }

    RouteFollowerSettings settings_;
    std::optional<Vec2> goal_;
    std::vector<Vec2> route_;
    float replan_in_{};
};

} // namespace kinetra
