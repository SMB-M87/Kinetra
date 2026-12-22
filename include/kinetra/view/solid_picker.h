#pragma once

#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/solid_height.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace kinetra {

namespace detail {
inline void require_solid(bool shape_is_valid, SolidHeight rise) {
    if (!shape_is_valid)
        throw std::invalid_argument("A solid needs a finite place and a finite size of 0 or more");
    if (!std::isfinite(rise.base) || !std::isfinite(rise.height) || rise.height < 0)
        throw std::invalid_argument("A solid needs a finite base and a finite height of 0 or more");
}
inline void require_box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise) {
    require_solid(finite(center) && finite(half_extents) && half_extents.x >= 0 && half_extents.y >= 0 &&
                      std::isfinite(angle),
                  rise);
}
inline void require_circle(Vec2 center, float radius, SolidHeight rise) {
    require_solid(finite(center) && std::isfinite(radius) && radius >= 0, rise);
}
inline void require_line(Vec2 from, Vec2 to, float width, SolidHeight rise) {
    require_solid(finite(from) && finite(to) && std::isfinite(width) && width >= 0, rise);
}
inline void require_mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale, float angle) {
    if (!mesh)
        throw std::invalid_argument("A solid needs a mesh");
    if (mesh.use_count() == 0)
        throw std::invalid_argument("A mesh needs a shared pointer with an owner");
    if (!finite(place) || !finite(scale) || scale.x < 0 || scale.y < 0 || scale.z < 0 ||
        !std::isfinite(angle))
        throw std::invalid_argument("A mesh needs a finite place and angle and a finite scale of 0 or more");
}

inline bool in_window(Vec2 pixel, Vec2 window) {
    return pixel.x >= 0 && pixel.y >= 0 && pixel.x < window.x && pixel.y < window.y;
}

class Sight {
  public:
    Sight(const SceneCamera &eye, Vec2 pixel) : flat_(eye.view().mode == ViewMode::flat) {
        if (flat_) {
            const Vec2 point = eye.ground(pixel);
            from_ = {point.x, point.y, 0};
            along_ = {0, 0, -1};
            return;
        }
        Camera2D camera = eye.camera();
        constexpr double undecided_in_view_heights = 1e-5;
        undecided_ = undecided_in_view_heights * double(camera.world_length(camera.viewport.y));
        middle_ = std::exchange(camera.position, {});
        const SceneCamera centered{camera, eye.view()};
        const Ray3 ray = centered.ray(pixel);
        const DrawnRange range = centered.drawn_range(ray);
        from_ = exact(ray.origin);
        along_ = exact(ray.direction);
        nearest_ = range.nearest;
        farthest_ = range.farthest;
    }

    bool flat() const { return flat_; }
    double undecided() const { return undecided_; }
    double distance_at(float height) const { return flat_ ? 0 : (double(height) - from_.z) / along_.z; }

    std::optional<double> extruded(std::span<const Vec2> core, float radius, SolidHeight rise) const {
        const auto met = crossing(core, radius, rise);
        if (!met || (!flat_ && (met->from < nearest_ || met->from > farthest_)))
            return std::nullopt;
        return flat_ ? 0 : met->from;
    }

    std::optional<double> mesh(const Mesh &mesh, Vec3 place, Vec3 scale, Rotation rotation) const {
        std::optional<double> met;
        for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
            std::array<Point, 3> corners;
            for (std::size_t corner = 0; corner < corners.size(); ++corner) {
                const Vec3 point = mesh.vertices[mesh.indices[i + corner]].position;
                const double x = double(point.x) * scale.x, y = double(point.y) * scale.y;
                corners[corner] = {
                    double(place.x) - middle_.x - from_.x + rotation.cosine * x - rotation.sine * y,
                    double(place.y) - middle_.y - from_.y + rotation.sine * x + rotation.cosine * y,
                    double(place.z) - from_.z + double(point.z) * scale.z};
            }
            const auto distance = front(corners);
            if (distance && (flat_ || (*distance >= nearest_ && *distance <= farthest_)) &&
                (!met || *distance < *met))
                met = distance;
        }
        return met && flat_ ? 0 : met;
    }

    bool may_meet(std::span<const Vec2> outline, SolidHeight rise) const {
        return crossing(outline, 0, rise).has_value();
    }

  private:
    struct Point {
        double x, y, z;
    };
    struct Stretch {
        double from{-std::numeric_limits<double>::infinity()}, to{std::numeric_limits<double>::infinity()};
        bool empty() const { return from > to; }
        void keep(double value, double step) {
            if (step > 0)
                from = std::max(from, -value / step);
            else if (step < 0)
                to = std::min(to, -value / step);
            else if (value < 0)
                to = -std::numeric_limits<double>::infinity(), from = -to;
        }
    };

    static Point exact(Vec3 v) { return {v.x, v.y, v.z}; }
    static Point cross(Point a, Point b) {
        return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }
    static double dot(Point a, Point b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    static Point between(Point a, Point b) { return {b.x - a.x, b.y - a.y, b.z - a.z}; }

    std::optional<double> front(const std::array<Point, 3> &corners) const {
        const Point face = cross(between(corners[0], corners[1]), between(corners[0], corners[2]));
        const double facing = dot(face, along_);
        if (!(facing < 0))
            return std::nullopt;
        for (std::size_t i = 0; i < corners.size(); ++i)
            if (dot(along_, cross(corners[i], corners[(i + 1) % corners.size()])) > 0)
                return std::nullopt;
        return dot(face, corners[0]) / facing;
    }

    Point seen(Vec2 point) const {
        return {double(point.x) - middle_.x - from_.x, double(point.y) - middle_.y - from_.y, 0};
    }

    std::optional<Stretch> crossing(std::span<const Vec2> core, float radius, SolidHeight rise) const {
        Stretch within;
        if (!flat_)
            within = {distance_at(rise.top()), distance_at(rise.base)};
        std::optional<Stretch> first;
        const auto meet = [&](Stretch piece) {
            piece.from = std::max(piece.from, within.from);
            piece.to = std::min(piece.to, within.to);
            if (!piece.empty() && (!first || piece.from < first->from))
                first = piece;
        };
        double doubled_area = 0;
        for (std::size_t i = 1; i + 1 < core.size(); ++i)
            doubled_area +=
                cross(between(seen(core[0]), seen(core[i])), between(seen(core[0]), seen(core[i + 1]))).z;
        if (doubled_area != 0) {
            Stretch piece;
            const double winding = doubled_area < 0 ? -1 : 1;
            for (std::size_t i = 0; i < core.size(); ++i) {
                const Point a = seen(core[i]), side = between(a, seen(core[(i + 1) % core.size()]));
                piece.keep(-winding * (side.x * a.y - side.y * a.x),
                           winding * (side.x * along_.y - side.y * along_.x));
            }
            meet(piece);
        }
        if (radius == 0 && doubled_area == 0 && shows_no_side(core))
            return std::nullopt;
        if (radius > 0 || doubled_area == 0)
            for (std::size_t i = 0; i < core.size(); ++i) {
                meet(disc(seen(core[i]), radius));
                if (core.size() > 1)
                    meet(band(seen(core[i]), seen(core[(i + 1) % core.size()]), radius));
            }
        return first;
    }

    bool shows_no_side(std::span<const Vec2> core) const {
        return (along_.x == 0 && along_.y == 0) ||
               std::ranges::all_of(core, [&](Vec2 point) { return point == core.front(); });
    }

    Stretch disc(Point center, double radius) const {
        const double steep = along_.x * along_.x + along_.y * along_.y;
        const double middle = center.x * along_.x + center.y * along_.y;
        const double outside = center.x * center.x + center.y * center.y - radius * radius;
        Stretch piece;
        if (steep == 0) {
            piece.keep(-outside, 0);
            return piece;
        }
        const double root = middle * middle - steep * outside;
        if (root < 0)
            return {1, 0};
        return {(middle - std::sqrt(root)) / steep, (middle + std::sqrt(root)) / steep};
    }

    Stretch band(Point a, Point b, double radius) const {
        const Point side = between(a, b);
        const double length = std::hypot(side.x, side.y);
        if (length == 0)
            return {1, 0};
        const double x = side.x / length, y = side.y / length;
        const double passed = -(a.x * x + a.y * y), pass = along_.x * x + along_.y * y;
        const double aside = -(a.y * x - a.x * y), stray = along_.y * x - along_.x * y;
        Stretch piece;
        piece.keep(passed, pass);
        piece.keep(length - passed, -pass);
        piece.keep(radius + aside, stray);
        piece.keep(radius - aside, -stray);
        return piece;
    }

    bool flat_;
    Vec2 middle_{};
    Point from_{}, along_{};
    double nearest_{}, farthest_{}, undecided_{};
};

struct NearestSolid {
    double distance{std::numeric_limits<double>::infinity()};
    std::optional<std::size_t> index{};
    void meet(std::size_t candidate, double at, double undecided) {
        if (at > distance + undecided)
            return;
        distance = std::min(distance, at);
        index = candidate;
    }
};
}

class SolidPicker {
  public:
    void box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise) {
        detail::require_box(center, half_extents, angle, rise);
        const Rotation rotation{angle};
        std::array<Vec2, 4> corners{-half_extents, Vec2{half_extents.x, -half_extents.y}, half_extents,
                                    Vec2{-half_extents.x, half_extents.y}};
        for (Vec2 &corner : corners)
            corner = center + rotated(corner, rotation);
        add(corners, 0, rise);
    }
    void circle(Vec2 center, float radius, SolidHeight rise) {
        detail::require_circle(center, radius, rise);
        add(std::array{center}, radius, rise);
    }
    void polygon(std::span<const Vec2> outline, SolidHeight rise) {
        detail::require_solid(true, rise);
        detail::convex_winding_within_rounding(outline);
        add(outline, 0, rise);
    }
    void line(Vec2 from, Vec2 to, float width, SolidHeight rise) {
        detail::require_line(from, to, width, rise);
        const Vec2 side = perpendicular(normalized(to - from)) * (width / 2);
        add(std::array{from - side, to - side, to + side, from + side}, 0, rise);
    }
    void shape(const ConvexShape &shape, SolidHeight rise) {
        detail::require_solid(shape.count > 0 &&
                                  std::ranges::all_of(shape.core(), [](Vec2 p) { return finite(p); }) &&
                                  std::isfinite(shape.radius) && shape.radius >= 0,
                              rise);
        add(shape.core(), shape.radius, rise);
    }
    void mesh(std::shared_ptr<const SolidMesh> mesh, Vec3 place, Vec3 scale, float angle) {
        detail::require_mesh(mesh, place, scale, angle);
        const Vec3 low = mesh->low(), high = mesh->high();
        std::array<Vec2, 4> corners{Vec2{low.x, low.y}, Vec2{high.x, low.y}, Vec2{high.x, high.y},
                                    Vec2{low.x, high.y}};
        const Rotation rotation{angle};
        for (Vec2 &corner : corners)
            corner = Vec2{place.x, place.y} + rotated({corner.x * scale.x, corner.y * scale.y}, rotation);
        add(corners, 0, {place.z + low.z * scale.z, (high.z - low.z) * scale.z});
        solids_.back().free = FreeMesh{std::move(mesh), place, scale, rotation};
    }

    std::size_t size() const { return solids_.size(); }
    void clear() {
        solids_.clear();
        points_.clear();
    }

    std::optional<std::size_t> nearest(const SceneCamera &eye, Vec2 pixel) const {
        if (!detail::in_window(pixel, eye.camera().viewport))
            return std::nullopt;
        const detail::Sight sight{eye, pixel};
        detail::NearestSolid nearest;
        for (std::size_t i = 0; i < solids_.size(); ++i)
            if (const auto distance = met(sight, solids_[i]))
                nearest.meet(i, *distance, sight.undecided());
        return nearest.index;
    }

  private:
    struct FreeMesh {
        std::shared_ptr<const SolidMesh> mesh;
        Vec3 place, scale;
        Rotation rotation;
    };
    struct Solid {
        std::size_t first, count;
        float radius;
        SolidHeight rise;
        std::optional<FreeMesh> free{};
    };

    void add(std::span<const Vec2> core, float radius, SolidHeight rise) {
        solids_.push_back({points_.size(), core.size(), radius, rise});
        points_.insert(points_.end(), core.begin(), core.end());
    }
    std::optional<double> met(const detail::Sight &sight, const Solid &solid) const {
        const auto core = std::span<const Vec2>(points_).subspan(solid.first, solid.count);
        if (!solid.free)
            return sight.extruded(core, solid.radius, solid.rise);
        const auto &[mesh, place, scale, rotation] = *solid.free;
        if (!sight.may_meet(core, solid.rise))
            return std::nullopt;
        return sight.mesh(mesh->mesh(), place, scale, rotation);
    }

    std::vector<Solid> solids_;
    std::vector<Vec2> points_;
};

}
