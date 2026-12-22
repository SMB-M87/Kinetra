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

    Mat4 matrix() const {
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
        return Mat4::from_rows(row(right_, width, 0), row(up_, height, 0), depth, share);
    }

    std::optional<Vec2> screen(Vec3 point) const {
        if (view_.mode == ViewMode::flat)
            return camera_.world_to_screen({point.x, point.y});
        if (behind_eye(point))
            return std::nullopt;
        return project(point);
    }

    Vec2 ground(Vec2 pixel) const {
        if (view_.mode == ViewMode::flat)
            return camera_.screen_to_world(pixel);
        const Vec2 offset = view_offset(pixel);
        const float away = floor_distance(offset.y);
        const float across = offset.x * (1 + away * up_.z * inverse_eye_distance_);
        const Vec2 along{right_.x, right_.y};
        return camera_.position + along * across + perpendicular(along) * away;
    }

    Ray3 ray(Vec2 pixel) const {
        const Vec2 offset = view_offset(pixel);
        const Vec3 through = focus() + right_ * offset.x + up_ * offset.y;
        if (view_.mode != ViewMode::perspective)
            return {through - toward_eye_ * nearest_depth_, -toward_eye_};
        const Vec3 eye = focus() + toward_eye_ * eye_distance_;
        return {eye, normalized(through - eye)};
    }

    float depth(Vec3 point) const { return -dot(toward_eye_, point - focus()); }

    float pixels_per_unit(Vec3 point) const {
        return behind_eye(point) ? 0 : camera_.pixels_per_unit / distance_share(point);
    }

    friend std::optional<ui::Rect> screen_bounds(const SceneCamera &eye, Aabb box, float base, float height);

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

}
