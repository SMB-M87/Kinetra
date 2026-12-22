#include <kinetra/simulation/solid3.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {

constexpr float pi = std::numbers::pi_v<float>;
constexpr float unbounded = std::numeric_limits<float>::infinity();
constexpr float touching = 1e-6f;

void require(bool valid, const char *message) {
    if (!valid)
        throw std::invalid_argument(message);
}
bool positive(float value) {
    return std::isfinite(value) && value > 0;
}

struct Exact3 {
    double x{}, y{}, z{};
    explicit Exact3(Vec3 v) : x(v.x), y(v.y), z(v.z) {}
    Exact3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
    Exact3 operator-(Exact3 v) const { return {x - v.x, y - v.y, z - v.z}; }
    Exact3 operator+(Exact3 v) const { return {x + v.x, y + v.y, z + v.z}; }
    Exact3 operator*(double s) const { return {x * s, y * s, z * s}; }
};
double dot(Exact3 a, Exact3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
Exact3 cross(Exact3 a, Exact3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
double length(Exact3 v) {
    return std::sqrt(dot(v, v));
}

struct HullPlane {
    Exact3 normal;
    unsigned corners;
};

std::optional<HullPlane> hull_plane(std::span<const Vec3> corners, std::size_t i, std::size_t j,
                                    std::size_t k, double tolerance) {
    const Exact3 a{corners[i]}, ab = Exact3{corners[j]} - a, ac = Exact3{corners[k]} - a;
    const Exact3 across = cross(ab, ac);
    const double size = length(across);
    if (size <= tolerance * std::max(length(ab), length(ac)))
        return std::nullopt;
    Exact3 normal = across * (1 / size);
    bool above = false, below = false;
    unsigned members = 0;
    for (std::size_t c = 0; c < corners.size(); ++c) {
        const double height = dot(Exact3{corners[c]} - a, normal);
        if (std::abs(height) <= tolerance)
            members |= 1u << c;
        else
            (height > 0 ? above : below) = true;
    }
    if (above == below)
        return std::nullopt;
    return HullPlane{above ? normal * -1 : normal, members};
}

Block::Face hull_face(std::span<const Vec3> corners, const HullPlane &plane) {
    Block::Face face;
    Exact3 center{0, 0, 0};
    for (std::size_t c = 0; c < corners.size(); ++c)
        if (plane.corners & (1u << c)) {
            face.loop[face.count++] = static_cast<std::uint8_t>(c);
            center = center + Exact3{corners[c]};
        }
    center = center * (1. / face.count);
    const Exact3 first = Exact3{corners[face.loop[0]]} - center, second = cross(plane.normal, first);
    const auto turn = [&](std::uint8_t c) {
        const Exact3 arm = Exact3{corners[c]} - center;
        const double angle = std::atan2(dot(arm, second), dot(arm, first));
        return angle < 0 ? angle + 2 * std::numbers::pi : angle;
    };
    for (std::size_t sorted = 2; sorted < face.count; ++sorted)
        for (std::size_t i = sorted; i > 1 && turn(face.loop[i]) < turn(face.loop[i - 1]); --i)
            std::swap(face.loop[i], face.loop[i - 1]);
    Exact3 area{0, 0, 0};
    for (std::size_t i = 0; i < face.count; ++i)
        area = area + cross(Exact3{corners[face.loop[i]]} - center,
                            Exact3{corners[face.loop[(i + 1) % face.count]]} - center);
    const double size = length(area);
    face.normal = {static_cast<float>(area.x / size), static_cast<float>(area.y / size),
                   static_cast<float>(area.z / size)};
    return face;
}

int edge_uses(std::span<const Block::Face> faces, std::size_t start, std::size_t end) {
    int uses = 0;
    for (const auto &face : faces)
        for (std::size_t i = 0; i < face.count; ++i)
            uses += face.loop[i] == start && face.loop[(i + 1) % face.count] == end;
    return uses;
}

bool closed_hull(std::span<const Block::Face> faces, std::size_t corners) {
    std::size_t edges = 0;
    for (std::size_t c = 0; c < corners; ++c) {
        std::size_t around = 0;
        for (const auto &face : faces)
            around += std::ranges::count(face.corners(), c) == 1;
        if (around < 3)
            return false;
    }
    for (const auto &face : faces)
        for (std::size_t i = 0; i < face.count; ++i, ++edges) {
            const std::size_t start = face.loop[i], end = face.loop[(i + 1) % face.count];
            if (edge_uses(faces, start, end) != 1 || edge_uses(faces, end, start) != 1)
                return false;
        }
    return corners + faces.size() == edges / 2 + 2;
}

Vec3 nearest_on_segment(Vec3 point, Vec3 start, Vec3 end) {
    const Vec3 along = end - start;
    const float squared = dot(along, along), t = dot(point - start, along);
    return !(t > 0) ? start : t >= squared ? end : start + along * (t / squared);
}

struct Candidate {
    float distance{unbounded};
    Vec3 point{}, normal{};
    bool interior{};
};

Candidate nearest_on_polygon(Vec3 point, std::span<const Vec3> corners, Vec3 normal, float slack = 0) {
    const float height = dot(point - corners[0], normal);
    bool over = true;
    for (std::size_t i = 0; i < corners.size() && over; ++i) {
        const Vec3 start = corners[i], side = corners[(i + 1) % corners.size()] - start;
        over = dot(cross(normal, side), point - start) >= -slack * length(side);
    }
    if (over)
        return {std::abs(height), point - normal * height, normal, true};
    Candidate best{.normal = normal};
    for (std::size_t i = 0; i < corners.size(); ++i) {
        const Vec3 on = nearest_on_segment(point, corners[i], corners[(i + 1) % corners.size()]);
        if (const float away = length(point - on); i == 0 || away < best.distance) {
            best.distance = away;
            best.point = on;
        }
    }
    return best;
}

Vec3 outward(const Candidate &nearest, Vec3 point, bool inside) {
    if (nearest.interior || nearest.distance <= touching)
        return nearest.normal;
    return normalized(inside ? nearest.point - point : point - nearest.point);
}

SurfacePoint nearest_local(const Block &block, Vec3 point) {
    const auto corners = block.corners();
    float highest = -unbounded;
    Vec3 inside_normal{};
    for (const auto &face : block.faces())
        if (const float height = dot(point - corners[face.loop[0]], face.normal); height > highest) {
            highest = height;
            inside_normal = face.normal;
        }
    if (highest <= 0)
        return {highest, inside_normal, SurfaceKind::face};
    Candidate best;
    for (const auto &face : block.faces()) {
        if (!(dot(point - corners[face.loop[0]], face.normal) > 0))
            continue;
        std::array<Vec3, Block::corner_capacity> loop{};
        for (std::size_t i = 0; i < face.count; ++i)
            loop[i] = corners[face.loop[i]];
        const auto found = nearest_on_polygon(point, {loop.data(), face.count}, face.normal);
        if (found.distance < best.distance)
            best = found;
    }
    return {best.distance, outward(best, point, false),
            best.interior ? SurfaceKind::face : SurfaceKind::edge};
}

SurfacePoint nearest_on_box(Vec3 point, Vec3 low, Vec3 high) {
    const auto side = [](float value, float least, float most) {
        const float under = least - value, over = value - most;
        return under > over ? std::pair{under, -1.f} : std::pair{over, 1.f};
    };
    const auto [x, x_sign] = side(point.x, low.x, high.x);
    const auto [y, y_sign] = side(point.y, low.y, high.y);
    const auto [z, z_sign] = side(point.z, low.z, high.z);
    if ((x > 0) + (y > 0) + (z > 0) > 1) {
        const Vec3 away{std::max(x, 0.f) * x_sign, std::max(y, 0.f) * y_sign, std::max(z, 0.f) * z_sign};
        return {length(away), normalized(away), SurfaceKind::edge};
    }
    if (z >= x && z >= y)
        return {z, {0, 0, z_sign}, SurfaceKind::face};
    return x >= y ? SurfacePoint{x, {x_sign, 0, 0}, SurfaceKind::face}
                  : SurfacePoint{y, {0, y_sign, 0}, SurfaceKind::face};
}

SurfacePoint nearest_local(const Basin &basin, Vec3 point) {
    const auto &size = basin.size();
    const Vec2 flat = size.flat_half_extents, slab = size.slab_half_extents;
    const float radius = size.radius;
    const Vec2 center{std::clamp(point.x, -flat.x, flat.x), std::clamp(point.y, -flat.y, flat.y)};
    const Vec2 aside{point.x - center.x, point.y - center.y};
    const float beside = length(aside);
    const bool over_slab = std::abs(point.x) <= slab.x && std::abs(point.y) <= slab.y;
    const SurfacePoint outer =
        nearest_on_box(point, {-slab.x, -slab.y, -size.slab_depth}, {slab.x, slab.y, 0});
    if (!over_slab || point.z < -size.slab_depth || (point.z >= 0 && beside >= radius))
        return outer;

    if (point.z < 0) {
        const Vec3 arm{aside.x, aside.y, point.z};
        const float from_center = length(arm);
        const SurfacePoint bowl{radius - from_center,
                                from_center > touching ? -arm / from_center : Vec3{0, 0, 1},
                                SurfaceKind::smooth};
        if (from_center <= radius)
            return bowl;
        SurfacePoint shell = outer;
        if (beside < radius && shell.normal.z > 0) {
            const float side_x = std::abs(point.x) - slab.x, side_y = std::abs(point.y) - slab.y,
                        under = -size.slab_depth - point.z;
            shell = {under, {0, 0, -1}, SurfaceKind::face};
            if (side_x > shell.distance)
                shell = {side_x, {std::copysign(1.f, point.x), 0, 0}, SurfaceKind::face};
            if (side_y > shell.distance)
                shell = {side_y, {0, std::copysign(1.f, point.y), 0}, SurfaceKind::face};
        }
        return bowl.distance >= shell.distance ? bowl : shell;
    }

    const float room_x = flat.x - std::abs(point.x), room_y = flat.y - std::abs(point.y);
    const bool over_flat = beside <= touching;
    Vec2 to_rim{};
    if (!over_flat)
        to_rim = aside * ((radius - beside) / beside);
    else if (room_x <= room_y)
        to_rim = {std::copysign(room_x + radius, point.x), 0};
    else
        to_rim = {0, std::copysign(room_y + radius, point.y)};
    const Vec3 from_rim{-to_rim.x, -to_rim.y, point.z};
    const float rim = length(from_rim);
    if (over_flat && point.z + radius <= rim)
        return {point.z + radius, {0, 0, 1}, SurfaceKind::smooth};
    return {rim, rim > touching ? normalized(from_rim) : Vec3{0, 0, 1}, SurfaceKind::edge};
}

struct ProfilePoint {
    float distance{unbounded};
    Vec2 normal{};
    SurfaceKind kind{SurfaceKind::face};
};

ProfilePoint nearest_on_line(Vec2 point, Vec2 start, Vec2 end, Vec2 normal, bool inside) {
    const Vec2 along = end - start;
    const float squared = dot(along, along), t = dot(point - start, along);
    if (t > 0 && t < squared) {
        const float height = dot(point - start, normal);
        return {height < 0 && !inside ? unbounded : std::abs(height), normal, SurfaceKind::face};
    }
    const Vec2 away = point - (t > 0 ? end : start);
    const float distance = length(away);
    return {distance, distance > touching ? away * ((inside ? -1 : 1) / distance) : normal,
            SurfaceKind::edge};
}

ProfilePoint nearest_on_profile(const Curve &curve, Vec2 point) {
    const auto &size = curve.size();
    const Vec2 center{0, curve.foot() + size.radius};
    const Vec2 arm = point - center;
    const float from_center = length(arm);
    const bool inside = point.x >= 0 && point.x <= curve.run() && point.y >= 0 && point.y <= size.height &&
                        from_center >= size.radius;
    if (curve.foot() == 0 && !inside && length(point) <= touching)
        return {length(point), {0, 1}, SurfaceKind::smooth};
    const Vec2 lip{curve.run(), size.height}, back{curve.run(), 0};
    ProfilePoint best = nearest_on_line(point, back, lip, {1, 0}, inside);
    const auto consider = [&](const ProfilePoint &found) {
        if (found.distance < best.distance)
            best = found;
    };
    consider(nearest_on_line(point, {0, 0}, back, {0, -1}, inside));
    if (curve.foot() > 0)
        consider(nearest_on_line(point, {0, 0}, {0, curve.foot()}, {-1, 0}, inside));
    if (from_center <= touching) {
        const float middle = size.arc / 2;
        consider(
            {size.radius - from_center, {-kinetra::sin(middle), kinetra::cos(middle)}, SurfaceKind::smooth});
    } else if ((inside || from_center <= size.radius) && arm.x >= 0 && cross(arm, lip - center) >= 0) {
        const ProfilePoint hollow{std::abs(size.radius - from_center), arm / -from_center,
                                  SurfaceKind::smooth};
        if (hollow.distance <= best.distance)
            best = hollow;
    }
    if (inside)
        best.distance = -best.distance;
    return best;
}

SurfacePoint nearest_local(const Curve &curve, Vec3 point) {
    const auto profile = nearest_on_profile(curve, {point.x, point.z});
    const float beside = std::abs(point.y) - curve.size().width / 2;
    const float side = std::copysign(1.f, point.y);
    if (profile.distance > 0 && beside > 0) {
        const Vec3 away{profile.normal.x * profile.distance, side * beside,
                        profile.normal.y * profile.distance};
        return {length(away), normalized(away), SurfaceKind::edge};
    }
    if (profile.distance >= beside)
        return {profile.distance, {profile.normal.x, 0, profile.normal.y}, profile.kind};
    return {beside, {0, side, 0}, SurfaceKind::face};
}

SlideEdgePoint tube_line_at(const Tube &tube, float along) {
    const float bend = tube.size().bend;
    if (!(bend > 0))
        return {{along, 0, 0}, {1, 0, 0}};
    const float angle = along / bend, sine = kinetra::sin(angle), cosine = kinetra::cos(angle);
    const float half = kinetra::sin(angle / 2);
    return {{bend * sine, 2 * bend * half * half, 0}, {cosine, sine, 0}};
}

struct LinePoint {
    float along{};
    Vec3 point{};
};

LinePoint nearest_on_tube_line(const Tube &tube, Vec3 point) {
    const auto &size = tube.size();
    if (!(size.bend > 0)) {
        const float along = std::clamp(point.x, 0.f, size.length);
        return {along, {along, 0, 0}};
    }
    const Vec2 arm{point.x, point.y - size.bend};
    const float beside = length(arm);
    const float turned = beside > touching ? kinetra::atan2(arm.x, -arm.y) : 0;
    const float angle = turned < 0 ? turned + 2 * pi : turned;
    if (tube.closed() || angle * size.bend <= size.length) {
        const Vec2 on = beside > touching ? arm * (size.bend / beside) : Vec2{0, -size.bend};
        return {std::min(angle * size.bend, size.length), {on.x, on.y + size.bend, 0}};
    }
    const Vec3 end = tube_line_at(tube, size.length).point;
    return length(point) <= length(point - end) ? LinePoint{0, {}} : LinePoint{size.length, end};
}

SurfacePoint nearest_local(const Tube &tube, Vec3 point) {
    const Vec3 away = point - nearest_on_tube_line(tube, point).point;
    const float from_line = length(away);
    return {from_line - tube.size().radius, from_line > touching ? away / from_line : Vec3{0, 0, 1},
            SurfaceKind::smooth};
}

std::size_t cell_of(float value, std::span<const float> lines) {
    const auto above = std::upper_bound(lines.begin() + 1, lines.end() - 1, value);
    return static_cast<std::size_t>(above - lines.begin()) - 1;
}

float gap_to_cell(float value, std::span<const float> lines, std::size_t cell) {
    return std::max({lines[cell] - value, value - lines[cell + 1], 0.f});
}

template <class Visit>
void outward_from(float value, std::span<const float> lines, const float &reach, Visit visit) {
    const std::size_t cells = lines.size() - 1, first = cell_of(value, lines);
    for (std::size_t cell = first; cell < cells && gap_to_cell(value, lines, cell) <= reach; ++cell)
        visit(cell);
    for (std::size_t cell = first; cell > 0 && gap_to_cell(value, lines, cell - 1) <= reach; --cell)
        visit(cell - 1);
}

struct FieldSearch {
    const Field &field;
    Vec3 point;
    Aabb bounds;
    Candidate best{};
    SurfaceKind kind{SurfaceKind::smooth};
    float rounding = 2.5e-7f * std::max({std::abs(bounds.min.x), std::abs(bounds.min.y),
                                         std::abs(bounds.max.x), std::abs(bounds.max.y), std::abs(point.z)});

    bool on_border(Vec3 on) const {
        return on.x <= bounds.min.x || on.y <= bounds.min.y || on.x >= bounds.max.x || on.y >= bounds.max.y;
    }
    void top(const std::array<Vec3, 3> &corners) {
        const Vec3 normal = normalized(cross(corners[1] - corners[0], corners[2] - corners[0]));
        const auto found = nearest_on_polygon(point, corners, normal, rounding);
        if (found.distance < best.distance) {
            best = found;
            kind = !found.interior && on_border(found.point) ? SurfaceKind::edge : SurfaceKind::smooth;
        }
    }
    void cell(std::size_t column, std::size_t row) {
        const Vec3 a = field.corner(column, row), b = field.corner(column + 1, row),
                   c = field.corner(column + 1, row + 1), d = field.corner(column, row + 1);
        const float x = std::max({a.x - point.x, point.x - b.x, 0.f});
        const float y = std::max({a.y - point.y, point.y - d.y, 0.f});
        const float z = std::max(
            {std::min({a.z, b.z, c.z, d.z}) - point.z, point.z - std::max({a.z, b.z, c.z, d.z}), 0.f});
        if (length(Vec3{x, y, z}) > best.distance)
            return;
        top({a, b, c});
        top({a, c, d});
    }
    void tops() {
        const auto &grid = field.grid();
        outward_from(point.y, grid.y, best.distance, [&](std::size_t row) {
            outward_from(point.x, grid.x, best.distance, [&](std::size_t column) { cell(column, row); });
        });
    }
    void flat(std::span<const Vec3> corners, Vec3 normal) {
        const auto found = nearest_on_polygon(point, corners, normal);
        if (found.distance < best.distance) {
            best = found;
            kind = found.interior ? SurfaceKind::face : SurfaceKind::edge;
        }
    }
    void wall(Vec3 start, Vec3 end, Vec3 normal) {
        const float bottom = field.grid().bottom;
        flat(std::array{Vec3{start.x, start.y, bottom}, Vec3{end.x, end.y, bottom}, end, start}, normal);
    }
    void walls() {
        const std::size_t columns = field.grid().x.size() - 1, rows = field.grid().y.size() - 1;
        const Vec2 low = bounds.min, high = bounds.max;
        const auto within = [&](float gap) { return std::abs(gap) < best.distance; };
        for (std::size_t c = 0; c < columns && within(point.y - low.y); ++c)
            wall(field.corner(c, 0), field.corner(c + 1, 0), {0, -1, 0});
        for (std::size_t c = 0; c < columns && within(point.y - high.y); ++c)
            wall(field.corner(c + 1, rows), field.corner(c, rows), {0, 1, 0});
        for (std::size_t r = 0; r < rows && within(point.x - low.x); ++r)
            wall(field.corner(0, r + 1), field.corner(0, r), {-1, 0, 0});
        for (std::size_t r = 0; r < rows && within(point.x - high.x); ++r)
            wall(field.corner(columns, r), field.corner(columns, r + 1), {1, 0, 0});
        const float z = field.grid().bottom;
        if (!within(point.z - z))
            return;
        flat(std::array{Vec3{low.x, low.y, z}, Vec3{low.x, high.y, z}, Vec3{high.x, high.y, z},
                        Vec3{high.x, low.y, z}},
             {0, 0, -1});
    }
};

SurfacePoint nearest_local(const Field &field, Vec3 point) {
    FieldSearch search{.field = field, .point = point, .bounds = field.bounds()};
    search.tops();
    search.walls();
    const Vec2 low = search.bounds.min, high = search.bounds.max;
    const bool inside = point.x >= low.x && point.x <= high.x && point.y >= low.y && point.y <= high.y &&
                        point.z >= field.grid().bottom && point.z <= field.height_at({point.x, point.y});
    return {inside ? -search.best.distance : search.best.distance, outward(search.best, point, inside),
            search.kind};
}

SlideEdgePoint local_slide_edge_at(const Solid &solid, std::size_t edge, float along) {
    if (const auto *tube = std::get_if<Tube>(&solid.shape()))
        return tube_line_at(*tube, along);
    const auto &block = std::get<Block>(solid.shape());
    const auto pair = block.slide_edges()[edge];
    const Vec3 start = block.corners()[pair.start], direction = normalized(block.corners()[pair.end] - start);
    return {start + direction * along, direction};
}

SlideEdgePoint in_world(const Solid &solid, SlideEdgePoint local) {
    return {to_world(solid.pose(), local.point), rotated(local.direction, solid.pose().rotation)};
}

}

Block::Block(std::span<const Vec3> corners, std::span<const CornerPair> slide_edges) {
    require(corners.size() >= 4 && corners.size() <= corner_capacity, "A block needs four to eight corners");
    require(std::ranges::all_of(corners, [](Vec3 corner) { return finite(corner); }),
            "A block needs finite corners");
    std::ranges::copy(corners, corners_.begin());
    corner_count_ = corners.size();
    double extent = 0, reach = 0;
    for (const Vec3 corner : corners) {
        extent = std::max(extent, length(Exact3{corner} - Exact3{corners[0]}));
        reach = std::max(reach, length(Exact3{corner}));
    }
    const double tolerance = std::max(1e-5 * extent, 4e-7 * reach);

    std::vector<HullPlane> planes;
    for (std::size_t i = 0; i < corners.size(); ++i)
        for (std::size_t j = i + 1; j < corners.size(); ++j)
            for (std::size_t k = j + 1; k < corners.size(); ++k) {
                const auto plane = hull_plane(corners, i, j, k, tolerance);
                if (!plane || std::ranges::any_of(planes, [&](const HullPlane &known) {
                        return (known.corners & plane->corners) == plane->corners;
                    }))
                    continue;
                std::erase_if(planes, [&](const HullPlane &known) {
                    return (known.corners & plane->corners) == known.corners;
                });
                planes.push_back(*plane);
            }
    constexpr const char *not_convex = "A block needs corners that are the corners of a convex solid";
    require(planes.size() >= 4 && planes.size() <= face_capacity, not_convex);
    for (const auto &plane : planes)
        faces_[face_count_++] = hull_face(corners, plane);
    require(closed_hull(faces(), corner_count_), not_convex);

    for (const auto pair : slide_edges)
        require(pair.start != pair.end && edge_uses(faces(), pair.start, pair.end) == 1,
                "A block's slide edge needs two corners that share an edge");
    slide_edges_.assign(slide_edges.begin(), slide_edges.end());
}

Block box_block(Vec3 half) {
    require(positive(half.x) && positive(half.y) && positive(half.z), "A box needs positive half extents");
    return Block{std::array{Vec3{-half.x, -half.y, -half.z}, Vec3{half.x, -half.y, -half.z},
                            Vec3{half.x, half.y, -half.z}, Vec3{-half.x, half.y, -half.z},
                            Vec3{-half.x, -half.y, half.z}, Vec3{half.x, -half.y, half.z},
                            Vec3{half.x, half.y, half.z}, Vec3{-half.x, half.y, half.z}}};
}

Basin::Basin(const BasinSize &size) : size_(size) {
    const Vec2 flat = size.flat_half_extents, slab = size.slab_half_extents;
    require(positive(size.radius), "A basin needs a positive radius");
    require(finite(flat) && flat.x >= 0 && flat.y >= 0, "A basin's flat cannot be negative");
    require(finite(slab) && slab.x > flat.x + size.radius && slab.y > flat.y + size.radius,
            "A basin's slab needs a deck on every side of the bowl");
    require(std::isfinite(size.slab_depth) && size.slab_depth > size.radius,
            "A basin's slab needs to be deeper than the bowl");
}

float arc_to_height(float radius, float height) {
    require(positive(radius) && positive(height) && height <= radius,
            "A curve's height needs to be positive and at most its radius");
    return 2 * kinetra::asin(std::sqrt(height / (2 * radius)));
}

Curve::Curve(const CurveSize &size) : size_(size) {
    require(positive(size.radius) && positive(size.height) && positive(size.width),
            "A curve needs a positive radius, height and width");
    constexpr float rounding = 1e-6f;
    require(positive(size.arc) && size.arc <= pi / 2 + rounding,
            "A curve's arc needs to be at most a quarter");
    size_.arc = std::min(size.arc, pi / 2);
    const float half = kinetra::sin(size_.arc / 2),
                climb = std::min(2 * size.radius * half * half, size.radius);
    foot_ = size.height - climb;
    require(foot_ >= -8 * rounding * size.radius, "A curve cannot climb higher than its height");
    if (foot_ <= 8 * rounding * size.radius)
        foot_ = 0;
    size_.height = foot_ + climb;
    run_ = size.radius * kinetra::sin(size_.arc);
}

Tube::Tube(const TubeSize &size) : size_(size) {
    require(positive(size.radius) && positive(size.length), "A tube needs a positive radius and length");
    require(std::isfinite(size.bend) && (size.bend == 0 || size.bend > size.radius),
            "A tube's bend needs to be zero or wider than the tube");
    if (size.bend == 0)
        return;
    const float ring = 2 * pi * size.bend;
    constexpr float rounding = 1e-5f;
    require(size.length <= ring * (1 + rounding), "A bent tube cannot be longer than one turn");
    closed_ = size.length >= ring * (1 - rounding);
    if (closed_)
        size_.length = ring;
    const float ends_apart = 2 * size.bend * kinetra::sin(size.length / (2 * size.bend));
    require(closed_ || size.length <= pi * size.bend || ends_apart > 2 * size.radius,
            "A bent tube's ends cannot run into each other unless they close the ring");
}

std::vector<float> even_lines(std::size_t count, float spacing) {
    require(positive(spacing), "Even lines need a positive spacing");
    std::vector<float> lines(count);
    for (std::size_t i = 0; i < count; ++i)
        lines[i] = static_cast<float>(i) * spacing;
    return lines;
}

Field::Field(FieldGrid grid, std::vector<float> heights)
    : grid_(std::move(grid)), heights_(std::move(heights)) {
    for (const auto *lines : {&grid_.x, &grid_.y}) {
        require(lines->size() >= 2, "A field needs at least two lines each way");
        require(std::ranges::all_of(*lines, [](float line) { return std::isfinite(line); }),
                "A field needs finite lines");
        require(std::ranges::adjacent_find(*lines, std::greater_equal{}) == lines->end(),
                "A field needs lines that increase");
    }
    require(heights_.size() / grid_.x.size() == grid_.y.size() && heights_.size() % grid_.x.size() == 0,
            "A field needs one height for each crossing of its lines");
    require(std::isfinite(grid_.bottom), "A field needs a finite bottom");
    require(std::ranges::all_of(heights_,
                                [&](float height) { return std::isfinite(height) && height > grid_.bottom; }),
            "A field needs finite heights above its bottom");
}

Vec3 Field::corner(std::size_t column, std::size_t row) const {
    return {grid_.x[column], grid_.y[row], heights_[row * grid_.x.size() + column]};
}

Aabb Field::bounds() const {
    return {{grid_.x.front(), grid_.y.front()}, {grid_.x.back(), grid_.y.back()}};
}

float Field::height_at(Vec2 local) const {
    const auto [least, most] = bounds();
    const float x = std::clamp(local.x, least.x, most.x), y = std::clamp(local.y, least.y, most.y);
    const std::size_t column = cell_of(x, grid_.x), row = cell_of(y, grid_.y);
    const Vec3 low = corner(column, row), high = corner(column + 1, row + 1);
    const float across = (x - low.x) / (high.x - low.x), up = (y - low.y) / (high.y - low.y);
    if (across >= up) {
        const float beside = corner(column + 1, row).z;
        return low.z + (beside - low.z) * across + (high.z - beside) * up;
    }
    const float beside = corner(column, row + 1).z;
    return low.z + (beside - low.z) * up + (high.z - beside) * across;
}

Solid::Solid(SolidShape shape, const Pose &pose) : shape_(std::move(shape)), pose_(pose) {
    require(finite(pose.position) && finite(pose.rotation), "A solid needs a finite pose");
    require(std::abs(dot(pose.rotation, pose.rotation) - 1) < 1e-3f,
            "A solid needs a rotation of length one");
    pose_.rotation = normalized(pose.rotation);
}

Solid tube_between(Vec3 start, Vec3 end, float radius) {
    require(finite(start) && finite(end), "A tube needs finite ends");
    const Vec3 along = end - start;
    return Solid{Tube{TubeSize{.radius = radius, .length = length(along)}},
                 Pose{start, rotation_between({1, 0, 0}, along)}};
}

SurfacePoint nearest_surface(const Solid &solid, Vec3 point) {
    require(finite(point), "A nearest surface needs a finite point");
    const Vec3 local = to_local(solid.pose(), point);
    SurfacePoint found =
        std::visit([&](const auto &shape) { return nearest_local(shape, local); }, solid.shape());
    found.normal = rotated(found.normal, solid.pose().rotation);
    return found;
}

std::size_t slide_edge_count(const Solid &solid) {
    if (const auto *block = std::get_if<Block>(&solid.shape()))
        return block->slide_edges().size();
    return std::holds_alternative<Tube>(solid.shape()) ? 1 : 0;
}

SlideEdge slide_edge(const Solid &solid, std::size_t edge) {
    if (edge >= slide_edge_count(solid))
        throw std::out_of_range("The solid has no such slide edge");
    if (const auto *tube = std::get_if<Tube>(&solid.shape()))
        return {tube->size().length, tube->size().radius, tube->closed()};
    const auto &block = std::get<Block>(solid.shape());
    const auto pair = block.slide_edges()[edge];
    return {length(block.corners()[pair.end] - block.corners()[pair.start]), 0, false};
}

SlideEdgePoint slide_edge_at(const Solid &solid, std::size_t edge, float along) {
    const auto line = slide_edge(solid, edge);
    require(std::isfinite(along), "A place along a slide edge needs to be finite");
    if (line.closed) {
        along = std::fmod(along, line.length);
        along = along < 0 ? along + line.length : along;
    }
    return in_world(solid, local_slide_edge_at(solid, edge, std::clamp(along, 0.f, line.length)));
}

std::optional<NearestSlideEdge> nearest_slide_edge(const Solid &solid, Vec3 point) {
    require(finite(point), "A nearest slide edge needs a finite point");
    const Vec3 local = to_local(solid.pose(), point);
    std::optional<NearestSlideEdge> best;
    for (std::size_t edge = 0; edge < slide_edge_count(solid); ++edge) {
        const auto line = slide_edge(solid, edge);
        float along{};
        if (const auto *tube = std::get_if<Tube>(&solid.shape())) {
            along = nearest_on_tube_line(*tube, local).along;
        } else {
            const auto start = local_slide_edge_at(solid, edge, 0);
            along = std::clamp(dot(local - start.point, start.direction), 0.f, line.length);
        }
        const auto at = local_slide_edge_at(solid, edge, along);
        const float distance = length(local - at.point) - line.radius;
        if (!best || distance < best->distance)
            best = NearestSlideEdge{edge, along, distance, in_world(solid, at)};
    }
    return best;
}

}
