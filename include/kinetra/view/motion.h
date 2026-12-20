#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/view/accessibility.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace kinetra {

inline constexpr float max_transition_scale = 4;

namespace detail {

[[nodiscard]] constexpr float unit_interval(float t) {
    return t > 0 ? std::min(t, 1.f) : 0.f;
}

[[nodiscard]] inline double motion_step(double real_seconds) {
    return std::isfinite(real_seconds) && real_seconds > 0 ? real_seconds : 0;
}

[[nodiscard]] inline double motion_scale(float scale, float most) {
    return scale > 0 ? static_cast<double>(std::min(scale, most)) : 0;
}

[[nodiscard]] constexpr std::uint64_t mix64(std::uint64_t value) {
    value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ULL;
    value = (value ^ (value >> 27)) * 0x94d049bb133111ebULL;
    return value ^ (value >> 31);
}

inline void require_motion_seconds(double seconds, const char *what) {
    if (!std::isfinite(seconds) || seconds < 0)
        throw std::invalid_argument(what);
}

}

[[nodiscard]] inline double transition_seconds(double seconds, const ui::Motion &motion) {
    return seconds * detail::motion_scale(motion.transition_scale, max_transition_scale);
}

[[nodiscard]] constexpr float smoothstep(float t) {
    const float x = detail::unit_interval(t);
    return x * x * (3 - 2 * x);
}

[[nodiscard]] constexpr float ease_out_cubic(float t) {
    const float left = 1 - detail::unit_interval(t);
    return 1 - left * left * left;
}

[[nodiscard]] constexpr float ease_in_out_cubic(float t) {
    const float x = detail::unit_interval(t);
    if (x < 0.5f)
        return 4 * x * x * x;
    const float left = 2 - 2 * x;
    return 1 - left * left * left / 2;
}

class Transition {
  public:
    explicit Transition(double seconds, bool open = false) : seconds_(seconds), target_(open ? 1 : 0) {
        detail::require_motion_seconds(seconds, "Transition: seconds must be finite and zero or more");
        progress_ = target_;
    }

    double seconds() const { return seconds_; }

    void open() { target_ = 1; }
    void close() { target_ = 0; }
    void set_open(bool open) { target_ = open ? 1 : 0; }
    void toggle() { target_ = 1 - target_; }
    bool opening() const { return target_ == 1; }

    void advance(double real_seconds, const ui::Motion &motion) {
        const double duration = transition_seconds(seconds_, motion);
        if (duration <= 0) {
            progress_ = target_;
            return;
        }
        const double delta = detail::motion_step(real_seconds) / duration;
        progress_ =
            target_ > progress_ ? std::min(target_, progress_ + delta) : std::max(target_, progress_ - delta);
    }

    float progress() const { return static_cast<float>(progress_); }
    bool settled() const { return progress_ == target_; }
    bool shown() const { return progress_ > 0; }

  private:
    double seconds_;
    double target_;
    double progress_{};
};

inline constexpr double follower_half_life_rate = 1.6783469900166603;

class Follower {
  public:
    explicit Follower(double half_life, float value = 0)
        : half_life_(half_life), target_(finite_or_zero(value)), value_(target_) {
        detail::require_motion_seconds(half_life, "Follower: half_life must be finite and zero or more");
    }

    double half_life() const { return half_life_; }

    void follow(float target) {
        if (!std::isfinite(target))
            return;
        target_ = target;
        if (velocity_ * (target_ - value_) <= 0)
            velocity_ = 0;
    }
    void snap(float value) {
        if (!std::isfinite(value))
            return;
        target_ = value;
        value_ = value;
        velocity_ = 0;
    }

    void advance(double real_seconds, const ui::Motion &motion) {
        const double half_life = transition_seconds(half_life_, motion);
        if (half_life <= 0) {
            value_ = target_;
            velocity_ = 0;
            return;
        }
        const double rate = follower_half_life_rate / half_life;
        const double dt = detail::motion_step(real_seconds);
        const double offset = value_ - target_;
        const double carry = velocity_ + rate * offset;
        const double fade = std::exp(-rate * dt);
        const double next = (offset + carry * dt) * fade;
        if (next * offset <= 0) {
            value_ = target_;
            velocity_ = 0;
            return;
        }
        value_ = target_ + next;
        velocity_ = (velocity_ - rate * carry * dt) * fade;
    }

    float value() const { return static_cast<float>(value_); }
    float velocity() const { return static_cast<float>(velocity_); }
    float target() const { return static_cast<float>(target_); }

  private:
    static double finite_or_zero(float value) { return std::isfinite(value) ? value : 0; }

    double half_life_;
    double target_;
    double value_;
    double velocity_{};
};

class Shake {
  public:
    explicit Shake(std::uint32_t seed, float max_offset = 8, double fade_seconds = 1, double frequency = 15)
        : max_offset_(max_offset), fade_seconds_(fade_seconds), frequency_(frequency),
          seed_(detail::mix64(seed)) {
        if (!std::isfinite(max_offset) || max_offset < 0)
            throw std::invalid_argument("Shake: max_offset must be finite and zero or more");
        if (!std::isfinite(fade_seconds) || fade_seconds <= 0)
            throw std::invalid_argument("Shake: fade_seconds must be finite and more than zero");
        if (!std::isfinite(frequency) || frequency <= 0)
            throw std::invalid_argument("Shake: frequency must be finite and more than zero");
    }

    float max_offset() const { return max_offset_; }
    double fade_seconds() const { return fade_seconds_; }
    double frequency() const { return frequency_; }

    void add(float trauma) {
        if (std::isfinite(trauma) && trauma > 0)
            trauma_ = std::min(1.0, trauma_ + static_cast<double>(trauma));
    }
    float trauma() const { return static_cast<float>(trauma_); }

    void advance(double real_seconds) {
        const double dt = detail::motion_step(real_seconds);
        trauma_ = std::max(0.0, trauma_ - dt / fade_seconds_);
        const double phase = phase_ + dt * frequency_;
        if (!std::isfinite(phase)) {
            phase_ = 0;
            return;
        }
        const double whole = std::floor(phase);
        phase_ = phase - whole;
        knot_ += static_cast<std::uint64_t>(std::fmod(whole, knot_wrap));
    }

    Vec2 offset(const ui::Motion &motion) const {
        const double amplitude =
            max_offset_ * trauma_ * trauma_ * detail::motion_scale(motion.shake_scale, 1);
        if (amplitude <= 0)
            return {};
        const float blend = smoothstep(static_cast<float>(phase_));
        return lerp(knot(knot_), knot(knot_ + 1), blend) * static_cast<float>(amplitude);
    }
    bool highlighted(const ui::Motion &motion) const {
        return trauma_ > 0 && detail::motion_scale(motion.shake_scale, 1) <= 0;
    }

  private:
    static constexpr double knot_wrap = 18446744073709551616.0;

    Vec2 knot(std::uint64_t index) const {
        const std::uint64_t bits = detail::mix64(seed_ + (index + 1) * 0x9e3779b97f4a7c15ULL);
        constexpr float half_range = 8388608.f;
        Vec2 at;
        at.x = static_cast<float>(bits >> 40) / half_range - 1.f;
        at.y = static_cast<float>((bits >> 16) & 0xffffffULL) / half_range - 1.f;
        return at;
    }

    float max_offset_;
    double fade_seconds_;
    double frequency_;
    std::uint64_t seed_;
    double trauma_{};
    double phase_{};
    std::uint64_t knot_{};
};

class Flash {
  public:
    explicit Flash(double seconds = 0.2) : seconds_(seconds) {
        if (!std::isfinite(seconds) || seconds <= 0 ||
            seconds > 1 / static_cast<double>(calm_flashes_per_second))
            throw std::invalid_argument(
                "Flash: seconds must be more than zero and at most one flash interval");
    }

    double seconds() const { return seconds_; }

    bool trigger(const ui::Motion &motion) {
        if (!motion.flashes) {
            flash_left_ = 0;
            highlight_left_ = seconds_;
            return false;
        }
        if (since_flash_ < 1 / static_cast<double>(calm_flashes_per_second) + flash_margin_seconds) {
            highlight_left_ = seconds_;
            return false;
        }
        since_flash_ = 0;
        flash_left_ = seconds_;
        return true;
    }

    void advance(double real_seconds) {
        const double dt = detail::motion_step(real_seconds);
        since_flash_ += dt;
        flash_left_ = std::max(0.0, flash_left_ - dt);
        highlight_left_ = std::max(0.0, highlight_left_ - dt);
    }

    float intensity(const ui::Motion &motion) const {
        return motion.flashes ? static_cast<float>(flash_left_ / seconds_) : 0.f;
    }
    bool highlighted(const ui::Motion &motion) const {
        return intensity(motion) == 0 && (highlight_left_ > 0 || flash_left_ > 0);
    }

  private:
    static constexpr double flash_margin_seconds = 1e-6;

    double seconds_;
    double since_flash_{std::numeric_limits<double>::infinity()};
    double flash_left_{};
    double highlight_left_{};
};

class Pulse {
  public:
    explicit Pulse(double seconds, float growth, float ring)
        : seconds_(seconds), growth_(growth), ring_(ring) {
        if (!std::isfinite(seconds) || seconds <= 0)
            throw std::invalid_argument("Pulse: seconds must be finite and more than zero");
        if (!std::isfinite(growth) || growth < 0)
            throw std::invalid_argument("Pulse: growth must be finite and zero or more");
        if (!std::isfinite(ring) || ring < 1)
            throw std::invalid_argument("Pulse: ring must be finite and at least 1");
    }

    double seconds() const { return seconds_; }
    float growth() const { return growth_; }
    float ring() const { return ring_; }

    void trigger() { elapsed_ = 0; }
    void advance(double real_seconds) {
        elapsed_ = std::min(elapsed_ + detail::motion_step(real_seconds), finished());
    }

    bool moving(const ui::Motion &motion) const {
        const double duration = transition_seconds(seconds_, motion);
        return duration > 0 && elapsed_ < duration;
    }
    float progress(const ui::Motion &motion) const {
        return moving(motion) ? static_cast<float>(elapsed_ / transition_seconds(seconds_, motion)) : 0.f;
    }
    float envelope(const ui::Motion &motion) const {
        if (!moving(motion))
            return 0;
        const float at = progress(motion), rise = static_cast<float>(std::min(rise_seconds / seconds_, 0.5));
        return at < rise ? at / rise : 1 - ease_out_cubic((at - rise) / (1 - rise));
    }
    float scale(const ui::Motion &motion) const { return 1 + growth_ * envelope(motion); }
    float ring_scale(const ui::Motion &motion) const {
        return 1 + (ring_ - 1) * ease_out_cubic(progress(motion));
    }
    bool highlighted(const ui::Motion &motion) const {
        return transition_seconds(seconds_, motion) <= 0 && elapsed_ < seconds_;
    }

  private:
    static constexpr double rise_seconds = 0.05;
    double finished() const { return seconds_ * max_transition_scale; }

    double seconds_;
    float growth_;
    float ring_;
    double elapsed_{std::numeric_limits<double>::infinity()};
};

class TextPop {
  public:
    explicit TextPop(double seconds, float from_scale) : seconds_(seconds), from_scale_(from_scale) {
        if (!std::isfinite(seconds) || seconds <= 0)
            throw std::invalid_argument("TextPop: seconds must be finite and more than zero");
        if (!std::isfinite(from_scale) || from_scale < 1)
            throw std::invalid_argument("TextPop: from_scale must be finite and at least 1");
    }

    double seconds() const { return seconds_; }
    float from_scale() const { return from_scale_; }

    void start() { elapsed_ = 0; }
    void stop() { elapsed_ = -1; }
    bool started() const { return elapsed_ >= 0; }
    void advance(double real_seconds) {
        if (started())
            elapsed_ =
                std::min(elapsed_ + detail::motion_step(real_seconds), seconds_ * max_transition_scale);
    }

    float progress(const ui::Motion &motion) const {
        const double duration = transition_seconds(seconds_, motion);
        if (!started())
            return 0;
        return duration > 0 ? static_cast<float>(std::min(1.0, elapsed_ / duration)) : 1.f;
    }
    float scale(const ui::Motion &motion) const {
        if (!started())
            return 1;
        return 1 + (from_scale_ - 1) * (1 - ease_out_cubic(progress(motion)));
    }
    float opacity(const ui::Motion &motion) const {
        return started() ? std::min(1.f, progress(motion) * fade_in_parts) : 0.f;
    }
    bool highlighted(const ui::Motion &motion) const {
        return started() && transition_seconds(seconds_, motion) <= 0 && elapsed_ < seconds_;
    }

  private:
    static constexpr float fade_in_parts = 3;

    double seconds_;
    float from_scale_;
    double elapsed_{-1};
};

struct FeedbackStrength {
    float shake_offset{};
    float shake_trauma{};
    double shake_fade_seconds{};
    double flash_seconds{};
    float flash_opacity{};
    double pulse_seconds{};
    float pulse_growth{};
    float pulse_ring{};
    double text_seconds{};
    float text_from_scale{};
};

inline constexpr FeedbackStrength feedback_tight{.shake_offset = 4,
                                                 .shake_trauma = 0.5f,
                                                 .shake_fade_seconds = 0.6,
                                                 .flash_seconds = 0.10,
                                                 .flash_opacity = 0.25f,
                                                 .pulse_seconds = 0.25,
                                                 .pulse_growth = 0.12f,
                                                 .pulse_ring = 1.6f,
                                                 .text_seconds = 0.20,
                                                 .text_from_scale = 1.15f};
inline constexpr FeedbackStrength feedback_neutral{.shake_offset = 8,
                                                   .shake_trauma = 0.6f,
                                                   .shake_fade_seconds = 0.6,
                                                   .flash_seconds = 0.18,
                                                   .flash_opacity = 0.40f,
                                                   .pulse_seconds = 0.40,
                                                   .pulse_growth = 0.25f,
                                                   .pulse_ring = 2.2f,
                                                   .text_seconds = 0.30,
                                                   .text_from_scale = 1.4f};
inline constexpr FeedbackStrength feedback_playful{.shake_offset = 14,
                                                   .shake_trauma = 0.8f,
                                                   .shake_fade_seconds = 0.6,
                                                   .flash_seconds = 0.28,
                                                   .flash_opacity = 0.60f,
                                                   .pulse_seconds = 0.60,
                                                   .pulse_growth = 0.45f,
                                                   .pulse_ring = 3.0f,
                                                   .text_seconds = 0.45,
                                                   .text_from_scale = 2.0f};

}
