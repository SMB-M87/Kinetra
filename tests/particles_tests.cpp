#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/random.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/particles.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using kinetra::Burst;
using kinetra::Fingerprint;
using kinetra::Particle;
using kinetra::ParticleField;
using kinetra::Shake;
using kinetra::Vec2;
using kinetra::ui::calm_motion;

namespace {

constexpr kinetra::ui::Motion full{};

std::uint64_t fingerprint(const ParticleField &field) {
    Fingerprint hash;
    hash.add(field.size());
    for (const Particle &particle : field.particles()) {
        hash.add(particle.position);
        hash.add(particle.velocity);
        hash.add(particle.size);
        hash.add(particle.color.r);
        hash.add(particle.color.g);
        hash.add(particle.color.b);
        hash.add(particle.color.a);
        hash.add(particle.age);
        hash.add(particle.life);
    }
    return hash.value();
}

Burst burst_of(int count, float red = 1) {
    Burst burst;
    burst.position = {3, -2};
    burst.velocity = {1, 0.5f};
    burst.count = count;
    burst.min_speed = 1;
    burst.max_speed = 5;
    burst.min_life = 0.5f;
    burst.max_life = 1.5f;
    burst.color = {red, 0.5f, 0.25f, 1};
    return burst;
}

std::uint64_t run(std::uint32_t seed) {
    ParticleField field(seed, {0, -9.81f}, 1.5f);
    field.emit(burst_of(40), full);
    for (int i = 0; i < 20; ++i) {
        field.advance(1.0 / 60);
        if (i % 5 == 0)
            field.emit(burst_of(7, 0.5f), full);
    }
    return fingerprint(field);
}

class Drop {
  public:
    explicit Drop(std::uint32_t seed) : random_(seed) {
        kinetra::Body floor;
        floor.shape = kinetra::Shape::box;
        floor.motion = kinetra::Motion::fixed;
        floor.position = {0, -1};
        floor.half_extents = {20, 1};
        world_.add(floor);
        world_.gravity = {0, -9.81f};
        for (int i = 0; i < 6; ++i) {
            kinetra::Body ball;
            ball.position = {kinetra::uniform_between(random_, -8, 8),
                             kinetra::uniform_between(random_, 2, 9)};
            ball.restitution = 0.7f;
            world_.add(ball);
        }
    }

    void tick() {
        const auto kicked = static_cast<std::size_t>(1 + kinetra::uniform_index(random_, 6));
        world_.body(kicked).velocity.x += kinetra::uniform_signed_unit(random_) * 0.2f;
        world_.step(1.f / 60);
    }

    const kinetra::World &world() const { return world_; }

    std::uint64_t fingerprint() const {
        Fingerprint hash;
        for (const kinetra::Body &body : world_.bodies()) {
            hash.add(body.position);
            hash.add(body.velocity);
        }
        std::mt19937 next = random_;
        hash.add(std::uint64_t{next()});
        return hash.value();
    }

  private:
    std::mt19937 random_;
    kinetra::World world_;
};

class Effects {
  public:
    explicit Effects(kinetra::ui::Motion motion) : motion_(motion) {}

    void on_tick(const kinetra::World &world, std::vector<float> &falling) {
        const auto bodies = world.bodies();
        falling.resize(bodies.size());
        for (std::size_t i = 1; i < bodies.size(); ++i) {
            const float vertical = bodies[i].velocity.y;
            if (falling[i] < -0.5f && vertical > 0) {
                Burst burst;
                burst.position = bodies[i].position;
                burst.count = 12;
                particles_.emit(burst, motion_);
                shake_.add(0.4f);
                ++bounces_;
            }
            falling[i] = vertical;
        }
        particles_.advance(1.0 / 60);
        shake_.advance(1.0 / 60);
        const Vec2 offset = shake_.offset(motion_);
        most_particles_ = std::max(most_particles_, particles_.size());
        shaken_ = shaken_ || offset.x != 0 || offset.y != 0;
    }

    int bounces() const { return bounces_; }
    std::size_t most_particles() const { return most_particles_; }
    bool shaken() const { return shaken_; }

  private:
    kinetra::ui::Motion motion_;
    ParticleField particles_{77, {0, -4}, 2};
    Shake shake_{78};
    int bounces_{};
    std::size_t most_particles_{};
    bool shaken_{};
};

std::vector<std::uint64_t> fingerprints(std::optional<kinetra::ui::Motion> motion, Effects *seen = nullptr) {
    Drop drop(2024);
    std::optional<Effects> effects;
    if (motion)
        effects.emplace(*motion);
    std::vector<float> falling;
    std::vector<std::uint64_t> ticks;
    for (int i = 0; i < 300; ++i) {
        drop.tick();
        if (effects)
            effects->on_tick(drop.world(), falling);
        ticks.push_back(drop.fingerprint());
    }
    if (seen && effects)
        *seen = *effects;
    return ticks;
}

}

TEST_CASE("a field holds at most its capacity and a full field replaces its oldest particles") {
    ParticleField field(1, {}, 0, 8);
    CHECK(field.capacity() == 8);
    for (int i = 1; i <= 5; ++i) {
        CHECK(field.emit(burst_of(4, static_cast<float>(i)), full) == 4);
        CHECK(field.size() == std::min<std::size_t>(8, static_cast<std::size_t>(4 * i)));
    }
    const auto particles = field.particles();
    for (std::size_t i = 0; i < particles.size(); ++i)
        CHECK(particles[i].color.r == (i < 4 ? 4.f : 5.f));

    CHECK(field.emit(burst_of(20, 6), full) == 8);
    CHECK(field.size() == 8);
    for (const Particle &particle : field.particles())
        CHECK(particle.color.r == 6.f);

    ParticleField roomy(1);
    CHECK(roomy.capacity() == kinetra::default_particle_capacity);
    ParticleField largest(1, {}, 0, kinetra::max_particle_capacity);
    CHECK(largest.emit(burst_of(5000), full) == kinetra::max_particle_capacity);
    CHECK(largest.size() == kinetra::max_particle_capacity);
}

TEST_CASE("the same seed and frame times give the same field, another seed another") {
    CHECK(run(42) == run(42));
    CHECK(run(42) != run(43));
}

TEST_CASE("the same seed gives the same field on every platform") {
    CHECK(run(42) == 0x07716e4f3b3ad682ULL);
}

TEST_CASE("the particle scale sets how many a burst emits, and calm motion emits none") {
    auto emitted = [](float scale, int count) {
        ParticleField field(3);
        kinetra::ui::Motion motion;
        motion.particle_scale = scale;
        return field.emit(burst_of(count), motion);
    };
    CHECK(emitted(1, 10) == 10);
    CHECK(emitted(0.5f, 10) == 5);
    CHECK(emitted(0.25f, 10) == 3);
    CHECK(emitted(0, 10) == 0);
    CHECK(emitted(-1, 10) == 0);
    CHECK(emitted(std::numeric_limits<float>::quiet_NaN(), 10) == 0);
    CHECK(emitted(2, 10) == 20);
    CHECK(emitted(std::numeric_limits<float>::infinity(), 10) == 40);

    ParticleField field(3);
    CHECK(field.emit(burst_of(50), calm_motion) == 0);
    CHECK(field.empty());
}

TEST_CASE("a burst's particles start at its position within its speeds and lives") {
    ParticleField field(5);
    const Burst burst = burst_of(200);
    field.emit(burst, full);
    REQUIRE(field.size() == 200);
    Vec2 sum{};
    for (const Particle &particle : field.particles()) {
        CHECK(particle.position == burst.position);
        const float speed = kinetra::length(particle.velocity - burst.velocity);
        CHECK(speed >= doctest::Approx(burst.min_speed));
        CHECK(speed <= doctest::Approx(burst.max_speed));
        CHECK(particle.life >= burst.min_life);
        CHECK(particle.life < burst.max_life);
        CHECK(particle.age == 0.f);
        CHECK(particle.progress() == 0.f);
        CHECK(particle.size == burst.size);
        sum += kinetra::normalized(particle.velocity - burst.velocity);
    }
    CHECK(kinetra::length(sum) / 200 < 0.2f);
}

TEST_CASE("without drag a particle flies the exact parabola under gravity") {
    ParticleField field(7, {0, -10}, 0);
    Burst burst = burst_of(1);
    burst.min_speed = burst.max_speed = 0;
    burst.velocity = {2, 5};
    burst.min_life = burst.max_life = 10;
    field.emit(burst, full);
    for (int i = 0; i < 50; ++i)
        field.advance(0.01);
    const Particle &particle = field.particles()[0];
    CHECK(particle.position.x == doctest::Approx(3 + 2 * 0.5f));
    CHECK(particle.position.y == doctest::Approx(-2 + 5 * 0.5f - 5 * 0.25f));
    CHECK(particle.velocity.y == doctest::Approx(5 - 10 * 0.5f));
    CHECK(particle.age == doctest::Approx(0.5f));
    CHECK(particle.progress() == doctest::Approx(0.05f));
}

TEST_CASE("drag slows a particle to the speed where gravity and drag balance") {
    ParticleField field(7, {0, -6}, 3);
    Burst burst = burst_of(1);
    burst.min_speed = burst.max_speed = 0;
    burst.velocity = {4, 8};
    burst.min_life = burst.max_life = 100;
    field.emit(burst, full);
    field.advance(1.0 / 3);
    const Particle &first = field.particles()[0];
    const float fade = std::exp(-1.f);
    CHECK(first.velocity.x == doctest::Approx(4 * fade));
    CHECK(first.velocity.y == doctest::Approx(-2 + 10 * fade));
    CHECK(first.position.x == doctest::Approx(3 + 4 * (1 - fade) / 3));
    CHECK(first.position.y == doctest::Approx(-2 - 2.f / 3 + 10 * (1 - fade) / 3));
    for (int i = 0; i < 60; ++i)
        field.advance(0.5);
    CHECK(field.particles()[0].velocity.x == doctest::Approx(0).epsilon(1e-6));
    CHECK(field.particles()[0].velocity.y == doctest::Approx(-2));
}

TEST_CASE("a field does not depend on the frame rate") {
    auto stepped = [](int steps) {
        ParticleField field(11, {0.5f, -9.81f}, 1.2f);
        field.emit(burst_of(30), full);
        for (int i = 0; i < steps; ++i)
            field.advance(0.1 / steps);
        return field;
    };
    const ParticleField coarse = stepped(1);
    const ParticleField fine = stepped(10);
    REQUIRE(coarse.size() == fine.size());
    for (std::size_t i = 0; i < coarse.size(); ++i) {
        const Particle &one = coarse.particles()[i];
        const Particle &other = fine.particles()[i];
        CHECK(one.position.x == doctest::Approx(other.position.x).epsilon(1e-4));
        CHECK(one.position.y == doctest::Approx(other.position.y).epsilon(1e-4));
        CHECK(one.velocity.x == doctest::Approx(other.velocity.x).epsilon(1e-4));
        CHECK(one.velocity.y == doctest::Approx(other.velocity.y).epsilon(1e-4));
        CHECK(one.age == doctest::Approx(other.age));
    }
}

TEST_CASE("a particle leaves the field at the end of its life") {
    ParticleField field(13);
    Burst short_lived = burst_of(3);
    short_lived.min_life = short_lived.max_life = 0.25f;
    Burst long_lived = burst_of(2, 0.5f);
    long_lived.min_life = long_lived.max_life = 1;
    field.emit(short_lived, full);
    field.emit(long_lived, full);
    field.advance(0.125);
    CHECK(field.size() == 5);
    field.advance(0.125);
    REQUIRE(field.size() == 2);
    for (const Particle &particle : field.particles())
        CHECK(particle.color.r == 0.5f);
    field.advance(10);
    CHECK(field.empty());
}

TEST_CASE("a frame that is not a positive finite time moves nothing") {
    ParticleField field(17, {0, -9.81f}, 1);
    field.emit(burst_of(10), full);
    const std::uint64_t before = fingerprint(field);
    for (const double dt :
         {0.0, -0.5, std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity()})
        field.advance(dt);
    CHECK(fingerprint(field) == before);
    field.clear();
    CHECK(field.empty());
}

TEST_CASE("a field refuses settings and bursts it cannot run") {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(ParticleField(1, {nan, 0}), std::invalid_argument);
    CHECK_THROWS_AS(ParticleField(1, {}, -1), std::invalid_argument);
    CHECK_THROWS_AS(ParticleField(1, {}, nan), std::invalid_argument);
    CHECK_THROWS_AS(ParticleField(1, {}, 0, 0), std::invalid_argument);
    CHECK_THROWS_AS(ParticleField(1, {}, 0, kinetra::max_particle_capacity + 1), std::invalid_argument);

    ParticleField field(1);
    Burst burst = burst_of(4);
    burst.position.x = nan;
    CHECK_THROWS_AS(field.emit(burst, full), std::invalid_argument);
    burst = burst_of(-1);
    CHECK_THROWS_AS(field.emit(burst, full), std::invalid_argument);
    burst = burst_of(4);
    burst.min_speed = 6;
    CHECK_THROWS_AS(field.emit(burst, full), std::invalid_argument);
    burst = burst_of(4);
    burst.min_life = 0;
    CHECK_THROWS_AS(field.emit(burst, full), std::invalid_argument);
    burst = burst_of(4);
    burst.size = -1;
    CHECK_THROWS_AS(field.emit(burst, full), std::invalid_argument);
    CHECK(field.empty());
}

TEST_CASE("a run gives the same fingerprints with particles and shake on, off and calm") {
    Effects on(full);
    const auto plain = fingerprints(std::nullopt);
    const auto lively = fingerprints(full, &on);
    const auto calm = fingerprints(calm_motion);
    REQUIRE(on.bounces() > 0);
    CHECK(on.most_particles() > 0);
    CHECK(on.shaken());
    CHECK(lively == plain);
    CHECK(calm == plain);
}

TEST_CASE("a small drag follows the exact curve and does not lose gravity") {
    for (const float drag : {1e-30f, 1e-12f, 1e-6f, 1e-4f, 1e-3f}) {
        CAPTURE(drag);
        ParticleField field(19, {0, -10}, drag);
        Burst burst = burst_of(1);
        burst.min_speed = burst.max_speed = 0;
        burst.velocity = {3, 5};
        burst.min_life = burst.max_life = 10;
        field.emit(burst, full);
        for (int i = 0; i < 60; ++i)
            field.advance(1.0 / 60);
        REQUIRE(field.size() == 1);
        const Particle &particle = field.particles()[0];
        const double k = drag;
        const double travel = 1 - k / 2 + k * k / 6;
        const double fall = 0.5 - k / 6 + k * k / 24;
        const double fade = 1 - k * travel;
        const double expected_vx = 3 * fade;
        const double expected_vy = 5 * fade - 10 * travel;
        const double expected_x = 3 + 3 * travel;
        const double expected_y = -2 + 5 * travel - 10 * fall;
        CHECK(particle.velocity.x == doctest::Approx(expected_vx).epsilon(1e-4));
        CHECK(particle.velocity.y == doctest::Approx(expected_vy).epsilon(1e-3));
        CHECK(particle.position.x == doctest::Approx(expected_x).epsilon(1e-4));
        CHECK(particle.position.y == doctest::Approx(expected_y).epsilon(1e-3));
    }
}

TEST_CASE("a burst that emits nothing leaves a full field as it was") {
    ParticleField field(23, {}, 0, 6);
    field.emit(burst_of(6), full);
    field.advance(0.1);
    const std::uint64_t before = fingerprint(field);
    CHECK(field.emit(burst_of(4), calm_motion) == 0);
    CHECK(field.emit(burst_of(0), full) == 0);
    CHECK(fingerprint(field) == before);
}

TEST_CASE("a burst at the edges of its ranges is accepted") {
    ParticleField field(29);
    Burst burst = burst_of(3);
    burst.min_speed = burst.max_speed = 0;
    burst.min_life = burst.max_life = 0.5f;
    burst.size = 0;
    REQUIRE(field.emit(burst, full) == 3);
    for (const Particle &particle : field.particles()) {
        CHECK(particle.velocity == burst.velocity);
        CHECK(particle.life == 0.5f);
        CHECK(particle.size == 0.f);
    }
}

TEST_CASE("a particle without a life reads as finished, not as NaN") {
    Particle particle;
    CHECK(particle.progress() == 1.f);
    particle.age = 0.5f;
    CHECK(particle.progress() == 1.f);
    particle.life = -1;
    CHECK(particle.progress() == 1.f);
}
