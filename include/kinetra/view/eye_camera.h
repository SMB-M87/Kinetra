#pragma once

#include <kinetra/simulation/math3.h>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <optional>
#include <stdexcept>

namespace kinetra {

struct EyeView {
    static constexpr float straight_down = 0;
    static constexpr float level = std::numbers::pi_v<float> / 2;
    static constexpr float straight_up = std::numbers::pi_v<float>;
    static constexpr float narrowest_field = std::numbers::pi_v<float> / 3600;
    static constexpr float widest_field = std::numbers::pi_v<float> * 2 / 3;

    Vec3 place{};
    float turn{};
    float tilt{level};
    float field_of_view{std::numbers::pi_v<float> / 3};
    constexpr bool operator==(const EyeView &) const = default;
};

struct SightRange {
    float nearest{0.05f}, farthest{1000};
    constexpr bool operator==(const SightRange &) const = default;
};

inline Vec3 sight_direction(float turn, float tilt) {
    const Rotation around{turn}, up{tilt};
    return {-around.sine * up.sine, around.cosine * up.sine, -up.cosine};
}

inline EyeView looking_at(EyeView view, Vec3 target) {
    const Vec3 toward = target - view.place;
    const float across = length(Vec2{toward.x, toward.y});
    if (across > 0)
        view.turn = kinetra::atan2(-toward.x, toward.y);
    if (across > 0 || toward.z != 0)
        view.tilt = kinetra::atan2(across, -toward.z);
    return view;
}

class EyeCamera {
  public:
    EyeCamera(const EyeView &view, Vec2 viewport, SightRange range = {})
        : view_(within_limits(view)), viewport_(viewport), range_(range) {
        if (!finite(viewport) || viewport.x <= 0 || viewport.y <= 0)
            throw std::invalid_argument("An eye camera needs a finite viewport above 0");
        if (!std::isfinite(range.nearest) || !std::isfinite(range.farthest) || range.nearest <= 0 ||
            range.farthest <= range.nearest)
            throw std::invalid_argument("An eye camera needs a sight range from above 0 to farther away");
        const Rotation turn{view_.turn}, tilt{view_.tilt};
        right_ = {turn.cosine, turn.sine, 0};
        up_ = {-turn.sine * tilt.cosine, turn.cosine * tilt.cosine, tilt.sine};
        ahead_ = sight_direction(view_.turn, view_.tilt);
        const Rotation half{view_.field_of_view / 2};
        half_height_ = half.sine / half.cosine;
    }

    static EyeView within_limits(EyeView view) {
        if (!finite(view.place) || !std::isfinite(view.turn) || !std::isfinite(view.tilt) ||
            !std::isfinite(view.field_of_view))
            throw std::invalid_argument("An eye view needs a finite place, turn, tilt and field of view");
        view.turn = wrapped_angle(view.turn);
        view.tilt = std::clamp(view.tilt, EyeView::straight_down, EyeView::straight_up);
        view.field_of_view = std::clamp(view.field_of_view, EyeView::narrowest_field, EyeView::widest_field);
        return view;
    }

    const EyeView &view() const { return view_; }
    Vec2 viewport() const { return viewport_; }
    SightRange range() const { return range_; }
    Vec3 eye() const { return view_.place; }
    Vec3 right() const { return right_; }
    Vec3 up() const { return up_; }
    Vec3 ahead() const { return ahead_; }

    Mat4 matrix() const {
        const float height = 1 / half_height_, width = height * viewport_.y / viewport_.x;
        const float span = range_.farthest - range_.nearest;
        const Vec4 share = row(ahead_, 1, 0);
        const float scale = (range_.farthest + range_.nearest) / span;
        const Vec4 depth = row(ahead_, scale, -2 * range_.farthest * (range_.nearest / span));
        return Mat4::from_rows(row(right_, width, 0), row(up_, height, 0), depth, share);
    }

    float depth(Vec3 point) const { return dot(ahead_, point - view_.place); }

    float pixels_per_unit(Vec3 point) const {
        const float away = depth(point);
        return away < range_.nearest ? 0 : viewport_.y / (2 * half_height_ * away);
    }

    std::optional<Vec2> screen(Vec3 point) const {
        const float scale = pixels_per_unit(point);
        if (!(scale > 0))
            return std::nullopt;
        const Vec3 offset = point - view_.place;
        return Vec2{viewport_.x / 2 + dot(right_, offset) * scale,
                    viewport_.y / 2 - dot(up_, offset) * scale};
    }

    Ray3 ray(Vec2 pixel) const {
        const float scale = 2 * half_height_ / viewport_.y;
        const float across = (pixel.x - viewport_.x / 2) * scale, above = (viewport_.y / 2 - pixel.y) * scale;
        return {view_.place, normalized(ahead_ + right_ * across + up_ * above)};
    }

  private:
    Vec4 row(Vec3 axis, float scale, float offset) const {
        const Vec3 scaled = axis * scale;
        return {scaled.x, scaled.y, scaled.z, offset - dot(scaled, view_.place)};
    }

    EyeView view_;
    Vec2 viewport_;
    SightRange range_;
    Vec3 right_, up_, ahead_;
    float half_height_{};
};

}
