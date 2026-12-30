#include <kinetra/simulation/solid_scene.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <numbers>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <variant>

namespace kinetra {
namespace {

constexpr float unbounded = std::numeric_limits<float>::infinity();
constexpr float solid_rounding = 4e-6f;
constexpr float path_rounding = 1e-6f;
constexpr float grazing = 1e-5f;
constexpr float edge_doubt = 1e-3f;
constexpr float beside = 1.5f;
constexpr float at_surface = 0.25f;
constexpr float just_beside = 0.75f;
constexpr float same_way = 0.9999f;
constexpr float moving_away = 0.01f;
constexpr float seam_room = 2;
constexpr float seam_height = 2.5f;
constexpr float smooth_height = 4 * beside;
constexpr float same_place = 4;
constexpr float passing = 2;
constexpr float leaving_step = 3;
constexpr std::array leaving_steps{0.5f, 1.f, 2.f, 4.f};
constexpr std::array off_shares{0.25f, 0.5f, 1.f};
constexpr std::array ring_radii{1.f, 3.f, 8.f};
constexpr int ring_count = 32;
constexpr int ring_stride = 11;
constexpr std::ptrdiff_t enough_rays = ring_count / 4;
constexpr float strip_rounding = 1e-5f;
constexpr float strip_room = 1e-15f;

void require(bool valid, const char *message) {
    if (!valid)
        throw std::invalid_argument(message);
}

void require_known(bool known) {
    if (!known)
        throw std::out_of_range("This solid is not in the scene");
}

Vec3 least(Vec3 a, Vec3 b) {
    return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
}
Vec3 most(Vec3 a, Vec3 b) {
    return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
}
float largest(Vec3 v) {
    return std::max({std::abs(v.x), std::abs(v.y), std::abs(v.z)});
}
float largest(const Aabb3 &box) {
    return std::max(largest(box.min), largest(box.max));
}
Aabb3 grown(const Aabb3 &box, float margin) {
    const Vec3 room{margin, margin, margin};
    return {box.min - room, box.max + room};
}
Aabb3 around(std::span<const Vec3> points) {
    Aabb3 box{points[0], points[0]};
    for (const Vec3 point : points)
        box = {least(box.min, point), most(box.max, point)};
    return box;
}

Aabb3 local_bounds(const Block &block) {
    return around(block.corners());
}
Aabb3 local_bounds(const Basin &basin) {
    const auto &size = basin.size();
    const Vec2 slab = size.slab_half_extents;
    return {{-slab.x, -slab.y, -size.slab_depth}, {slab.x, slab.y, 0}};
}
Aabb3 local_bounds(const Curve &curve) {
    const auto &size = curve.size();
    return {{0, -size.width / 2, 0}, {curve.run(), size.width / 2, size.height}};
}
Aabb3 local_bounds(const Tube &tube) {
    const auto &size = tube.size();
    if (!(size.bend > 0))
        return grown({{}, {size.length, 0, 0}}, size.radius);
    constexpr float quarter = std::numbers::pi_v<float> / 2;
    const float angle = size.length / size.bend, half = kinetra::sin(angle / 2);
    std::array<Vec3, 5> line{};
    line[1] = {size.bend * kinetra::sin(angle), 2 * size.bend * half * half, 0};
    if (angle >= quarter)
        line[2] = {size.bend, size.bend, 0};
    if (angle >= 2 * quarter)
        line[3] = {0, 2 * size.bend, 0};
    if (angle >= 3 * quarter)
        line[4] = {-size.bend, size.bend, 0};
    return grown(around(line), size.radius);
}
Aabb3 local_bounds(const Field &field) {
    const Aabb flat = field.bounds();
    return {{flat.min.x, flat.min.y, field.grid().bottom},
            {flat.max.x, flat.max.y, std::ranges::max(field.heights())}};
}

struct Extent {
    Aabb3 box;
    float rounding;
};

Extent extent_of(const Solid &solid) {
    const auto &pose = solid.pose();
    const Aabb3 local = std::visit([](const auto &shape) { return local_bounds(shape); }, solid.shape());
    Aabb3 box;
    if (const auto *block = std::get_if<Block>(&solid.shape())) {
        std::array<Vec3, Block::corner_capacity> corners{};
        std::ranges::transform(block->corners(), corners.begin(),
                               [&](Vec3 corner) { return to_world(pose, corner); });
        box = around({corners.data(), block->corners().size()});
    } else if (const auto *tube = std::get_if<Tube>(&solid.shape()); tube && !(tube->size().bend > 0)) {
        box = grown(around(std::array{pose.position, to_world(pose, {tube->size().length, 0, 0})}),
                    tube->size().radius);
    } else {
        std::array<Vec3, 8> corners{};
        for (std::size_t i = 0; i < corners.size(); ++i)
            corners[i] = to_world(pose, {i & 1 ? local.max.x : local.min.x, i & 2 ? local.max.y : local.min.y,
                                         i & 4 ? local.max.z : local.min.z});
        box = around(corners);
    }
    const float rounding = solid_rounding * std::max({largest(box), largest(local), largest(pose.position)});
    return {grown(box, rounding), rounding};
}

Aabb area_along(Vec3 from, Vec3 direction, float reach, float room) {
    const auto low = [&](float at, float along) {
        const float ahead = along < 0 ? along * reach * (1 + strip_rounding) : 0;
        return at + ahead - (room * (1 + strip_rounding) + std::abs(at) * strip_rounding + strip_room);
    };
    return {{low(from.x, direction.x), low(from.y, direction.y)},
            {-low(-from.x, -direction.x), -low(-from.y, -direction.y)}};
}

float gap_to(const Aabb3 &box, Vec3 point) {
    return length(most(most(box.min - point, point - box.max), {})) * (1 - path_rounding);
}

class OrderKey {
  public:
    void add(std::uint32_t value) { values_.push_back(value); }
    void add(float value) { add(std::bit_cast<std::uint32_t>(value)); }
    void add(Vec2 value) {
        add(value.x);
        add(value.y);
    }
    void add(Vec3 value) {
        add(value.x);
        add(value.y);
        add(value.z);
    }
    void add(std::span<const float> values) {
        add(static_cast<std::uint32_t>(values.size()));
        for (const float value : values)
            add(value);
    }
    void add(const Block &block) {
        add(static_cast<std::uint32_t>(block.corners().size()));
        for (const Vec3 corner : block.corners())
            add(corner);
        for (const auto pair : block.slide_edges()) {
            add(static_cast<std::uint32_t>(pair.start));
            add(static_cast<std::uint32_t>(pair.end));
        }
    }
    void add(const Basin &basin) {
        const auto &size = basin.size();
        add(size.flat_half_extents);
        add(size.radius);
        add(size.slab_half_extents);
        add(size.slab_depth);
    }
    void add(const Curve &curve) {
        const auto &size = curve.size();
        for (const float value : {size.radius, size.height, size.width, size.arc})
            add(value);
    }
    void add(const Tube &tube) {
        const auto &size = tube.size();
        for (const float value : {size.radius, size.length, size.bend})
            add(value);
    }
    void add(const Field &field) {
        add(std::span{field.grid().x});
        add(std::span{field.grid().y});
        add(field.grid().bottom);
        add(field.heights());
    }
    std::vector<std::uint32_t> take() { return std::move(values_); }

  private:
    std::vector<std::uint32_t> values_;
};

std::vector<std::uint32_t> order_of(const Solid &solid) {
    OrderKey key;
    key.add(static_cast<std::uint32_t>(solid.shape().index()));
    key.add(solid.pose().position);
    key.add(solid.pose().rotation.w);
    key.add(solid.pose().rotation.vector());
    std::visit([&](const auto &shape) { key.add(shape); }, solid.shape());
    return key.take();
}

struct Path {
    Vec3 origin, direction;
    float start{}, end{};
    Vec3 at(float along) const { return origin + direction * along; }
};

bool overflows(const Aabb3 &box) {
    return !finite(box.min) || !finite(box.max);
}

inline std::optional<Path> clipped(Path path, const Aabb3 &box) {
    const auto clip = [&](float origin, float direction, float low, float high) {
        if (direction == 0)
            return origin >= low && origin <= high;
        const float first = (low - origin) / direction, second = (high - origin) / direction;
        path.start = std::max(path.start, std::min(first, second));
        path.end = std::min(path.end, std::max(first, second));
        return path.start <= path.end;
    };
    if (!clip(path.origin.x, path.direction.x, box.min.x, box.max.x) ||
        !clip(path.origin.y, path.direction.y, box.min.y, box.max.y) ||
        !clip(path.origin.z, path.direction.z, box.min.z, box.max.z))
        return std::nullopt;
    return path;
}

struct Clearance {
    float distance{};
    Vec3 normal{};
    float empty_ball{unbounded};
    float doubt{};
};

float safe_step(const Clearance &at, Vec3 direction, float allowed) {
    const float room = at.distance - allowed, away = dot(direction, at.normal) - at.doubt;
    if (at.empty_ball == unbounded)
        return away < 0 ? room / -away : unbounded;
    const float ball = std::max(at.empty_ball, at.distance);
    const float outward = (ball - at.distance) * away, squared = room * (2 * ball - at.distance - allowed);
    const float root = std::sqrt(outward * outward + squared);
    return outward < 0 ? squared / (root - outward) : root + outward;
}

bool stays_free(float start, float end, float allowed, float step) {
    const float before = (start - allowed) * (start + allowed), after = (end - allowed) * (end + allowed);
    const float lowest = (before - after + step * step) / (2 * step);
    return after >= 0 && (lowest <= 0 || lowest >= step || before >= lowest * lowest);
}

template <class Nearest>
std::optional<float> first_touch(const Path &path, float radius, float tolerance, Nearest nearest) {
    constexpr int step_limit = 1 << 20;
    const float allowed = radius - tolerance, pressed = allowed + tolerance / 2;
    float along = path.start;
    Clearance at = nearest(path.at(along));
    for (int count = 0; count < step_limit; ++count) {
        if (at.distance <= pressed) {
            const float toward = -dot(path.direction, at.normal);
            const float back = toward > 0 ? std::max(radius - at.distance, 0.f) / toward : 0;
            const float touching = std::max(path.start, along - back);
            return nearest(path.at(touching)).distance <= radius + tolerance / 2 ? touching : along;
        }
        const float proven = safe_step(at, path.direction, allowed);
        if (!(along + proven <= path.end)) {
            if (!(along + safe_step(at, path.direction, pressed) <= path.end))
                return std::nullopt;
            along = path.end;
            at = nearest(path.at(along));
            if (!(at.distance <= pressed))
                return std::nullopt;
            continue;
        }
        float next = along + proven;
        Clearance there = nearest(path.at(next));
        if (allowed > 0)
            for (float step = 1.9f * std::sqrt((at.distance - allowed) * (at.distance + allowed));
                 step > 2 * proven; step /= 2) {
                const float further = std::min(along + step, path.end);
                const Clearance end = nearest(path.at(further));
                if (!stays_free(at.distance, end.distance, allowed, further - along))
                    continue;
                if (further >= path.end && !(end.distance <= pressed))
                    return std::nullopt;
                next = further;
                there = end;
                break;
            }
        along = next;
        at = there;
    }
    return along;
}

float empty_ball(const Solid &solid, SurfaceKind kind) {
    if (kind == SurfaceKind::face)
        return unbounded;
    if (const auto *basin = std::get_if<Basin>(&solid.shape()))
        return basin->size().radius;
    if (const auto *curve = std::get_if<Curve>(&solid.shape()))
        return curve->size().radius;
    if (const auto *tube = std::get_if<Tube>(&solid.shape()); tube && tube->size().bend > 0) {
        const auto &size = tube->size();
        const float angle = size.length / size.bend;
        const bool wide = !tube->closed() && angle > std::numbers::pi_v<float>;
        return std::max(0.f, (wide ? size.bend * kinetra::sin(angle / 2) : size.bend) - size.radius);
    }
    return unbounded;
}

struct Triangle {
    std::array<Vec3, 3> corners;
    Vec3 normal;

    Clearance clearance(Vec3 point, float slack) const {
        const float height = dot(point - corners[0], normal);
        bool over = true;
        float nearest = unbounded;
        Vec3 away{};
        for (std::size_t i = 0; i < corners.size(); ++i) {
            const Vec3 start = corners[i], side = corners[(i + 1) % corners.size()] - start;
            const Vec3 arm = point - start;
            over = over && dot(cross(normal, side), arm) >= -slack * length(side);
            const float along = std::clamp(dot(arm, side) / dot(side, side), 0.f, 1.f);
            const Vec3 apart = arm - side * along;
            if (const float distance = length(apart); distance < nearest) {
                nearest = distance;
                away = apart;
            }
        }
        if (over || !(nearest > 0))
            return {std::abs(height), height < 0 ? -normal : normal};
        return {nearest, away / nearest, unbounded, edge_doubt};
    }
};

class FieldSweep {
  public:
    FieldSweep(const Field &field, const Path &path, float radius, float tolerance)
        : field_(field), path_(path), radius_(std::max(radius, 2 * tolerance)), tolerance_(tolerance) {}

    std::optional<float> run() {
        tops();
        walls();
        return best_;
    }

  private:
    std::optional<Path> near(const Aabb3 &box) const {
        const auto part = clipped(path_, grown(box, radius_ + tolerance_));
        return part && !(best_ && part->start > *best_) ? part : std::nullopt;
    }
    void consider(const Triangle &triangle) {
        if (!(dot(path_.direction, triangle.normal) < 0))
            return;
        const auto part = near(around(triangle.corners));
        if (!part)
            return;
        const auto touch = first_touch(*part, radius_, tolerance_, [&](Vec3 point) {
            return triangle.clearance(point, tolerance_ / 16);
        });
        if (touch && (!best_ || *touch < *best_))
            best_ = touch;
    }
    void top(Vec3 a, Vec3 b, Vec3 c) { consider({{a, b, c}, normalized(cross(b - a, c - a))}); }
    void cell(std::size_t column, std::size_t row) {
        const std::array corners{field_.corner(column, row), field_.corner(column + 1, row),
                                 field_.corner(column + 1, row + 1), field_.corner(column, row + 1)};
        if (!near(around(corners)))
            return;
        top(corners[0], corners[1], corners[2]);
        top(corners[0], corners[2], corners[3]);
    }
    template <class Visit>
    void visit_steps(std::span<const float> lines, float first, float last, Visit visit) const {
        const float margin = radius_ + 2 * tolerance_;
        const float low = std::min(first, last) - margin, high = std::max(first, last) + margin;
        const auto begin = std::upper_bound(lines.begin() + 1, lines.end() - 1, low) - lines.begin() - 1;
        for (auto step = static_cast<std::size_t>(begin); step + 1 < lines.size() && lines[step] <= high;
             ++step)
            visit(step);
    }
    void tops() {
        const std::span<const float> x{field_.grid().x}, y{field_.grid().y};
        for (std::size_t row = 0; row + 1 < y.size(); ++row)
            if (const auto part = near({{x.front(), y[row], -unbounded}, {x.back(), y[row + 1], unbounded}}))
                visit_steps(x, part->at(part->start).x, part->at(part->end).x,
                            [&](std::size_t column) { cell(column, row); });
    }
    void wall(Vec3 start, Vec3 end, Vec3 normal) {
        const float bottom = field_.grid().bottom;
        const Vec3 below_start{start.x, start.y, bottom}, below_end{end.x, end.y, bottom};
        consider({{below_start, below_end, end}, normal});
        consider({{below_start, end, start}, normal});
    }
    void walls_across_y(std::size_t row, float facing) {
        const std::span<const float> x{field_.grid().x};
        const float y = field_.grid().y[row];
        const auto part = path_.direction.y * facing < 0
                              ? near({{x.front(), y, -unbounded}, {x.back(), y, unbounded}})
                              : std::nullopt;
        if (part)
            visit_steps(x, part->at(part->start).x, part->at(part->end).x, [&](std::size_t c) {
                const Vec3 low = field_.corner(c, row), high = field_.corner(c + 1, row);
                facing < 0 ? wall(low, high, {0, facing, 0}) : wall(high, low, {0, facing, 0});
            });
    }
    void walls_across_x(std::size_t column, float facing) {
        const std::span<const float> y{field_.grid().y};
        const float x = field_.grid().x[column];
        const auto part = path_.direction.x * facing < 0
                              ? near({{x, y.front(), -unbounded}, {x, y.back(), unbounded}})
                              : std::nullopt;
        if (part)
            visit_steps(y, part->at(part->start).y, part->at(part->end).y, [&](std::size_t r) {
                const Vec3 low = field_.corner(column, r), high = field_.corner(column, r + 1);
                facing < 0 ? wall(high, low, {facing, 0, 0}) : wall(low, high, {facing, 0, 0});
            });
    }
    void walls() {
        walls_across_y(0, -1);
        walls_across_y(field_.grid().y.size() - 1, 1);
        walls_across_x(0, -1);
        walls_across_x(field_.grid().x.size() - 1, 1);
        const Aabb flat = field_.bounds();
        const float z = field_.grid().bottom;
        const Vec3 a{flat.min.x, flat.min.y, z}, b{flat.min.x, flat.max.y, z}, c{flat.max.x, flat.max.y, z},
            d{flat.max.x, flat.min.y, z};
        consider({{a, b, c}, {0, 0, -1}});
        consider({{a, c, d}, {0, 0, -1}});
    }

    const Field &field_;
    Path path_;
    float radius_, tolerance_;
    std::optional<float> best_;
};

std::optional<float> touch_field(const Solid &solid, const Field &field, const Path &path, float radius,
                                 float tolerance, const SurfacePoint &first) {
    Path local{to_local(solid.pose(), path.origin), rotated(path.direction, conjugate(solid.pose().rotation)),
               path.start, path.end};
    const float ahead = path.start + 8 * tolerance;
    if (first.distance <= 2 * tolerance && ahead < path.end &&
        nearest_surface(solid, path.at(ahead)).distance >= 2 * tolerance)
        local.start = ahead;
    return FieldSweep{field, local, radius, tolerance}.run();
}

std::optional<float> touch_block(const Solid &solid, const Block &block, const Path &path, float start_height,
                                 float tolerance) {
    const Vec3 origin = to_local(solid.pose(), path.at(path.start));
    const Vec3 direction = rotated(path.direction, conjugate(solid.pose().rotation));
    const float pressed_height = start_height - tolerance / 2;
    float touching = 0, pressed = 0, leaving = path.end - path.start;
    for (const auto &face : block.faces()) {
        const float height = dot(origin - block.corners()[face.loop[0]], face.normal);
        const float climb = dot(direction, face.normal);
        if (climb < 0) {
            touching = std::max(touching, (start_height - height) / climb);
            pressed = std::max(pressed, (pressed_height - height) / climb);
        } else if (climb > 0) {
            leaving = std::min(leaving, (pressed_height - height) / climb);
        } else if (height > pressed_height) {
            return std::nullopt;
        }
    }
    return pressed <= leaving ? std::optional{path.start + touching} : std::nullopt;
}

std::optional<float> touch_from(const Solid &solid, const Path &path, bool ray, float radius, float tolerance,
                                const SurfacePoint &first) {
    if (const auto *field = std::get_if<Field>(&solid.shape()))
        return touch_field(solid, *field, path, radius, tolerance, first);
    if (const auto *block = std::get_if<Block>(&solid.shape()); block && ray)
        return touch_block(solid, *block, path, radius, tolerance);
    return first_touch(path, radius, tolerance, [&](Vec3 point) {
        const SurfacePoint surface = nearest_surface(solid, point);
        return Clearance{surface.distance, surface.normal, empty_ball(solid, surface.kind),
                         surface.kind == SurfaceKind::edge ? edge_doubt : 0.f};
    });
}

std::optional<float> touch_along(const Solid &solid, const Path &path, float radius, float tolerance,
                                 const SurfacePoint &first) {
    const float away = dot(path.direction, first.normal);
    if (first.distance < -tolerance || (first.distance < radius - tolerance / 2 && away < -grazing))
        return path.start;
    return touch_from(solid, path, radius == 0, std::min(radius, first.distance), tolerance, first);
}

std::optional<float> beside_along(const Solid &solid, const Path &path, float tolerance,
                                  const SurfacePoint &first) {
    if (first.distance <= tolerance)
        return path.start;
    return touch_from(solid, path, true, beside * tolerance, tolerance, first);
}

struct RayTouch {
    std::optional<float> beside, pressed;
};

RayTouch ray_touch(const Solid &solid, const Path &path, float tolerance, float nearest,
                   const SurfacePoint &first) {
    const auto pressed = [&] { return touch_along(solid, path, 0, tolerance, first); };
    if (std::holds_alternative<Field>(solid.shape())) {
        const auto touch = pressed();
        return {first.distance <= tolerance ? std::optional{path.start} : touch, touch};
    }
    const auto near = beside_along(solid, path, tolerance, first);
    return {near, near && *near <= nearest ? pressed() : std::nullopt};
}

Vec3 any_across(Vec3 direction) {
    const Vec3 size{std::abs(direction.x), std::abs(direction.y), std::abs(direction.z)};
    const Vec3 axis = size.x <= size.y && size.x <= size.z ? Vec3{1, 0, 0}
                      : size.y <= size.z                   ? Vec3{0, 1, 0}
                                                           : Vec3{0, 0, 1};
    return normalized(cross(direction, axis));
}

}

Aabb3 bounds(const Solid &solid) {
    return extent_of(solid).box;
}

void SolidScene::Strips::reserve(std::size_t solids) {
    if (solids < fewest_solids)
        return;
    if (edges_.capacity() < 2 * solids)
        edges_.reserve(4 * solids);
    bits_.reserve(4 * count * words_for(solids));
}

bool SolidScene::Strips::outgrown(std::size_t solids) const {
    return solids < fewest_solids || 4 * solids > 5 * drawn_for_ || 5 * solids < 4 * drawn_for_;
}

void SolidScene::Strips::draw_lines(std::span<const Placed> placed) noexcept {
    const auto draw = [&](Lines &lines, float Vec3::*axis) {
        edges_.clear();
        for (const auto &each : placed)
            for (const float edge : {each.bounds.min.*axis, each.bounds.max.*axis})
                if (std::isfinite(edge))
                    edges_.push_back(edge);
        std::ranges::sort(edges_);
        for (std::size_t i = 0; i < lines.size(); ++i)
            lines[i] = edges_.empty() ? 0.f : edges_[(i + 1) * edges_.size() / count];
    };
    draw(lines_[0], &Vec3::x);
    draw(lines_[1], &Vec3::y);
    drawn_for_ = placed.size();
}

std::size_t SolidScene::Strips::strip_of(const Lines &lines, float at) {
    std::size_t strip = 0;
    for (std::size_t half = count / 2; half > 0; half /= 2)
        strip += lines[strip + half - 1] <= at ? half : 0;
    return strip;
}

void SolidScene::Strips::mark(const Aabb3 &box, std::size_t place) noexcept {
    const bool known = finite(box.min) && finite(box.max);
    const std::size_t word = place / word_bits;
    const std::uint64_t bit = std::uint64_t{1} << (place % word_bits);
    const auto mark_axis = [&](std::size_t axis, float low, float high) {
        const std::size_t first = known ? strip_of(lines_[axis], low) : 0;
        const std::size_t last = known ? strip_of(lines_[axis], high) : count - 1;
        for (std::size_t strip = first; strip < count; ++strip)
            row(2 * axis, strip)[word] |= bit;
        for (std::size_t strip = 0; strip <= last; ++strip)
            row(2 * axis + 1, strip)[word] |= bit;
    };
    mark_axis(0, box.min.x, box.max.x);
    mark_axis(1, box.min.y, box.max.y);
}

void SolidScene::Strips::rebuild(std::span<const Placed> placed) noexcept {
    drawn_for_ = 0;
    if (placed.size() < fewest_solids)
        return;
    draw_lines(placed);
    words_ = words_for(placed.size());
    bits_.assign(4 * count * words_, 0);
    for (std::size_t i = 0; i < placed.size(); ++i)
        mark(placed[i].bounds, i);
}

void SolidScene::Strips::insert(std::span<const Placed> placed, std::size_t place) noexcept {
    if (outgrown(placed.size()))
        return rebuild(placed);
    const std::size_t word = place / word_bits;
    const std::uint64_t below = (std::uint64_t{1} << (place % word_bits)) - 1;
    for (auto bits = bits_.begin(); bits != bits_.end(); bits += static_cast<std::ptrdiff_t>(words_)) {
        const std::span words{bits, words_};
        for (std::size_t i = words_ - 1; i > word; --i)
            words[i] = words[i] << 1 | words[i - 1] >> (word_bits - 1);
        words[word] = (words[word] & below) | (words[word] & ~below) << 1;
    }
    mark(placed[place].bounds, place);
}

void SolidScene::Strips::remove(std::span<const Placed> placed, std::size_t place) noexcept {
    if (outgrown(placed.size()))
        return rebuild(placed);
    const std::size_t word = place / word_bits;
    const std::uint64_t below = (std::uint64_t{1} << (place % word_bits)) - 1;
    for (auto bits = bits_.begin(); bits != bits_.end(); bits += static_cast<std::ptrdiff_t>(words_)) {
        const std::span words{bits, words_};
        words[word] = (words[word] & below) | (words[word] >> 1 & ~below);
        for (std::size_t i = word + 1; i < words_; ++i) {
            words[i - 1] |= words[i] << (word_bits - 1);
            words[i] >>= 1;
        }
    }
}

SolidScene::Strips::Rows SolidScene::Strips::rows_near(const Aabb &area) const {
    const auto row = [&](std::size_t kind, float at) {
        return bits_.data() + (kind * count + strip_of(lines_[kind / 2], at)) * words_;
    };
    return {row(0, area.max.x), row(1, area.min.x), row(2, area.max.y), row(3, area.min.y)};
}

template <class Area, class Visit>
void SolidScene::Strips::visit(std::size_t solids, Area area, Visit visit) const {
    if (solids < fewest_solids) {
        for (std::size_t i = 0; i < solids; ++i)
            visit(i);
        return;
    }
    Rows rows = rows_near(area());
    const auto near_in = [&](std::size_t word) {
        return rows[0][word] & rows[1][word] & rows[2][word] & rows[3][word];
    };
    for (std::size_t word = 0; word * word_bits < solids; ++word)
        for (std::uint64_t near = near_in(word); near != 0;) {
            const bool narrower = visit(word * word_bits + static_cast<std::size_t>(std::countr_zero(near)));
            near &= near - 1;
            if (narrower) {
                rows = rows_near(area());
                near &= near_in(word);
            }
        }
}

SolidHandle SolidScene::insert(Solid solid) {
    const Extent extent = extent_of(solid);
    auto order = order_of(solid);
    placed_.reserve(placed_.size() + 1);
    free_.reserve(slots_.size() + 1);
    strips_.reserve(placed_.size() + 1);
    if (free_.empty()) {
        slots_.emplace_back();
        free_.push_back(static_cast<std::uint32_t>(slots_.size() - 1));
    }
    const std::uint32_t index = free_.back();
    free_.pop_back();
    auto &slot = slots_[index];
    slot.solid.emplace(std::move(solid));
    slot.order = std::move(order);
    ++slot.generation;
    const auto place = std::ranges::upper_bound(
        placed_, slot.order, std::ranges::less{},
        [&](const Placed &placed) -> const auto & { return slots_[placed.slot].order; });
    const auto inserted = placed_.insert(place, {extent.box, extent.rounding, index});
    strips_.insert(placed_, static_cast<std::size_t>(inserted - placed_.begin()));
    return {index, slot.generation};
}

bool SolidScene::contains(SolidHandle handle) const noexcept {
    return handle.slot < slots_.size() && slots_[handle.slot].solid &&
           slots_[handle.slot].generation == handle.generation;
}

void SolidScene::remove(SolidHandle handle) {
    require_known(contains(handle));
    const auto found = std::ranges::find(placed_, handle.slot, &Placed::slot);
    const auto place = static_cast<std::size_t>(found - placed_.begin());
    placed_.erase(found);
    strips_.remove(placed_, place);
    auto &slot = slots_[handle.slot];
    slot.solid.reset();
    slot.order.clear();
    free_.push_back(handle.slot);
}

const Solid &SolidScene::solid(SolidHandle handle) const {
    require_known(contains(handle));
    return *slots_[handle.slot].solid;
}

void SolidScene::surfaces_within(Vec3 point, float reach, std::vector<SceneSurface> &found) const {
    require(finite(point) && !std::isnan(reach), "A search for surfaces needs a finite point and a reach");
    found.clear();
    const float room = std::max(reach, 0.f);
    strips_.visit(
        placed_.size(), [&] { return area_along(point, {}, 0, room); },
        [&](std::size_t place) {
            const Placed &placed = placed_[place];
            if (gap_to(placed.bounds, point) > room)
                return false;
            const SurfacePoint surface = nearest_surface(*slots_[placed.slot].solid, point);
            if (!(surface.distance <= reach))
                return false;
            const auto after =
                std::ranges::upper_bound(found, surface.distance, std::ranges::less{},
                                         [](const SceneSurface &other) { return other.surface.distance; });
            found.insert(after, {handle_of(placed), surface});
            return false;
        });
}

std::optional<SceneSurface> SolidScene::nearest(Vec3 point, float reach) const {
    require(finite(point) && !std::isnan(reach), "A search for surfaces needs a finite point and a reach");
    std::optional<SceneSurface> best;
    const auto room = [&] { return std::max(best ? best->surface.distance : reach, 0.f); };
    strips_.visit(
        placed_.size(), [&] { return area_along(point, {}, 0, room()); },
        [&](std::size_t place) {
            const Placed &placed = placed_[place];
            if (gap_to(placed.bounds, point) > room())
                return false;
            const SurfacePoint surface = nearest_surface(*slots_[placed.slot].solid, point);
            if (!(surface.distance <= reach) || (best && !(surface.distance < best->surface.distance)))
                return false;
            best = SceneSurface{handle_of(placed), surface};
            return true;
        });
    return best;
}

class SolidScene::SeamSearch {
  public:
    SeamSearch(const SolidScene &scene, const Ray3 &ray, float reach, const std::optional<Met> &hit)
        : scene_(scene), ray_(ray), hit_(hit ? hit->placed : nullptr), limit_(hit ? hit->distance : reach),
          room_(path_rounding * largest(ray.origin)), side_(any_across(ray.direction)),
          other_(cross(ray.direction, side_)) {}

    bool lands_on_a_shared_face(float first_side) const {
        if (!hit_)
            return false;
        const Vec3 at = ray_.origin + ray_.direction * limit_;
        const SurfacePoint own = nearest_surface(solid(*hit_), at);
        const float toward = -dot(ray_.direction, own.normal);
        const auto same_face = [&](const SurfacePoint &other) {
            return other.kind == SurfaceKind::face && dot(other.normal, own.normal) > same_way;
        };
        const Vec3 under = at - own.normal * (seam_room * tolerance(*hit_));
        if (!same_face(own) || !(toward > moving_away) || !same_face(nearest_surface(solid(*hit_), under)))
            return false;
        bool shared = true;
        visit_along(ray_.origin, first_side, limit_, [&](const Placed &placed, const Path &path) {
            const auto along = shared ? side_from(placed, path) : std::nullopt;
            if (!along)
                return false;
            const float room = tolerance(placed);
            const SurfacePoint other = nearest_surface(solid(placed), at);
            shared = *along >= limit_ - seam_room * room / toward && same_face(other) &&
                     same_face(nearest_surface(solid(placed), under)) &&
                     std::abs(other.distance) <= at_surface * room;
            return false;
        });
        return shared;
    }

    std::optional<Met> run() const {
        float place = 0;
        bool leaving = true;
        for (bool skipped = false; place < limit_ || (hit_ && place == limit_);) {
            const Sides sides = sides_at(place);
            float next = sides.next;
            if (sides.count >= 2) {
                Closings closings;
                const auto open = open_until(place, sides.tolerance, closings);
                auto free = open;
                if (!open) {
                    const auto met = stop(place, sides.tolerance, closings, skipped);
                    const float step = place + leaving_step * sides.tolerance;
                    if (met && leaving && met->distance <= step)
                        free = free_beside(place, sides.tolerance);
                    if (!free)
                        return met;
                    free = std::min(sides.next, place == 0 ? step : *free);
                }
                leaving = !open && place == 0;
                skipped = *free > place + sides.tolerance;
                if (skipped)
                    next = *free;
            } else {
                leaving = skipped = false;
            }
            place = next;
        }
        return std::nullopt;
    }

  private:
    struct Sides {
        int count{};
        float tolerance{}, next{unbounded};
    };
    struct Entry {
        const Placed *placed{};
        float along{}, distance{}, toward{}, height{};
        Vec3 point{}, normal{};
        SurfaceKind kind{};
        float height_at(float further) const { return height - toward * further; }
    };
    struct Closing {
        float ahead{-unbounded}, toward{};
        Entry entry{};
    };
    enum class Trust { covered, edge, open };
    using Closings = std::array<Closing, ring_count>;

    const Solid &solid(const Placed &placed) const { return *scene_.slots_[placed.slot].solid; }
    float tolerance(const Placed &placed) const { return std::max(placed.rounding, room_); }

    bool convex(const Placed &placed) const { return std::holds_alternative<Block>(solid(placed).shape()); }

    template <class Visit> void visit_along(Vec3 origin, float start, const float &end, Visit visit) const {
        scene_.strips_.visit(
            scene_.placed_.size(), [&] { return area_along(origin, ray_.direction, end, room_); },
            [&](std::size_t index) {
                const Placed &placed = scene_.placed_[index];
                const auto path = part(placed, origin, start, end);
                return path && visit(placed, *path);
            });
    }
    std::optional<Path> part(const Placed &placed, Vec3 origin, float start, float end) const {
        if (overflows(placed.bounds))
            return std::nullopt;
        return clipped({origin, ray_.direction, start, end}, grown(placed.bounds, room_));
    }

    Vec3 aside_at(int i) const {
        const float angle = 2 * std::numbers::pi_v<float> * static_cast<float>(i * ring_stride) / ring_count;
        return side_ * kinetra::cos(angle) + other_ * kinetra::sin(angle);
    }
    bool leaves(const Placed &placed, Vec3 from) const {
        const Vec3 ahead = from + ray_.direction * (seam_room * tolerance(placed));
        return dot(ray_.direction, nearest_surface(solid(placed), ahead).normal) > moving_away;
    }
    bool nears_another(float place, float widest) const {
        const Vec3 from = ray_.origin + ray_.direction * place;
        const float close = (ring_radii.back() + seam_room) * widest;
        bool found = false;
        visit_along(ray_.origin, place, limit_, [&](const Placed &placed, const Path &path) {
            if (found || nearest_surface(solid(placed), from).distance > close)
                return false;
            const auto along = side_from(placed, path);
            found = along && *along > place + tolerance(placed);
            return false;
        });
        return found;
    }
    std::optional<float> free_beside(float place, float widest) const {
        std::optional<float> free;
        if (nears_another(place, widest))
            return free;
        const float beyond = place + (1 + same_place) * seam_room * widest;
        for (int i = 0; i < ring_count && free != limit_; ++i)
            if (stays_clear(place, widest, aside_at(i) + ray_.direction * seam_room))
                free = std::max(free.value_or(0), free_until(aside_at(i) * same_place * widest, beyond));
        return free;
    }
    bool stays_clear(float place, float widest, Vec3 off) const {
        const Vec3 from = ray_.origin + ray_.direction * place;
        bool clear = true;
        visit_along(ray_.origin, place, limit_, [&](const Placed &placed, const Path &path) {
            const float room = tolerance(placed);
            const auto along = clear ? side_from(placed, path) : std::nullopt;
            if (!along || *along > place + room)
                return false;
            for (const float further : leaving_steps)
                for (const float share : off_shares) {
                    const Vec3 beside_it = from + (ray_.direction * further + off * share) * room;
                    const SurfacePoint near = nearest_surface(solid(placed), beside_it);
                    if (near.distance < at_surface * share * room ||
                        dot(ray_.direction, near.normal) < -grazing)
                        return clear = false;
                }
            return false;
        });
        return clear &&
               !covered(from + (ray_.direction * seam_room + off * same_place) * widest, at_surface * widest);
    }
    bool goes_in(const Placed &placed, Vec3 from) const {
        const SurfacePoint near = nearest_surface(solid(placed), from);
        return near.distance <= at_surface * tolerance(placed) &&
               dot(ray_.direction, near.normal) < -moving_away;
    }
    std::optional<float> side_from(const Placed &placed, const Path &path) const {
        return beside_along(solid(placed), path, tolerance(placed),
                            nearest_surface(solid(placed), path.at(path.start)));
    }
    bool is_side(const Placed &placed, float place) const {
        const auto path = part(placed, ray_.origin, place, limit_);
        const auto along = path ? side_from(placed, *path) : std::nullopt;
        return along && *along <= place + tolerance(placed);
    }
    Sides sides_at(float place) const {
        Sides sides;
        visit_along(ray_.origin, place, limit_, [&](const Placed &placed, const Path &path) {
            const auto along = side_from(placed, path);
            if (along && *along <= place + tolerance(placed)) {
                ++sides.count;
                sides.tolerance = std::max(sides.tolerance, tolerance(placed));
            } else if (along) {
                sides.next = std::min(sides.next, *along);
            }
            return false;
        });
        return sides;
    }

    std::optional<float> touch(const Placed &placed, const Path &path) const {
        const float room = tolerance(placed);
        const Vec3 start = path.at(path.start);
        const SurfacePoint first = nearest_surface(solid(placed), start);
        const bool meets = first.distance <= at_surface * room;
        if (meets && (first.distance < -room / 2 || path.start > 0 || !leaves(placed, start)))
            return path.start;
        return meets && !convex(placed)
                   ? touch_again(placed, path)
                   : touch_from(solid(placed), path, true, meets ? first.distance : just_beside * room, room,
                                first);
    }
    std::optional<float> touch_again(const Placed &placed, Path path) const {
        const float room = tolerance(placed);
        for (float step = seam_room * room;;) {
            path.start += step;
            if (!(path.start < path.end))
                return std::nullopt;
            const SurfacePoint near = nearest_surface(solid(placed), path.at(path.start));
            const float away = dot(ray_.direction, near.normal);
            if (near.distance > just_beside * room)
                return touch_from(solid(placed), path, true, just_beside * room, room, near);
            if (!(away > moving_away))
                return path.start;
            step = (seam_room * room - near.distance) / away;
        }
    }
    float free_until(Vec3 aside, float place) const {
        float free = limit_;
        visit_along(ray_.origin + aside, place, free, [&](const Placed &placed, const Path &path) {
            const auto along = touch(placed, path);
            if (!along || !(*along < free))
                return false;
            free = *along;
            return true;
        });
        return free;
    }
    std::optional<Closing> closed(Vec3 aside, float place, float widest, bool where) const {
        const Vec3 origin = ray_.origin + aside;
        const float deepest = length(aside) + seam_height * widest;
        const float back = std::max(place - passing * length(aside), 0.f);
        std::optional<Closing> closing;
        std::optional<Entry> crossed;
        const auto before = [](const Entry &a, const Entry &b) {
            return std::tuple{a.along, !(a.toward > grazing), a.distance} <
                   std::tuple{b.along, !(b.toward > grazing), b.distance};
        };
        const auto surface_at = [&](const Placed &placed, float along) {
            const Vec3 point = origin + ray_.direction * along;
            const SurfacePoint surface = nearest_surface(solid(placed), point);
            const float toward = -dot(ray_.direction, surface.normal);
            const float height = surface.distance - dot(aside, surface.normal) + toward * (along - place);
            return Entry{&placed, along, surface.distance, toward,
                         height,  point, surface.normal,   surface.kind};
        };
        const auto close = [&](const Entry &entry, float ahead) {
            if (!closing)
                closing = Closing{ahead, entry.toward, entry};
            if (ahead < closing->ahead) {
                closing->ahead = ahead;
                closing->toward = entry.toward;
            }
            if (before(entry, closing->entry))
                closing->entry = entry;
        };
        const auto enters = [&](const Placed &placed, float along) {
            const Entry next = surface_at(placed, along);
            const float highest = next.kind == SurfaceKind::smooth ? smooth_height : seam_height;
            if (next.height > highest * widest || next.height < -deepest)
                return false;
            const bool plain = next.toward > grazing && std::abs(next.height) > at_surface * widest;
            close(next, plain ? std::min(next.height / next.toward, along - place) : 0);
            return true;
        };
        visit_along(origin, 0, unbounded, [&](const Placed &placed, const Path &path) {
            if (closing && (!where || (closing->ahead <= 0 && path.start > place)))
                return false;
            const bool side = path.start <= place && is_side(placed, place);
            if (path.end < place && !side)
                return false;
            const auto first = touch(placed, path);
            if (!first) {
                if (where && place == 0 && goes_in(placed, origin))
                    if (const Entry entry = surface_at(placed, -seam_room * widest);
                        (!crossed || before(entry, *crossed)) &&
                        trust_in(entry, place, widest) != Trust::covered)
                        crossed = entry;
                return false;
            }
            if (*first > 0 && (*first > place || side) && enters(placed, *first))
                return false;
            if (*first > place)
                return false;
            const auto rest = part(placed, origin, !side ? place : convex(placed) ? 0 : back, unbounded);
            const auto next = rest ? touch(placed, *rest) : std::nullopt;
            if (next && *next <= place) {
                const Entry here = surface_at(placed, place);
                close(here.distance > at_surface * widest ? here
                                                          : surface_at(placed, place - seam_room * widest),
                      *first > 0 ? 0 : -unbounded);
            } else if (next)
                enters(placed, *next);
            return false;
        });
        if (closing && crossed && before(*crossed, closing->entry))
            closing = Closing{std::min(closing->ahead, 0.f), crossed->toward, *crossed};
        return closing;
    }
    std::optional<float> open_until(float place, float widest, Closings &closings) const {
        for (const float radius : ring_radii)
            for (int i = 0; i < ring_count; ++i) {
                const Vec3 aside = aside_at(i) * radius * widest;
                const auto closing = closed(aside, place, widest, radius == ring_radii[0]);
                if (!closing)
                    return free_until(aside, place);
                if (radius == ring_radii[0])
                    closings[static_cast<std::size_t>(i)] = *closing;
            }
        return std::nullopt;
    }

    bool covered(Vec3 point, float room) const {
        bool found = false;
        scene_.strips_.visit(
            scene_.placed_.size(), [&] { return area_along(point, {}, 0, room); },
            [&](std::size_t index) {
                const Placed &placed = scene_.placed_[index];
                found = found || (gap_to(placed.bounds, point) <= room &&
                                  nearest_surface(solid(placed), point).distance <= room);
                return false;
            });
        return found;
    }
    bool runs_past(const Entry &entry, float place, float widest) const {
        return entry.height < -seam_room * widest * entry.toward &&
               dot(nearest_surface(solid(*entry.placed), ray_.origin + ray_.direction * place).normal,
                   entry.normal) < same_way;
    }
    Trust trust_in(const Entry &entry, float place, float widest) const {
        if (!(entry.toward > grazing) || runs_past(entry, place, widest) ||
            covered(entry.point + entry.normal * (seam_room * widest), at_surface * widest))
            return Trust::covered;
        return entry.kind == SurfaceKind::edge ? Trust::edge : Trust::open;
    }

    std::optional<Met> stop(float place, float widest, const Closings &closings, bool skipped) const {
        const auto share = [&](const Closing &closing, Vec3 normal) {
            return closing.entry.toward > grazing &&
                   std::abs(closing.entry.height) <= smooth_height * widest &&
                   dot(closing.entry.normal, normal) > same_way;
        };
        std::array<Trust, ring_count> trust{};
        std::ranges::transform(closings, trust.begin(), [&](const Closing &closing) {
            return trust_in(closing.entry, place, widest);
        });
        const Trust best = std::ranges::max(trust);
        const auto trusted = [&](const Closing &closing) {
            return trust[static_cast<std::size_t>(&closing - closings.data())] == best;
        };
        const auto rays_into = [&](Vec3 normal) {
            return std::ranges::count_if(
                closings, [&](const Closing &closing) { return trusted(closing) && share(closing, normal); });
        };
        const Vec3 facing =
            std::ranges::max_element(closings, {}, [&](const Closing &closing) {
                return std::tuple{trusted(closing), std::min(rays_into(closing.entry.normal), enough_rays),
                                  closing.entry.toward};
            })->entry.normal;
        const Closing &last = *std::ranges::max_element(closings, {}, [&](const Closing &closing) {
            return std::pair{share(closing, facing), closing.ahead};
        });
        const Entry &entry = last.entry;
        const bool planar = last.ahead > 0 || (skipped && last.ahead < 0 && last.ahead > -unbounded);
        const float distance = planar ? std::max(place + last.ahead, 0.f) : place;
        const float room = !planar                         ? place > 0 ? seam_room * widest : 0
                           : hit_ && is_side(*hit_, place) ? same_place * widest / last.toward
                                                           : widest / last.toward;
        const bool seam = distance + (hit_ ? std::max(room, seam_room * widest) : room) <= limit_;
        const auto known_at_hit = [&] {
            const Vec3 own = nearest_surface(solid(*hit_), ray_.origin + ray_.direction * limit_).normal;
            return dot(own, entry.normal) > same_way || rays_into(own) >= enough_rays;
        };
        if (!seam &&
            (!hit_ || std::abs(entry.height_at(limit_ - place)) > same_place * widest || known_at_hit()))
            return std::nullopt;
        const float at = seam ? distance : limit_, lift = same_place * widest;
        const Vec3 above = ray_.origin + ray_.direction * at + entry.normal * lift;
        const float height = nearest_surface(solid(*entry.placed), above).distance - lift;
        return Met{entry.placed, at, SurfacePoint{height, entry.normal, entry.kind}};
    }

    const SolidScene &scene_;
    Ray3 ray_;
    const Placed *hit_;
    float limit_, room_;
    Vec3 side_, other_;
};

std::optional<SceneHit> SolidScene::first_hit(Vec3 from, Vec3 direction, float reach, float radius) const {
    std::optional<Met> hit;
    float nearest = reach;
    float closest = unbounded, second_closest = unbounded;
    const float from_rounding = path_rounding * largest(from);
    strips_.visit(
        placed_.size(), [&] { return area_along(from, direction, nearest, radius + from_rounding); },
        [&](std::size_t place) {
            const Placed &placed = placed_[place];
            if (overflows(placed.bounds))
                return false;
            const auto path =
                clipped({from, direction, 0, reach}, grown(placed.bounds, radius + from_rounding));
            if (!path || (hit && path->start > nearest))
                return false;
            const float tolerance = std::max(placed.rounding, from_rounding);
            const Solid &solid = *slots_[placed.slot].solid;
            const SurfacePoint first = nearest_surface(solid, path->at(path->start));
            std::optional<float> touch;
            if (radius == 0) {
                const auto ray = ray_touch(solid, *path, tolerance, nearest, first);
                const float along = ray.beside.value_or(unbounded);
                second_closest = std::min(second_closest, std::max(closest, along));
                closest = std::min(closest, along);
                touch = ray.pressed;
            } else {
                touch = touch_along(solid, *path, radius, tolerance, first);
            }
            if (!touch || (hit && !(*touch < nearest)))
                return false;
            hit = Met{&placed, *touch, {}};
            nearest = *touch;
            return true;
        });
    if (second_closest < unbounded && second_closest <= nearest) {
        const SeamSearch search{*this, {from, direction}, reach, hit};
        if (!search.lands_on_a_shared_face(closest))
            if (const auto seam = search.run())
                hit = seam;
    }
    if (!hit)
        return std::nullopt;
    const Vec3 center = from + direction * hit->distance;
    return SceneHit{handle_of(*hit->placed), hit->distance, center,
                    hit->surface ? *hit->surface : nearest_surface(*slots_[hit->placed->slot].solid, center)};
}

std::optional<SceneHit> SolidScene::cast(const Ray3 &ray, float reach) const {
    const float size = largest(ray.direction);
    require(finite(ray.origin) && finite(ray.direction) && size > 0,
            "A ray needs a finite origin and a direction");
    require(reach >= 0, "A ray cannot have a negative reach");
    return first_hit(ray.origin, normalized(ray.direction / size), reach, 0);
}

std::optional<SceneHit> SolidScene::sweep(Vec3 from, Vec3 to, float radius) const {
    require(finite(from) && finite(to), "A swept ball needs a finite start and end");
    require(std::isfinite(radius) && radius >= 0, "A swept ball needs a radius that is not negative");
    const Vec3 half = to / 2 - from / 2;
    const float size = largest(half);
    if (!(size > 0))
        return first_hit(from, {}, 0, radius);
    return first_hit(from, normalized(half / size), length(half / size) * size * 2, radius);
}

}
