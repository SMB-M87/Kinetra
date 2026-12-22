#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numbers>
#include <optional>
#include <stdexcept>

namespace kinetra {

enum class ViewMode {
    flat,
    angled,
    perspective,
};

constexpr float radians(float degrees) {
    return degrees * std::numbers::pi_v<float> / 180;
}

struct SceneView {
    ViewMode mode{ViewMode::flat};
    float tilt{};
    float turn{};
    float field_of_view{};
    constexpr bool operator==(const SceneView &) const = default;
};

inline constexpr SceneView angled_view{ViewMode::angled, radians(45), 0, 0};
inline constexpr SceneView perspective_view{ViewMode::perspective, radians(50), 0, radians(45)};

inline constexpr float steepest_sight = radians(80);
inline constexpr float minimum_field_of_view = radians(0.05f);
inline constexpr float maximum_field_of_view = radians(120);

inline SceneView limited(SceneView view) {
    if (!std::isfinite(view.tilt) || !std::isfinite(view.turn) || !std::isfinite(view.field_of_view))
        throw std::invalid_argument("A scene view needs a finite tilt, turn and field of view");
    switch (view.mode) {
    case ViewMode::flat:
        return {};
    case ViewMode::angled:
        view.field_of_view = 0;
        break;
    case ViewMode::perspective:
        view.field_of_view = std::clamp(view.field_of_view, minimum_field_of_view, maximum_field_of_view);
        break;
    default:
        throw std::invalid_argument("Unknown ViewMode value");
    }
    view.tilt = std::clamp(view.tilt, 0.f, steepest_sight - view.field_of_view / 2);
    view.turn = wrapped_angle(view.turn);
    return view;
}

inline SceneView turned(SceneView view, float turn, float tilt) {
    view = limited(view);
    view.turn += turn;
    view.tilt += tilt;
    return limited(view);
}

struct DrawnRange {
    float nearest, farthest;
};

class SceneCamera {
  public:
    explicit SceneCamera(const Camera2D &camera, SceneView view = {})
        : camera_(camera), view_(limited(view)) {
        camera_.validate();
        const Rotation tilt{view_.tilt}, turn{view_.turn};
        right_ = {turn.cosine, turn.sine, 0};
        up_ = {-turn.sine * tilt.cosine, turn.cosine * tilt.cosine, tilt.sine};
        toward_eye_ = {turn.sine * tilt.sine, -turn.cosine * tilt.sine, tilt.cosine};
        const float view_height = camera_.world_length(camera_.viewport.y);
        const float depth_span = depth_span_in_view_heights * view_height;
        if (view_.mode == ViewMode::perspective) {
            eye_distance_ = view_height / (2 * tangent(view_.field_of_view / 2));
            inverse_eye_distance_ = 1 / eye_distance_;
            sight_limit_ = eye_distance_ * tangent(farthest_sight - view_.tilt);
        }
        const float farthest_floor = floor_distance(view_height / 2) * tilt.sine;
        nearest_depth_ = -std::min(depth_span, eye_distance_ * (1 - nearest_share));
        farthest_depth_ = farthest_floor + std::min(depth_span, eye_distance_ + farthest_floor);
    }

    const Camera2D &camera() const { return camera_; }
    const SceneView &view() const { return view_; }

    Mat4 matrix(float nearer = 0) const {
        const float width = 2 * camera_.pixels_per_unit / camera_.viewport.x;
        const float height = 2 * camera_.pixels_per_unit / camera_.viewport.y;
        const Vec4 share = row(toward_eye_, -inverse_eye_distance_, 1);
        const float range = farthest_depth_ - nearest_depth_;
        Vec4 depth = row(toward_eye_, -2 / range, -(farthest_depth_ + nearest_depth_) / range);
        if (view_.mode == ViewMode::perspective) {
            const float nearest = eye_distance_ + nearest_depth_, farthest = eye_distance_ + farthest_depth_;
            const float scale = (farthest + nearest) / range;
            depth = {share.x * scale, share.y * scale, share.z * scale,
                     share.w * scale - 2 * farthest * (nearest * inverse_eye_distance_) / range};
        }
        if (nearer != 0) {
            const float step =
                2 * nearer / range *
                (view_.mode == ViewMode::perspective ? (1 + nearest_depth_ * inverse_eye_distance_) *
                                                           (1 + farthest_depth_ * inverse_eye_distance_)
                                                     : 1);
            depth = {depth.x - step * share.x, depth.y - step * share.y, depth.z - step * share.z,
                     depth.w - step * share.w};
        }
        return Mat4::from_rows(row(right_, width, 0), row(up_, height, 0), depth, share);
    }

    std::optional<Vec2> screen(Vec3 point) const {
        if (view_.mode == ViewMode::flat)
            return camera_.world_to_screen({point.x, point.y});
        if (behind_eye(point))
            return std::nullopt;
        return project(point);
    }

    Vec2 ground(Vec2 pixel, float height = 0) const {
        if (view_.mode == ViewMode::flat)
            return camera_.screen_to_world(pixel);
        const Vec2 offset = view_offset(pixel);
        const float away = floor_distance(offset.y);
        const float eye_distances = 1 + away * up_.z * inverse_eye_distance_;
        const float across = offset.x * eye_distances;
        const Vec2 along{right_.x, right_.y}, ahead = perpendicular(along);
        const Vec2 floor = along * across + ahead * away;
        if (height == 0)
            return camera_.position + floor;
        const float back = up_.z / toward_eye_.z;
        if (view_.mode != ViewMode::perspective)
            return camera_.position + floor - ahead * (back * height);
        const float eye_height = toward_eye_.z * eye_distance_;
        const float highest_share = 1 - (1 + nearest_depth_ * inverse_eye_distance_) / eye_distances;
        const float share = std::min(height / eye_height, highest_share);
        return camera_.position + floor * (1 - share) - ahead * (back * eye_height * share);
    }

    Ray3 ray(Vec2 pixel) const {
        const Vec2 offset = view_offset(pixel);
        const Vec3 aside = right_ * offset.x + up_ * offset.y;
        if (view_.mode != ViewMode::perspective)
            return {focus() + aside - toward_eye_ * nearest_depth_, -toward_eye_};
        return {focus() + toward_eye_ * eye_distance_, normalized(aside - toward_eye_ * eye_distance_)};
    }

    DrawnRange drawn_range(const Ray3 &ray) const {
        const float from = depth(ray.origin), step = -dot(toward_eye_, ray.direction);
        return {(nearest_depth_ - from) / step, (farthest_depth_ - from) / step};
    }

    float depth(Vec3 point) const { return -dot(toward_eye_, point - focus()); }

    float pixels_per_unit(Vec3 point) const {
        return behind_eye(point) ? 0 : camera_.pixels_per_unit / distance_share(point);
    }

    friend std::optional<ui::Rect> screen_bounds(const SceneCamera &eye, Aabb box, float base, float height);
    friend Camera2D fitted(const SceneCamera &eye, Aabb box, float height, ui::Rect area);

  private:
    static constexpr float farthest_sight = radians(85);
    static constexpr float depth_span_in_view_heights = 16;
    static constexpr float nearest_share = 0.1f;

    static float tangent(float angle) { return kinetra::sin(angle) / kinetra::cos(angle); }
    Vec3 focus() const { return at_height(camera_.position, 0); }
    Vec4 row(Vec3 axis, float scale, float offset) const {
        const Vec3 scaled = axis * scale;
        return {scaled.x, scaled.y, scaled.z, offset - dot(scaled, focus())};
    }
    Vec2 view_offset(Vec2 pixel) const {
        const Vec2 middle = camera_.viewport / 2;
        return Vec2{pixel.x - middle.x, middle.y - pixel.y} / camera_.pixels_per_unit;
    }
    float floor_distance(float up) const {
        const float limited_up = std::min(up, sight_limit_);
        return limited_up / (toward_eye_.z - limited_up * inverse_eye_distance_ * up_.z);
    }
    float distance_share(Vec3 point) const { return 1 + depth(point) * inverse_eye_distance_; }
    bool behind_eye(Vec3 point) const {
        return view_.mode == ViewMode::perspective && depth(point) < nearest_depth_;
    }
    Vec2 project(Vec3 point) const {
        const Vec3 offset = point - focus();
        const float scale = camera_.pixels_per_unit / distance_share(point);
        return {camera_.viewport.x / 2 + dot(right_, offset) * scale,
                camera_.viewport.y / 2 - dot(up_, offset) * scale};
    }

    Camera2D camera_;
    SceneView view_;
    Vec3 right_, up_, toward_eye_;
    float eye_distance_{std::numeric_limits<float>::infinity()};
    float inverse_eye_distance_{};
    float sight_limit_{std::numeric_limits<float>::infinity()};
    float nearest_depth_{}, farthest_depth_{};
};

inline std::optional<ui::Rect> screen_bounds(const SceneCamera &eye, Aabb box, float base, float height) {
    if (!finite(box.min) || !finite(box.max) || box.min.x > box.max.x || box.min.y > box.max.y ||
        !std::isfinite(base) || !std::isfinite(height) || height < 0)
        throw std::invalid_argument(
            "Screen bounds need a finite box, a finite base and a height of 0 or more");
    constexpr std::size_t corner_count = 8;
    std::array<Vec3, corner_count> corners;
    for (std::size_t i = 0; i < corner_count; ++i)
        corners[i] = {i & 1 ? box.max.x : box.min.x, i & 2 ? box.max.y : box.min.y,
                      i & 4 ? base + height : base};
    std::optional<Aabb> bounds;
    const auto include = [&](Vec2 pixel) {
        const Aabb point{pixel, pixel};
        bounds = bounds ? bounds->merged(point) : point;
    };
    for (std::size_t i = 0; i < corner_count; ++i) {
        if (const auto pixel = eye.screen(corners[i]))
            include(*pixel);
        for (std::size_t j = i + 1; j < corner_count; ++j) {
            if (!std::has_single_bit(i ^ j) || eye.behind_eye(corners[i]) == eye.behind_eye(corners[j]))
                continue;
            const float from = eye.depth(corners[i]), to = eye.depth(corners[j]);
            include(eye.project(lerp(corners[i], corners[j], (eye.nearest_depth_ - from) / (to - from))));
        }
    }
    if (!bounds)
        return std::nullopt;
    return ui::Rect{bounds->min, bounds->max - bounds->min};
}

inline Aabb floor_in_view(const SceneCamera &eye, float tallest = 0) {
    if (!std::isfinite(tallest) || tallest < 0)
        throw std::invalid_argument("The floor in view needs a finite height of 0 or more");
    const Vec2 window = eye.camera().viewport;
    const Vec2 low = eye.ground({0, window.y}), high = eye.ground({window.x, 0});
    if (eye.view().mode == ViewMode::flat)
        return {low, high};
    Aabb bounds = Aabb{low, low}.merged({high, high});
    for (const Vec2 corner : {Vec2{0, 0}, Vec2{window.x, 0}, window, Vec2{0, window.y}})
        for (const float height : {0.f, tallest}) {
            const Vec2 point = eye.ground(corner, height);
            bounds = bounds.merged({point, point});
        }
    return bounds;
}

namespace detail {
struct ViewSpan {
    double low{std::numeric_limits<double>::infinity()}, high{-std::numeric_limits<double>::infinity()};
    void include(double value) {
        low = std::min(low, value);
        high = std::max(high, value);
    }
    double middle() const { return (low + high) / 2; }
    double size() const { return high - low; }
};

struct ViewCorner {
    double across, up, toward;
};
using ViewCorners = std::array<ViewCorner, 8>;

inline double least_distance(const ViewCorners &corners, double ViewCorner::*axis, ViewSpan sight) {
    ViewSpan low, high;
    for (const auto &corner : corners) {
        high.include(corner.*axis + sight.low * corner.toward);
        low.include(corner.*axis + sight.high * corner.toward);
    }
    return (low.high - high.low) / sight.size();
}

inline double centered_eye(const ViewCorners &corners, double ViewCorner::*axis, ViewSpan sight,
                           double distance) {
    ViewSpan places;
    for (const auto &corner : corners)
        for (const double edge : {sight.low, sight.high})
            places.include(corner.*axis - edge * (distance - corner.toward));
    constexpr int halvings = 60;
    for (int i = 0; i < halvings; ++i) {
        const double place = places.middle();
        ViewSpan seen;
        for (const auto &corner : corners)
            seen.include((corner.*axis - place) / (distance - corner.toward));
        (seen.middle() > sight.middle() ? places.low : places.high) = place;
    }
    return places.middle();
}

inline ui::Rect inside_window(ui::Rect area, Vec2 window) {
    const auto part = [](float from, float to, float end) {
        const float least = std::min(1.f, end);
        const float low = std::max(0.f, std::min(from, end - least));
        return Vec2{low, std::min(end, std::max(to, low + least))};
    };
    const Vec2 across = part(area.left(), area.right(), window.x);
    const Vec2 down = part(area.top(), area.bottom(), window.y);
    return {{across.x, down.x}, {across.y - across.x, down.y - down.x}};
}
}

inline Camera2D fitted(const SceneCamera &eye, Aabb box, float height, ui::Rect area) {
    if (!finite(box.min) || !finite(box.max) || box.min.x > box.max.x || box.min.y > box.max.y ||
        box.min == box.max || !std::isfinite(height) || height < 0)
        throw std::invalid_argument(
            "Fitting needs a finite box with a size and a finite height of 0 or more");
    if (!finite(area.corner) || !finite(area.size))
        throw std::invalid_argument("Fitting needs a finite area of the screen");
    const Vec2 window = eye.camera_.viewport, center = box.center();
    const ui::Rect room = detail::inside_window(area, window);
    if (eye.view_.mode == ViewMode::flat) {
        const float zoom = *fitting_zoom(room.size, box.max - box.min);
        const Vec2 aside = room.center() - window / 2;
        const Camera2D camera{center + Vec2{-aside.x, aside.y} / zoom, zoom, window};
        camera.validate();
        return camera;
    }

    using detail::ViewCorner;
    detail::ViewCorners corners;
    detail::ViewSpan across, up, toward;
    for (std::size_t i = 0; i < corners.size(); ++i) {
        const Vec2 half = box.half_extents();
        const Vec3 corner{i & 1 ? half.x : -half.x, i & 2 ? half.y : -half.y, i & 4 ? height : 0};
        corners[i] = {dot(eye.right_, corner), dot(eye.up_, corner), dot(eye.toward_eye_, corner)};
        across.include(corners[i].across);
        up.include(corners[i].up);
        toward.include(corners[i].toward);
    }
    const bool perspective = eye.view_.mode == ViewMode::perspective;
    const double unit =
        perspective ? 2. * SceneCamera::tangent(eye.view_.field_of_view / 2) / double(window.y) : 1;
    const Vec2 middle = window / 2;
    const detail::ViewSpan sight_across{(double(room.left()) - middle.x) * unit,
                                        (double(room.right()) - middle.x) * unit};
    const detail::ViewSpan sight_up{(middle.y - double(room.bottom())) * unit,
                                    (middle.y - double(room.top())) * unit};
    const double back = double(eye.up_.z) / eye.toward_eye_.z;
    const auto placed = [&](double distance) -> std::optional<Camera2D> {
        double eye_across, eye_up, zoom, reach;
        if (perspective) {
            eye_across = detail::centered_eye(corners, &ViewCorner::across, sight_across, distance);
            eye_up = detail::centered_eye(corners, &ViewCorner::up, sight_up, distance);
            const double eye_distance = distance + eye_up * back;
            zoom = 1 / (eye_distance * unit);
            reach = eye_distance * (1 - SceneCamera::nearest_share);
        } else {
            eye_across = across.middle() - sight_across.middle() * distance;
            eye_up = up.middle() - sight_up.middle() * distance;
            zoom = 1 / distance;
            reach = std::numeric_limits<double>::infinity();
        }
        constexpr double cut_slack = 1e-4;
        reach = std::min(reach, SceneCamera::depth_span_in_view_heights * double(window.y) / zoom);
        if (toward.high + back * eye_up > reach * (1 - cut_slack))
            return std::nullopt;
        const Vec2 along{eye.right_.x, eye.right_.y};
        Camera2D camera{center + along * static_cast<float>(eye_across) +
                            perpendicular(along) * static_cast<float>(eye_up / eye.toward_eye_.z),
                        static_cast<float>(zoom), window};
        camera.validate();
        return camera;
    };
    constexpr double least_share = 1e-3;
    double distance = perspective
                          ? std::max({detail::least_distance(corners, &ViewCorner::across, sight_across),
                                      detail::least_distance(corners, &ViewCorner::up, sight_up),
                                      toward.high + least_share * (across.size() + up.size())})
                          : std::max(across.size() / sight_across.size(), up.size() / sight_up.size());
    std::optional<Camera2D> camera = placed(distance);
    if (camera)
        return *camera;
    double cut = distance;
    while (!(camera = placed(distance *= 2)))
        cut = distance;
    constexpr int halvings = 20;
    for (int i = 0; i < halvings; ++i) {
        const double middle_distance = (cut + distance) / 2;
        if (const auto closer = placed(middle_distance)) {
            camera = closer;
            distance = middle_distance;
        } else
            cut = middle_distance;
    }
    return *camera;
}

}
