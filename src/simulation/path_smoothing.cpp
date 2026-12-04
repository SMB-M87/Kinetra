#include <kinetra/simulation/path_smoothing.h>

#include <algorithm>
#include <cmath>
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

} // namespace

void validate(const PathSmoothingSettings &settings) {
    switch (settings.method) {
    case PathSmoothing::none:
    case PathSmoothing::shortcut:
    case PathSmoothing::funnel:
    case PathSmoothing::catmull_rom:
    case PathSmoothing::funnel_catmull_rom:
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
    }
    return result;
}

} // namespace kinetra
