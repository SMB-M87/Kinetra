#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/quaternion.h>
#include <kinetra/simulation/solid3.h>
#include <kinetra/simulation/solid_scene.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <numbers>
#include <optional>
#include <ostream>
#include <vector>

namespace kinetra {

struct RollingSettings {
    float mass{75};
    Vec3 inertia{4, 4, 1.5f};
    Vec3 gravity{0, 0, -9.81f};
    float wheelbase{0.45f};
    float track{0.2f};
    float wheel_radius{0.027f};
    float weight_radius{0.15f};
    float board_height{0.052f};

    float steer{0.2f};
    float lean_limit{0.5f};
    float lean_rate{10};
    float grip{0.9f};
    float brake_grip{0.5f};
    float rolling_drag{0.01f};
    float air_drag{0.004f};
    float weight_grip{0.6f};

    float spin_torque{60};
    float balance_help{};
    float settle_help{};
    float landing_help{};
    float landing_sight{0.8f};

    float slide_reach{0.12f};
    float slide_angle{std::numbers::pi_v<float> / 6};
    float slide_grip{0.15f};
    float slide_hold{4000};
};

struct RollingControls {
    float push{};
    float brake{};
    float lean{};
    Vec3 weight{0, 0, 0.6f};
    float weight_speed{2};
    float weight_acceleration{10};
    Vec3 spin{};
    bool slide{};
};

struct RollingContact {
    SolidHandle solid{};
    Vec3 point{};
    Vec3 normal{};
    SurfaceKind kind{SurfaceKind::face};
    float load{};
    friend bool operator==(const RollingContact &, const RollingContact &) = default;
};

struct SlideHold {
    SolidHandle solid{};
    std::size_t edge{};
    float along{};
    friend bool operator==(const SlideHold &, const SlideHold &) = default;
};

struct RollingState {
    static constexpr std::size_t axle_count = 2;
    static constexpr std::size_t wheel_count = 2 * axle_count;

    Vec3 position{0, 0, 0.627f};
    Quaternion rotation{};
    Vec3 velocity{};
    Vec3 angular_velocity{};
    Vec3 weight{0, 0, 0.6f};
    Vec3 weight_velocity{};
    std::array<float, axle_count> axle_lean{};
    std::array<std::optional<RollingContact>, wheel_count> wheels{};
    std::optional<RollingContact> weight_contact{};
    std::optional<RollingContact> board_contact{};
    std::array<std::optional<SlideHold>, axle_count> slides{};

    Pose pose() const;
    Vec3 forward() const { return rotated({1, 0, 0}, rotation); }
    Vec3 up() const { return rotated({0, 0, 1}, rotation); }
    float forward_speed() const { return dot(velocity, forward()); }
    std::size_t wheels_touching() const;
    bool sliding() const;

    std::uint64_t fingerprint() const;
    void store(std::ostream &out) const;
    static RollingState restored(std::istream &in);
    friend bool operator==(const RollingState &, const RollingState &) = default;
};

RollingState rolling_state_at(const Pose &pose, Vec3 weight = {0, 0, 0.6f});

class RollingBody {
  public:
    explicit RollingBody(const RollingSettings &settings, const RollingState &state = {});

    const RollingSettings &settings() const { return settings_; }
    void settings(const RollingSettings &settings);
    const RollingState &state() const { return state_; }
    void state(const RollingState &state);

    Vec3 wheel(std::size_t index) const;
    void step(const SolidScene &scene, const RollingControls &controls, float seconds);

  private:
    RollingSettings settings_;
    RollingState state_;
    std::vector<SceneSurface> near_;
};

}
