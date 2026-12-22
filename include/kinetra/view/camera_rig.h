#pragma once

#include <kinetra/simulation/solid_scene.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/eye_camera.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace kinetra {

struct CameraFeel {
    float radius{};
    float place_seconds{};
    float turn_seconds{};
    float look_seconds{};
};

namespace detail {

inline void require_camera(bool valid, const char *what) {
    if (!valid)
        throw std::invalid_argument(what);
}

inline bool above_zero(float value) {
    return std::isfinite(value) && value > 0;
}

inline bool usable_field(float field_of_view) {
    return field_of_view >= EyeView::narrowest_field && field_of_view <= EyeView::widest_field;
}

inline bool usable_tilts(float least, float most) {
    return least >= EyeView::straight_down && least <= most && most <= EyeView::straight_up;
}

inline void require_feel(const CameraFeel &feel) {
    require_camera(above_zero(feel.radius), "A camera needs a finite radius above 0");
    require_camera(above_zero(feel.place_seconds) && above_zero(feel.turn_seconds) &&
                       above_zero(feel.look_seconds),
                   "A camera eases in finite times above 0");
}

struct Ease {
    float share, kept, lag;
    Ease(float time, float step)
        : share(step / relaxation_time(time, step, Relaxation::exact)), kept(1 - share),
          lag(share * time / step) {}

    template <class Value> Value toward(Value value, Value goal_before, Value goal) const {
        return goal + (value - goal_before) * kept - (goal - goal_before) * lag;
    }
    float toward_angle(float angle, float goal_before, float goal) const {
        return wrapped_angle(goal + wrapped_angle(angle - goal_before) * kept -
                             wrapped_angle(goal - goal_before) * lag);
    }
};

inline void require_camera_time(double seconds) {
    require_camera(std::isfinite(seconds) && seconds >= 0, "A camera moves on by a finite time, not back");
}

template <class Step> void in_camera_steps(double seconds, Step step) {
    constexpr double steps_per_second = 120, most_steps = 240;
    const double count = std::clamp(std::ceil(seconds * steps_per_second), 1., most_steps);
    const auto each = static_cast<float>(seconds / count);
    if (!(each > 0))
        return;
    for (int i = 1; i <= static_cast<int>(count); ++i)
        step(static_cast<float>(i / count), each);
}

inline constexpr float least_camera_room = 0.5f;

inline bool cramped(const SolidScene &scene, Vec3 place, float radius) {
    constexpr float rounding = 0.9f;
    return scene.nearest(place, radius * least_camera_room * rounding).has_value();
}

inline Vec3 roomy_place(const SolidScene &scene, Vec3 place, float radius) {
    constexpr int full_pushes = 4, most_pushes = 16, most_rises = 48;
    constexpr float enough = 0.75f, over = 1.001f;
    const auto surface_near = [&](Vec3 at) { return scene.nearest(at, radius); };
    Vec3 roomiest = place;
    float room = -std::numeric_limits<float>::infinity();
    for (int push = 0; push < most_pushes; ++push) {
        const auto near = surface_near(place);
        if (!near)
            return place;
        if (near->surface.distance > room) {
            room = near->surface.distance;
            roomiest = place;
        }
        const float strength = push < full_pushes ? 1 : 0.5f;
        place = place + near->surface.normal * (strength * (radius * over - near->surface.distance));
    }
    if (room >= radius * least_camera_room)
        return roomiest;
    const auto roomy = [&](Vec3 at) {
        const auto near = surface_near(at);
        return !near || near->surface.distance >= radius * enough;
    };
    float rise = radius;
    for (int i = 0; i < most_rises; ++i, rise *= 1.5f)
        if (const Vec3 higher = place + Vec3{0, 0, rise}; roomy(higher))
            return higher;
    return place;
}

class LeashedEye {
  public:
    Vec3 place() const { return place_; }

    void put(const SolidScene &scene, Vec3 point, Vec3 wanted, float radius) {
        point_ = point;
        const Vec3 pivot = roomy_place(scene, point, radius);
        corners_.assign(1, pivot);
        place_ = goal_ = reachable(scene, pivot, wanted, radius);
    }

    bool start(const SolidScene &scene, Vec3 place, Vec3 point, Vec3 wanted, float radius) {
        const Vec3 pivot = roomy_place(scene, point, radius);
        if (cramped(scene, place, radius) || !open(scene, place, pivot, radius)) {
            put(scene, point, wanted, radius);
            return false;
        }
        point_ = point;
        corners_.assign(1, pivot);
        place_ = goal_ = place;
        return true;
    }

    bool advance(const SolidScene &scene, Vec3 point, Vec3 wanted, float radius, const Ease &ease) {
        const auto cut = [&] {
            put(scene, point, wanted, radius);
            return true;
        };
        if (cramped(scene, place_, radius) || !whole(scene, radius))
            return cut();
        carry(scene, point, radius);
        const Vec3 pivot = roomy_place(scene, point, radius);
        const bool linked = link(scene, pivot, radius);
        while (corners_.size() > 1 && open(scene, place_, corners_[1], radius))
            corners_.erase(corners_.begin());
        const Vec3 goal = linked ? reachable(scene, pivot, wanted, radius) : corners_.back();
        if (open(scene, place_, goal, radius))
            glide(scene, goal, radius, ease);
        else
            follow_corners(goal, ease.share);
        goal_ = goal;
        const bool lost = !linked && length(corners_.back() - place_) <= radius * least_camera_room;
        return lost && cut();
    }

  private:
    static bool open(const SolidScene &scene, Vec3 from, Vec3 to, float radius) {
        return !scene.sweep(from, to, radius * least_camera_room);
    }

    bool whole(const SolidScene &scene, float radius) const {
        Vec3 from = place_;
        for (const Vec3 corner : corners_) {
            if (!open(scene, from, corner, radius))
                return false;
            from = corner;
        }
        return true;
    }

    static Vec3 reachable(const SolidScene &scene, Vec3 pivot, Vec3 wanted, float radius) {
        const auto hit = scene.sweep(pivot, wanted, radius);
        return hit ? hit->center : wanted;
    }

    void carry(const SolidScene &scene, Vec3 point, float radius) {
        const Vec3 moved{point.x - point_.x, point.y - point_.y, 0};
        point_ = point;
        if (corners_.size() > 1 || !open(scene, place_, place_ + moved, radius) ||
            !open(scene, place_ + moved, corners_.front(), radius))
            return;
        place_ = place_ + moved;
        goal_ = goal_ + moved;
    }

    bool link(const SolidScene &scene, Vec3 pivot, float radius) {
        const std::size_t count = corners_.size();
        if (open(scene, place_, pivot, radius))
            corners_.assign(1, pivot);
        else if (count > 1 && open(scene, corners_[count - 2], pivot, radius))
            corners_.back() = pivot;
        else if (open(scene, corners_.back(), pivot, radius))
            corners_.push_back(pivot);
        else
            return false;
        return true;
    }

    void glide(const SolidScene &scene, Vec3 goal, float radius, const Ease &ease) {
        Vec3 next = ease.toward(place_, goal_, goal);
        if (!open(scene, place_, next, radius))
            next = lerp(place_, goal, ease.share);
        if (!open(scene, next, corners_.front(), radius))
            corners_.insert(corners_.begin(), place_);
        place_ = next;
    }

    void follow_corners(Vec3 goal, float share) {
        const Vec3 toward = corners_.front() - place_;
        const float away = length(toward);
        float left = away + length(goal - corners_.back());
        for (std::size_t i = 1; i < corners_.size(); ++i)
            left += length(corners_[i] - corners_[i - 1]);
        place_ = left * share < away ? place_ + toward * (left * share / away) : corners_.front();
    }

    Vec3 place_, goal_, point_;
    std::vector<Vec3> corners_;
};

struct Aim {
    float turn, tilt;
};

inline Aim aimed(Vec3 from, Vec3 target, const Aim &own, float radius) {
    constexpr float beside = 0.01f;
    const Vec3 toward = target - from;
    const float away = length(toward), across = length(Vec2{toward.x, toward.y});
    if (away <= 2 * radius)
        return own;
    const EyeView view = looking_at({from, own.turn, own.tilt}, target);
    return {across > beside * away ? view.turn : own.turn, view.tilt};
}

class EasedSight {
  public:
    float turn() const { return turn_; }
    float tilt() const { return tilt_; }

    void set(const EyeView &view) {
        turn_ = turn_goal_ = view.turn;
        tilt_ = tilt_goal_ = view.tilt;
    }
    void look(const Aim &aim, const Ease &ease) {
        turn_ = ease.toward_angle(turn_, turn_goal_, aim.turn);
        tilt_ = std::clamp(ease.toward(tilt_, tilt_goal_, aim.tilt), EyeView::straight_down,
                           EyeView::straight_up);
        turn_goal_ = aim.turn;
        tilt_goal_ = aim.tilt;
    }

  private:
    float turn_{}, tilt_{EyeView::level};
    float turn_goal_{}, tilt_goal_{EyeView::level};
};

}

struct Followed {
    Vec3 point{};
    Vec3 heading{};
    float speed{};
};

struct FollowSettings {
    float back{};
    float above{};
    float look_ahead{};
    float hold_heading_below{};
    float field_of_view{};
    float field_at_full_speed{};
    float full_speed{};
    CameraFeel feel{};
};

class FollowCamera {
  public:
    explicit FollowCamera(const FollowSettings &settings) { set(settings); }

    const FollowSettings &settings() const { return settings_; }
    void set(const FollowSettings &settings) {
        detail::require_camera(std::isfinite(settings.back) && settings.back >= 0 &&
                                   std::isfinite(settings.above) && std::isfinite(settings.look_ahead) &&
                                   settings.back + std::abs(settings.above) > 0,
                               "A follow camera needs a finite place behind or above what it follows");
        detail::require_camera(std::isfinite(settings.hold_heading_below) && settings.hold_heading_below >= 0,
                               "A follow camera holds its heading below a finite length of 0 or more");
        detail::require_camera(detail::usable_field(settings.field_of_view) &&
                                   detail::usable_field(settings.field_at_full_speed) &&
                                   detail::above_zero(settings.full_speed),
                               "A follow camera needs two usable fields of view and a full speed above 0");
        detail::require_feel(settings.feel);
        settings_ = settings;
    }

    const EyeView &view() const { return view_; }

    void cut(const SolidScene &scene, const Followed &followed) {
        require(followed);
        turn_ = turn_goal_ = heading(followed, turn_goal_);
        eye_.put(scene, followed.point, wanted(followed.point), settings_.feel.radius);
        settle(followed);
    }

    bool start(const SolidScene &scene, const EyeView &from, const Followed &followed) {
        require(followed);
        const EyeView view = EyeCamera::within_limits(from);
        turn_ = view.turn;
        turn_goal_ = heading(followed, view.turn);
        if (!eye_.start(scene, view.place, followed.point, wanted(followed.point), settings_.feel.radius)) {
            cut(scene, followed);
            return false;
        }
        sight_.set(view);
        view_ = view;
        view_.place = eye_.place();
        before_ = followed;
        return true;
    }

    bool advance(const SolidScene &scene, const Followed &followed, double seconds) {
        require(followed);
        detail::require_camera_time(seconds);
        if (!before_) {
            cut(scene, followed);
            return true;
        }
        const Followed before = *before_;
        const float heading_before = turn_goal_, heading_now = heading(followed, turn_goal_);
        bool was_cut = false;
        detail::in_camera_steps(seconds, [&](float share, float step) {
            const Followed now{lerp(before.point, followed.point, share), followed.heading,
                               before.speed + (followed.speed - before.speed) * share};
            was_cut |= move(scene, now, wrapped_angle(lerp_angle(heading_before, heading_now, share)), step);
        });
        return was_cut;
    }

  private:
    static void require(const Followed &followed) {
        detail::require_camera(finite(followed.point) && finite(followed.heading) &&
                                   std::isfinite(followed.speed),
                               "A follow camera needs a finite point, heading and speed to follow");
    }
    float heading(const Followed &followed, float held) const {
        const Vec2 flat{followed.heading.x, followed.heading.y};
        return length(flat) > settings_.hold_heading_below ? kinetra::atan2(-flat.x, flat.y) : held;
    }
    Vec3 forward() const { return sight_direction(turn_, EyeView::level); }
    Vec3 wanted(Vec3 point) const { return point - forward() * settings_.back + Vec3{0, 0, settings_.above}; }
    Vec3 target(Vec3 point) const { return point + forward() * settings_.look_ahead; }
    float field(float speed) const {
        const float share = std::clamp(std::abs(speed) / settings_.full_speed, 0.f, 1.f);
        return settings_.field_of_view + (settings_.field_at_full_speed - settings_.field_of_view) * share;
    }
    detail::Aim aim(Vec3 point) const {
        const EyeView own = looking_at({wanted(point), turn_}, target(point));
        return detail::aimed(eye_.place(), target(point), {own.turn, own.tilt}, settings_.feel.radius);
    }
    void settle(const Followed &followed) {
        const detail::Aim now = aim(followed.point);
        view_ = {eye_.place(), now.turn, now.tilt, field(followed.speed)};
        sight_.set(view_);
        before_ = followed;
    }
    bool move(const SolidScene &scene, const Followed &now, float goal, float step) {
        const detail::Ease place{settings_.feel.place_seconds, step}, turn{settings_.feel.turn_seconds, step},
            look{settings_.feel.look_seconds, step};
        turn_ = turn.toward_angle(turn_, turn_goal_, goal);
        turn_goal_ = goal;
        const bool was_cut = eye_.advance(scene, now.point, wanted(now.point), settings_.feel.radius, place);
        if (was_cut) {
            settle(now);
            return true;
        }
        sight_.look(aim(now.point), look);
        const float lens = field(now.speed);
        view_ = {eye_.place(), sight_.turn(), sight_.tilt(), look.toward(view_.field_of_view, lens, lens)};
        before_ = now;
        return false;
    }

    FollowSettings settings_;
    detail::LeashedEye eye_;
    detail::EasedSight sight_;
    std::optional<Followed> before_;
    EyeView view_;
    float turn_{}, turn_goal_{};
};

struct OrbitSettings {
    ZoomLimits distance{};
    float least_tilt{};
    float most_tilt{};
    float field_of_view{};
    CameraFeel feel{};
};

struct OrbitPlace {
    float turn{};
    float tilt{};
    float distance{};
};

class OrbitCamera {
  public:
    explicit OrbitCamera(const OrbitSettings &settings, const OrbitPlace &place) {
        set(settings);
        go(place);
        now_ = goal_;
    }

    const OrbitSettings &settings() const { return settings_; }
    void set(const OrbitSettings &settings) {
        validate(settings.distance);
        detail::require_camera(detail::usable_tilts(settings.least_tilt, settings.most_tilt),
                               "An orbit camera needs tilts from straight down to straight up");
        detail::require_camera(detail::usable_field(settings.field_of_view),
                               "An orbit camera needs a usable field of view");
        detail::require_feel(settings.feel);
        settings_ = settings;
        goal_ = within_limits(goal_);
    }

    const EyeView &view() const { return view_; }
    OrbitPlace goal() const { return {wrapped_angle(goal_.turn), goal_.tilt, goal_.distance}; }

    void go(const OrbitPlace &place) {
        require(place);
        goal_ =
            within_limits({now_.turn + wrapped_angle(place.turn - now_.turn), place.tilt, place.distance});
    }
    void turn(float turn, float tilt) {
        const OrbitPlace turned{goal_.turn + turn, goal_.tilt + tilt, goal_.distance};
        require(turned);
        goal_ = within_limits(turned);
    }
    void zoom(float steps) {
        detail::require_camera(std::isfinite(steps), "An orbit camera zooms by a finite number of steps");
        goal_.distance = std::clamp(goal_.distance * std::pow(zoom_factor, -steps),
                                    settings_.distance.minimum, settings_.distance.maximum);
    }

    void cut(const SolidScene &scene, Vec3 point) {
        require(point);
        now_ = goal_;
        eye_.put(scene, point, wanted(point), settings_.feel.radius);
        settle(point);
    }

    bool start(const SolidScene &scene, const EyeView &from, Vec3 point) {
        require(point);
        const EyeView view = EyeCamera::within_limits(from);
        const EyeView toward = looking_at(view, point);
        go({toward.turn, toward.tilt, length(point - view.place)});
        now_ = goal_;
        if (!eye_.start(scene, view.place, point, wanted(point), settings_.feel.radius)) {
            settle(point);
            return false;
        }
        sight_.set(view);
        view_ = view;
        view_.place = eye_.place();
        before_ = point;
        return true;
    }

    bool advance(const SolidScene &scene, Vec3 point, double seconds) {
        require(point);
        detail::require_camera_time(seconds);
        if (!before_) {
            cut(scene, point);
            return true;
        }
        const Vec3 before = *before_;
        bool was_cut = false;
        detail::in_camera_steps(seconds, [&](float share, float step) {
            was_cut |= move(scene, lerp(before, point, share), step);
        });
        return was_cut;
    }

  private:
    static void require(Vec3 point) {
        detail::require_camera(finite(point), "An orbit camera needs a finite point to circle");
    }
    static void require(const OrbitPlace &place) {
        detail::require_camera(std::isfinite(place.turn) && std::isfinite(place.tilt) &&
                                   std::isfinite(place.distance),
                               "An orbit camera needs a finite turn, tilt and distance");
    }
    OrbitPlace within_limits(const OrbitPlace &place) const {
        return {place.turn, std::clamp(place.tilt, settings_.least_tilt, settings_.most_tilt),
                std::clamp(place.distance, settings_.distance.minimum, settings_.distance.maximum)};
    }
    Vec3 wanted(Vec3 point) const { return point - sight_direction(now_.turn, now_.tilt) * now_.distance; }
    detail::Aim aim(Vec3 point) const {
        return detail::aimed(eye_.place(), point, {wrapped_angle(now_.turn), now_.tilt},
                             settings_.feel.radius);
    }
    void settle(Vec3 point) {
        const detail::Aim now = aim(point);
        view_ = {eye_.place(), now.turn, now.tilt, settings_.field_of_view};
        sight_.set(view_);
        before_ = point;
    }
    bool move(const SolidScene &scene, Vec3 point, float step) {
        const detail::Ease place{settings_.feel.place_seconds, step}, turn{settings_.feel.turn_seconds, step},
            look{settings_.feel.look_seconds, step};
        const float nearest_turn = wrapped_angle(goal_.turn);
        now_.turn += nearest_turn - goal_.turn;
        goal_.turn = nearest_turn;
        now_ = {turn.toward(now_.turn, goal_.turn, goal_.turn),
                turn.toward(now_.tilt, goal_.tilt, goal_.tilt),
                turn.toward(now_.distance, goal_.distance, goal_.distance)};
        if (eye_.advance(scene, point, wanted(point), settings_.feel.radius, place)) {
            settle(point);
            return true;
        }
        sight_.look(aim(point), look);
        const float lens = settings_.field_of_view;
        view_ = {eye_.place(), sight_.turn(), sight_.tilt(), look.toward(view_.field_of_view, lens, lens)};
        before_ = point;
        return false;
    }

    OrbitSettings settings_;
    OrbitPlace goal_, now_;
    detail::LeashedEye eye_;
    detail::EasedSight sight_;
    std::optional<Vec3> before_;
    EyeView view_;
};

struct FlySettings {
    float speed{};
    float ease_seconds{};
    float radius{};
    float least_tilt{};
    float most_tilt{};
    float field_of_view{};
};

struct FlyInput {
    float right{};
    float ahead{};
    float up{};
    float turn{};
    float tilt{};
};

class FlyCamera {
  public:
    explicit FlyCamera(const FlySettings &settings, const EyeView &from = {}) {
        set(settings);
        start(from);
    }

    const FlySettings &settings() const { return settings_; }
    void set(const FlySettings &settings) {
        detail::require_camera(detail::above_zero(settings.speed) &&
                                   detail::above_zero(settings.ease_seconds) &&
                                   detail::above_zero(settings.radius),
                               "A flying camera needs a finite speed, easing time and radius above 0");
        detail::require_camera(detail::usable_tilts(settings.least_tilt, settings.most_tilt),
                               "A flying camera needs tilts from straight down to straight up");
        detail::require_camera(detail::usable_field(settings.field_of_view),
                               "A flying camera needs a usable field of view");
        settings_ = settings;
    }

    const EyeView &view() const { return view_; }

    void start(const EyeView &from) {
        view_ = EyeCamera::within_limits(from);
        velocity_ = {};
    }

    bool advance(const SolidScene &scene, const FlyInput &input, double seconds) {
        const Vec3 asked{input.right, input.ahead, input.up};
        detail::require_camera(finite(asked) && std::isfinite(input.turn) && std::isfinite(input.tilt),
                               "A flying camera needs finite input");
        detail::require_camera_time(seconds);
        view_.turn = wrapped_angle(view_.turn + input.turn);
        view_.tilt = std::clamp(view_.tilt + input.tilt, std::min(settings_.least_tilt, view_.tilt),
                                std::max(settings_.most_tilt, view_.tilt));
        const Vec3 along = sight_direction(view_.turn, view_.tilt);
        const Vec3 right = at_height(unit_vector(view_.turn), 0);
        const Vec3 way = right * asked.x + along * asked.y + Vec3{0, 0, asked.z};
        const Vec3 goal = way * (settings_.speed / std::max(1.f, length(way)));
        bool was_cut = false;
        detail::in_camera_steps(seconds, [&](float, float step) { was_cut |= move(scene, goal, step); });
        return was_cut;
    }

  private:
    bool move(const SolidScene &scene, Vec3 goal, float step) {
        const bool buried = detail::cramped(scene, view_.place, settings_.radius);
        if (buried)
            view_.place = detail::roomy_place(scene, view_.place, settings_.radius);
        const detail::Ease ease{settings_.ease_seconds, step};
        const Vec3 way = goal * step + (velocity_ - goal) * (ease.lag * step);
        velocity_ = ease.toward(velocity_, goal, goal);
        slide(scene, way);
        const float lens = settings_.field_of_view;
        view_.field_of_view = ease.toward(view_.field_of_view, lens, lens);
        return buried;
    }
    void slide(const SolidScene &scene, Vec3 way) {
        constexpr int most_turns = 4;
        constexpr float skin = 0.02f;
        for (int i = 0; i < most_turns; ++i) {
            const auto hit = scene.sweep(view_.place, view_.place + way, settings_.radius);
            if (!hit) {
                view_.place = view_.place + way;
                return;
            }
            const Vec3 normal = hit->surface.normal;
            way = way - (hit->center - view_.place);
            view_.place = hit->center + normal * (settings_.radius * skin);
            way = way - normal * std::min(0.f, dot(way, normal));
            velocity_ = velocity_ - normal * std::min(0.f, dot(velocity_, normal));
        }
    }

    FlySettings settings_;
    EyeView view_;
    Vec3 velocity_;
};

}
