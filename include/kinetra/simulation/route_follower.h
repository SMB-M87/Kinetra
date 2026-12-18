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

template <class P>
concept RoutePlanner = requires(P &planner, Vec2 position, Vec2 goal) {
    { planner(position, goal) } -> std::convertible_to<std::vector<Vec2>>;
};

template <class T>
concept RouteTargetPolicy = requires(T &target, Vec2 position, std::vector<Vec2> &route) {
    { target(position, route) } -> std::convertible_to<Vec2>;
};

enum class ReplanGoal {
    kept,
    route_end,
};

enum class FailedReplan {
    drops_route,
    keeps_route,
};

struct RouteFollowerSettings {
    float replan_interval;
    float arrival_distance;
    ReplanGoal replan_goal;
    FailedReplan failed_replan;
};

class RouteFollower {
  public:
    explicit RouteFollower(RouteFollowerSettings settings) : settings_(settings) {
        if (!(settings.replan_interval > 0) || !std::isfinite(settings.arrival_distance) ||
            settings.arrival_distance < 0 ||
            (settings.replan_goal != ReplanGoal::kept && settings.replan_goal != ReplanGoal::route_end) ||
            (settings.failed_replan != FailedReplan::drops_route &&
             settings.failed_replan != FailedReplan::keeps_route))
            throw std::invalid_argument("Route follower requires a positive replan interval, a finite, "
                                        "nonnegative arrival distance and known replan policies");
    }

    const RouteFollowerSettings &settings() const { return settings_; }
    bool following() const { return goal_.has_value(); }
    std::optional<Vec2> goal() const { return goal_; }
    std::span<const Vec2> route() const { return route_; }
    float replan_in() const { return replan_in_; }
    bool replan_due() const { return following() && replan_in_ <= 0; }

    template <RoutePlanner Planner> bool follow(Vec2 position, Vec2 destination, Planner &&planner) {
        require_finite(position);
        require_finite(destination);
        std::vector<Vec2> route = planner(position, destination);
        require_finite(route);
        follow(std::move(route));
        return following();
    }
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
    void head_for(Vec2 goal) {
        require_finite(goal);
        goal_ = goal;
        replan_in_ = 0;
    }
    void stop() {
        goal_.reset();
        route_.clear();
    }
    void drop_route() { route_.clear(); }
    void invalidate() {
        if (following())
            replan_in_ = 0;
    }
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

    bool arrive(Vec2 position) {
        require_finite(position);
        if (!following() || !(distance(*goal_, position) < settings_.arrival_distance))
            return false;
        stop();
        return true;
    }

    template <RoutePlanner Planner, RouteTargetPolicy Target>
    Vec2 advance(Vec2 position, float dt, Planner &&planner, Target &&target) {
        require_step(position, dt);
        if (!following())
            return position;
        const float remaining = replan_in_ - dt;
        if (remaining <= 0)
            replan(position, planner);
        else
            replan_in_ = remaining;
        return steering_point(position, target);
    }
    template <RouteTargetPolicy Target> Vec2 advance(Vec2 position, float dt, Target &&target) {
        require_step(position, dt);
        if (!following())
            return position;
        replan_in_ -= dt;
        return steering_point(position, target);
    }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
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

}
