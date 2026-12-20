#pragma once

#include <kinetra/simulation/detail/portable_math.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/random.h>
#include <kinetra/view/input.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/ui/theme.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

namespace kinetra {

inline constexpr std::size_t default_particle_capacity = 512;
inline constexpr std::size_t max_particle_capacity = 4096;
inline constexpr float max_particle_scale = 4;

struct Particle {
    Vec2 position{};
    Vec2 velocity{};
    float size{};
    Color color{};
    float age{};
    float life{};

    float progress() const { return life > 0 ? std::min(age / life, 1.f) : 1.f; }
};

struct Burst {
    Vec2 position{};
    Vec2 velocity{};
    int count{16};
    float min_speed{0};
    float max_speed{4};
    float min_life{0.4f};
    float max_life{0.8f};
    float size{0.1f};
    Color color{1, 1, 1, 1};
};

class ParticleField {
  public:
    explicit ParticleField(std::uint32_t seed, Vec2 gravity = {}, float drag = 0,
                           std::size_t capacity = default_particle_capacity)
        : random_(seed), gravity_(gravity), drag_(drag), capacity_(capacity) {
        if (!std::isfinite(gravity.x) || !std::isfinite(gravity.y))
            throw std::invalid_argument("ParticleField: gravity must be finite");
        if (!std::isfinite(drag) || drag < 0)
            throw std::invalid_argument("ParticleField: drag must be finite and zero or more");
        if (capacity == 0 || capacity > max_particle_capacity)
            throw std::invalid_argument("ParticleField: capacity must be between 1 and 4096");
        particles_.reserve(capacity);
    }

    Vec2 gravity() const { return gravity_; }
    float drag() const { return drag_; }
    std::size_t capacity() const { return capacity_; }
    std::size_t size() const { return particles_.size(); }
    bool empty() const { return particles_.empty(); }
    std::span<const Particle> particles() const { return particles_; }
    void clear() { particles_.clear(); }

    std::size_t emit(const Burst &burst, const ui::Motion &motion) {
        check(burst);
        const double scaled = static_cast<double>(burst.count) *
                              detail::motion_scale(motion.particle_scale, max_particle_scale);
        const auto wanted = static_cast<std::size_t>(std::floor(scaled + 0.5));
        const std::size_t count = std::min(wanted, capacity_);
        if (particles_.size() + count > capacity_)
            particles_.erase(particles_.begin(),
                             particles_.begin() +
                                 static_cast<std::ptrdiff_t>(particles_.size() + count - capacity_));
        for (std::size_t i = 0; i < count; ++i) {
            const Vec2 direction = draw_direction();
            const float speed = uniform_between(random_, burst.min_speed, burst.max_speed);
            const float life = uniform_between(random_, burst.min_life, burst.max_life);
            particles_.push_back(
                {burst.position, burst.velocity + direction * speed, burst.size, burst.color, 0, life});
        }
        return count;
    }

    void advance(double real_seconds) {
        const double dt = detail::motion_step(real_seconds);
        if (dt <= 0 || particles_.empty())
            return;
        const auto seconds = static_cast<float>(dt);
        const Drift drift = drift_over(drag_, dt);
        const auto keep = static_cast<float>(drift.keep);
        const auto travel = static_cast<float>(dt * drift.travel);
        const Vec2 fall = gravity_ * static_cast<float>(dt * dt * drift.fall);
        const Vec2 gain = gravity_ * travel;
        for (Particle &particle : particles_) {
            particle.position += particle.velocity * travel + fall;
            particle.velocity = particle.velocity * keep + gain;
            particle.age += seconds;
        }
        std::erase_if(particles_, [](const Particle &particle) { return particle.age >= particle.life; });
    }

  private:
    struct Drift {
        double keep;
        double travel;
        double fall;
    };

    static Drift drift_over(double drag, double dt) {
        constexpr double series_below = 0.5;
        constexpr int series_terms = 16;
        const double x = drag * dt;
        if (x >= series_below) {
            const double fade = detail::portable_exp(-x);
            return {fade, (1 - fade) / x, (x - 1 + fade) / (x * x)};
        }
        double travel = 0;
        double fall = 0;
        double factorial = 1;
        for (int term = 0; term < series_terms; ++term)
            factorial *= term + 1;
        for (int term = series_terms - 1; term >= 0; --term) {
            travel = 1 / factorial - x * travel;
            fall = 1 / (factorial * (term + 2)) - x * fall;
            factorial /= term + 1;
        }
        return {1 - x * travel, travel, fall};
    }

    static void check(const Burst &burst) {
        const float values[] = {burst.position.x, burst.position.y, burst.velocity.x,
                                burst.velocity.y, burst.min_speed,  burst.max_speed,
                                burst.min_life,   burst.max_life,   burst.size};
        for (const float value : values)
            if (!std::isfinite(value))
                throw std::invalid_argument("Burst: every value must be finite");
        if (burst.count < 0)
            throw std::invalid_argument("Burst: count must be zero or more");
        if (burst.min_speed < 0 || burst.min_speed > burst.max_speed)
            throw std::invalid_argument("Burst: speeds must run from zero or more up to max_speed");
        if (burst.min_life <= 0 || burst.min_life > burst.max_life)
            throw std::invalid_argument("Burst: lives must run from more than zero up to max_life");
        if (burst.size < 0)
            throw std::invalid_argument("Burst: size must be zero or more");
    }

    Vec2 draw_direction() {
        for (;;) {
            const float x = uniform_signed_unit(random_);
            const float y = uniform_signed_unit(random_);
            const float squared = x * x + y * y;
            if (squared > 0 && squared <= 1)
                return Vec2{x, y} / std::sqrt(squared);
        }
    }

    std::mt19937 random_;
    Vec2 gravity_;
    float drag_;
    std::size_t capacity_;
    std::vector<Particle> particles_;
};

}
