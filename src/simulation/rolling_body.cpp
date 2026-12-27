#include <kinetra/simulation/rolling_body.h>

#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/state_text.h>

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <variant>

namespace kinetra {
namespace {

constexpr std::size_t axle_count = RollingState::axle_count;
constexpr std::size_t wheel_count = RollingState::wheel_count;

constexpr float touch_gap = 2e-4f;
constexpr float joint_height = 5e-4f;
constexpr float same_plane = 1 - 1e-6f;
constexpr float smooth_turn = 0.955f;
constexpr float support_slope = 0.5f;
constexpr float upright = 0.5f;
constexpr float swept_part = 0.85f;
constexpr int most_pieces = 8;
constexpr float least_piece = 1.f / 16;
constexpr float shorter_piece = 0.25f;
constexpr int place_rounds = 8;
constexpr float place_accuracy = 1e-6f;
constexpr int impulse_rounds = 24;
constexpr int push_rounds = 10;
constexpr int leaning_push_rounds = 3;
constexpr int lean_rounds = 3;
constexpr float axle_return_rate = 5;
constexpr float lean_stride = 0.5f;
constexpr int lean_halvings = 12;
constexpr int way_out_rounds = 4;
constexpr float way_out_reach = 100;
constexpr float slide_pull_rate = 10;
constexpr float slide_leave_speed = 0.3f;
constexpr float slide_end_slack = 1e-3f;
constexpr int sight_parts = 8;
constexpr int landing_rounds = 6;
constexpr float settle_rate = 20;
constexpr float heading_speed = 0.5f;
constexpr float landing_urgency = 5;
constexpr std::size_t bar_count = 2;
constexpr float bar_rounding = 0.3f;
constexpr int bar_parts = 8;
constexpr int bar_rounds = 14;
constexpr int bar_halvings = 24;
constexpr float bar_stride = 0.25f;
constexpr int bar_looks = 4;
constexpr float golden_share = 0.381966f;
constexpr float least_crossing = 0.05f;
constexpr int bar_ways = 16;
constexpr int bar_ends = 12;
constexpr float bar_spread = 0.5f;
constexpr std::size_t most_sights = 32;
constexpr float distance_rounding = 1e-5f;
constexpr float unbounded = std::numeric_limits<float>::infinity();

void require(bool valid, const char *message) {
    if (!valid)
        throw std::invalid_argument(message);
}

float clamped(float value, float limit) {
    return std::clamp(value, -limit, limit);
}
Vec3 clamped(Vec3 value, float limit) {
    const float size = length(value);
    return size > limit ? value * (limit / size) : value;
}
Vec3 across(Vec3 v, Vec3 normal) {
    return v - normal * dot(v, normal);
}

struct Place {
    Vec3 position;
    Quaternion rotation;
    Vec3 weight;

    bool operator==(const Place &) const = default;
    Vec3 arm(Vec3 local) const { return rotated(local - weight, rotation); }
    Vec3 at(Vec3 local) const { return position + arm(local); }
    Vec3 forward() const { return rotated({1, 0, 0}, rotation); }
    Vec3 up() const { return rotated({0, 0, 1}, rotation); }
};

struct Motion {
    Vec3 velocity;
    Vec3 turning;
};

struct Inertia {
    float mass;
    Vec3 principal;
    Quaternion rotation;

    Vec3 turning(Vec3 momentum) const {
        const Vec3 local = rotated(momentum, conjugate(rotation));
        return rotated({local.x / principal.x, local.y / principal.y, local.z / principal.z}, rotation);
    }
    Vec3 momentum(Vec3 turning) const {
        const Vec3 local = rotated(turning, conjugate(rotation));
        return rotated({local.x * principal.x, local.y * principal.y, local.z * principal.z}, rotation);
    }
    float energy(const Motion &motion) const {
        return (mass * dot(motion.velocity, motion.velocity) +
                dot(motion.turning, momentum(motion.turning))) /
               2;
    }
};

struct Row {
    Vec3 direction{}, twist{}, turned{};
    float mass{}, impulse{}, drive{};

    float speed(const Motion &motion) const {
        return dot(direction, motion.velocity) + dot(twist, motion.turning) - drive;
    }
    void apply(Motion &motion, float amount, float inverse_mass) const {
        motion.velocity = motion.velocity + direction * (amount * inverse_mass);
        motion.turning = motion.turning + turned * amount;
    }
    void solve(Motion &motion, float target, float least, float most, float inverse_mass) {
        const float wanted = std::clamp(impulse + (target - speed(motion)) * mass, least, most);
        apply(motion, wanted - impulse, inverse_mass);
        impulse = wanted;
    }
};

Row row_of(const Inertia &inertia, Vec3 direction, Vec3 arm, Vec3 driven) {
    Row row{.direction = direction, .twist = cross(arm, direction)};
    row.turned = inertia.turning(row.twist);
    row.mass = 1 / (1 / inertia.mass + dot(row.twist, row.turned));
    row.drive = dot(direction, driven);
    return row;
}

struct Touch {
    SolidHandle solid{};
    SurfacePoint surface{};
    Vec3 point{};
    float gap{};
};

enum class Hold {
    both_wheels,
    left_wheel,
    right_wheel,
    slide,
    wheel_side,
    weight,
    board,
};

struct Contact {
    Hold hold{};
    std::size_t index{};
    std::array<std::optional<Touch>, 2> wheels{};
    Vec3 arm{}, ground{}, normal{}, forward{}, side{};
    float gap{}, along{}, side_speed{};
    float forward_grip{}, side_grip{}, side_hold{};
    bool smooth{}, level{};

    bool on_axle() const { return hold < Hold::slide; }
    bool guided() const { return on_axle() || hold == Hold::slide; }
};

class Contacts {
  public:
    static constexpr std::size_t capacity = 24;
    void add(const Contact &contact) {
        if (count_ < capacity)
            contacts_[count_++] = contact;
    }
    bool covers(const Contact &contact) const {
        return std::any_of(begin(), end(), [&](const Contact &other) {
            return other.index == contact.index &&
                   (contact.guided()
                        ? other.guided()
                        : other.hold == contact.hold && other.wheels[0]->solid == contact.wheels[0]->solid);
        });
    }
    void hold_back(Contact contact) {
        contact.gap = 0;
        const auto same = std::find_if(begin(), end(), [&](const Contact &other) {
            return other.hold == contact.hold && other.index == contact.index &&
                   other.wheels[0].has_value() == contact.wheels[0].has_value() &&
                   (!contact.wheels[0] || other.wheels[0]->solid == contact.wheels[0]->solid);
        });
        if (same == end())
            add(contact);
        else
            *same = contact;
    }
    Contact *begin() { return contacts_.data(); }
    Contact *end() { return contacts_.data() + count_; }
    const Contact *begin() const { return contacts_.data(); }
    const Contact *end() const { return contacts_.data() + count_; }
    std::size_t size() const { return count_; }
    const Contact &operator[](std::size_t i) const { return contacts_[i]; }
    const Contact *guide(std::size_t axle) const {
        const auto found = std::find_if(begin(), end(), [&](const Contact &contact) {
            return contact.guided() && contact.index == axle;
        });
        return found == end() ? nullptr : found;
    }

  private:
    std::array<Contact, capacity> contacts_{};
    std::size_t count_{};
};

struct Rows {
    Row normal, forward, side;
    float earlier_load{}, earlier_side{};
};
using ContactRows = std::array<Rows, Contacts::capacity>;

struct Push {
    Vec3 force{}, torque{}, turn{};
    std::array<float, axle_count> shift{};

    Quaternion turned(float seconds) const { return rotation_about(turn, length(turn) * seconds); }
};

bool turns_along(const Contact &before, const Contact &after) {
    if (before.hold != after.hold)
        return false;
    const float same = dot(before.normal, after.normal);
    return same >= same_plane || ((before.smooth || after.smooth) && same >= smooth_turn);
}

class Stepper {
  public:
    Stepper(const SolidScene &scene, const RollingSettings &settings, const RollingControls &controls,
            RollingState &state, std::vector<SceneSurface> &near)
        : scene_(scene), set_(settings), controls_(controls), state_(state), near_(near),
          first_up_(state.up()) {
        const float size = length(settings.gravity);
        up_ = size > 0 ? -settings.gravity / size : Vec3{0, 0, 1};
    }

    void run(float seconds) {
        for (std::size_t i = 0; i < wheel_count; ++i)
            if (const auto &wheel = state_.wheels[i]; wheel && dot(wheel->normal, first_up_) > support_slope)
                lean_load_[i / 2] += wheel->load;
        search(state_.position, seconds);
        drop_lost_slides();
        leave_solids(seconds);
        keep_slides();
        float left = seconds;
        const float least = seconds * least_piece;
        for (int count = 0; count < most_pieces && left >= least; ++count)
            left -= piece(left, least);
        report(seconds);
    }

  private:
    Place place() const { return {state_.position, state_.rotation, state_.weight}; }
    Inertia inertia(Quaternion rotation) const { return {set_.mass, set_.inertia, rotation}; }
    float axle_x(std::size_t axle) const { return axle == 0 ? set_.wheelbase / 2 : -set_.wheelbase / 2; }

    void search(Vec3 from, float seconds) {
        const float reach = length(state_.weight) + set_.wheelbase + 2 * set_.track + set_.wheel_radius +
                            set_.weight_radius + set_.slide_reach +
                            (length(state_.velocity) + length(state_.weight_velocity)) * 2 * seconds +
                            length(set_.gravity) * seconds * seconds;
        scene_.surfaces_within(from, reach, near_);
        searched_ = from;
        planes_ = {};
        sights_ = {};
        shared_.reset();
        for (auto &asked : asked_)
            std::fill_n(asked.begin(), std::min(near_.size(), most_sights), std::nullopt);
        rounding_ =
            touch_gap + distance_rounding * (std::abs(from.x) + std::abs(from.y) + std::abs(from.z) + reach);
    }

    struct Asked {
        Vec3 center;
        SurfacePoint surface;
    };

    float least_distance(std::size_t ball, std::size_t near, Vec3 center) const {
        float least = near_[near].surface.distance - length(center - searched_);
        if (near < most_sights)
            if (const auto &last = asked_[ball][near])
                least = std::max(least, last->surface.distance - length(center - last->center));
        return least - rounding_;
    }

    SurfacePoint surface_near(std::size_t ball, std::size_t near, Vec3 center) const {
        const Solid &solid = scene_.solid(near_[near].solid);
        if (near >= most_sights)
            return nearest_surface(solid, center);
        auto &last = asked_[ball][near];
        if (!last || last->center != center)
            last = Asked{center, nearest_surface(solid, center)};
        return last->surface;
    }

    std::optional<Touch> touch(std::size_t ball, std::size_t near, Vec3 center, float radius,
                               float reach) const {
        if (least_distance(ball, near, center) - radius > reach)
            return std::nullopt;
        const SolidHandle solid = near_[near].solid;
        const SurfacePoint surface = surface_near(ball, near, center);
        if (!(surface.distance - radius <= reach))
            return std::nullopt;
        return Touch{solid, surface, surface.on_surface(center), surface.distance - radius};
    }

    std::optional<Touch> support(std::size_t ball, Vec3 center, Vec3 up) const {
        std::optional<Touch> best;
        const auto rank = [](const Touch &touch) {
            return touch.gap + (touch.surface.kind == SurfaceKind::edge ? joint_height : 0);
        };
        for (std::size_t near = 0; near < near_.size(); ++near) {
            const float reach = best ? std::min(set_.track, rank(*best)) : set_.track;
            const auto found = touch(ball, near, center, set_.wheel_radius, reach);
            if (found && dot(found->surface.normal, up) > support_slope &&
                (!best || rank(*found) < rank(*best)))
                best = found;
        }
        return best;
    }

    std::array<Vec3, 2> wheel_centers(const Place &at, std::size_t axle, float lean) const {
        const float half = set_.track / 2;
        const Vec3 out{0, half * kinetra::cos(lean), half * kinetra::sin(lean)};
        const Vec3 middle{axle_x(axle), 0, 0};
        return {at.at(middle + out), at.at(middle - out)};
    }

    static NearestSlideEdge nearest_on_edge(const Solid &solid, std::size_t edge, Vec3 point) {
        if (const auto nearest = nearest_slide_edge(solid, point); nearest->edge == edge)
            return *nearest;
        const auto start = slide_edge_at(solid, edge, 0);
        const auto line = slide_edge(solid, edge);
        const float along = std::clamp(dot(point - start.point, start.direction), 0.f, line.length);
        const auto at = slide_edge_at(solid, edge, along);
        return {edge, along, length(point - at.point) - line.radius, at};
    }

    std::optional<Contact> slide_contact(const Place &at, std::size_t axle, SolidHandle solid,
                                         std::size_t edge) const {
        const Vec3 center = at.at({axle_x(axle), 0, 0});
        if (edge >= slide_edge_count(scene_.solid(solid)))
            return std::nullopt;
        const auto line = slide_edge(scene_.solid(solid), edge);
        const auto nearest = nearest_on_edge(scene_.solid(solid), edge, center);
        const Vec3 direction = nearest.at.direction, offset = center - nearest.at.point;
        const Vec3 normal = normalized(across(up_, direction));
        if (normal == Vec3{} || (!line.closed && std::abs(dot(offset, direction)) > slide_end_slack))
            return std::nullopt;
        Contact contact{.hold = Hold::slide, .index = axle};
        contact.wheels[0] = Touch{solid, {0, normal, SurfaceKind::smooth}, nearest.at.point, 0};
        contact.normal = normal;
        contact.forward = direction;
        contact.side = cross(normal, direction);
        contact.arm = center - at.position;
        contact.ground = contact.arm - normal * set_.wheel_radius;
        contact.gap = dot(offset, normal) - line.radius - set_.wheel_radius;
        contact.along = nearest.along;
        contact.side_speed = -dot(offset, contact.side) * slide_pull_rate;
        contact.forward_grip = set_.slide_grip;
        contact.side_hold = set_.slide_hold;
        contact.smooth = contact.level = true;
        return contact;
    }

    float free_lean(const Place &at, std::size_t axle, float from, float to, float pressed) const {
        const float arm = set_.track / 2;
        for (std::size_t near = 0; near < near_.size(); ++near)
            for (std::size_t side = 0; side < 2; ++side) {
                const std::size_t ball = 2 * axle + side;
                const float travel = std::abs(to - from) * arm;
                if (travel <= touch_gap)
                    return to;
                const auto gap = [&](float lean) {
                    return surface_near(ball, near, wheel_centers(at, axle, lean)[side]).distance -
                           set_.wheel_radius;
                };
                if (least_distance(ball, near, wheel_centers(at, axle, from)[side]) - set_.wheel_radius >
                    travel)
                    continue;
                const float first = gap(from), least = std::min({0.f, pressed, first}) - place_accuracy;
                if (first - travel >= least)
                    continue;
                const int strides = 1 + static_cast<int>(travel / (lean_stride * set_.wheel_radius));
                const float stride = (to - from) / static_cast<float>(strides);
                for (int i = 1; i <= strides; ++i) {
                    float blocked = i == strides ? to : from + stride * static_cast<float>(i);
                    if (gap(blocked) >= least)
                        continue;
                    float free = from + stride * static_cast<float>(i - 1);
                    for (int halving = 0; halving < lean_halvings; ++halving) {
                        const float middle = (free + blocked) / 2;
                        (gap(middle) >= least ? free : blocked) = middle;
                    }
                    to = free;
                    break;
                }
            }
        return to;
    }

    std::optional<Contact> axle_contact(const Place &at, std::size_t axle, float &lean,
                                        int rounds = lean_rounds) const {
        const Vec3 up = at.up();
        std::array<Vec3, 2> centers{};
        std::array<std::optional<Touch>, 2> wheels{};
        const auto look = [&] {
            centers = wheel_centers(at, axle, lean);
            wheels = {support(2 * axle, centers[0], up), support(2 * axle + 1, centers[1], up)};
        };
        const float first = lean;
        for (int round = 0;; ++round) {
            look();
            if (!wheels[0] || !wheels[1] || round == rounds)
                break;
            const float next =
                clamped(lean - (wheels[0]->gap - wheels[1]->gap) / set_.track, set_.lean_limit);
            if (std::abs(next - lean) <= place_accuracy)
                break;
            lean = next;
        }
        const auto gap = [](const std::optional<Touch> &wheel) { return wheel ? wheel->gap : 0; };
        if (const float free = free_lean(at, axle, first, lean, std::min(gap(wheels[0]), gap(wheels[1])));
            free != lean) {
            lean = free;
            look();
        }
        if (!wheels[0] && !wheels[1])
            return std::nullopt;
        Contact contact{.index = axle, .wheels = wheels};
        Vec3 center;
        if (wheels[0] && wheels[1] && std::abs(wheels[0]->gap - wheels[1]->gap) <= touch_gap) {
            contact.hold = Hold::both_wheels;
            contact.gap = (wheels[0]->gap + wheels[1]->gap) / 2;
            contact.normal = normalized(wheels[0]->surface.normal + wheels[1]->surface.normal);
            center = (centers[0] + centers[1]) / 2;
        } else {
            const std::size_t lower = !wheels[1] || (wheels[0] && wheels[0]->gap <= wheels[1]->gap) ? 0 : 1;
            contact.hold = lower == 0 ? Hold::left_wheel : Hold::right_wheel;
            contact.gap = wheels[lower]->gap;
            contact.normal = wheels[lower]->surface.normal;
            center = centers[lower];
        }
        contact.smooth = (wheels[0] && wheels[0]->surface.kind == SurfaceKind::smooth) ||
                         (wheels[1] && wheels[1]->surface.kind == SurfaceKind::smooth);
        contact.level = contact.hold == Hold::both_wheels && wheels[0]->surface.kind != SurfaceKind::edge &&
                        wheels[1]->surface.kind != SurfaceKind::edge;
        const Vec3 ahead = normalized(across(at.forward(), contact.normal));
        const Vec3 left = cross(contact.normal, ahead);
        const float slope = (axle == 0 ? set_.steer : -set_.steer) * kinetra::sin(lean) / kinetra::cos(lean);
        const float size = std::sqrt(1 + slope * slope);
        contact.forward = (ahead + left * slope) / size;
        contact.side = (left - ahead * slope) / size;
        contact.arm = center - at.position;
        contact.ground = contact.arm - contact.normal * set_.wheel_radius;
        contact.forward_grip = set_.rolling_drag + controls_.brake * set_.brake_grip;
        contact.side_grip = set_.grip;
        return contact;
    }

    void add_ball(Contacts &contacts, const Place &at, Hold hold, std::size_t index, Vec3 center,
                  float radius, const std::optional<Touch> &under,
                  std::optional<SolidHandle> slid = std::nullopt) const {
        const std::size_t ball = hold == Hold::weight ? wheel_count : index;
        for (std::size_t near = 0; near < near_.size(); ++near) {
            const auto found = touch(ball, near, center, radius, touch_gap);
            if (!found || (under && under->solid == found->solid))
                continue;
            if (under && dot(found->point - under->point, under->surface.normal) <= joint_height)
                continue;
            Contact contact{.hold = hold, .index = index};
            contact.wheels[0] = found;
            contact.normal = found->surface.normal;
            contact.forward = any_perpendicular(contact.normal);
            contact.side = cross(contact.normal, contact.forward);
            contact.arm = center - at.position;
            contact.ground = found->point - at.position;
            contact.gap = found->gap;
            if (slid == found->solid)
                contact.forward_grip = contact.side_grip = set_.slide_grip;
            else if (hold == Hold::weight || !under)
                contact.forward_grip = contact.side_grip = set_.weight_grip;
            contacts.add(contact);
        }
    }

    struct Bar {
        Vec3 front, back;
        Vec3 at(float part) const { return front + (back - front) * part; }
    };

    struct Crossing {
        Vec3 center, normal;
        float depth;
    };

    struct Plane {
        Vec3 normal;
        float offset;
    };

    struct Sight {
        Bar bar;
        float clear;
    };

    Bar board_bar(const Place &at, std::size_t side) const {
        const float aside = side == 0 ? set_.track / 2 : -set_.track / 2;
        const float height = set_.board_height + bar_rounding * set_.wheel_radius;
        return {at.at({axle_x(0), aside, height}), at.at({axle_x(1), aside, height})};
    }

    std::optional<float> way_out(const Solid &solid, Vec3 from, Vec3 way) const {
        const auto inside = [&](float moved) {
            return !(nearest_surface(solid, from + way * moved).distance > 0);
        };
        float within = 0;
        for (int i = 1; i <= bar_ways; ++i) {
            float out = set_.wheelbase * static_cast<float>(i) / bar_ways;
            if (inside(out)) {
                within = out;
                continue;
            }
            for (int halving = 0; halving < bar_ends; ++halving) {
                const float middle = (within + out) / 2;
                (inside(middle) ? within : out) = middle;
            }
            const bool free = std::ranges::none_of(near_, [&](const SceneSurface &other) {
                return nearest_surface(scene_.solid(other.solid), from + way * out).distance < 0;
            });
            return free ? std::optional{out} : std::nullopt;
        }
        return std::nullopt;
    }

    std::optional<Crossing> crossing_along(const Solid &solid, const Bar &bar, float entry, float exit,
                                           Vec3 way) const {
        std::optional<Crossing> deepest;
        for (int i = 0; i <= bar_looks; ++i) {
            const float share = (static_cast<float>(i) + 0.5f) / (bar_looks + 1);
            const Vec3 from = bar.at(entry + (exit - entry) * share);
            const auto depth = way_out(solid, from, way);
            if (!depth)
                return std::nullopt;
            if (!deepest || *depth > deepest->depth)
                deepest = Crossing{from, way, *depth};
        }
        return deepest;
    }

    std::optional<Crossing> crossed_edge(const Solid &solid, const Bar &bar, float inside) const {
        const auto outside = [&](float part) { return nearest_surface(solid, bar.at(part)).distance > 0; };
        if (!outside(0) || !outside(1))
            return std::nullopt;
        float before = 0, entered = inside, left = inside, after = 1;
        for (int i = 0; i < bar_halvings; ++i) {
            const float first = (before + entered) / 2, second = (left + after) / 2;
            (outside(first) ? before : entered) = first;
            (outside(second) ? after : left) = second;
        }
        const Vec3 along = normalized(bar.back - bar.front);
        const Vec3 in = nearest_surface(solid, bar.at(before)).normal;
        const Vec3 out = nearest_surface(solid, bar.at(after)).normal;
        const Vec3 line = cross(in, out), over = cross(along, line);
        if (length(line) > least_crossing && length(over) > least_crossing * length(line))
            return crossing_along(solid, bar, before, after,
                                  dot(over, in + out) < 0 ? -normalized(over) : normalized(over));
        const Vec3 level = across(up_, along), beside = cross(in, along);
        const bool askew = length(beside) > least_crossing;
        const Vec3 first = askew             ? normalized(beside)
                           : level == Vec3{} ? any_perpendicular(along)
                                             : normalized(level);
        const Vec3 second = askew ? cross(in, first) : cross(along, first);
        std::optional<Crossing> nearest;
        for (const Vec3 way : {first, -first, second, -second})
            if (const auto found = crossing_along(solid, bar, before, after, way);
                found && (!nearest || found->depth < nearest->depth))
                nearest = found;
        return nearest;
    }

    struct BarTouch {
        Touch touch;
        float part;
        bool crossed;
    };

    static bool above_field(const Field &field, const Pose &pose, const Bar &bar, float room) {
        const Vec3 front = to_local(pose, bar.front), back = to_local(pose, bar.back);
        const auto lines_within = [&](const std::vector<float> &lines, float one, float other) {
            const auto first = std::ranges::upper_bound(lines, std::min(one, other) - room);
            const auto last = std::ranges::lower_bound(lines, std::max(one, other) + room);
            return std::pair{first == lines.begin() ? first : first - 1,
                             last == lines.end() ? last : last + 1};
        };
        const auto &grid = field.grid();
        const auto [first_column, last_column] = lines_within(grid.x, front.x, back.x);
        const auto [first_row, last_row] = lines_within(grid.y, front.y, back.y);
        float highest = -unbounded;
        for (auto row = first_row; row != last_row; ++row)
            for (auto column = first_column; column != last_column; ++column)
                highest = std::max(highest, field
                                                .corner(static_cast<std::size_t>(column - grid.x.begin()),
                                                        static_cast<std::size_t>(row - grid.y.begin()))
                                                .z);
        return std::min(front.z, back.z) - highest > room;
    }

    Touch bar_point(const Bar &bar, SolidHandle handle, float part) const {
        const float radius = bar_rounding * set_.wheel_radius;
        const Vec3 center = bar.at(part);
        const SurfacePoint surface = nearest_surface(scene_.solid(handle), center);
        return Touch{handle, surface, surface.on_surface(center), surface.distance - radius};
    }

    std::optional<BarTouch> bar_touch(const Bar &bar, std::size_t side, std::size_t near, float reach) const {
        const SolidHandle handle = near_[near].solid;
        const Solid &solid = scene_.solid(handle);
        const float radius = bar_rounding * set_.wheel_radius, half = set_.wheelbase / 2;
        const float sure = reach + rounding_;
        const auto behind = [&](const Plane &plane) {
            return std::min(dot(plane.normal, bar.front), dot(plane.normal, bar.back)) - plane.offset -
                       radius >
                   sure;
        };
        const float away = std::max(length(bar.front - searched_), length(bar.back - searched_));
        if (near_[near].surface.distance - away - radius > sure)
            return std::nullopt;
        if (const Field *field = std::get_if<Field>(&solid.shape());
            field && above_field(*field, solid.pose(), bar, reach + radius))
            return std::nullopt;
        const bool kept = near < most_sights, flat_sided = std::holds_alternative<Block>(solid.shape());
        if (const SurfacePoint &seen = near_[near].surface; kept && flat_sided && !planes_[near])
            planes_[near] = Plane{seen.normal, dot(seen.normal, searched_) - seen.distance};
        if (kept && planes_[near] && behind(*planes_[near]))
            return std::nullopt;
        if (const auto &seen = sights_[side][kept ? near : 0]; kept && seen) {
            const float moved =
                std::max(length(bar.front - seen->bar.front), length(bar.back - seen->bar.back));
            if (seen->clear - moved > sure)
                return std::nullopt;
        }
        const auto distance = [&](float part) { return nearest_surface(solid, bar.at(part)).distance; };
        const SurfacePoint middle = nearest_surface(solid, bar.at(0.5f));
        if (kept && flat_sided) {
            planes_[near] = Plane{middle.normal, dot(middle.normal, middle.on_surface(bar.at(0.5f)))};
            if (behind(*planes_[near]))
                return std::nullopt;
        }
        float nearest = 0.5f, least = middle.distance;
        const auto look = [&](float part) {
            if (const float found = distance(part); found < least) {
                least = found;
                nearest = part;
            }
        };
        const auto out_of_reach = [&](int spacing) {
            const float clear = least - radius - half * static_cast<float>(spacing) / bar_parts;
            if (kept)
                sights_[side][near] = Sight{bar, clear};
            return clear > sure;
        };
        if (out_of_reach(bar_parts))
            return std::nullopt;
        look(0);
        look(1);
        for (int spacing = bar_parts / 2; spacing >= 1; spacing /= 2) {
            if (out_of_reach(spacing))
                return std::nullopt;
            if (spacing == 1)
                break;
            for (int i = spacing / 2; i < bar_parts; i += spacing)
                look(static_cast<float>(i) / bar_parts);
        }
        float low = std::max(0.f, nearest - 1.f / bar_parts), high = std::min(1.f, nearest + 1.f / bar_parts);
        float inner = low + (high - low) * golden_share, outer = high - (high - low) * golden_share;
        float at_inner = distance(inner), at_outer = distance(outer);
        for (int round = 0; round < bar_rounds; ++round) {
            const float unseen = (high - low) * golden_share * set_.wheelbase;
            if (std::min(at_inner, at_outer) - radius - unseen > sure)
                return std::nullopt;
            if (at_inner < at_outer) {
                high = outer;
                outer = inner;
                at_outer = at_inner;
                inner = low + (high - low) * golden_share;
                at_inner = distance(inner);
            } else {
                low = inner;
                inner = outer;
                at_inner = at_outer;
                outer = high - (high - low) * golden_share;
                at_outer = distance(outer);
            }
        }
        const float part = (low + high) / 2;
        const SurfacePoint surface = nearest_surface(solid, bar.at(part));
        if (surface.distance - radius > reach)
            return std::nullopt;
        if (surface.distance > 0)
            return BarTouch{bar_point(bar, handle, part), part, false};
        const Crossing found = crossed_edge(solid, bar, part)
                                   .value_or(Crossing{bar.at(part), surface.normal, -surface.distance});
        return BarTouch{Touch{handle,
                              {-found.depth, found.normal, surface.kind},
                              found.center + found.normal * found.depth,
                              -found.depth - radius},
                        part, true};
    }

    float bar_end(const Bar &bar, SolidHandle handle, float touching, float free) const {
        if (bar_point(bar, handle, free).gap <= touch_gap)
            return free;
        for (int i = 0; i < bar_ends; ++i) {
            const float middle = (touching + free) / 2;
            (bar_point(bar, handle, middle).gap <= touch_gap ? touching : free) = middle;
        }
        return touching;
    }

    void add_bar(Contacts &contacts, const Place &at, std::size_t index, const Touch &found) const {
        Contact contact{.hold = Hold::board, .index = index};
        contact.wheels[0] = found;
        contact.normal = found.surface.normal;
        contact.ground = found.point - at.position;
        contact.arm = contact.ground + contact.normal * found.surface.distance;
        const Vec3 sliding = normalized(across(contact_velocity(contact), contact.normal));
        contact.forward = sliding == Vec3{} ? any_perpendicular(contact.normal) : sliding;
        contact.side = cross(contact.normal, contact.forward);
        contact.gap = found.gap;
        contact.forward_grip = contact.side_grip = set_.slide_grip;
        contacts.add(contact);
    }

    void add_board(Contacts &contacts, const Place &at) const {
        if (state_.sliding())
            return;
        for (std::size_t side = 0; side < bar_count; ++side) {
            const Bar bar = board_bar(at, side);
            for (std::size_t near = 0; near < near_.size(); ++near) {
                const auto found = bar_touch(bar, side, near, touch_gap);
                if (!found)
                    continue;
                const SolidHandle solid = near_[near].solid;
                const float inset = bar_rounding * set_.wheel_radius / set_.wheelbase;
                const float front =
                    found->crossed ? found->part : bar_end(bar, solid, found->part, 0) + inset;
                const float back = found->crossed ? found->part : bar_end(bar, solid, found->part, 1) - inset;
                if ((back - front) * set_.wheelbase <= bar_spread * set_.wheel_radius) {
                    add_bar(contacts, at, 2 * side, found->touch);
                    continue;
                }
                add_bar(contacts, at, 2 * side, bar_point(bar, solid, front));
                add_bar(contacts, at, 2 * side + 1, bar_point(bar, solid, back));
            }
        }
    }

    using Touching = std::array<std::array<bool, most_sights>, bar_count>;

    struct Shared {
        Place start, end;
        float share;
    };

    float board_gap(const Place &at, float reach, const Touching &left_out = {}) const {
        float least = unbounded;
        for (std::size_t side = 0; side < bar_count; ++side) {
            const Bar bar = board_bar(at, side);
            for (std::size_t near = 0; near < near_.size(); ++near) {
                if (near < most_sights && left_out[side][near])
                    continue;
                if (const auto found = bar_touch(bar, side, near, reach))
                    least = std::min(least, found->touch.gap);
            }
        }
        return least;
    }

    bool board_near(const Place &at, float reach, const Touching &left_out) const {
        for (std::size_t side = 0; side < bar_count; ++side) {
            const Bar bar = board_bar(at, side);
            for (std::size_t near = 0; near < near_.size(); ++near)
                if (!(near < most_sights && left_out[side][near]) && bar_touch(bar, side, near, reach))
                    return true;
        }
        return false;
    }

    Touching board_touching(const Place &at) const {
        Touching touching{};
        for (std::size_t side = 0; side < bar_count; ++side) {
            const Bar bar = board_bar(at, side);
            for (std::size_t near = 0; near < std::min(near_.size(), most_sights); ++near)
                touching[side][near] = bar_touch(bar, side, near, touch_gap).has_value();
        }
        return touching;
    }

    float board_share(const Place &start, const Place &end) {
        if (state_.sliding())
            return 1;
        if (!shared_ || shared_->start != start || shared_->end != end)
            shared_ = Shared{start, end, share_of_board(start, end)};
        return shared_->share;
    }

    float share_of_board(const Place &start, const Place &end) const {
        float travel = 0;
        for (std::size_t side = 0; side < bar_count; ++side) {
            const Bar from = board_bar(start, side), to = board_bar(end, side);
            travel = std::max({travel, length(to.front - from.front), length(to.back - from.back)});
        }
        if (travel <= place_accuracy)
            return 1;
        const Touching touching = board_touching(start);
        if (!board_near(start, travel, touching))
            return 1;
        const float deepest = (1 - swept_part) * set_.wheel_radius;
        const int strides = 1 + static_cast<int>(travel / (bar_stride * set_.wheel_radius));
        Place before = start;
        for (int i = 1; i <= strides; ++i) {
            const float part = static_cast<float>(i) / static_cast<float>(strides);
            const Place at{lerp(start.position, end.position, part),
                           slerp(start.rotation, end.rotation, part), lerp(start.weight, end.weight, part)};
            const float after = board_gap(at, -deepest, touching);
            if (after < -deepest) {
                const float free = std::clamp(board_gap(before, travel, touching), 0.f, travel);
                return (static_cast<float>(i - 1) + (free + deepest / 2) / (free - after)) /
                       static_cast<float>(strides);
            }
            before = at;
        }
        return 1;
    }

    Contacts contacts_at(const Place &at, std::array<float, axle_count> &leans, int rounds = lean_rounds,
                         bool with_board = true) const {
        Contacts contacts;
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            std::array<std::optional<Touch>, 2> under{};
            std::optional<SolidHandle> slid;
            if (const auto &slide = state_.slides[axle]) {
                slid = slide->solid;
                if (const auto contact = slide_contact(at, axle, slide->solid, slide->edge))
                    contacts.add(*contact);
            } else if (const auto contact = axle_contact(at, axle, leans[axle], rounds)) {
                contacts.add(*contact);
                under = contact->wheels;
            }
            const auto centers = wheel_centers(at, axle, leans[axle]);
            for (std::size_t side = 0; side < 2; ++side)
                add_ball(contacts, at, Hold::wheel_side, 2 * axle + side, centers[side], set_.wheel_radius,
                         under[side], slid);
        }
        add_ball(contacts, at, Hold::weight, 0, at.position, set_.weight_radius, std::nullopt);
        if (with_board)
            add_board(contacts, at);
        return contacts;
    }

    Vec3 contact_velocity(const Contact &contact) const {
        return state_.velocity + cross(state_.angular_velocity, contact.arm) -
               rotated(state_.weight_velocity, state_.rotation);
    }

    float axle_speed(const Contact &contact) const { return dot(contact_velocity(contact), contact.normal); }

    void drop_lost_slides() {
        for (auto &slide : state_.slides)
            if (slide && !(controls_.slide && scene_.contains(slide->solid)))
                slide.reset();
    }

    void hold_slides() {
        const Place at = place();
        const auto fits = [&](const Contact &contact) {
            const float aside = contact.side_speed / slide_pull_rate;
            return dot(at.up(), contact.normal) >= upright && contact.gap > -set_.wheel_radius &&
                   contact.gap * contact.gap + aside * aside <= set_.slide_reach * set_.slide_reach &&
                   !(contact.gap > touch_gap && axle_speed(contact) > slide_leave_speed) &&
                   std::abs(dot(at.forward(), contact.forward)) >= kinetra::cos(set_.slide_angle);
        };
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            auto &slide = state_.slides[axle];
            if (!slide)
                continue;
            const auto contact = slide_contact(at, axle, slide->solid, slide->edge);
            if (contact && fits(*contact))
                slide->along = contact->along;
            else
                slide.reset();
        }
        if (!controls_.slide || (state_.slides[0] && state_.slides[1]))
            return;
        for (const auto &near : near_) {
            const Solid &solid = scene_.solid(near.solid);
            std::array<std::optional<SlideHold>, axle_count> best{};
            float closest = unbounded;
            for (std::size_t source = 0; source < axle_count; ++source) {
                const auto nearest = nearest_slide_edge(solid, at.at({axle_x(source), 0, 0}));
                if (!nearest)
                    break;
                auto held = state_.slides;
                float off = 0;
                for (std::size_t axle = 0; axle < axle_count; ++axle) {
                    if (held[axle])
                        continue;
                    const auto contact = slide_contact(at, axle, near.solid, nearest->edge);
                    if (!contact || !fits(*contact))
                        break;
                    const float aside = contact->side_speed / slide_pull_rate;
                    off += contact->gap * contact->gap + aside * aside;
                    held[axle] = SlideHold{near.solid, nearest->edge, contact->along};
                }
                if (held[0] && held[1] && off < closest) {
                    closest = off;
                    best = held;
                }
            }
            if (best[0]) {
                state_.slides = best;
                return;
            }
        }
    }

    void keep_slides() {
        hold_slides();
        if (!state_.slides[0] || !state_.slides[1])
            state_.slides = {};
    }

    void move_weight(float seconds) {
        if (state_.weight_contact) {
            state_.weight_velocity = {};
            return;
        }
        const Vec3 offset = controls_.weight - state_.weight;
        const float left = length(offset);
        const float fastest = std::min(
            {controls_.weight_speed, left / seconds, std::sqrt(2 * controls_.weight_acceleration * left)});
        const Vec3 wanted = left > 0 ? offset * (fastest / left) : Vec3{};
        state_.weight_velocity = state_.weight_velocity + clamped(wanted - state_.weight_velocity,
                                                                  controls_.weight_acceleration * seconds);
    }

    float turn_rate(float wanted, float seconds) const { return std::min(wanted, 0.5f / seconds); }

    void balance(Push &push, const Place &at, const Contacts &contacts, float seconds) const {
        Vec3 normal{};
        float lean = 0, room = 0;
        std::array<float, axle_count> rooms{};
        std::size_t held = 0, level = 0;
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            const Contact *contact = contacts.guide(axle);
            if (!contact || contact->gap > touch_gap)
                continue;
            normal = normal + contact->normal;
            ++held;
            if (contact->hold != Hold::both_wheels)
                continue;
            ++level;
            lean += state_.axle_lean[axle];
            rooms[axle] = lean_load_[axle] * set_.track / 2;
            room += rooms[axle];
        }
        const Vec3 up = at.up();
        normal = normalized(normal);
        if (held == 0 || dot(up, normal) < upright)
            return;
        const Vec3 ahead = normalized(across(at.forward(), normal)), left = cross(normal, ahead);
        lean = level > 0 ? lean / static_cast<float>(level) : kinetra::atan2(dot(up, left), dot(up, normal));
        const float rate = turn_rate(set_.lean_rate, seconds);
        const float height = set_.mass * state_.weight.z * state_.weight.z;
        const float wanted = clamped(controls_.lean, set_.lean_limit) - lean;
        const float roll =
            clamped((set_.inertia.x + height) *
                        (rate * rate * wanted + 2 * rate * dot(state_.angular_velocity, ahead)),
                    room + set_.balance_help);
        push.torque = push.torque - ahead * roll;
        if (const float carried = clamped(roll, room); room > 0)
            for (std::size_t axle = 0; axle < axle_count; ++axle) {
                if (!(rooms[axle] > 0))
                    continue;
                const Contact &contact = *contacts.guide(axle);
                push.shift[axle] = carried * (rooms[axle] / room) / set_.track;
                const Vec3 shifted = (contact.wheels[1]->surface.normal - contact.wheels[0]->surface.normal) *
                                     push.shift[axle];
                const Vec3 course = normalized(contact_velocity(contact));
                const Vec3 drift = shifted - course * std::max(0.f, dot(shifted, course));
                push.force = push.force + drift;
                push.torque = push.torque + cross(contact.arm, drift);
            }
    }

    void balance_on_board(Push &push, const Place &at, const Contact &board, float seconds) const {
        const Vec3 up = at.up();
        if (dot(up, board.normal) < upright)
            return;
        const Vec3 ahead = normalized(across(at.forward(), board.normal)), left = cross(board.normal, ahead);
        const float lean = kinetra::atan2(dot(up, left), dot(up, board.normal));
        const float rate = turn_rate(set_.lean_rate, seconds);
        const float height = set_.mass * state_.weight.z * state_.weight.z;
        const float wanted = clamped(controls_.lean, set_.lean_limit) - lean;
        const float roll =
            clamped((set_.inertia.x + height) *
                        (rate * rate * wanted + 2 * rate * dot(state_.angular_velocity, ahead)),
                    set_.balance_help);
        push.torque = push.torque - ahead * roll;
    }

    void settle(Push &push, const Place &at, std::size_t lifted, float seconds) const {
        const Vec3 from = at.at({axle_x(lifted), 0, 0});
        const auto ground = scene_.sweep(from, from - at.up() * set_.wheelbase, set_.wheel_radius);
        if (!ground)
            return;
        const float toward = lifted == 0 ? 1.f : -1.f;
        const float left = toward * kinetra::atan2(ground->distance, set_.wheelbase);
        const float turning = dot(state_.angular_velocity, rotated({0, 1, 0}, at.rotation));
        const float rate = turn_rate(settle_rate, seconds);
        const float wanted =
            clamped(set_.inertia.y * (rate * rate * left - 2 * rate * turning), set_.settle_help);
        const float work = wanted * (turning + wanted / set_.inertia.y * seconds / 2) * seconds;
        const float ride = set_.mass * dot(state_.velocity, state_.velocity) / 2;
        const float paid = std::clamp(work, 0.f, ride);
        const float torque = work > 0 ? wanted * (paid / work) : wanted;
        push.torque = push.torque + rotated({0, torque, 0}, at.rotation);
        if (paid > 0)
            push.force =
                push.force - state_.velocity * (set_.mass * (1 - std::sqrt(1 - paid / ride)) / seconds);
    }

    struct Landing {
        Vec3 normal, velocity;
        float seconds;
    };
    std::optional<Landing> landing(const Place &at) const {
        auto seen = landing_from(at.position);
        if (!seen)
            return seen;
        Vec3 low = seen->normal, high = low;
        bool between = false;
        for (int round = 0; round < landing_rounds; ++round) {
            const Vec3 stand = between ? normalized(low + high) : high;
            const auto next = landing_from(at.position - stand * length(at.weight));
            if (!next)
                break;
            if (next->seconds > seen->seconds) {
                seen->velocity = next->velocity;
                seen->seconds = next->seconds;
            }
            const bool onward = dot(next->normal - stand, high - low) >= 0;
            const bool settled = !between && next->normal == stand;
            if (between || !onward) {
                between = true;
                (onward ? low : high) = stand;
            } else {
                low = stand;
                high = next->normal;
            }
            if (settled)
                break;
        }
        seen->normal = between ? normalized(low + high) : high;
        return seen;
    }

    std::optional<Landing> landing_from(Vec3 from) const {
        const float part = set_.landing_sight / sight_parts;
        Vec3 velocity = state_.velocity;
        for (int i = 0; i < sight_parts; ++i) {
            const Vec3 to = from + velocity * part + set_.gravity * (part * part / 2);
            if (const auto hit = scene_.sweep(from, to, set_.wheel_radius)) {
                const float whole = length(to - from);
                const float share = whole > 0 ? hit->distance / whole : 0;
                velocity = velocity + set_.gravity * (part * share);
                if (dot(hit->surface.normal, up_) <= 0)
                    return std::nullopt;
                return Landing{hit->surface.normal, velocity, (static_cast<float>(i) + share) * part};
            }
            from = to;
            velocity = velocity + set_.gravity * part;
        }
        return std::nullopt;
    }

    void fly(Push &push, const Place &at, float seconds) const {
        const Vec3 local = rotated(state_.angular_velocity, conjugate(at.rotation));
        const auto spun = [&](float wanted, float now, float inertia) {
            return wanted == 0 ? 0 : clamped((wanted - now) * inertia / seconds, set_.spin_torque);
        };
        Vec3 torque{spun(controls_.spin.x, local.x, set_.inertia.x),
                    spun(controls_.spin.y, local.y, set_.inertia.y),
                    spun(controls_.spin.z, local.z, set_.inertia.z)};
        if (const auto ground = set_.landing_help > 0 ? landing(at) : std::nullopt) {
            const Vec3 up = at.up(), axis = cross(up, ground->normal);
            const float angle = kinetra::atan2(length(axis), dot(up, ground->normal));
            const Vec3 about = axis == Vec3{} ? at.forward() : normalized(axis);
            Vec3 error = rotated(about * angle, conjugate(at.rotation));
            const Quaternion level = rotation_about(about, angle);
            const Vec3 ahead = rotated(at.forward(), level);
            Vec3 course = across(ground->velocity, ground->normal);
            if (length(course) > heading_speed) {
                course = dot(course, ahead) < 0 ? -course : course;
                error.z += kinetra::atan2(dot(cross(ahead, course), ground->normal), dot(ahead, course));
            }
            const auto unasked = [&](Vec3 value) {
                return Vec3{controls_.spin.x == 0 ? value.x : 0, controls_.spin.y == 0 ? value.y : 0,
                            controls_.spin.z == 0 ? value.z : 0};
            };
            const Inertia own{set_.mass, set_.inertia, {}};
            const auto rate_for = [&](const Landing &landing) {
                return turn_rate(
                    std::max(set_.lean_rate, landing_urgency / std::max(landing.seconds, seconds)), seconds);
            };
            const auto wheels = landing_from(at.position - rotated(at.weight, at.rotation));
            const float rate = rate_for(*ground),
                        brake_rate = wheels ? std::max(rate, rate_for(*wheels)) : rate;
            torque = torque - clamped(own.momentum(unasked(local)) * (2 * brake_rate), set_.landing_help);
            error = unasked(error);
            if (length(error) > 0) {
                const float stoppable = std::sqrt(2 * set_.landing_help / length(own.momentum(error)));
                push.turn = rotated(error * std::min(rate, stoppable), at.rotation);
            }
        }
        push.torque = push.torque + rotated(torque, at.rotation);
    }

    Push push_at(const Place &at, const Contacts &contacts, float seconds) const {
        Push push;
        const float speed = length(state_.velocity);
        push.force = set_.gravity * set_.mass - state_.velocity * (set_.air_drag * set_.mass * speed);
        std::size_t held = 0, lifted = 0;
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            const Contact *contact = contacts.guide(axle);
            if (!contact || (contact->on_axle() && contact->gap > touch_gap)) {
                lifted = axle;
                continue;
            }
            if (contact->on_axle() && held == 0)
                push.force = push.force + normalized(across(at.forward(), contact->normal)) * controls_.push;
            ++held;
        }
        if (held == 1 && set_.settle_help > 0)
            settle(push, at, lifted, seconds);
        const Vec3 up = at.up();
        const Contact *board = nullptr;
        for (const Contact &contact : contacts)
            if (contact.hold == Hold::board && (!board || dot(contact.normal, up) > dot(board->normal, up)))
                board = &contact;
        if (held > 0)
            balance(push, at, contacts, seconds);
        else if (board)
            balance_on_board(push, at, *board, seconds);
        else if (std::ranges::none_of(contacts, [](const Contact &contact) { return !contact.guided(); }))
            fly(push, at, seconds);
        return push;
    }

    void kick(Motion &motion, const Push &push, const Inertia &inertia, float seconds) const {
        motion.velocity = motion.velocity + push.force * (seconds / set_.mass);
        motion.turning = motion.turning + inertia.turning(push.torque * seconds);
    }

    Place moved(const Place &from, const Motion &motion, const Inertia &inertia, float seconds) const {
        const Vec3 momentum = inertia.momentum(motion.turning);
        const Inertia half{set_.mass, set_.inertia, advanced(from.rotation, motion.turning, seconds / 2)};
        return {from.position + motion.velocity * seconds,
                advanced(from.rotation, half.turning(momentum), seconds),
                from.weight + state_.weight_velocity * seconds};
    }

    static std::array<std::size_t, Contacts::capacity> level_partners(const Contacts &contacts) {
        std::array<std::size_t, Contacts::capacity> partners{};
        partners.fill(Contacts::capacity);
        std::array<std::size_t, axle_count> level{Contacts::capacity, Contacts::capacity};
        for (std::size_t i = 0; i < contacts.size(); ++i)
            if (contacts[i].level)
                level[contacts[i].index] = i;
        if (level[0] < Contacts::capacity && level[1] < Contacts::capacity) {
            partners[level[0]] = level[1];
            partners[level[1]] = level[0];
        }
        return partners;
    }

    void solve(const Contacts &contacts, ContactRows &rows, Motion &motion,
               const std::array<float, Contacts::capacity> &targets, float seconds) const {
        const float inverse = 1 / set_.mass;
        const auto partners = level_partners(contacts);
        const float pull = set_.balance_help / set_.wheelbase * seconds;
        for (int round = 0; round < impulse_rounds; ++round)
            for (std::size_t i = 0; i < contacts.size(); ++i) {
                const Contact &contact = contacts[i];
                Rows &row = rows[i];
                const float least = partners[i] < contacts.size()
                                        ? -std::min(pull, std::max(0.f, rows[partners[i]].normal.impulse))
                                        : 0;
                row.normal.solve(motion, targets[i], least, unbounded, inverse);
                const float load = std::max(0.f, row.normal.impulse);
                const float along = contact.forward_grip * load;
                row.forward.solve(motion, 0, -along, along, inverse);
                const float whole = contact.side_grip * (row.earlier_load + load);
                const float used = row.forward.impulse;
                const float aside = contact.hold == Hold::slide
                                        ? contact.side_hold * seconds
                                        : std::sqrt(std::max(0.f, whole * whole - used * used));
                row.side.solve(motion, contact.side_speed, -aside - row.earlier_side,
                               aside - row.earlier_side, inverse);
            }
    }

    ContactRows rows_at(const Contacts &contacts, const Place &at, const Inertia &inertia,
                        Quaternion sideways) const {
        ContactRows rows{};
        const Vec3 driven = rotated(state_.weight_velocity, at.rotation);
        for (std::size_t i = 0; i < contacts.size(); ++i) {
            const Contact &contact = contacts[i];
            const Vec3 drive = contact.hold == Hold::weight ? Vec3{} : driven;
            rows[i].normal = row_of(inertia, contact.normal, contact.arm, drive);
            rows[i].forward = row_of(inertia, contact.forward, contact.ground, drive);
            rows[i].side =
                row_of(inertia, rotated(contact.side, sideways), rotated(contact.ground, sideways), drive);
        }
        return rows;
    }

    static Contacts touching(const Contacts &all) {
        Contacts kept;
        for (const Contact &contact : all)
            if (contact.gap <= touch_gap || contact.hold == Hold::slide)
                kept.add(contact);
        return kept;
    }

    struct Drift {
        Motion motion;
        Place place;
        std::array<float, axle_count> leans;
        ContactRows rows;
    };

    Drift drift(const Place &start, const Contacts &contacts, const Push &push, float seconds) const {
        const Inertia inertia = this->inertia(start.rotation);
        Drift result{{state_.velocity, state_.angular_velocity}, start, state_.axle_lean, {}};
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            const Contact *guide = contacts.guide(axle);
            if (!guide || !guide->on_axle())
                result.leans[axle] -= clamped(result.leans[axle], axle_return_rate * seconds);
        }
        result.rows =
            rows_at(contacts, start, inertia,
                    rotation_about(state_.angular_velocity, length(state_.angular_velocity) * seconds / 2));
        kick(result.motion, push, inertia, seconds / 2);
        std::array<float, Contacts::capacity> targets{};
        for (std::size_t i = 0; i < contacts.size(); ++i)
            targets[i] = std::min(0.f, -contacts[i].gap / seconds);
        for (int round = 0; round < place_rounds; ++round) {
            solve(contacts, result.rows, result.motion, targets, seconds);
            result.place = moved(start, result.motion, inertia, seconds);
            result.place.rotation = push.turned(seconds) * result.place.rotation;
            float worst = 0;
            for (std::size_t i = 0; i < contacts.size(); ++i) {
                const Contact &before = contacts[i];
                if (!before.guided())
                    continue;
                const auto after = guide_at(result.place, before.index, result.leans[before.index]);
                if (!after || !turns_along(before, *after)) {
                    targets[i] = 0;
                    continue;
                }
                const float speed = result.rows[i].normal.speed(result.motion);
                const float missing = std::min(0.f, before.gap) - after->gap;
                if (missing > 0 || result.rows[i].normal.impulse != 0)
                    worst = std::max(worst, std::abs(missing));
                const float most = lift_into(result.rows[i].normal, before, *after, result, inertia) +
                                   place_accuracy / seconds;
                targets[i] = std::min(speed + missing / seconds, most);
            }
            if (worst <= place_accuracy)
                break;
        }
        return result;
    }

    float lift_into(const Row &row, const Contact &before, const Contact &after, const Drift &moved,
                    const Inertia &inertia) const {
        const Inertia turned = this->inertia(moved.place.rotation);
        const Row next =
            row_of(turned, after.normal, after.arm, rotated(state_.weight_velocity, moved.place.rotation));
        const Motion motion{moved.motion.velocity, turned.turning(inertia.momentum(moved.motion.turning))};
        const float same = dot(before.normal, after.normal);
        return std::max(0.f, row.speed(moved.motion) * same - next.speed(motion)) /
               (std::sqrt(row.mass / next.mass) + same);
    }

    std::optional<Contact> guide_at(const Place &at, std::size_t axle, float &lean) const {
        if (const auto &slide = state_.slides[axle])
            return slide_contact(at, axle, slide->solid, slide->edge);
        return axle_contact(at, axle, lean);
    }

    struct Swept {
        Vec3 from{}, to{};
        float share{1};
    };

    float swept_share(std::size_t ball, Vec3 from, Vec3 to) {
        const float radius = ball < wheel_count ? set_.wheel_radius : set_.weight_radius;
        const float whole = length(to - from);
        if (whole <= (1 - swept_part) * radius)
            return 1;
        Swept &last = swept_[ball];
        if (last.from == from && last.to == to)
            return last.share;
        const auto hit = scene_.sweep(from, to, radius * swept_part);
        last = {from, to, hit ? std::min(1.f, hit->distance / whole) : 1};
        return last.share;
    }

    float axle_share(const Place &start, const Place &end, std::size_t axle, float lean) {
        const auto from = wheel_centers(start, axle, state_.axle_lean[axle]);
        const auto to = wheel_centers(end, axle, lean);
        return std::min(swept_share(2 * axle, from[0], to[0]), swept_share(2 * axle + 1, from[1], to[1]));
    }

    float free_share(const Place &start, const Place &end, std::array<float, axle_count> &leans) {
        float share =
            std::min(swept_share(wheel_count, start.position, end.position), board_share(start, end));
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            const float turned = axle_share(start, end, axle, leans[axle]), kept = state_.axle_lean[axle];
            if (turned < 1 && leans[axle] != kept && axle_share(start, end, axle, kept) == 1)
                leans[axle] = kept;
            else
                share = std::min(share, turned);
        }
        return share;
    }

    bool deep(const Contact &contact) const { return deep(-contact.gap); }
    bool sunk(const Contacts &contacts) const {
        return std::ranges::any_of(contacts, [&](const Contact &contact) { return deep(contact); });
    }

    Contacts pushed_out(Place &at, std::array<float, axle_count> &leans, Contacts &pressed,
                        bool with_board = true) const {
        for (int round = 0;; ++round) {
            const Contacts contacts =
                contacts_at(at, leans, round < leaning_push_rounds ? lean_rounds : 0, with_board);
            const Inertia inertia = this->inertia(at.rotation);
            std::array<Row, Contacts::capacity> rows{};
            std::array<float, Contacts::capacity> missing{};
            std::size_t count = 0;
            for (const Contact &contact : contacts)
                if (contact.gap < -place_accuracy) {
                    pressed.hold_back(contact);
                    missing[count] = -contact.gap;
                    rows[count++] = row_of(inertia, contact.normal, contact.arm, {});
                }
            if (count == 0 || round == push_rounds)
                return contacts;
            Motion move{};
            float change = unbounded;
            for (int sweep = 0; sweep < impulse_rounds && change > place_accuracy; ++sweep) {
                change = 0;
                for (std::size_t i = 0; i < count; ++i) {
                    const float before = rows[i].impulse;
                    rows[i].solve(move, missing[i], 0, unbounded, 1 / set_.mass);
                    change = std::max(change, std::abs(rows[i].impulse - before) / rows[i].mass);
                }
            }
            at.position = at.position + move.velocity;
            at.rotation = advanced(at.rotation, move.turning, 1);
        }
    }

    bool lower_lean_loads(const Contacts &contacts, const ContactRows &rows, float seconds) {
        bool lowered = false;
        for (std::size_t i = 0; i < contacts.size(); ++i) {
            if (contacts[i].hold != Hold::both_wheels)
                continue;
            float &load = lean_load_[contacts[i].index];
            const float carried = 2 * std::max(0.f, rows[i].normal.impulse) / seconds;
            lowered = lowered || carried < load;
            load = std::min(load, carried);
        }
        return lowered;
    }

    float depth(const Place &at) const {
        float deepest = 0;
        const auto look = [&](std::size_t ball, Vec3 center, float radius) {
            for (std::size_t near = 0; near < near_.size(); ++near)
                if (!(least_distance(ball, near, center) > radius))
                    deepest = std::max(deepest, radius - surface_near(ball, near, center).distance);
        };
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            const auto centers = wheel_centers(at, axle, state_.axle_lean[axle]);
            for (std::size_t side = 0; side < 2; ++side)
                look(2 * axle + side, centers[side], set_.wheel_radius);
        }
        look(wheel_count, at.position, set_.weight_radius);
        return state_.sliding() ? deepest : std::max(deepest, -board_gap(at, 0));
    }
    bool deep(float depth) const { return depth > (1 - swept_part) * set_.wheel_radius; }

    void leave_solids(float seconds) {
        const Place start = place();
        if (!deep(depth(start)))
            return;
        const auto leans = state_.axle_lean;
        Place out = start;
        bool outside = false;
        for (int round = 0; round < way_out_rounds && !outside; ++round) {
            Contacts pressed;
            pushed_out(out, state_.axle_lean, pressed, false);
            search(out.position, seconds);
            outside = !deep(depth(out));
        }
        if (!outside) {
            state_.axle_lean = leans;
            out.position = nearest_way_out(start, seconds);
            out.rotation = start.rotation;
            search(out.position, seconds);
        }
        const Vec3 own_turning = rotated(state_.angular_velocity, conjugate(start.rotation));
        const Motion motion = lifted({state_.velocity, rotated(own_turning, out.rotation)}, start, out);
        state_.position = out.position;
        state_.rotation = out.rotation;
        state_.velocity = motion.velocity;
        state_.angular_velocity = motion.turning;
    }

    Vec3 nearest_way_out(const Place &start, float seconds) {
        const Vec3 nose = across(start.forward(), up_), top = across(start.up(), up_);
        const Vec3 ahead = normalized(length(nose) >= length(top) ? nose : top), left = cross(up_, ahead);
        Vec3 best = start.position;
        float least = unbounded;
        for (const Vec3 direction : {up_, ahead, -ahead, left, -left}) {
            Place at = start;
            for (float moved = 0; moved < std::min(least, way_out_reach);) {
                at.position = start.position + direction * moved;
                search(at.position, seconds);
                const float sunk_by = depth(at);
                if (!deep(sunk_by)) {
                    least = moved;
                    best = at.position;
                    break;
                }
                moved += sunk_by;
            }
        }
        return best;
    }

    Motion lifted(const Motion &motion, const Place &from, const Place &to) const {
        const float lift = -dot(set_.gravity, to.position - from.position);
        if (!(lift > 0))
            return motion;
        const float energy = inertia(to.rotation).energy(motion);
        const float kept = energy > 0 ? std::sqrt(std::max(0.f, 1 - set_.mass * lift / energy)) : 0;
        return {motion.velocity * kept, motion.turning * kept};
    }

    float piece(float left, float least) {
        const Place start = place();
        std::array<float, axle_count> leans = state_.axle_lean;
        const Contacts all = contacts_at(start, leans);
        state_.axle_lean = leans;
        const Contacts contacts = touching(all);
        const Vec3 weight_velocity = state_.weight_velocity;
        move_weight(left);
        Push push = push_at(start, contacts, left);
        float seconds = left;
        Drift moved = drift(start, contacts, push, seconds);
        if (lower_lean_loads(contacts, moved.rows, seconds)) {
            push = push_at(start, contacts, left);
            moved = drift(start, contacts, push, seconds);
        }
        const auto shorten = [&](float wanted) {
            seconds = std::min(left, std::max(wanted, least));
            state_.weight_velocity = weight_velocity;
            move_weight(seconds);
            moved = drift(start, contacts, push, seconds);
        };
        auto swept_leans = moved.leans;
        if (const float share = free_share(start, moved.place, swept_leans); share < 1)
            shorten(left * share);
        while (!finish(moved, start, contacts, push, seconds, seconds <= least)) {
            if (push.turn == Vec3{}) {
                shorten(seconds * shorter_piece);
                continue;
            }
            push.turn = {};
            moved = drift(start, contacts, push, seconds);
        }
        return seconds;
    }

    bool finish(Drift &moved, const Place &start, const Contacts &before, Push push, float seconds,
                bool last_try) {
        Place at = moved.place;
        Motion motion = moved.motion;
        Contacts pressed;
        Contacts after = pushed_out(at, moved.leans, pressed);
        const auto settled = moved.leans;
        const float share = free_share(start, at, moved.leans);
        if (moved.leans != settled)
            after = contacts_at(at, moved.leans, 0);
        if (share < 1 || sunk(after)) {
            pressed = {};
            const auto leans = moved.leans;
            const auto stop_at = [&](float part) {
                at = {lerp(start.position, at.position, part), slerp(start.rotation, at.rotation, part),
                      lerp(start.weight, at.weight, part)};
                for (std::size_t axle = 0; axle < axle_count; ++axle)
                    moved.leans[axle] =
                        state_.axle_lean[axle] + (leans[axle] - state_.axle_lean[axle]) * part;
                after = contacts_at(at, moved.leans, 0);
            };
            if (share < 1)
                stop_at(share);
            if (sunk(after)) {
                if (!last_try)
                    return false;
                const Contacts blocking = after;
                stop_at(0);
                for (const Contact &contact : blocking)
                    if (deep(contact))
                        after.hold_back(contact);
            }
        }
        after = touching(after);
        for (const Contact &contact : pressed)
            if (!after.covers(contact))
                after.add(contact);
        const Inertia inertia = this->inertia(at.rotation);
        const Quaternion turned = push.turned(seconds);
        motion.turning =
            inertia.turning(rotated(this->inertia(start.rotation).momentum(motion.turning), turned));
        push.torque = rotated(push.torque, turned);
        ContactRows rows = rows_at(after, at, inertia, {});
        for (std::size_t i = 0; i < before.size(); ++i) {
            const auto held = std::ranges::find_if(after, [&](const Contact &contact) {
                return contact.guided() && contact.guided() == before[i].guided() &&
                       contact.index == before[i].index;
            });
            if (held == after.end())
                continue;
            const Row &side = moved.rows[i].side;
            Rows &later = rows[static_cast<std::size_t>(held - after.begin())];
            later.earlier_load = std::max(0.f, moved.rows[i].normal.impulse);
            later.earlier_side = 2 * side.impulse;
            motion.velocity = motion.velocity + side.direction * (side.impulse / set_.mass);
            motion.turning = motion.turning + inertia.turning(side.twist * side.impulse);
        }
        kick(motion, push, inertia, seconds / 2);
        if (const float lift = -dot(set_.gravity, at.position - moved.place.position);
            push.turn != Vec3{} && lift > 0 && set_.mass * lift > inertia.energy(motion))
            return false;
        motion = lifted(motion, moved.place, at);
        state_.weight = at.weight;
        std::array<float, Contacts::capacity> targets{};
        for (std::size_t i = 0; i < after.size(); ++i)
            targets[i] = std::min(0.f, -after[i].gap / seconds);
        solve(after, rows, motion, targets, seconds);
        stop_tumbling(after, rows, motion, inertia);
        note_loads(before, moved.rows);
        note_loads(after, rows);
        for (std::size_t axle = 0; axle < axle_count; ++axle) {
            shift_[axle] += push.shift[axle] * seconds;
            state_.axle_lean[axle] = moved.leans[axle];
        }
        state_.position = at.position;
        state_.rotation = at.rotation;
        state_.velocity = motion.velocity;
        state_.angular_velocity = motion.turning;
        last_ = after;
        return true;
    }

    void stop_tumbling(const Contacts &contacts, const ContactRows &rows, Motion &motion,
                       const Inertia &inertia) const {
        float held = 0;
        for (std::size_t i = 0; i < contacts.size(); ++i)
            if (contacts[i].hold == Hold::weight)
                held += rows[i].normal.impulse * set_.weight_grip * set_.weight_radius;
        if (!(held > 0))
            return;
        const Vec3 momentum = inertia.momentum(motion.turning);
        motion.turning = inertia.turning(momentum - clamped(momentum, held));
    }

    float &ball_load(const Contact &contact) {
        return (dot(contact.normal, first_up_) > support_slope ? loads_ : side_loads_)[contact.index];
    }

    void note_loads(const Contacts &contacts, const ContactRows &rows) {
        for (std::size_t i = 0; i < contacts.size(); ++i) {
            const float impulse = rows[i].normal.impulse;
            const Contact &contact = contacts[i];
            const std::size_t axle = contact.index;
            switch (contact.hold) {
            case Hold::both_wheels:
                loads_[2 * axle] += impulse / 2;
                loads_[2 * axle + 1] += impulse / 2;
                break;
            case Hold::left_wheel:
                loads_[2 * axle] += impulse;
                break;
            case Hold::right_wheel:
                loads_[2 * axle + 1] += impulse;
                break;
            case Hold::wheel_side:
                ball_load(contact) += impulse;
                break;
            case Hold::weight:
                weight_load_ += impulse;
                break;
            case Hold::board:
                board_load_ += impulse;
                break;
            case Hold::slide:
                break;
            }
        }
    }

    void report(float seconds) {
        state_.wheels = {};
        state_.weight_contact.reset();
        const auto note = [&](std::optional<RollingContact> &place, const Touch &touch, float impulse) {
            if (!place && touch.gap <= touch_gap)
                place = RollingContact{touch.solid, touch.point, touch.surface.normal, touch.surface.kind,
                                       std::max(0.f, impulse / seconds)};
        };
        for (const Contact &contact : last_) {
            if (contact.on_axle())
                for (std::size_t side = 0; side < 2; ++side) {
                    const float shifted = side == 0 ? -shift_[contact.index] : shift_[contact.index];
                    const std::size_t wheel = 2 * contact.index + side;
                    if (contact.wheels[side])
                        note(state_.wheels[wheel], *contact.wheels[side], loads_[wheel] + shifted);
                }
            else if (contact.hold == Hold::wheel_side)
                note(state_.wheels[contact.index], *contact.wheels[0], ball_load(contact));
            else if (contact.hold == Hold::weight)
                note(state_.weight_contact, *contact.wheels[0], weight_load_);
        }
        report_board(seconds);
    }

    void report_board(float seconds) {
        state_.board_contact.reset();
        const Contact *first = nullptr;
        for (const Contact &contact : last_)
            if (contact.hold == Hold::board && contact.gap <= touch_gap &&
                (!first || contact.wheels[0]->solid.slot < first->wheels[0]->solid.slot))
                first = &contact;
        if (!first)
            return;
        RollingContact seen{.solid = first->wheels[0]->solid, .load = std::max(0.f, board_load_ / seconds)};
        float count = 0;
        for (const Contact &contact : last_) {
            if (contact.hold != Hold::board || contact.gap > touch_gap ||
                contact.wheels[0]->solid != seen.solid)
                continue;
            seen.point = seen.point + contact.wheels[0]->point;
            seen.normal = seen.normal + contact.normal;
            seen.kind = std::max(seen.kind, contact.wheels[0]->surface.kind);
            ++count;
        }
        seen.point = seen.point / count;
        seen.normal = length(seen.normal) > 0 ? normalized(seen.normal) : first->normal;
        state_.board_contact = seen;
    }

    const SolidScene &scene_;
    const RollingSettings &set_;
    const RollingControls &controls_;
    RollingState &state_;
    std::vector<SceneSurface> &near_;
    Vec3 first_up_, up_{}, searched_{};
    std::array<float, axle_count> lean_load_{}, shift_{};
    std::array<float, wheel_count> loads_{}, side_loads_{};
    float weight_load_{}, board_load_{};
    std::array<Swept, wheel_count + 1> swept_{};
    float rounding_{};
    mutable std::array<std::array<std::optional<Asked>, most_sights>, wheel_count + 1> asked_{};
    mutable std::array<std::optional<Plane>, most_sights> planes_{};
    mutable std::array<std::array<std::optional<Sight>, most_sights>, bar_count> sights_{};
    std::optional<Shared> shared_;
    Contacts last_;
};

void require_valid(const RollingSettings &set) {
    const auto positive = [](std::initializer_list<float> values) {
        return std::ranges::all_of(values, [](float value) { return std::isfinite(value) && value > 0; });
    };
    const auto not_negative = [](std::initializer_list<float> values) {
        return std::ranges::all_of(values, [](float value) { return std::isfinite(value) && value >= 0; });
    };
    require(positive({set.mass, set.inertia.x, set.inertia.y, set.inertia.z, set.wheelbase, set.track,
                      set.wheel_radius, set.weight_radius, set.board_height}),
            "A rolling body needs a mass, an inertia and sizes above zero");
    require(finite(set.gravity) && std::isfinite(set.steer), "Gravity and steering must be finite");
    require(
        not_negative({set.lean_limit, set.lean_rate, set.grip, set.brake_grip, set.rolling_drag, set.air_drag,
                      set.weight_grip, set.spin_torque, set.balance_help, set.settle_help, set.landing_help,
                      set.landing_sight, set.slide_reach, set.slide_angle, set.slide_grip, set.slide_hold}),
        "A rolling body's settings cannot be negative");
    require(set.lean_limit <= 1, "An axle can lean at most one radian");
}

void require_valid(const RollingControls &controls) {
    require(std::isfinite(controls.push) && std::isfinite(controls.lean) && finite(controls.weight) &&
                finite(controls.spin),
            "A rolling body's controls must be finite");
    require(controls.brake >= 0 && controls.brake <= 1, "A brake is between 0 and 1");
    require(std::isfinite(controls.weight_speed) && controls.weight_speed >= 0 &&
                std::isfinite(controls.weight_acceleration) && controls.weight_acceleration >= 0,
            "A weight moves with a finite speed and acceleration that are not negative");
}

bool all_finite(const RollingState &state) {
    const auto contact = [](const std::optional<RollingContact> &held) {
        return !held || (finite(held->point) && finite(held->normal) && std::isfinite(held->load));
    };
    const auto slide = [](const std::optional<SlideHold> &held) {
        return !held || std::isfinite(held->along);
    };
    return finite(state.position) && finite(state.rotation) && finite(state.velocity) &&
           finite(state.angular_velocity) && finite(state.weight) && finite(state.weight_velocity) &&
           std::ranges::all_of(state.axle_lean, [](float lean) { return std::isfinite(lean); }) &&
           std::ranges::all_of(state.wheels, contact) && contact(state.weight_contact) &&
           contact(state.board_contact) && std::ranges::all_of(state.slides, slide);
}

bool sound(const RollingState &state) {
    const auto pressed = [](const std::optional<RollingContact> &held) { return !held || held->load >= 0; };
    const float size = dot(state.rotation, state.rotation);
    return all_finite(state) && size > 0 && std::isfinite(size) &&
           std::ranges::all_of(state.wheels, pressed) && pressed(state.weight_contact) &&
           pressed(state.board_contact);
}

Quaternion turn_of(Quaternion rotation) {
    return std::abs(dot(rotation, rotation) - 1) > 1e-5f ? normalized(rotation) : rotation;
}

RollingState valid(RollingState state) {
    require(sound(state), "A rolling body's state must be finite, with a rotation and no negative load");
    state.rotation = turn_of(state.rotation);
    return state;
}

void write(StateWriter &out, Vec3 value) {
    out << value.x << value.y << value.z;
}
Vec3 read_vector(StateReader &in) {
    const float x = in.value<float>();
    const float y = in.value<float>();
    const float z = in.value<float>();
    return {x, y, z};
}
void write(StateWriter &out, SolidHandle solid) {
    out << solid.slot << solid.generation;
}
SolidHandle read_handle(StateReader &in) {
    const auto slot = in.value<std::uint32_t>();
    return {slot, in.value<std::uint32_t>()};
}

constexpr std::string_view contact_tag = "rolling_contact";
constexpr std::string_view slide_tag = "rolling_slide";

void write(StateWriter &out, const std::optional<RollingContact> &contact) {
    out.line(contact_tag) << contact.has_value();
    if (!contact)
        return;
    write(out, contact->solid);
    write(out, contact->point);
    write(out, contact->normal);
    out << contact->kind << contact->load;
}
std::optional<RollingContact> read_contact(StateReader &in) {
    if (!in.line(contact_tag).value<bool>())
        return std::nullopt;
    RollingContact contact;
    contact.solid = read_handle(in);
    contact.point = read_vector(in);
    contact.normal = read_vector(in);
    contact.kind = in.choice(SurfaceKind::edge);
    contact.load = in.value<float>();
    return contact;
}
void write(StateWriter &out, const std::optional<SlideHold> &slide) {
    out.line(slide_tag) << slide.has_value();
    if (!slide)
        return;
    write(out, slide->solid);
    out << slide->edge << slide->along;
}
std::optional<SlideHold> read_slide(StateReader &in) {
    if (!in.line(slide_tag).value<bool>())
        return std::nullopt;
    SlideHold slide;
    slide.solid = read_handle(in);
    slide.edge = in.value<std::size_t>();
    slide.along = in.value<float>();
    return slide;
}

void add(Fingerprint &hash, const std::optional<RollingContact> &contact) {
    hash.add(contact.has_value());
    if (!contact)
        return;
    hash.add(contact->solid.slot);
    hash.add(contact->solid.generation);
    hash.add(contact->point);
    hash.add(contact->normal);
    hash.add(static_cast<int>(contact->kind));
    hash.add(contact->load);
}

}

Pose RollingState::pose() const {
    return {position - rotated(weight, rotation), rotation};
}

std::size_t RollingState::wheels_touching() const {
    return static_cast<std::size_t>(
        std::ranges::count_if(wheels, [](const auto &wheel) { return wheel.has_value(); }));
}

bool RollingState::sliding() const {
    return std::ranges::any_of(slides, [](const auto &slide) { return slide.has_value(); });
}

std::uint64_t RollingState::fingerprint() const {
    Fingerprint hash;
    hash.add(position);
    hash.add(rotation.w);
    hash.add(rotation.vector());
    for (const Vec3 value : {velocity, angular_velocity, weight, weight_velocity})
        hash.add(value);
    for (const float lean : axle_lean)
        hash.add(lean);
    for (const auto &wheel : wheels)
        add(hash, wheel);
    add(hash, weight_contact);
    add(hash, board_contact);
    for (const auto &slide : slides) {
        hash.add(slide.has_value());
        if (!slide)
            continue;
        hash.add(slide->solid.slot);
        hash.add(slide->solid.generation);
        hash.add(slide->edge);
        hash.add(slide->along);
    }
    return hash.value();
}

void RollingState::store(std::ostream &stream) const {
    StateWriter out{stream};
    write(out.line("rolling_place"), position);
    out << rotation.w;
    write(out, rotation.vector());
    write(out.line("rolling_motion"), velocity);
    write(out, angular_velocity);
    write(out.line("rolling_weight"), weight);
    write(out, weight_velocity);
    out.line("rolling_axles");
    for (const float lean : axle_lean)
        out << lean;
    for (const auto &wheel : wheels)
        write(out, wheel);
    write(out, weight_contact);
    write(out, board_contact);
    for (const auto &slide : slides)
        write(out, slide);
}

RollingState RollingState::restored(std::istream &stream) {
    StateReader in{stream};
    RollingState state;
    state.position = read_vector(in.line("rolling_place"));
    const float w = in.value<float>();
    const Vec3 axis = read_vector(in);
    state.rotation = {w, axis.x, axis.y, axis.z};
    state.velocity = read_vector(in.line("rolling_motion"));
    state.angular_velocity = read_vector(in);
    state.weight = read_vector(in.line("rolling_weight"));
    state.weight_velocity = read_vector(in);
    in.line("rolling_axles");
    for (float &lean : state.axle_lean)
        lean = in.value<float>();
    for (auto &wheel : state.wheels)
        wheel = read_contact(in);
    state.weight_contact = read_contact(in);
    state.board_contact = read_contact(in);
    for (auto &slide : state.slides)
        slide = read_slide(in);
    in.end_line();
    if (!sound(state))
        throw std::runtime_error(
            "Invalid state: a rolling body needs finite values, a rotation and no negative load");
    return state;
}

RollingState rolling_state_at(const Pose &pose, Vec3 weight) {
    RollingState state;
    state.rotation = pose.rotation;
    state.weight = weight;
    state = valid(state);
    state.position = to_world({pose.position, state.rotation}, weight);
    return valid(state);
}

RollingBody::RollingBody(const RollingSettings &settings, const RollingState &state)
    : settings_(settings), state_(valid(state)) {
    require_valid(settings);
}

void RollingBody::settings(const RollingSettings &settings) {
    require_valid(settings);
    settings_ = settings;
}

void RollingBody::state(const RollingState &state) {
    state_ = valid(state);
}

Vec3 RollingBody::wheel(std::size_t index) const {
    if (index >= wheel_count)
        throw std::out_of_range("A rolling body has four wheels");
    const std::size_t axle = index / 2;
    const float lean = state_.axle_lean[axle],
                half = index % 2 == 0 ? settings_.track / 2 : -settings_.track / 2;
    return to_world(state_.pose(), {axle == 0 ? settings_.wheelbase / 2 : -settings_.wheelbase / 2,
                                    half * kinetra::cos(lean), half * kinetra::sin(lean)});
}

void RollingBody::step(const SolidScene &scene, const RollingControls &controls, float seconds) {
    require(std::isfinite(seconds) && seconds > 0, "A step needs a finite time above zero");
    require_valid(controls);
    RollingState next = state_;
    Stepper{scene, settings_, controls, next, near_}.run(seconds);
    require(all_finite(next), "A rolling body moved out of the numbers");
    state_ = next;
}

}
