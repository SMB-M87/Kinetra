#include <kinetra/view/surface_mesh.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <map>
#include <numbers>
#include <optional>
#include <stdexcept>
#include <utility>
#include <variant>

namespace kinetra {
namespace {

constexpr float pi = std::numbers::pi_v<float>;
constexpr std::size_t most_vertices = std::numeric_limits<std::uint16_t>::max();
constexpr const char *too_fine =
    "A mesh is too fine for 16-bit indices: allow more deviation or longer edges";

void require(bool valid, const char *message) {
    if (!valid)
        throw std::invalid_argument(message);
}

struct Spot {
    Vec3 position, normal;
    Vec2 place;
};

Vec2 flat_place(Vec3 position, Vec3 normal) {
    constexpr float nearly_level = 1e-3f;
    const Vec3 level = cross({0, 0, 1}, normal);
    const Vec3 across = length(level) > nearly_level ? normalized(level) : Vec3{1, 0, 0};
    return {dot(position, across), dot(position, cross(normal, across))};
}

Spot flat_spot(Vec3 position, Vec3 normal) {
    return {position, normal, flat_place(position, normal)};
}

bool splits(Vec3 start, Vec3 end, float longest) {
    constexpr float rounding = 1.001f, still_distinct = 1e-6f;
    const Vec3 side = end - start;
    const float size = length(side);
    const bool diagonal = (side.x != 0) + (side.y != 0) + (side.z != 0) > 1;
    if (size <= longest * rounding * (diagonal ? std::numbers::sqrt2_v<float> : 1))
        return false;
    require(size > still_distinct * std::max(length(start), length(end)), too_fine);
    return true;
}

float length_to_split(Vec3 start, Vec3 end, float longest) {
    return splits(start, end, longest) ? length(end - start) : 0;
}

void halve(float start, float end, float longest, std::vector<float> &lines) {
    if (splits({start, 0, 0}, {end, 0, 0}, longest)) {
        const float middle = (start + end) * 0.5f;
        halve(start, middle, longest, lines);
        halve(middle, end, longest, lines);
        return;
    }
    require(lines.size() < most_vertices, too_fine);
    lines.push_back(end);
}

std::vector<float> halved(float start, float end, float longest) {
    std::vector<float> lines{start};
    halve(start, end, longest, lines);
    return lines;
}

class MeshBuilder {
  public:
    void triangle(const Spot &a, const Spot &b, const Spot &c) {
        if (a.position == b.position || b.position == c.position || c.position == a.position)
            return;
        for (const Spot *spot : {&a, &b, &c})
            surface_.mesh.indices.push_back(index_of(*spot));
    }

    template <class SpotAt> void grid(std::size_t rows, std::size_t columns, SpotAt spot_at) {
        for (std::size_t row = 0; row + 1 < rows; ++row)
            for (std::size_t column = 0; column + 1 < columns; ++column) {
                const Spot low = spot_at(row, column), high = spot_at(row + 1, column + 1);
                triangle(low, spot_at(row, column + 1), high);
                triangle(low, high, spot_at(row + 1, column));
            }
    }

    void refined(const Spot &a, const Spot &b, const Spot &c, float longest) {
        const float ab = length_to_split(a.position, b.position, longest),
                    bc = length_to_split(b.position, c.position, longest),
                    ca = length_to_split(c.position, a.position, longest);
        if (ab >= bc && ab >= ca)
            refined_across(a, b, c, longest);
        else if (bc >= ca)
            refined_across(b, c, a, longest);
        else
            refined_across(c, a, b, longest);
    }

    void flat(std::span<const Vec3> loop, Vec3 normal, float longest) {
        const Spot first = flat_spot(loop[0], normal);
        for (std::size_t i = 1; i + 1 < loop.size(); ++i)
            refined(first, flat_spot(loop[i], normal), flat_spot(loop[i + 1], normal), longest);
    }

    void underside(std::span<const Vec3> loop, float longest) {
        constexpr Vec3 down{0, 0, -1};
        Vec3 middle;
        for (const Vec3 corner : loop)
            middle = middle + corner / static_cast<float>(loop.size());
        middle.z = loop[0].z;
        for (std::size_t i = 0; i < loop.size(); ++i)
            rim(flat_spot(middle, down), flat_spot(loop[i], down),
                flat_spot(loop[(i + 1) % loop.size()], down), longest);
    }

    SurfaceMesh take() { return std::move(surface_); }

  private:
    void refined_across(const Spot &start, const Spot &end, const Spot &beside, float longest) {
        if (start.position == end.position || start.position == beside.position ||
            end.position == beside.position)
            return;
        if (!splits(start.position, end.position, longest))
            return triangle(start, end, beside);
        const Vec3 normal = start.normal == end.normal ? start.normal : normalized(start.normal + end.normal);
        const Spot middle{(start.position + end.position) * 0.5f, normal, (start.place + end.place) * 0.5f};
        refined(start, middle, beside, longest);
        refined(middle, end, beside, longest);
    }

    void rim(const Spot &middle, const Spot &start, const Spot &end, float longest) {
        if (start.position == end.position || !splits(start.position, end.position, longest))
            return triangle(middle, start, end);
        const Spot between = flat_spot((start.position + end.position) * 0.5f, start.normal);
        rim(middle, start, between, longest);
        rim(middle, between, end, longest);
    }

    std::uint16_t index_of(const Spot &spot) {
        const auto [position, normal, place] = spot;
        const auto [known, fresh] = indices_.try_emplace(
            {position.x, position.y, position.z, normal.x, normal.y, normal.z, place.x, place.y},
            static_cast<std::uint16_t>(surface_.mesh.vertices.size()));
        if (fresh) {
            require(surface_.mesh.vertices.size() < most_vertices, too_fine);
            surface_.mesh.vertices.push_back({position, normal});
            surface_.places.push_back(place);
        }
        return known->second;
    }

    SurfaceMesh surface_;
    std::map<std::array<float, 8>, std::uint16_t> indices_;
};

std::size_t whole_steps(float steps) {
    require(steps < static_cast<float>(most_vertices), too_fine);
    return std::max<std::size_t>(1, static_cast<std::size_t>(std::ceil(steps)));
}

std::size_t arc_steps(float radius, float arc, const MeshFineness &fineness) {
    const float share = std::min(1.f, fineness.deviation / (2 * radius));
    const float widest = std::min(4 * kinetra::asin(std::sqrt(share)), pi / 2);
    return whole_steps(std::max(arc / widest, arc * radius / fineness.longest_edge));
}

MeshFineness for_two_ways_curved(const MeshFineness &fineness) {
    return {fineness.deviation / 2, fineness.longest_edge};
}

struct ArcStep {
    float angle, sine, cosine;
};

std::vector<ArcStep> arc_from_zero(float arc, std::size_t steps) {
    std::vector<ArcStep> along;
    along.reserve(steps + 1);
    for (std::size_t i = 0; i <= steps; ++i) {
        const float angle = i == steps ? arc : arc * (static_cast<float>(i) / static_cast<float>(steps));
        along.push_back({angle, kinetra::sin(angle), kinetra::cos(angle)});
    }
    return along;
}

std::vector<ArcStep> quarter(std::size_t steps) {
    auto along = arc_from_zero(pi / 2, steps);
    along.back() = {pi / 2, 1, 0};
    return along;
}

void add_shape(MeshBuilder &builder, const Block &block, const MeshFineness &fineness) {
    for (const auto &face : block.faces()) {
        std::array<Vec3, Block::corner_capacity> loop;
        for (std::size_t i = 0; i < face.count; ++i)
            loop[i] = block.corners()[face.loop[i]];
        builder.flat({loop.data(), face.count}, face.normal, fineness.longest_edge);
    }
}

struct BasinMesher {
    MeshBuilder &builder;
    const BasinSize &size;
    float longest;
    std::vector<ArcStep> climb;

    static float reach(Vec2 half_extents, Vec2 axis) {
        return half_extents.x * std::abs(axis.x) + half_extents.y * std::abs(axis.y);
    }
    Vec2 flat_corner(Vec2 out, Vec2 along) const {
        return out * reach(size.flat_half_extents, out) + along * reach(size.flat_half_extents, along);
    }
    Spot bowl_spot(Vec2 base, Vec2 out, const ArcStep &step) const {
        return {at_height(base + out * (size.radius * step.sine), -size.radius * step.cosine),
                at_height(out * -step.sine, step.cosine), base + out * (size.radius * step.angle)};
    }
    void level(std::span<const Vec2> loop, float height, Vec3 normal) const {
        std::vector<Vec3> corners;
        for (const Vec2 corner : loop)
            corners.push_back(at_height(corner, height));
        builder.flat(corners, normal, longest);
    }

    void side(Vec2 out) const {
        const Vec2 along = perpendicular(out), slab = size.slab_half_extents;
        const float half = reach(size.flat_half_extents, along), slab_half = reach(slab, along);
        const Vec2 middle = out * reach(size.flat_half_extents, out);
        const auto lines = halved(-half, half, longest);
        builder.grid(lines.size(), climb.size(), [&](std::size_t row, std::size_t column) {
            return bowl_spot(middle + along * lines[row], out, climb[column]);
        });
        const Vec2 rim = middle + out * size.radius, border = out * reach(slab, out);
        level(
            std::array{rim - along * half, border - along * half, border + along * half, rim + along * half},
            0, {0, 0, 1});
        const std::array edges{-slab_half, -half, half, slab_half};
        for (std::size_t i = 0; i + 1 < edges.size(); ++i) {
            const Vec2 start = border + along * edges[i], end = border + along * edges[i + 1];
            const float bottom = -size.slab_depth;
            builder.flat(std::array{at_height(start, bottom), at_height(end, bottom), at_height(end, 0),
                                    at_height(start, 0)},
                         at_height(out, 0), longest);
        }
    }

    void corner(Vec2 out) const {
        const Vec2 along = perpendicular(out), base = flat_corner(out, along);
        const auto toward = [&](std::size_t step) {
            return out * climb[step].cosine + along * climb[step].sine;
        };
        builder.grid(climb.size(), climb.size(), [&](std::size_t row, std::size_t column) {
            return bowl_spot(base, toward(row), climb[column]);
        });
        const Vec2 slab = size.slab_half_extents, far_out = out * reach(slab, out),
                   far_along = along * reach(slab, along);
        std::vector<Vec2> deck{far_out + far_along, out * reach(size.flat_half_extents, out) + far_along};
        for (std::size_t step = climb.size(); step-- > 0;)
            deck.push_back(base + toward(step) * size.radius);
        deck.push_back(far_out + along * reach(size.flat_half_extents, along));
        level(deck, 0, {0, 0, 1});
    }

    void bottom() const {
        const Vec2 flat = size.flat_half_extents, slab = size.slab_half_extents;
        const float low = -size.slab_depth;
        std::vector<Vec3> loop;
        for (const float y : {-slab.y, -flat.y, flat.y})
            loop.push_back({-slab.x, y, low});
        for (const float x : {-slab.x, -flat.x, flat.x})
            loop.push_back({x, slab.y, low});
        for (const float y : {slab.y, flat.y, -flat.y})
            loop.push_back({slab.x, y, low});
        for (const float x : {slab.x, flat.x, -flat.x})
            loop.push_back({x, -slab.y, low});
        builder.underside(loop, longest);
    }

    void all() const {
        const Vec2 flat = size.flat_half_extents;
        level(std::array{-flat, Vec2{flat.x, -flat.y}, flat, Vec2{-flat.x, flat.y}}, -size.radius, {0, 0, 1});
        for (const Vec2 out : {Vec2{1, 0}, Vec2{0, 1}, Vec2{-1, 0}, Vec2{0, -1}}) {
            side(out);
            corner(out);
        }
        bottom();
    }
};

void add_shape(MeshBuilder &builder, const Basin &basin, const MeshFineness &fineness) {
    const auto &size = basin.size();
    BasinMesher{builder, size, fineness.longest_edge,
                quarter(arc_steps(size.radius, pi / 2, for_two_ways_curved(fineness)))}
        .all();
}

void add_shape(MeshBuilder &builder, const Curve &curve, const MeshFineness &fineness) {
    const auto &size = curve.size();
    const float half = size.width / 2, run = curve.run(), longest = fineness.longest_edge;
    const auto climb = arc_from_zero(size.arc, arc_steps(size.radius, size.arc, fineness));
    std::vector<Vec2> profile;
    for (std::size_t i = 0; i < climb.size(); ++i) {
        const float sine = kinetra::sin(climb[i].angle / 2);
        profile.push_back(i == 0                  ? Vec2{0, curve.foot()}
                          : i + 1 == climb.size() ? Vec2{run, size.height}
                                                  : Vec2{size.radius * climb[i].sine,
                                                         curve.foot() + 2 * size.radius * sine * sine});
    }
    const auto lines = halved(-half, half, longest);
    builder.grid(lines.size(), climb.size(), [&](std::size_t row, std::size_t column) {
        const Vec2 on = profile[column];
        const auto &step = climb[column];
        return Spot{
            {on.x, lines[row], on.y}, {-step.sine, 0, step.cosine}, {size.radius * step.angle, lines[row]}};
    });

    const auto rectangle = [&](Vec2 start, Vec2 end, Vec3 normal) {
        builder.flat(std::array{Vec3{start.x, -half, start.y}, Vec3{start.x, half, start.y},
                                Vec3{end.x, half, end.y}, Vec3{end.x, -half, end.y}},
                     normal, longest);
    };
    rectangle({run, 0}, {run, size.height}, {1, 0, 0});
    builder.underside(
        std::array{Vec3{0, -half, 0}, Vec3{0, half, 0}, Vec3{run, half, 0}, Vec3{run, -half, 0}}, longest);
    std::vector<Vec2> outline{{run, 0}};
    outline.insert(outline.end(), profile.rbegin(), profile.rend());
    if (curve.foot() > 0) {
        rectangle({0, curve.foot()}, {0, 0}, {-1, 0, 0});
        outline.push_back({0, 0});
    }
    const auto end_face = [&](float y, Vec3 normal) {
        std::vector<Vec3> loop;
        for (const Vec2 corner : outline)
            loop.push_back({corner.x, y, corner.y});
        builder.flat(loop, normal, longest);
    };
    end_face(-half, {0, -1, 0});
    std::reverse(outline.begin() + 1, outline.end());
    end_face(half, {0, 1, 0});
}

void add_shape(MeshBuilder &builder, const Tube &tube, const MeshFineness &fineness) {
    const auto &size = tube.size();
    const MeshFineness twice = for_two_ways_curved(fineness);
    const std::size_t quarter_steps = arc_steps(size.radius, pi / 2, twice);
    const std::size_t around = 4 * quarter_steps;
    const std::size_t steps = size.bend > 0
                                  ? arc_steps(size.bend + size.radius, size.length / size.bend, twice)
                                  : whole_steps(size.length / fineness.longest_edge);
    struct Ring {
        SlideEdgePoint at;
        float forward, wide, place;
    };
    std::vector<Ring> rings;
    const Solid solid{tube};
    const auto cap = quarter(quarter_steps);
    const auto start = slide_edge_at(solid, 0, 0), end = slide_edge_at(solid, 0, size.length);
    if (!tube.closed())
        for (std::size_t i = quarter_steps; i > 0; --i)
            rings.push_back({start, -cap[i].sine, cap[i].cosine, -size.radius * cap[i].angle});
    for (std::size_t i = 0; i <= steps; ++i) {
        const float along =
            i == steps ? size.length : size.length * (static_cast<float>(i) / static_cast<float>(steps));
        rings.push_back({slide_edge_at(solid, 0, along), 0, 1, along});
    }
    if (!tube.closed())
        for (std::size_t i = 1; i <= quarter_steps; ++i)
            rings.push_back({end, cap[i].sine, cap[i].cosine, size.length + size.radius * cap[i].angle});

    builder.grid(around + 1, rings.size(), [&](std::size_t row, std::size_t column) {
        const auto &ring = rings[column];
        const float share = static_cast<float>(row) / static_cast<float>(around);
        const Vec2 turned = unit_vector(row == around ? 0 : 2 * pi * share);
        const Vec3 forward = ring.at.direction, right{forward.y, -forward.x, 0};
        const Vec3 normal = forward * ring.forward + (right * turned.y - Vec3{0, 0, turned.x}) * ring.wide;
        return Spot{ring.at.point + normal * size.radius,
                    normalized(normal),
                    {ring.place, 2 * pi * size.radius * share}};
    });
}

void add_shape(MeshBuilder &builder, const Field &field, const MeshFineness &fineness) {
    const auto &grid = field.grid();
    const std::size_t width = grid.x.size(), depth = grid.y.size();
    const float longest = fineness.longest_edge;
    const auto each_triangle = [&](const auto &visit) {
        for (std::size_t row = 0; row + 1 < depth; ++row)
            for (std::size_t column = 0; column + 1 < width; ++column) {
                const std::size_t a = row * width + column, b = a + 1, d = a + width, c = d + 1;
                visit(a, b, c);
                visit(a, c, d);
            }
    };
    const auto corner = [&](std::size_t index) { return field.corner(index % width, index / width); };
    std::vector<Vec3> normals(width * depth);
    each_triangle([&](std::size_t a, std::size_t b, std::size_t c) {
        const Vec3 face = cross(corner(b) - corner(a), corner(c) - corner(a));
        for (const std::size_t index : {a, b, c})
            normals[index] = normals[index] + face;
    });
    constexpr float least_agreement = 0.01f;
    each_triangle([&](std::size_t a, std::size_t b, std::size_t c) {
        const Vec3 face = normalized(cross(corner(b) - corner(a), corner(c) - corner(a)));
        const auto top = [&](std::size_t index) {
            const Vec3 position = corner(index), average = normalized(normals[index]);
            return Spot{
                position, dot(average, face) > least_agreement ? average : face, {position.x, position.y}};
        };
        builder.refined(top(a), top(b), top(c), longest);
    });

    const Aabb bounds = field.bounds();
    std::vector<Vec3> below;
    const auto wall = [&](std::size_t from, std::size_t to, Vec3 normal) {
        const Vec3 start = corner(from), end = corner(to);
        const Vec3 low_start{start.x, start.y, grid.bottom}, low_end{end.x, end.y, grid.bottom};
        builder.flat(std::array{low_start, low_end, end, start}, normal, longest);
    };
    const std::size_t last_row = (depth - 1) * width;
    for (std::size_t column = 0; column + 1 < width; ++column) {
        wall(column, column + 1, {0, -1, 0});
        wall(last_row + column + 1, last_row + column, {0, 1, 0});
    }
    for (std::size_t row = 0; row < last_row; row += width) {
        wall(row + width, row, {-1, 0, 0});
        wall(row + width - 1, row + 2 * width - 1, {1, 0, 0});
    }
    for (std::size_t row = 0; row + 1 < depth; ++row)
        below.push_back({bounds.min.x, grid.y[row], grid.bottom});
    for (std::size_t column = 0; column + 1 < width; ++column)
        below.push_back({grid.x[column], bounds.max.y, grid.bottom});
    for (std::size_t row = depth - 1; row > 0; --row)
        below.push_back({bounds.max.x, grid.y[row], grid.bottom});
    for (std::size_t column = width - 1; column > 0; --column)
        below.push_back({grid.x[column], bounds.min.y, grid.bottom});
    builder.underside(below, longest);
}

struct LoftCorner {
    Vec3 position;
    Vec2 place;
    std::size_t point;
    float perimeter{};
};

struct LoftFace {
    std::vector<LoftCorner> corners;
    Vec3 normal;
    bool has_area{true};
    bool is_end{false};
};

Vec3 loop_area(std::span<const LoftCorner> loop) {
    Vec3 sum;
    for (std::size_t i = 1; i + 1 < loop.size(); ++i)
        sum = sum + cross(loop[i].position - loop[0].position, loop[i + 1].position - loop[0].position);
    return sum;
}

float longest_side(std::span<const LoftCorner> loop) {
    float longest = 0;
    for (std::size_t i = 0; i < loop.size(); ++i)
        longest = std::max(longest, length(loop[(i + 1) % loop.size()].position - loop[i].position));
    return longest;
}

bool split_at_first_corner(std::span<const LoftCorner> quad, Vec3 normal) {
    const auto facing = [&](std::size_t a, std::size_t b, std::size_t c) {
        return dot(loop_area(std::array{quad[a], quad[b], quad[c]}), normal);
    };
    const float first = std::min(facing(0, 1, 2), facing(0, 2, 3));
    const float second = std::min(facing(0, 1, 3), facing(1, 2, 3));
    if (first > 0 && second > 0)
        return length(quad[2].position - quad[0].position) <= length(quad[3].position - quad[1].position);
    return first >= second;
}

struct ExactPoint {
    double x, y;
};

double turn(ExactPoint a, ExactPoint b, ExactPoint c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

std::vector<std::array<std::size_t, 3>> clipped_ears(std::span<const ExactPoint> loop) {
    std::vector<std::size_t> left(loop.size());
    for (std::size_t i = 0; i < left.size(); ++i)
        left[i] = i;
    std::vector<std::array<std::size_t, 3>> triangles;
    std::size_t at = 0;
    while (left.size() >= 3) {
        const auto ear_at = [&](std::size_t i) -> std::optional<std::array<std::size_t, 3>> {
            const std::size_t count = left.size();
            const std::array ear{left[(i + count - 1) % count], left[i % count], left[(i + 1) % count]};
            const auto [a, b, c] = std::array{loop[ear[0]], loop[ear[1]], loop[ear[2]]};
            if (!(turn(a, b, c) > 0))
                return std::nullopt;
            for (const std::size_t other : left)
                if (std::ranges::find(ear, other) == ear.end() && turn(a, b, loop[other]) >= 0 &&
                    turn(b, c, loop[other]) >= 0 && turn(c, a, loop[other]) >= 0)
                    return std::nullopt;
            return ear;
        };
        std::optional<std::array<std::size_t, 3>> ear;
        std::size_t tried = 0;
        for (; tried < left.size() && !ear; ++tried)
            ear = ear_at(at + tried);
        require(ear.has_value(), "A loft's first and last outline cannot cross themselves");
        triangles.push_back(*ear);
        const std::size_t clipped = (at + tried - 1) % left.size();
        left.erase(left.begin() + static_cast<std::ptrdiff_t>(clipped));
        at = clipped + 1;
    }
    return triangles;
}

class LoftBuilder {
  public:
    LoftBuilder(std::span<const std::vector<Vec3>> outlines, float crease_angle)
        : outlines_(outlines.begin(), outlines.end()), least_(kinetra::cos(crease_angle)) {
        require(outlines.size() >= 2, "A loft needs at least two outlines");
        for (const auto &outline : outlines) {
            require(outline.size() >= 3 && outline.size() == outlines[0].size(),
                    "A loft needs outlines of the same number of points, at least three");
            require(std::ranges::all_of(outline, [](Vec3 point) { return finite(point); }),
                    "A loft needs finite points");
        }
        close_tiny_outlines();
        add_sides();
        add_end(outlines_.front(), true);
        add_end(outlines_.back(), false);
        face_outward();
        borrow_normals();
    }

    SurfaceMesh smoothed() const {
        std::vector<std::vector<Around>> around(points_.size());
        for (std::size_t face = 0; face < faces_.size(); ++face) {
            const auto &corners = faces_[face].corners;
            for (std::size_t i = 0; i < corners.size(); ++i)
                around[corners[i].point].push_back({face, i,
                                                    corners[(i + corners.size() - 1) % corners.size()],
                                                    corners[(i + 1) % corners.size()]});
        }
        std::vector<std::vector<Vec3>> normals(faces_.size());
        for (std::size_t face = 0; face < faces_.size(); ++face)
            normals[face].resize(faces_[face].corners.size());
        for (const auto &corners : around)
            smooth_point(corners, normals);

        MeshBuilder builder;
        for (std::size_t face = 0; face < faces_.size(); ++face)
            add_face(builder, faces_[face], normals[face]);
        return builder.take();
    }

  private:
    struct Around {
        std::size_t face, corner;
        LoftCorner before, after;
    };

    LoftCorner corner(Vec3 position, Vec2 place) {
        const auto [known, fresh] = points_.try_emplace({position.x, position.y, position.z}, points_.size());
        return {.position = position, .place = place, .point = known->second};
    }

    void close_tiny_outlines() {
        constexpr float rounding = 1e-6f;
        float reach = 0;
        for (const auto &outline : outlines_)
            for (const Vec3 point : outline)
                reach = std::max({reach, std::abs(point.x), std::abs(point.y), std::abs(point.z)});
        no_width_ = rounding * reach;
        for (auto &outline : outlines_)
            if (std::ranges::all_of(outline,
                                    [&](Vec3 point) { return length(point - outline[0]) <= no_width_; }))
                std::ranges::fill(outline, Vec3{outline[0]});
    }

    void add_sides() {
        const std::size_t count = outlines_[0].size();
        const auto mean_distance = [&](const std::vector<Vec3> &from, const std::vector<Vec3> &to) {
            float sum = 0;
            for (std::size_t i = 0; i < count; ++i)
                sum += length(to[i] - from[i]);
            return sum / static_cast<float>(count);
        };
        std::vector<std::vector<LoftCorner>> rows;
        std::vector<bool> is_point;
        float along = 0;
        for (std::size_t row = 0; row < outlines_.size(); ++row) {
            const auto &outline = outlines_[row];
            if (row > 0)
                along += mean_distance(outlines_[row - 1], outline);
            float round = 0;
            auto &corners = rows.emplace_back();
            for (std::size_t i = 0; i <= count; ++i) {
                corners.push_back(corner(outline[i % count], {along, round}));
                round += length(outline[(i + 1) % count] - outline[i % count]);
            }
            for (auto &at : corners)
                at.perimeter = corners.back().place.y;
            is_point.push_back(corners.back().place.y == 0);
        }
        for (std::size_t row = 0; row + 1 < rows.size(); ++row)
            for (std::size_t i = 0; i < count; ++i) {
                std::array low{rows[row][i], rows[row][i + 1]}, high{rows[row + 1][i], rows[row + 1][i + 1]};
                if (is_point[row])
                    place_between(low, high);
                else if (is_point[row + 1])
                    place_between(high, low);
                add({low[0], low[1], high[1], high[0]});
            }
    }

    static void place_between(std::array<LoftCorner, 2> &point, const std::array<LoftCorner, 2> &side) {
        for (auto &at : point) {
            at.place.y = (side[0].place.y + side[1].place.y) * 0.5f;
            at.perimeter = side[0].perimeter;
        }
    }

    void measure(LoftFace &face) const {
        const Vec3 area = loop_area(face.corners);
        face.normal = normalized(area);
        face.has_area = length(area) > no_width_ * longest_side(face.corners);
    }

    void add(std::span<const LoftCorner> quad) {
        if (quad[0].point == quad[2].point || quad[1].point == quad[3].point)
            return;
        LoftFace face;
        for (std::size_t i = 0; i < quad.size(); ++i)
            if (quad[i].point != quad[(i + 1) % quad.size()].point)
                face.corners.push_back(quad[i]);
        if (face.corners.size() < 3)
            return;
        measure(face);
        if (face.corners.size() == 4) {
            const auto &at = face.corners;
            std::array<LoftFace, 2> halves;
            if (split_at_first_corner(at, face.normal)) {
                halves[0].corners = {at[0], at[1], at[2]};
                halves[1].corners = {at[0], at[2], at[3]};
            } else {
                halves[0].corners = {at[0], at[1], at[3]};
                halves[1].corners = {at[1], at[2], at[3]};
            }
            for (auto &half : halves)
                measure(half);
            if (halves[0].has_area && halves[1].has_area &&
                dot(halves[0].normal, halves[1].normal) < least_) {
                std::ranges::move(halves, std::back_inserter(faces_));
                return;
            }
        }
        faces_.push_back(std::move(face));
    }
    void add(std::initializer_list<LoftCorner> quad) { add(std::span{quad.begin(), quad.size()}); }

    void add_end(const std::vector<Vec3> &outline, bool backward) {
        std::vector<LoftCorner> loop;
        for (std::size_t i = 0; i < outline.size(); ++i) {
            const LoftCorner next = corner(backward ? outline[outline.size() - 1 - i] : outline[i], {});
            if (loop.empty() || loop.back().point != next.point)
                loop.push_back(next);
        }
        while (loop.size() > 1 && loop.back().point == loop.front().point)
            loop.pop_back();
        if (loop.size() == 1)
            return;
        const Vec3 area = loop_area(loop), normal = normalized(area);
        require(length(area) > no_width_ * longest_side(loop),
                "A loft's first and last outline need an area, or to be one point");
        const Vec3 across = any_perpendicular(normal), up = cross(normal, across);
        std::vector<ExactPoint> flat;
        float size = 0, off = 0;
        for (const auto &at : loop) {
            const Vec3 arm = at.position - loop[0].position;
            flat.push_back({dot(arm, across), dot(arm, up)});
            size = std::max(size, length(arm));
            off = std::max(off, std::abs(dot(arm, normal)));
        }
        constexpr float flat_enough = 1e-3f;
        require(off <= flat_enough * size, "A loft's first and last outline need to be flat");
        for (const auto &[a, b, c] : clipped_ears(flat))
            faces_.push_back({.corners = {loop[a], loop[b], loop[c]}, .normal = normal, .is_end = true});
    }

    void face_outward() {
        const Vec3 origin = outlines_[0][0];
        double volume = 0, extent = 0;
        for (const auto &face : faces_)
            for (std::size_t i = 1; i + 1 < face.corners.size(); ++i) {
                const Vec3 a = face.corners[0].position - origin, b = face.corners[i].position - origin,
                           c = face.corners[i + 1].position - origin;
                volume += dot(a, cross(b, c));
                extent = std::max({extent, double(length(a)), double(length(b)), double(length(c))});
            }
        require(std::abs(volume) > 1e-9 * extent * extent * extent, "A loft needs to enclose a volume");
        if (volume < 0)
            for (auto &face : faces_) {
                std::ranges::reverse(face.corners);
                face.normal = -face.normal;
            }
        place_outward(volume > 0);
    }

    void place_outward(bool sides_are_mirrored) {
        for (auto &face : faces_)
            for (auto &at : face.corners)
                if (face.is_end)
                    at.place = flat_place(at.position, face.normal);
                else if (sides_are_mirrored)
                    at.place.y = at.perimeter - at.place.y;
    }

    void borrow_normals() {
        std::vector<std::size_t> waiting;
        for (std::size_t face = 0; face < faces_.size(); ++face)
            if (!faces_[face].has_area)
                waiting.push_back(face);
        if (waiting.empty())
            return;
        std::map<std::pair<std::size_t, std::size_t>, std::vector<std::size_t>> sides;
        for (std::size_t face = 0; face < faces_.size(); ++face) {
            const auto &corners = faces_[face].corners;
            for (std::size_t i = 0; i < corners.size(); ++i)
                sides[{corners[i].point, corners[(i + 1) % corners.size()].point}].push_back(face);
        }
        std::vector<bool> known(faces_.size(), true);
        for (const std::size_t face : waiting)
            known[face] = false;
        const auto lender = [&](std::size_t face) {
            const auto &corners = faces_[face].corners;
            std::optional<std::size_t> best;
            float longest = 0;
            for (std::size_t i = 0; i < corners.size(); ++i) {
                const LoftCorner &from = corners[i], &to = corners[(i + 1) % corners.size()];
                const auto beside = sides.find({to.point, from.point});
                const float side = length(to.position - from.position);
                if (beside == sides.end() || side <= longest)
                    continue;
                const auto other =
                    std::ranges::find_if(beside->second, [&](std::size_t index) { return known[index]; });
                if (other != beside->second.end()) {
                    best = *other;
                    longest = side;
                }
            }
            return best;
        };
        while (!waiting.empty()) {
            std::vector<std::pair<std::size_t, Vec3>> found;
            for (const std::size_t face : waiting)
                if (const auto from = lender(face))
                    found.push_back({face, faces_[*from].normal});
            if (found.empty())
                break;
            for (const auto &[face, normal] : found) {
                faces_[face].normal = normal;
                known[face] = true;
            }
            std::erase_if(waiting, [&](std::size_t face) { return known[face]; });
        }
        for (const std::size_t face : waiting) {
            const auto &corners = faces_[face].corners;
            faces_[face].normal = any_perpendicular(normalized(corners[1].position - corners[0].position));
        }
    }

    void smooth_point(std::span<const Around> corners, std::vector<std::vector<Vec3>> &normals) const {
        std::vector<bool> done(corners.size());
        for (std::size_t first = 0; first < corners.size(); ++first) {
            if (done[first])
                continue;
            std::vector<std::size_t> group{first};
            done[first] = true;
            Vec3 sum;
            for (std::size_t reached = 0; reached < group.size(); ++reached) {
                const Around &at = corners[group[reached]];
                const Vec3 normal = faces_[at.face].normal;
                const Vec3 center = faces_[at.face].corners[at.corner].position;
                const Vec3 before = at.before.position - center, after = at.after.position - center;
                sum = sum + normal * kinetra::atan2(length(cross(after, before)), dot(after, before));
                for (std::size_t other = 0; other < corners.size(); ++other) {
                    const Around &next = corners[other];
                    const bool beside =
                        next.before.point == at.after.point || next.after.point == at.before.point;
                    if (!done[other] && beside && dot(normal, faces_[next.face].normal) >= least_) {
                        done[other] = true;
                        group.push_back(other);
                    }
                }
            }
            const Vec3 smooth = normalized(sum);
            for (const std::size_t member : group) {
                const Vec3 own = faces_[corners[member].face].normal;
                normals[corners[member].face][corners[member].corner] = dot(smooth, own) > 0 ? smooth : own;
            }
        }
    }

    static void add_face(MeshBuilder &builder, const LoftFace &face, std::span<const Vec3> normals) {
        const auto &corners = face.corners;
        const auto triangle = [&](std::size_t a, std::size_t b, std::size_t c) {
            const auto spot = [&](std::size_t i) {
                return Spot{corners[i].position, normals[i], corners[i].place};
            };
            builder.triangle(spot(a), spot(b), spot(c));
        };
        if (corners.size() == 3)
            return triangle(0, 1, 2);
        if (split_at_first_corner(corners, face.normal)) {
            triangle(0, 1, 2);
            triangle(0, 2, 3);
        } else {
            triangle(0, 1, 3);
            triangle(1, 2, 3);
        }
    }

    std::vector<std::vector<Vec3>> outlines_;
    float least_;
    float no_width_{0};
    std::map<std::array<float, 3>, std::size_t> points_;
    std::vector<LoftFace> faces_;
};

}

SurfaceMesh surface_mesh(const SolidShape &shape, const MeshFineness &fineness) {
    require(std::isfinite(fineness.deviation) && fineness.deviation > 0, "A mesh needs a positive deviation");
    require(fineness.longest_edge > 0, "A mesh needs a positive longest edge");
    MeshBuilder builder;
    std::visit([&](const auto &kind) { add_shape(builder, kind, fineness); }, shape);
    return builder.take();
}

SurfaceMesh surface_mesh(const Solid &solid, const MeshFineness &fineness) {
    return placed_mesh(surface_mesh(solid.shape(), fineness), solid.pose());
}

SurfaceMesh placed_mesh(SurfaceMesh mesh, const Pose &pose) {
    for (auto &vertex : mesh.mesh.vertices)
        vertex = {to_world(pose, vertex.position), normalized(rotated(vertex.normal, pose.rotation))};
    return mesh;
}

SurfaceMesh loft_mesh(std::span<const std::vector<Vec3>> outlines, float crease_angle) {
    require(crease_angle >= 0 && crease_angle <= pi, "A loft's crease angle lies between 0 and half a turn");
    return LoftBuilder{outlines, crease_angle}.smoothed();
}

}
