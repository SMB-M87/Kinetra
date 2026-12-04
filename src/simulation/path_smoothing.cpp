#include <kinetra/simulation/path_smoothing.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace kinetra {
namespace {

/// More cells than one segment of a game's route crosses; a grid this fine for its route is a
/// caller's error, reported before the walk allocates the corridor.
constexpr std::int64_t max_corridor_cells = std::int64_t{1} << 20;
/// Two crossings of a segment with a column and a row edge closer than this fraction of a
/// cell pass the corner between them: a grid route's diagonal step goes through a corner
/// exactly, and rounding must not decide which side cell the corridor takes.
constexpr float corner_tolerance = 1.f / 1024;
/// At most this many samples per span of a curve, however small the spacing against it.
constexpr int max_span_samples = 1024;

void require_finite(Vec2 point) {
    if (!finite(point))
        throw std::invalid_argument("Path smoothing requires finite points");
}

void validate(CorridorGrid grid) {
    if (!finite(grid.origin) || !std::isfinite(grid.cell.x) || !std::isfinite(grid.cell.y) ||
        !(grid.cell.x > 0) || !(grid.cell.y > 0))
        throw std::invalid_argument(
            "A corridor grid requires a finite origin and a finite positive cell size");
}

GridCell cell_of(Vec2 point, CorridorGrid grid) {
    require_finite(point);
    return {detail::floor_index(point.y - grid.origin.y, grid.cell.y),
            detail::floor_index(point.x - grid.origin.x, grid.cell.x)};
}

Vec2 center_of(GridCell cell, CorridorGrid grid) {
    return {grid.origin.x + (float(cell.column) + 0.5f) * grid.cell.x,
            grid.origin.y + (float(cell.row) + 0.5f) * grid.cell.y};
}

/// The corridor under construction: cells in order, and where each one stands, so a cell
/// reached again cuts the loop since its first visit.
class Corridor {
  public:
    void push(GridCell cell) {
        const auto [found, inserted] = index_.try_emplace(key(cell), cells_.size());
        if (inserted) {
            cells_.push_back(cell);
            return;
        }
        const std::size_t keep = found->second + 1;
        for (std::size_t i = keep; i < cells_.size(); ++i)
            index_.erase(key(cells_[i]));
        cells_.resize(keep);
    }
    GridCell back() const { return cells_.back(); }
    std::vector<GridCell> take() { return std::move(cells_); }

  private:
    static std::uint64_t key(GridCell cell) {
        return (std::uint64_t(std::uint32_t(cell.row)) << 32) | std::uint32_t(cell.column);
    }
    std::vector<GridCell> cells_;
    std::unordered_map<std::uint64_t, std::size_t> index_;
};

/// The parameter along `a` to `b` (0 at `a`, 1 at `b`) where the segment crosses the edge
/// of cell index `index` it heads for, by `step`, on one axis; infinite without motion on
/// that axis. Computed from the index each time, so no error accumulates along a long walk.
float crossing(float a, float delta, int index, int step, float origin, float cell) {
    if (step == 0)
        return std::numeric_limits<float>::infinity();
    const float edge = origin + float(index + (step > 0 ? 1 : 0)) * cell;
    return (edge - a) / delta;
}

/// Walks the cells from the cell of `a` to that of `b` along the segment (Amanatides and
/// Woo), pushing each cell after the first onto `corridor`.
void walk(Vec2 a, Vec2 b, CorridorGrid grid, const ClearTest &clear, Corridor &corridor) {
    GridCell current = cell_of(a, grid);
    const GridCell end = cell_of(b, grid);
    if (std::abs(std::int64_t(end.column) - current.column) + std::abs(std::int64_t(end.row) - current.row) >
        max_corridor_cells)
        throw std::invalid_argument(
            "Path smoothing requires segments that cross at most 2^20 corridor cells");
    const Vec2 delta = b - a;
    const int step_x = delta.x > 0 ? 1 : (delta.x < 0 ? -1 : 0);
    const int step_y = delta.y > 0 ? 1 : (delta.y < 0 ? -1 : 0);
    // A tie is measured in cells crossed, so it does not depend on the segment's length.
    const float tie = corner_tolerance * std::min(step_x ? grid.cell.x / std::abs(delta.x) : 1.f,
                                                  step_y ? grid.cell.y / std::abs(delta.y) : 1.f);
    // Every step moves one index towards the end cell, so the walk ends there.
    while (!(current == end)) {
        const float next_x = crossing(a.x, delta.x, current.column, step_x, grid.origin.x, grid.cell.x);
        const float next_y = crossing(a.y, delta.y, current.row, step_y, grid.origin.y, grid.cell.y);
        const bool column_done = current.column == end.column;
        const bool row_done = current.row == end.row;
        if (!column_done && !row_done && std::abs(next_x - next_y) <= tie) {
            // Through a corner: one side cell keeps the corridor connected by edges. The
            // column's neighbor unless the clearance test rejects the way through it.
            const GridCell side_x{current.row, current.column + step_x};
            const GridCell side_y{current.row + step_y, current.column};
            const GridCell diagonal{current.row + step_y, current.column + step_x};
            const Vec2 from = center_of(current, grid);
            const Vec2 side = center_of(side_x, grid);
            const bool via_x = clear(from, side) && clear(side, center_of(diagonal, grid));
            corridor.push(via_x ? side_x : side_y);
            current = diagonal;
        } else if (row_done || (!column_done && next_x < next_y)) {
            current.column += step_x;
        } else {
            current.row += step_y;
        }
        corridor.push(current);
    }
}

/// The corridor and portals of `points`, then the funnel's corners after the first point.
std::vector<Vec2> taut_corners(std::span<const Vec2> points, const PathSmoothingSettings &settings,
                               const ClearTest &clear) {
    const std::vector<GridCell> cells = corridor_cells(points, settings.grid, clear);
    const std::vector<Portal> portals = corridor_portals(cells, settings.grid, settings.portal_margin);
    return funnel(points.front(), points.back(), portals);
}

/// Appends the taut path from points[0] to points.back() to `out`, the corners after the
/// first point. A taut path with a segment `clear` rejects is split at its middle point and
/// each half is tightened alone, down to single segments of the route, which stay as they are.
void append_taut(std::span<const Vec2> points, const PathSmoothingSettings &settings, const ClearTest &clear,
                 std::vector<Vec2> &out, int &fallbacks) {
    if (points.size() <= 2) {
        out.push_back(points.back());
        return;
    }
    const std::vector<Vec2> corners = taut_corners(points, settings, clear);
    Vec2 previous = points.front();
    bool clear_path = true;
    for (const Vec2 corner : corners) {
        if (!clear(previous, corner)) {
            clear_path = false;
            break;
        }
        previous = corner;
    }
    if (clear_path) {
        out.insert(out.end(), corners.begin(), corners.end());
        return;
    }
    ++fallbacks;
    const std::size_t middle = (points.size() - 1) / 2;
    append_taut(points.first(middle + 1), settings, clear, out, fallbacks);
    append_taut(points.subspan(middle), settings, clear, out, fallbacks);
}

/// Linear blend of `a` at parameter `ta` and `b` at `tb`, evaluated at `t`. The weights are
/// ratios of parameters, so they do not change when the points are scaled.
Vec2 blend(Vec2 a, Vec2 b, float ta, float tb, float t) {
    return a * ((tb - t) / (tb - ta)) + b * ((t - ta) / (tb - ta));
}

/// Whether the centripetal spline from p1 to p2 is the straight segment: each neighbor that
/// is not a mirrored end lies on the line, before p1 or after p2.
bool straight(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3, bool first, bool last) {
    const Vec2 chord = p2 - p1;
    const bool before = first || (cross(p1 - p0, chord) == 0 && dot(p1 - p0, chord) > 0);
    const bool after = last || (cross(chord, p3 - p2) == 0 && dot(chord, p3 - p2) > 0);
    return before && after;
}

/// Appends the samples of the centripetal Catmull-Rom spline through `corners` after the
/// first corner. A span whose sampled segments `clear` does not all accept is the straight
/// segment between its corners instead.
void append_spline(std::span<const Vec2> corners, float spacing, const ClearTest &clear,
                   std::vector<Vec2> &out, int &fallbacks) {
    std::vector<Vec2> samples;
    const std::size_t spans = corners.size() - 1;
    for (std::size_t k = 0; k < spans; ++k) {
        const Vec2 p1 = corners[k];
        const Vec2 p2 = corners[k + 1];
        const bool first = k == 0;
        const bool last = k + 1 == spans;
        // Mirrored end points, so the curve leaves the start and reaches the goal along its
        // chord.
        const Vec2 p0 = first ? p1 + (p1 - p2) : corners[k - 1];
        const Vec2 p3 = last ? p2 + (p2 - p1) : corners[k + 2];
        // Knot intervals are the square roots of the chords (α = ½), measured in spacings so
        // the parameters do not change when the route is scaled.
        const float t0 = 0;
        const float t1 = t0 + std::sqrt(distance(p0, p1) / spacing);
        const float t2 = t1 + std::sqrt(distance(p1, p2) / spacing);
        const float t3 = t2 + std::sqrt(distance(p2, p3) / spacing);
        if (straight(p0, p1, p2, p3, first, last) || !(t1 > t0 && t2 > t1 && t3 > t2)) {
            out.push_back(p2);
            continue;
        }
        const int count =
            int(std::clamp(std::ceil(distance(p1, p2) / spacing), 1.f, float(max_span_samples)));
        samples.clear();
        for (int i = 1; i < count; ++i) {
            const float t = t1 + (t2 - t1) * (float(i) / float(count));
            // Barry and Goldman's pyramid for a nonuniform Catmull-Rom spline.
            const Vec2 a1 = blend(p0, p1, t0, t1, t);
            const Vec2 a2 = blend(p1, p2, t1, t2, t);
            const Vec2 a3 = blend(p2, p3, t2, t3, t);
            const Vec2 b1 = blend(a1, a2, t0, t2, t);
            const Vec2 b2 = blend(a2, a3, t1, t3, t);
            samples.push_back(blend(b1, b2, t1, t2, t));
        }
        samples.push_back(p2);
        Vec2 previous = p1;
        bool clear_span = true;
        for (const Vec2 sample : samples) {
            if (!clear(previous, sample)) {
                clear_span = false;
                break;
            }
            previous = sample;
        }
        if (clear_span) {
            out.insert(out.end(), samples.begin(), samples.end());
        } else {
            ++fallbacks;
            out.push_back(p2);
        }
    }
}

/// `start` followed by `rest`, without consecutive equal points: a spline needs distinct
/// corners.
std::vector<Vec2> distinct_corners(Vec2 start, std::span<const Vec2> rest) {
    std::vector<Vec2> corners{start};
    for (const Vec2 point : rest) {
        // An equal point replaces the one before, so the last corner keeps the route's bits.
        if (point == corners.back())
            corners.back() = point;
        else
            corners.push_back(point);
    }
    return corners;
}

/// A corner of a corner method: the points of its cut, from the cut point on the leg before
/// the corner to the cut point on the leg after it, both included; none for a corner that
/// stays, and whether it stays because the cut does not fit (a sharp corner).
struct CornerCut {
    std::vector<Vec2> points;
    bool sharp = false;
};

/// Where a corner method may put the cut point of `corner` on the leg to `next`: the leg's
/// middle between two corners, or the leg's far end when that is the start or the goal.
/// `whole` is whether the leg ends at the start or goal.
Vec2 cut_bound(Vec2 corner, Vec2 next, bool whole) {
    return whole ? next : (corner + next) * 0.5f;
}

/// Chaikin's corner cutting of the corner `corner` between the cut points `a` and `b`:
/// `rounds` rounds at a quarter and three quarters of each segment, the ends kept.
CornerCut chaikin_cut(Vec2 a, Vec2 corner, Vec2 b, int rounds) {
    std::vector<Vec2> polygon{a, corner, b};
    std::vector<Vec2> next;
    for (int round = 0; round < rounds; ++round) {
        next.clear();
        next.push_back(polygon.front());
        const std::size_t segments = polygon.size() - 1;
        for (std::size_t i = 0; i < segments; ++i) {
            // The first segment keeps its start and the last its end, so a cut next to either
            // would be a point on a straight line.
            if (i > 0)
                next.push_back(polygon[i] * 0.75f + polygon[i + 1] * 0.25f);
            if (i + 1 < segments)
                next.push_back(polygon[i] * 0.25f + polygon[i + 1] * 0.75f);
        }
        next.push_back(polygon.back());
        std::swap(polygon, next);
    }
    return {std::move(polygon)};
}

/// A circular arc of `radius` tangent to the legs from `before` to `corner` and from `corner`
/// to `after`, sampled at most every `spacing` along it, from tangent point to tangent point;
/// sharp when its tangent points lie beyond `limit_in` or `limit_out` from the corner or
/// the corner turns back on itself.
CornerCut fillet_cut(Vec2 before, Vec2 corner, Vec2 after, float limit_in, float limit_out, float radius,
                     float spacing) {
    const Vec2 in = corner - before;
    const Vec2 out = after - corner;
    const Vec2 u = in / length(in);
    const Vec2 w = out / length(out);
    const float sine = cross(u, w);
    const float cosine = dot(u, w);
    // tan(θ / 2) of the turn θ, from its sine and cosine; a U-turn has none.
    const float half_turn_tangent = std::abs(sine) / (1 + cosine);
    const float reach = radius * half_turn_tangent;
    if (!(1 + cosine > 0) || !std::isfinite(reach) || !(reach <= limit_in) || !(reach <= limit_out))
        return {{}, true};
    const Vec2 a = corner - u * reach;
    const Vec2 b = corner + w * reach;
    const float turn = std::atan2(std::abs(sine), cosine);
    const float sign = sine > 0 ? 1.f : -1.f;
    // Toward the inside of the turn: left of the leg in for a left turn.
    const Vec2 inside = perpendicular(u) * sign;
    const Vec2 center = a + inside * radius;
    const Vec2 arm = a - center;
    const int count = int(std::clamp(std::ceil(radius * turn / spacing), 1.f, float(max_span_samples)));
    CornerCut cut;
    cut.points.push_back(a);
    for (int i = 1; i < count; ++i) {
        // Each sample turns the arm from the first tangent point anew, so no error accumulates.
        const float angle = sign * turn * (float(i) / float(count));
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        cut.points.push_back(center + Vec2{arm.x * c - arm.y * s, arm.x * s + arm.y * c});
    }
    cut.points.push_back(b);
    return cut;
}

/// Appends the path through `corners` (the first one the start) with each interior corner
/// cut by `cut_at(k)`, after the start. A cut is tested from the path's last point through
/// its points (and on to the goal for the last corner); one that fails keeps its corner, as
/// does a sharp one. Before a kept corner is appended, the segment into it must be a whole
/// leg between two corners or one `clear` accepts; else the cut before it is undone and its
/// corner kept, in turn.
template <class CutAt>
void append_corner_cuts(std::span<const Vec2> corners, CutAt cut_at, const ClearTest &clear,
                        std::vector<Vec2> &out, int &fallbacks, int &sharp_corners) {
    const std::size_t last = corners.size() - 1;
    struct Piece {
        std::size_t begin;
        bool on_corner;
        std::size_t at_corner;
    };
    std::vector<Piece> pieces;
    // The path ends at corner `at_corner` while `on_corner`, else at the end of the last cut.
    bool on_corner = true;
    std::size_t at_corner = 0;
    const auto end_point = [&] { return out.empty() ? corners.front() : out.back(); };
    const auto append = [&](Vec2 point) {
        // An equal point replaces the one before, so a corner keeps its bits.
        if (!out.empty() && out.back() == point)
            out.back() = point;
        else if (!(out.empty() && point == corners.front()))
            out.push_back(point);
    };
    const auto keep = [&](std::size_t corner) {
        std::vector<std::size_t> pending{corner};
        while (!pending.empty()) {
            const std::size_t target = pending.back();
            if ((on_corner && at_corner + 1 == target) || clear(end_point(), corners[target])) {
                append(corners[target]);
                on_corner = true;
                at_corner = target;
                pending.pop_back();
                continue;
            }
            // The path ends at the cut of the corner before `target`: undo it and keep that
            // corner first.
            const Piece piece = pieces.back();
            pieces.pop_back();
            out.resize(piece.begin);
            on_corner = piece.on_corner;
            at_corner = piece.at_corner;
            ++fallbacks;
            pending.push_back(target - 1);
        }
    };
    std::vector<Vec2> tested;
    for (std::size_t k = 1; k < last; ++k) {
        const CornerCut cut = cut_at(k);
        if (cut.points.empty()) {
            if (cut.sharp)
                ++sharp_corners;
            keep(k);
            continue;
        }
        tested = cut.points;
        if (k + 1 == last)
            tested.push_back(corners[last]);
        Vec2 previous = end_point();
        bool clear_cut = true;
        for (const Vec2 point : tested) {
            if (!clear(previous, point)) {
                clear_cut = false;
                break;
            }
            previous = point;
        }
        if (!clear_cut) {
            ++fallbacks;
            keep(k);
            continue;
        }
        pieces.push_back({out.size(), on_corner, at_corner});
        for (const Vec2 point : cut.points)
            append(point);
        on_corner = false;
    }
    keep(last);
}

} // namespace

void validate(const PathSmoothingSettings &settings) {
    switch (settings.method) {
    case PathSmoothing::none:
    case PathSmoothing::shortcut:
    case PathSmoothing::funnel:
    case PathSmoothing::catmull_rom:
    case PathSmoothing::funnel_catmull_rom:
    case PathSmoothing::chaikin:
    case PathSmoothing::fillet:
        break;
    default:
        throw std::invalid_argument("Path smoothing requires a known method");
    }
    if (!std::isfinite(settings.spacing) || !(settings.spacing > 0))
        throw std::invalid_argument("Path smoothing requires a finite positive spacing");
    validate(settings.grid);
    if (!std::isfinite(settings.portal_margin) || settings.portal_margin < 0 ||
        !(settings.portal_margin < 0.5f))
        throw std::invalid_argument("Path smoothing requires a portal margin in [0, 0.5)");
    if (settings.chaikin_rounds < 1 || settings.chaikin_rounds > PathSmoothingSettings::max_chaikin_rounds)
        throw std::invalid_argument("Path smoothing requires 1 to 8 rounds of Chaikin corner cutting");
    if (!std::isfinite(settings.fillet_radius) || settings.fillet_radius < 0 ||
        (settings.method == PathSmoothing::fillet && !(settings.fillet_radius > 0)))
        throw std::invalid_argument(
            "Path smoothing requires a finite nonnegative fillet radius, positive for fillets");
}

float turn_radius(float speed, float lateral_acceleration) {
    if (!std::isfinite(speed) || speed < 0 || !std::isfinite(lateral_acceleration) ||
        !(lateral_acceleration > 0))
        throw std::invalid_argument(
            "A turn radius requires a finite nonnegative speed and a finite positive lateral acceleration");
    return speed * speed / lateral_acceleration;
}

Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead) {
    if (!std::isfinite(lookahead) || !(lookahead > 0))
        throw std::invalid_argument("Pure pursuit requires a finite positive look-ahead");
    require_finite(position);
    if (route.empty())
        return position;
    std::size_t passed = 0;
    while (passed + 1 < route.size()) {
        const Vec2 waypoint = route[passed];
        if (!(distance(position, waypoint) <= lookahead) ||
            !(dot(position - waypoint, route[passed + 1] - waypoint) > 0))
            break;
        ++passed;
    }
    route.erase(route.begin(), route.begin() + std::ptrdiff_t(passed));
    float remaining = lookahead;
    Vec2 from = position;
    for (const Vec2 waypoint : route) {
        const float leg = distance(from, waypoint);
        if (leg >= remaining)
            return from + (waypoint - from) * (remaining / leg);
        remaining -= leg;
        from = waypoint;
    }
    return route.back();
}

std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear) {
    require_finite(start);
    for (const Vec2 waypoint : route)
        require_finite(waypoint);
    std::vector<Vec2> kept;
    Vec2 corner = start;
    std::size_t next = 0;
    while (next < route.size()) {
        std::size_t last = next;
        while (last + 1 < route.size() && clear(corner, route[last + 1]))
            ++last;
        kept.push_back(route[last]);
        corner = route[last];
        next = last + 1;
    }
    return kept;
}

std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid,
                                     const ClearTest &clear) {
    validate(grid);
    for (const Vec2 point : points)
        require_finite(point);
    if (points.empty())
        return {};
    Corridor corridor;
    corridor.push(cell_of(points.front(), grid));
    for (std::size_t i = 1; i < points.size(); ++i)
        walk(points[i - 1], points[i], grid, clear, corridor);
    return corridor.take();
}

std::vector<Portal> corridor_portals(std::span<const GridCell> cells, CorridorGrid grid, float margin) {
    validate(grid);
    if (!std::isfinite(margin) || margin < 0 || !(margin < 0.5f))
        throw std::invalid_argument("Corridor portals require a margin in [0, 0.5)");
    std::vector<Portal> portals;
    portals.reserve(cells.empty() ? 0 : cells.size() - 1);
    for (std::size_t i = 1; i < cells.size(); ++i) {
        const GridCell from = cells[i - 1];
        const GridCell to = cells[i];
        const std::int64_t columns = std::int64_t(to.column) - from.column;
        const std::int64_t rows = std::int64_t(to.row) - from.row;
        if (std::abs(columns) + std::abs(rows) != 1)
            throw std::invalid_argument("Corridor portals require consecutive cells that share an edge");
        if (columns != 0) {
            const float x = grid.origin.x + float(from.column + (columns > 0 ? 1 : 0)) * grid.cell.x;
            const float low = grid.origin.y + float(from.row) * grid.cell.y + margin * grid.cell.y;
            const float high = grid.origin.y + float(from.row + 1) * grid.cell.y - margin * grid.cell.y;
            // Travelling along +X, +Y is to the left.
            portals.push_back(columns > 0 ? Portal{{x, high}, {x, low}} : Portal{{x, low}, {x, high}});
        } else {
            const float y = grid.origin.y + float(from.row + (rows > 0 ? 1 : 0)) * grid.cell.y;
            const float low = grid.origin.x + float(from.column) * grid.cell.x + margin * grid.cell.x;
            const float high = grid.origin.x + float(from.column + 1) * grid.cell.x - margin * grid.cell.x;
            // Travelling along +Y, -X is to the left.
            portals.push_back(rows > 0 ? Portal{{low, y}, {high, y}} : Portal{{high, y}, {low, y}});
        }
    }
    return portals;
}

std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals) {
    // The start and the goal are portals of one point at either end of the sequence.
    const std::size_t count = portals.size() + 2;
    const auto portal = [&](std::size_t i) {
        if (i == 0)
            return Portal{start, start};
        if (i == count - 1)
            return Portal{goal, goal};
        return portals[i - 1];
    };
    std::vector<Vec2> corners;
    const auto add = [&](Vec2 corner) {
        if (!(corner == (corners.empty() ? start : corners.back())))
            corners.push_back(corner);
    };
    Vec2 apex = start, left = start, right = start;
    std::size_t apex_index = 0, left_index = 0, right_index = 0;
    for (std::size_t i = 1; i < count; ++i) {
        const auto [next_left, next_right] = portal(i);
        // The right side tightens when its new end lies counterclockwise of it.
        if (cross(right - apex, next_right - apex) >= 0) {
            if (apex == right || cross(left - apex, next_right - apex) < 0) {
                right = next_right;
                right_index = i;
            } else {
                // The right side crossed the left: the left end is a corner, and the scan
                // restarts from it.
                apex = left;
                apex_index = left_index;
                add(apex);
                right = left = apex;
                right_index = left_index = apex_index;
                i = apex_index;
                continue;
            }
        }
        // The left side tightens when its new end lies clockwise of it.
        if (cross(left - apex, next_left - apex) <= 0) {
            if (apex == left || cross(right - apex, next_left - apex) > 0) {
                left = next_left;
                left_index = i;
            } else {
                apex = right;
                apex_index = right_index;
                add(apex);
                right = left = apex;
                right_index = left_index = apex_index;
                i = apex_index;
                continue;
            }
        }
    }
    add(goal);
    // A corner exactly on the line through its neighbors, heading on, bends nothing.
    std::vector<Vec2> bends;
    Vec2 previous = start;
    for (std::size_t i = 0; i < corners.size(); ++i) {
        if (i + 1 < corners.size()) {
            const Vec2 in = corners[i] - previous;
            const Vec2 out = corners[i + 1] - corners[i];
            if (cross(in, out) == 0 && dot(in, out) > 0)
                continue;
        }
        bends.push_back(corners[i]);
        previous = corners[i];
    }
    return bends;
}

SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,
                         const PathSmoothingSettings &settings) {
    validate(settings);
    require_finite(start);
    for (const Vec2 waypoint : route)
        require_finite(waypoint);
    SmoothedPath result;
    if (route.empty())
        return result;
    const auto taut = [&] {
        std::vector<Vec2> points{start};
        points.insert(points.end(), route.begin(), route.end());
        std::vector<Vec2> corners;
        append_taut(points, settings, clear, corners, result.fallbacks);
        return corners;
    };
    switch (settings.method) {
    case PathSmoothing::none:
        result.waypoints.assign(route.begin(), route.end());
        break;
    case PathSmoothing::shortcut:
        result.waypoints = shortcut(start, route, clear);
        break;
    case PathSmoothing::funnel:
        result.waypoints = taut();
        break;
    case PathSmoothing::catmull_rom:
    case PathSmoothing::funnel_catmull_rom: {
        const std::vector<Vec2> corners = settings.method == PathSmoothing::catmull_rom
                                              ? distinct_corners(start, shortcut(start, route, clear))
                                              : distinct_corners(start, taut());
        if (corners.size() < 2) {
            // Every waypoint is the start itself: the route's last one is the path.
            result.waypoints.push_back(route.back());
            break;
        }
        append_spline(corners, settings.spacing, clear, result.waypoints, result.fallbacks);
        break;
    }
    case PathSmoothing::chaikin:
    case PathSmoothing::fillet: {
        const std::vector<Vec2> corners = distinct_corners(start, shortcut(start, route, clear));
        if (corners.size() < 2) {
            result.waypoints.push_back(route.back());
            break;
        }
        const std::size_t last = corners.size() - 1;
        const auto cut_at = [&](std::size_t k) {
            const Vec2 before = corners[k - 1], corner = corners[k], after = corners[k + 1];
            const bool first = k == 1, end_leg = k + 1 == last;
            if (cross(corner - before, after - corner) == 0 && dot(corner - before, after - corner) > 0)
                return CornerCut{};
            if (settings.method == PathSmoothing::chaikin)
                return chaikin_cut(cut_bound(corner, before, first), corner,
                                   cut_bound(corner, after, end_leg), settings.chaikin_rounds);
            const float in = distance(before, corner), out = distance(corner, after);
            return fillet_cut(before, corner, after, first ? in : in * 0.5f, end_leg ? out : out * 0.5f,
                              settings.fillet_radius, settings.spacing);
        };
        append_corner_cuts(corners, cut_at, clear, result.waypoints, result.fallbacks, result.sharp_corners);
        break;
    }
    }
    return result;
}

} // namespace kinetra
