#pragma once

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <kinetra/simulation/spatial_grid.h>
#include <limits>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;

enum class Shape { circle, box, polygon };
enum class Motion { fixed, controlled, dynamic };

struct Body {
    Shape shape{Shape::circle};
    Motion motion{Motion::dynamic};
    Vec2 position{}, velocity{}, acceleration{};
    Vec2 half_extents{0.5f, 0.5f};
    float radius{0.5f}, angle{}, angular_velocity{};
    float mass{1}, restitution{0.4f}, friction{0.3f};
    std::vector<Vec2> vertices;
};

void store_state(StateWriter &out, const Body &body);
void restore_state(StateReader &in, Body &body);

struct Contact {
    Vec2 normal;
    Vec2 point;
    float penetration;
};

Vec2 local_extents(const Body &body);
float bounding_radius(const Body &body);
float inner_radius(const Body &body);
Body regular_polygon(int sides, float radius);
Aabb bounds(const Body &body);
struct ContactSettings {
    float penetration_slop{0.001f};
    float bounce_speed{0.5f};
    float coincident_distance{0.000001f};
    float clip_depth{0.00001f};
    float sweep_length_floor{1};
    float closing_speed_floor{1};
    ToleranceMode tolerances{ToleranceMode::absolute};
};

void validate(const ContactSettings &settings);

std::optional<Contact> collide(const Body &a, const Body &b, const ContactSettings &settings = {});
void resolve_contact(Body &a, Body &b, const Contact &contact, const ContactSettings &settings = {});
void apply_body_impulse(Body &body, Vec2 impulse, Vec2 point);
void integrate(Body &body, float seconds, float damping = 0);
inline constexpr int world_step_substeps = 2;
Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);
Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,
                        float speed_limit = std::numeric_limits<float>::infinity());
std::optional<float> segment_circle(Vec2 start, Vec2 end, Vec2 center, float radius);
struct SweepContact {
    float fraction;
    Contact contact;
};
std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,
                                         const ContactSettings &settings = {});
Aabb swept_box_bounds(Vec2 from, Vec2 to, Vec2 extent);

bool swept_box_overlaps(Vec2 from, Vec2 to, Vec2 extent, const Body &other);

bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);

Body box_body(Aabb area);
Body box_body(Vec2 position, Vec2 half_extents, Motion motion);
Body circle_body(Vec2 position, float radius, Motion motion);

enum class FlushExit {
    moving_away,
    at_touch,
};

Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,
                    FlushExit flush_exit = FlushExit::moving_away);
Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,
                    FlushExit flush_exit = FlushExit::moving_away);

struct BoxPairMoves {
    Vec2 a;
    Vec2 b;
    bool operator==(const BoxPairMoves &) const = default;
};
BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,
                                     float flush, FlushExit flush_exit = FlushExit::moving_away);
BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,
                                     float gap, FlushExit flush_exit = FlushExit::moving_away);

std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);
namespace detail {
std::optional<SweepContact> sweep_translation_with(const Body &body, Vec2 end, const Body &obstacle,
                                                   const ContactSettings &settings);
}
template <std::same_as<ContactSettings> Settings>
std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle,
                                              const Settings &settings) {
    return detail::sweep_translation_with(body, end, obstacle, settings);
}
std::optional<SweepContact> sweep_translation(const Body &a, Vec2 end_a, const Body &b, Vec2 end_b,
                                              const ContactSettings &settings = {});
void validate(const Body &body);
void validate(const Body &body, Predicates predicates);

class ValidBody {
  public:
    ValidBody() = default;
    explicit ValidBody(Body body) : body_(std::move(body)) { validate(body_); }
    ValidBody(const ValidBody &) = default;
    ValidBody &operator=(const ValidBody &) = default;
    ~ValidBody() = default;
    const Body &body() const { return body_; }
    operator const Body &() const { return body_; }
    void move_to(Vec2 position, Vec2 velocity, Vec2 acceleration) {
        constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;
        std::uint32_t below_infinity = top;
        for (const float value :
             {position.x, position.y, velocity.x, velocity.y, acceleration.x, acceleration.y})
            below_infinity &= (std::bit_cast<std::uint32_t>(value) & magnitude) - infinity;
        if ((below_infinity & top) == 0)
            reject_motion();
        body_.position = position;
        body_.velocity = velocity;
        body_.acceleration = acceleration;
    }

  private:
    [[noreturn]] static void reject_motion();
    Body body_;
};

struct BodyHandle {
    std::uint32_t slot{};
    std::uint32_t generation{};
    friend bool operator==(BodyHandle, BodyHandle) = default;
};

enum class RotationalSweep {
    off,
    on,
};

class World {
  public:
    explicit World(float cell_size = 4) : grid_(cell_size), fixed_grid_(cell_size) {}
    std::size_t add(Body body);
    BodyHandle insert(Body body);
    void remove(BodyHandle handle);
    void clear();
    bool contains(BodyHandle handle) const noexcept {
        if (handle.slot >= slots_.size())
            return false;
        const std::uint32_t at = slots_[handle.slot].index;
        return at < handles_.size() && handles_[at] == handle;
    }
    void sleep(BodyHandle handle) { asleep_[index(handle)] = true; }
    void wake(BodyHandle handle) { asleep_[index(handle)] = false; }
    bool asleep(BodyHandle handle) const { return asleep_[index(handle)]; }
    std::size_t index(BodyHandle handle) const;
    BodyHandle handle(std::size_t index) const { return handles_.at(index); }
    std::span<const BodyHandle> handles() const { return handles_; }
    Body &body(std::size_t id) { return bodies_.at(id); }
    const Body &body(std::size_t id) const { return bodies_.at(id); }
    Body &body(BodyHandle handle) { return bodies_[index(handle)]; }
    const Body &body(BodyHandle handle) const { return bodies_[index(handle)]; }
    std::span<const Body> bodies() const { return bodies_; }
    void step(float seconds);
    Vec2 gravity{};
    ContactSettings contact_settings{};
    RotationalSweep rotational_sweep{RotationalSweep::off};
    std::size_t candidate_pairs() const { return candidate_pairs_; }
    bool sweep_budget_exhausted() const { return sweep_budget_exhausted_; }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    struct Slot {
        std::uint32_t index;
        std::uint32_t generation;
    };
    static constexpr std::uint32_t vacant = 0xffffffffu;

    bool fixed_index_current() const;
    void index_fixed_bodies();
    void candidates(Aabb area, bool with_fixed, std::vector<std::size_t> &out);
    bool reusable(std::uint32_t slot) const;
    void release(std::uint32_t slot) noexcept;
    void freeze_sleepers();
    void thaw_sleepers() noexcept;

    std::vector<Body> bodies_;
    std::vector<BodyHandle> handles_;
    std::vector<Slot> slots_;
    std::vector<std::uint32_t> free_slots_;
    std::vector<bool> asleep_;
    struct Frozen {
        std::size_t index;
        Motion motion;
        Vec2 position, velocity;
        float angular_velocity;
    };
    std::vector<Frozen> frozen_;
    SpatialGrid grid_;
    SpatialGrid fixed_grid_;
    std::vector<Body> fixed_bodies_;
    std::vector<std::size_t> fixed_ids_, moving_ids_;
    std::vector<Aabb> boxes_, moving_boxes_;
    std::vector<std::size_t> fixed_found_, moving_found_;
    bool fixed_index_valid_{};
    std::size_t candidate_pairs_{};
    bool sweep_budget_exhausted_{};
};

}
