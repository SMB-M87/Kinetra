// Convergence of Kinetra's integration scheme (include/kinetra/simulation/physics.h,
// steering.h, avoidance.h): semi-implicit Euler, integrate_velocity() then advance(), and the
// exact relaxation of a time constant over a step (Relaxation, relaxation_time()). The
// contracts of the two halves and of relaxation_time(); an exact relaxation that follows the
// continuous model at every step; and, per mechanism, a smooth scenario integrated at a step
// and at a half, a quarter and an eighth of it, whose differences between successive halvings
// shrink by about half each time (an observed order of about 1), with its error at a step as
// long as the time constant within a stated bound. And steer()'s bounded escape: no turn back
// between updates at any step, no steering into a corner, out of the clearance between two
// neighbors instead of standing, no dance of two movers that both steer, seek and no step toward
// a neighbor that drives away within the clearance, walls that close the sides past a parked
// neighbor and in a corridor too narrow for two, where one mover gives way, a crossing where the
// one that can back off the way it came gives way, a step out of the way of a neighbor that holds
// the goal and heads through the agent, and the same path and the same time to pass at 200 and 1600
// steps per second.
#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/steering.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <functional>
#include <limits>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using namespace kinetra;

namespace {

/// Whether two floats are the same bits.
bool same(float a, float b) {
    return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);
}
bool same(Vec2 a, Vec2 b) {
    return same(a.x, b.x) && same(a.y, b.y);
}

/// One run of a scenario: the positions it ends at after its time, integrated at `dt`.
using Run = std::function<std::vector<Vec2>(float dt)>;

/// The largest distance between the positions of two runs of one scenario.
double difference(const std::vector<Vec2> &a, const std::vector<Vec2> &b) {
    REQUIRE(a.size() == b.size());
    double largest = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        largest = std::max(largest, double(distance(a[i], b[i])));
    return largest;
}

/// The observed order of convergence of `run` from `dt` on: with `x_k` the run at `dt / 2^k`,
/// the two orders `log2(|x0 - x1| / |x1 - x2|)` and `log2(|x1 - x2| / |x2 - x3|)`. A first-order
/// scheme gives about 1 for both once the step resolves the scenario.
std::array<double, 2> observed_orders(const Run &run, float dt) {
    std::array<std::vector<Vec2>, 4> x;
    for (std::size_t k = 0; k < x.size(); ++k)
        x[k] = run(dt / float(1u << k));
    const double d0 = difference(x[0], x[1]), d1 = difference(x[1], x[2]), d2 = difference(x[2], x[3]);
    REQUIRE(d2 > 0);
    return {std::log2(d0 / d1), std::log2(d1 / d2)};
}

/// Checks both orders of `run` from `dt` against the test plan's band, 0.8 to 1.2.
void check_first_order(const Run &run, float dt) {
    const auto orders = observed_orders(run, dt);
    INFO("observed orders " << orders[0] << ", " << orders[1]);
    CHECK(orders[0] >= 0.8);
    CHECK(orders[0] <= 1.2);
    CHECK(orders[1] >= 0.8);
    CHECK(orders[1] <= 1.2);
}

/// The steps of a scenario that lasts `seconds` at `dt`; every `dt` here divides it.
int steps_of(float seconds, float dt) {
    return int(std::lround(seconds / dt));
}

/// Steering of the seek scenarios: a top speed of 5 units per second reached with the time
/// constant `tau`, arrival slowing down from 20 units, so the desired velocity depends on the
/// position and the motion couples both, and an acceleration cap no step reaches.
Steering seek_steering(float tau, Relaxation relaxation, float dt) {
    Steering s;
    s.max_speed = 5;
    s.max_acceleration = 1e6f;
    s.response_time = tau;
    s.slow_radius = 20;
    s.stop_radius = 0.01f;
    s.relaxation = relaxation;
    s.step = dt;
    return s;
}

/// Time constant of the scenarios, and how long each lasts: four time constants.
constexpr float tau = 0.1f, duration = 4 * tau;
/// The coarsest step of an order measurement: a sixteenth of the time constant, from which the
/// scenarios are in the asymptotic range of the scheme. At coarser steps the error is still
/// first order but not yet proportional to the step: the escape of avoid_collisions() errs at
/// τ, τ/2, τ/4 and τ/8 by 0.24, 0.14, 0.085 and 0.048 in the turning press below, ratios of
/// 1.65 to 1.8 where the asymptote is 2. The error at a step as long as the time constant is
/// bounded by its own case.
constexpr float resolved_step = tau / 16;

/// steer() alone: an agent at rest seeks a target 12 units off along a diagonal.
Run seek_run(Relaxation relaxation) {
    return [relaxation](float dt) {
        const Steering settings = seek_steering(tau, relaxation, dt);
        Body agent;
        agent.motion = Motion::controlled;
        Vec2 carry{};
        const Vec2 target{9.6f, 7.2f};
        for (int i = 0, n = steps_of(duration, dt); i < n; ++i) {
            const Vec2 a = steer(agent, target, {}, settings);
            agent.velocity = integrate_velocity(agent.velocity, a, dt, settings.max_speed);
            advance(agent.position, agent.velocity * dt, carry);
        }
        return std::vector<Vec2>{agent.position};
    };
}

/// Avoidance limits that no scenario reaches, so the motion stays smooth: only the constraints
/// between the agents act.
AvoidanceSettings open_avoidance(Relaxation relaxation) {
    AvoidanceSettings s;
    s.max_speed = 50;
    s.max_acceleration = 1e6f;
    s.horizon = 1;
    s.clearance = 0;
    s.passing_bias = 0;
    s.overlap_horizon = tau;
    s.relaxation = relaxation;
    return s;
}

/// Two reciprocal circles of radius 1 on a diagonal that overlap by 0.5.
std::array<AvoidanceAgent, 2> overlapping_pair() {
    return {AvoidanceAgent{0, {0, 0}, {}, 1, true}, AvoidanceAgent{1, {0.9f, 1.2f}, {}, 1, true}};
}

/// Two agents integrated from one snapshot per step: `accelerate(k, snapshot, dt)` gives agent
/// `k`'s acceleration from the snapshot, then every agent takes its velocity, then every agent
/// moves. Returns where they end after the scenario's time.
template <class Accelerate>
std::vector<Vec2> run_pair(std::array<AvoidanceAgent, 2> agents, float dt, Accelerate accelerate) {
    std::array<Vec2, 2> carry{};
    for (int i = 0, n = steps_of(duration, dt); i < n; ++i) {
        const auto snapshot = agents;
        for (std::size_t k = 0; k < 2; ++k)
            agents[k].velocity = integrate_velocity(snapshot[k].velocity, accelerate(k, snapshot, dt), dt);
        for (std::size_t k = 0; k < 2; ++k)
            advance(agents[k].position, agents[k].velocity * dt, carry[k]);
    }
    return {agents[0].position, agents[1].position};
}

/// avoid_collisions() alone: the overlapping pair wants to stand still and comes apart, each
/// agent taking half of the escape. The escape is the only motion, a relaxation of the overlap.
Run escape_run(Relaxation relaxation) {
    return [relaxation](float dt) {
        const AvoidanceSettings settings = open_avoidance(relaxation);
        return run_pair(overlapping_pair(), dt, [&](std::size_t k, const auto &snapshot, float step) {
            const AvoidanceAgent other = snapshot[1 - k];
            return avoid_collisions(snapshot[k], {}, std::span{&other, 1}, step, settings).acceleration;
        });
    };
}

/// avoid_collisions() against a push: the overlapping pair wants to move into each other and
/// past each other, so the escape holds them apart while they turn about each other, and the
/// normal between them turns with them.
Run press_run(Relaxation relaxation) {
    return [relaxation](float dt) {
        const AvoidanceSettings settings = open_avoidance(relaxation);
        const Vec2 line{0.6f, 0.8f};
        const Vec2 push = line * 2.f + perpendicular(line) * 1.5f;
        return run_pair(overlapping_pair(), dt, [&](std::size_t k, const auto &snapshot, float step) {
            const AvoidanceAgent other = snapshot[1 - k];
            const Vec2 preferred = k == 0 ? push : -push;
            return avoid_collisions(snapshot[k], preferred, std::span{&other, 1}, step, settings)
                .acceleration;
        });
    };
}

/// reciprocal_steer(): the overlapping pair each seeks a target beyond and beside the other, so
/// seek presses them together and past each other and the escape keeps them apart, both
/// relaxing with the time constant, while they turn about each other and seek slows down by
/// arrival.
Run pressing_run(Relaxation relaxation) {
    return [relaxation](float dt) {
        const Steering steering = seek_steering(tau, relaxation, dt);
        const AvoidanceSettings avoidance = open_avoidance(relaxation);
        const std::array<Vec2, 2> targets{Vec2{10, 5}, Vec2{-9.1f, -3.8f}};
        return run_pair(overlapping_pair(), dt, [&](std::size_t k, const auto &snapshot, float step) {
            const AvoidanceAgent other = snapshot[1 - k];
            return reciprocal_steer(snapshot[k], targets[k], std::span{&other, 1}, step, steering, avoidance,
                                    PreferredVelocity::update)
                .acceleration;
        });
    };
}

/// priority_steer() alone, as a caller whose time unit is its step uses it: every value with a
/// time in it converted to steps of `dt`. An unrotated box at rest seeks a target 12 units off
/// with the time constant, arrival slowing down from 20 units. It has no Relaxation: linear.
Run priority_run() {
    return [](float dt) {
        PrioritySteering s;
        s.max_speed = 5 * dt;
        s.max_acceleration = 1e6f * dt * dt;
        s.arrival_radius = 20;
        s.border_distance = 1;
        s.border_strength = 1;
        s.border_lookahead = 1;
        s.prediction_steps = 0;
        s.prediction_step = 1;
        s.safety_multiplier = 1;
        s.response_time = tau / dt;
        Body agent;
        agent.shape = Shape::box;
        agent.motion = Motion::controlled;
        Vec2 carry{};
        const Vec2 target{9.6f, 7.2f};
        for (int i = 0, n = steps_of(duration, dt); i < n; ++i) {
            const Vec2 a = priority_steer(agent, target, {}, {}, s).acceleration;
            agent.velocity = integrate_velocity(agent.velocity, a, 1, s.max_speed);
            advance(agent.position, agent.velocity, carry);
        }
        return std::vector<Vec2>{agent.position};
    };
}

/// World::step(): a ball thrown under gravity, without contacts; World::step() integrates by
/// semi-implicit Euler in its substeps.
Run thrown_run() {
    return [](float dt) {
        World world;
        world.gravity = {0, -10};
        Body ball;
        ball.velocity = {3, 4};
        const auto handle = world.insert(ball);
        for (int i = 0, n = steps_of(duration, dt); i < n; ++i)
            world.step(dt);
        return std::vector<Vec2>{world.body(handle).position};
    };
}

/// relaxation_time() with its inputs taken through a volatile, so that the C library computes
/// it when the test runs, not the compiler when it folds constant arguments.
float relaxation_at_run_time(float time_constant, float step, Relaxation relaxation) {
    volatile float t = time_constant, s = step;
    return relaxation_time(t, s, relaxation);
}

/// The error of `run` at `dt` against the same scenario at a step 64 times finer, which stands
/// for the continuous solution.
double error_at(const Run &run, float dt) {
    return difference(run(dt), run(dt / 64));
}

/// steer() as Kinetra-Lab's i4sim calls it, a caller whose time unit is its step, at `rate`
/// steps per second: millimetres, a top speed of 400 mm/s, an acceleration cap of 24,000 mm/s²,
/// a response time of 5 ms, a look ahead of 0.16 s and 2 mm of clearance between boxes. At 200
/// steps per second the cap moves the velocity 120 mm/s in a step; at 1600, 15 mm/s.
Steering mover_steering(float rate, SteerAvoidance avoidance) {
    Steering s;
    s.max_speed = 400 / rate;
    s.max_acceleration = 24000 / (rate * rate);
    s.response_time = 0.005f * rate;
    s.slow_radius = 60;
    s.stop_radius = 0.01f;
    s.lookahead = 0.16f * rate;
    s.clearance = 2;
    s.rectangular_clearance = true;
    s.travel_speed = 40 / rate;
    s.avoidance = avoidance;
    s.step = 1;
    return s;
}

/// A mover of Kinetra-Lab's size, 120 by 120 mm, standing at `position`.
Body mover_at(Vec2 position, Motion motion = Motion::controlled) {
    Body body;
    body.shape = Shape::box;
    body.half_extents = {60, 60};
    body.position = position;
    body.motion = motion;
    return body;
}

/// An encounter of the passing scenes: a mover that starts at the origin and seeks 800 mm along
/// x, and a second mover in its way, fixed, standing or itself seeking `other_target`.
struct PassingScene {
    const char *name;
    Vec2 other, other_target;
    Motion motion;
};

/// The scenes: frontal and grazing approaches of a fixed box, a standing body that steer() reads
/// as one that may move, and two movers head-on that both steer.
constexpr std::array<PassingScene, 4> passing_scenes{{
    {"frontal, fixed", {400, 0}, {400, 0}, Motion::fixed},
    {"grazing, fixed", {400, 100}, {400, 100}, Motion::fixed},
    {"grazing, standing", {400, -50}, {400, -50}, Motion::dynamic},
    {"head-on, both steering", {800, 10}, {0, 10}, Motion::controlled},
}};

/// What a passing scene did over three seconds at `rate` steps per second.
struct Passing {
    /// The first mover's position every 1/200 s, the coarsest step's times.
    std::vector<Vec2> path;
    /// How many times the first mover's look ahead began to meet the other mover.
    int encounters = 0;
    /// Updates in which the first mover's acceleration across the direction it wants turned to
    /// the other side than in the update before, both while it met the other mover and both
    /// beyond a quarter of the cap: the turn back of a limit cycle.
    int reversals = 0;
    /// The smallest gap between the two boxes, in mm, along the axis on which they are apart.
    float closest = std::numeric_limits<float>::max();
};

Passing pass(const PassingScene &scene, float rate, SteerAvoidance avoidance) {
    const Steering settings = mover_steering(rate, avoidance);
    const Vec2 target{800, 0};
    Body agent = mover_at({0, 0}), other = mover_at(scene.other, scene.motion);
    const bool steers = scene.motion == Motion::controlled;
    const int every = int(rate) / 200;
    Passing result;
    bool meeting = false;
    float side = 0;
    for (int i = 0, n = int(3 * rate); i < n; ++i) {
        const SteerForces forces = steer_forces(agent, target, std::span{&other, 1}, settings);
        const Vec2 other_acceleration =
            steers ? steer(other, scene.other_target, std::span{&agent, 1}, settings) : Vec2{};
        if (forces.encounter && !meeting)
            ++result.encounters;
        meeting = forces.encounter.has_value();
        float across = cross(normalized(forces.desired), forces.acceleration);
        if (!meeting || std::abs(across) < settings.max_acceleration / 4)
            across = 0;
        if (across * side < 0)
            ++result.reversals;
        side = across;
        agent.velocity = integrate_velocity(agent.velocity, forces.acceleration, 1, settings.max_speed);
        other.velocity = integrate_velocity(other.velocity, other_acceleration, 1, settings.max_speed);
        agent.position += agent.velocity;
        other.position += other.velocity;
        const Vec2 apart = agent.position - other.position;
        result.closest = std::min(result.closest, std::max(std::abs(apart.x), std::abs(apart.y)) - 120);
        if (i % every == every - 1)
            result.path.push_back(agent.position);
    }
    return result;
}

} // namespace

TEST_CASE("integrate_velocity is the velocity half of semi-implicit Euler, bit for bit") {
    const Vec2 v{1.25f, -3.5f}, a{0.3f, 0.7f};
    // A caller whose time unit is its update: limited(v + a, limit), as i4sim computed it.
    CHECK(same(integrate_velocity(v, a, 1, 2.5f), limited(v + a, 2.5f)));
    CHECK(same(integrate_velocity(v, a, 1), v + a));
    CHECK(same(integrate_velocity(v, a, 0.125f), v + a * 0.125f));
    // The default limit caps nothing, and a velocity at the limit stays.
    CHECK(same(integrate_velocity({3e30f, 0}, {}, 1), Vec2{3e30f, 0}));
    CHECK(same(integrate_velocity({0, 2}, {}, 1, 2), Vec2{0, 2}));
    CHECK(length(integrate_velocity({4, 0}, {0, 3}, 1, 2)) == doctest::Approx(2));
    // integrate() takes its velocity from it: the same bits as the two halves by hand.
    Body body;
    body.velocity = v;
    body.acceleration = a;
    body.position = {7, 8};
    integrate(body, 0.25f);
    const Vec2 velocity = integrate_velocity(v, a, 0.25f);
    CHECK(same(body.velocity, velocity));
    CHECK(same(body.position, Vec2{7, 8} + velocity * 0.25f));
    for (float dt : {-1.f, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()})
        CHECK_THROWS_AS(integrate_velocity(v, a, dt), std::invalid_argument);
    for (float limit : {-1.f, std::numeric_limits<float>::quiet_NaN()})
        CHECK_THROWS_AS(integrate_velocity(v, a, 1, limit), std::invalid_argument);
}

TEST_CASE("relaxation_time keeps the time constant when linear and integrates it exactly otherwise") {
    // Linear: the time constant itself, bit for bit, whatever the step.
    for (float time_constant : {0.005f, 0.25f, 1.f, 30.f})
        for (float step : {0.f, 1.f, -1.f, std::numeric_limits<float>::quiet_NaN()})
            CHECK(same(relaxation_time(time_constant, step, Relaxation::linear), time_constant));
    // Exact: step / (1 - e^(-step / tau)), between tau and tau + step.
    CHECK(relaxation_at_run_time(1, 1, Relaxation::exact) ==
          doctest::Approx(1 / (1 - std::exp(-1.0))).epsilon(1e-7));
    for (float time_constant : {0.001f, 0.125f, 1.f, 8.f, 1000.f})
        for (float step : {0.001f, 0.125f, 1.f}) {
            const float t = relaxation_at_run_time(time_constant, step, Relaxation::exact);
            CHECK(t >= time_constant);
            CHECK(t <= time_constant + step);
        }
    // A step far shorter than the time constant keeps its precision: tau + step / 2 to first order.
    CHECK(relaxation_at_run_time(1, 1e-6f, Relaxation::exact) == doctest::Approx(1 + 0.5e-6).epsilon(1e-7));
    // A time constant far shorter than the step closes the gap in one step.
    CHECK(same(relaxation_at_run_time(1e-30f, 1, Relaxation::exact), 1.f));
    CHECK_THROWS_AS(relaxation_time(1, 1, Relaxation(7)), std::invalid_argument);
    for (float bad :
         {0.f, -1.f, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()}) {
        CHECK_THROWS_AS(relaxation_time(bad, 1, Relaxation::linear), std::invalid_argument);
        CHECK_THROWS_AS(relaxation_time(bad, 1, Relaxation::exact), std::invalid_argument);
        CHECK_THROWS_AS(relaxation_time(1, bad, Relaxation::exact), std::invalid_argument);
    }
}

TEST_CASE("the settings validate the relaxation, and linear is the default") {
    CHECK(Steering{}.relaxation == Relaxation::linear);
    CHECK(AvoidanceSettings{}.relaxation == Relaxation::linear);
    Body agent;
    Steering exact;
    exact.relaxation = Relaxation::exact;
    // Exact needs the step it integrates over; linear never reads it.
    CHECK_THROWS_AS(steer(agent, {5, 0}, {}, exact), std::invalid_argument);
    exact.step = -1;
    CHECK_THROWS_AS(steer(agent, {5, 0}, {}, exact), std::invalid_argument);
    exact.step = 0.25f;
    CHECK_NOTHROW(steer(agent, {5, 0}, {}, exact));
    Steering unknown;
    unknown.relaxation = Relaxation(7);
    CHECK_THROWS_AS(steer(agent, {5, 0}, {}, unknown), std::invalid_argument);
    AvoidanceSettings avoidance;
    avoidance.relaxation = Relaxation(7);
    CHECK_THROWS_AS(avoid_collisions(AvoidanceAgent{0, {}, {}, 1, true}, {}, {}, 1, avoidance),
                    std::invalid_argument);
    // reciprocal_steer() relaxes seek over its dt, without Steering::step.
    exact.step = 0;
    CHECK_NOTHROW(reciprocal_steer(AvoidanceAgent{0, {}, {}, 1, true}, {5, 0}, {}, 0.25f, exact, {}));
}

TEST_CASE("an exact relaxation follows the continuous model at every step") {
    // Seek alone toward a target far beyond the slow radius, so the desired velocity stays the
    // top speed along one line: the velocity after time T is desired + (v0 - desired) e^(-T/tau)
    // at every step, unclamped, where linear at dt = tau reaches the desired velocity at once.
    const Vec2 direction{0.6f, 0.8f}, target = direction * 1e4f;
    const Vec2 v0 = direction * -2.f, desired = direction * 5.f;
    for (float ratio : {1.f, 2.f, 8.f}) {
        const float dt = 0.01f, time_constant = ratio * dt;
        for (int steps : {1, 4, 64}) {
            Steering settings = seek_steering(time_constant, Relaxation::exact, dt);
            settings.slow_radius = 20;
            Body agent;
            agent.motion = Motion::controlled;
            agent.velocity = v0;
            for (int i = 0; i < steps; ++i)
                agent.velocity = integrate_velocity(agent.velocity, steer(agent, target, {}, settings), dt);
            const double t = double(steps) * dt;
            const Vec2 expected = desired + (v0 - desired) * float(std::exp(-t / time_constant));
            INFO("tau " << time_constant << ", " << steps << " steps");
            // A few float epsilons of the speeds per step.
            CHECK(distance(agent.velocity, expected) <= rounding_guard(4, 7) * float(steps));
        }
    }
    Body agent;
    agent.velocity = v0;
    const Vec2 linear = integrate_velocity(
        v0, steer(agent, target, {}, seek_steering(0.01f, Relaxation::linear, 0.01f)), 0.01f);
    CHECK(distance(linear, desired) <= rounding_guard(4, 7));
}

TEST_CASE("each mechanism converges at first order with the exact relaxation") {
    SUBCASE("steer") {
        check_first_order(seek_run(Relaxation::exact), resolved_step);
    }
    SUBCASE("avoid_collisions") {
        check_first_order(press_run(Relaxation::exact), resolved_step);
    }
    SUBCASE("reciprocal_steer") {
        check_first_order(pressing_run(Relaxation::exact), resolved_step);
    }
}

TEST_CASE("priority_steer and World::step converge at first order") {
    // priority_steer() relaxes linearly.
    SUBCASE("priority_steer") {
        check_first_order(priority_run(), resolved_step);
    }
    SUBCASE("World::step") {
        check_first_order(thrown_run(), resolved_step);
    }
}

TEST_CASE("at a step as long as the time constant the exact relaxation errs less than one step's travel") {
    // Each scenario at dt = tau against a step 64 times finer: the exact relaxation errs by
    // less than the scenario's speed covers in one step, and by less than the linear one, which
    // closes the whole gap in that step.
    struct Case {
        std::string name;
        Run exact, linear;
        float speed;
    };
    const Case cases[] = {
        {"steer", seek_run(Relaxation::exact), seek_run(Relaxation::linear), 5},
        {"avoid_collisions", press_run(Relaxation::exact), press_run(Relaxation::linear), 2.5f},
        {"reciprocal_steer", pressing_run(Relaxation::exact), pressing_run(Relaxation::linear), 5},
    };
    for (const auto &c : cases) {
        const double exact_error = error_at(c.exact, tau), linear_error = error_at(c.linear, tau);
        INFO(c.name << ": exact " << exact_error << ", linear " << linear_error);
        CHECK(exact_error < c.speed * tau);
        CHECK(exact_error < linear_error);
    }
}

TEST_CASE("an overlap escape alone is exact at every step with the exact relaxation") {
    // The overlap of a pair that wants to stand still shrinks by e^(-dt/tau) per step, what the
    // continuous model gives: the end positions agree at every step to rounding, where the
    // linear relaxation at dt = tau closes the whole overlap in the first step.
    for (float dt : {tau, tau / 2, tau / 8})
        CHECK(error_at(escape_run(Relaxation::exact), dt) <= rounding_guard(4, 2));
    CHECK(error_at(escape_run(Relaxation::linear), tau) > 0.004);
}

TEST_CASE("the linear default gives every earlier result bit for bit") {
    // The same calls with the relaxation left out and set to linear with any step: the same bits.
    Body agent;
    agent.velocity = {0.5f, -1};
    Body obstacle;
    obstacle.position = {3, 0.2f};
    const std::vector<Body> obstacles{obstacle};
    Steering plain;
    plain.response_time = 0.005f;
    Steering linear = plain;
    linear.relaxation = Relaxation::linear;
    linear.step = 0.005f;
    CHECK(same(steer(agent, {10, 0}, obstacles, plain), steer(agent, {10, 0}, obstacles, linear)));
    const AvoidanceAgent self{0, {0, 0}, {0.2f, 0}, 1, true}, other{1, {1.5f, 0}, {-0.2f, 0}, 1, true};
    AvoidanceSettings a;
    a.overlap_horizon = 0.005f;
    AvoidanceSettings b = a;
    b.relaxation = Relaxation::linear;
    const auto first = avoid_collisions(self, {1, 0}, std::span{&other, 1}, 0.005f, a);
    const auto second = avoid_collisions(self, {1, 0}, std::span{&other, 1}, 0.005f, b);
    CHECK(same(first.acceleration, second.acceleration));
    CHECK(same(first.velocity, second.velocity));
}

namespace {
/// i4sim's traced chatter (Kinetra-Lab #411): a mover 11 mm short of its goal, moving toward it
/// at 54 mm/s, and a fixed neighbor 9 mm ahead whose widened bounds the goal lies in, 3 mm off
/// its axis. What the mover did over one second at `rate` steps per second.
struct Approach {
    /// Updates in which the velocity along x, beyond 5 mm/s, turned against the last one that was.
    int reversals = 0;
    /// Where the mover ended.
    Vec2 end;
};

Approach approach(float rate, SteerAvoidance avoidance) {
    const Steering settings = mover_steering(rate, avoidance);
    Body agent = mover_at({0, 0});
    agent.velocity = {54 / rate, 0};
    const Body neighbor = mover_at({129, 3}, Motion::fixed);
    Approach result;
    float last = 0;
    for (int i = 0; i < int(rate); ++i) {
        const Vec2 acceleration = steer(agent, {11, 0}, std::span{&neighbor, 1}, settings);
        agent.velocity = integrate_velocity(agent.velocity, acceleration, 1, settings.max_speed);
        agent.position += agent.velocity;
        const float along = agent.velocity.x * rate;
        if (std::abs(along) > 5) {
            if (along * last < 0)
                ++result.reversals;
            last = along;
        }
    }
    result.end = agent.position;
    return result;
}
} // namespace

TEST_CASE(
    "the bounded escape never turns back between updates beside a fixed neighbor, where the escape does") {
    // The escape aims at top speed away from the neighbor, an update overshoots the edge of the
    // look ahead, seek turns the mover back, and its velocity swings forward and back every
    // update or two. The bounded escape stops each update at the edge and comes to rest at the
    // clearance in front of the neighbor.
    CHECK(approach(200, SteerAvoidance::escape).reversals > 50);
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Approach bounded = approach(rate, SteerAvoidance::bounded_escape);
        CHECK(bounded.reversals == 0);
        CHECK(129 - 120 - bounded.end.x >= 1.99f);
    }
    // In the passing scenes, its acceleration across the desired direction never changes side
    // from one update to the next while it meets the other mover.
    for (const auto &scene : passing_scenes)
        for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
            CAPTURE(scene.name);
            CAPTURE(rate);
            CHECK(pass(scene, rate, SteerAvoidance::bounded_escape).reversals == 0);
        }
}

// i4sim's corner (8640x4800, seed 32, 200 steps per second, tick 23,531, Improved): a mover whose
// desired velocity points up and right, at (263, 302) mm/s, stands 0.19 mm below a standing
// neighbor over its full width and corner to corner with a parked one to its lower right, 0.05 mm
// apart on x and 0.001 mm inside touching on y. Movers of i4sim's 138.5 mm, half extents summed.
// The edge avoidance turned toward the parked one at full speed. The escape answers whichever
// neighbor is listed first and, with the parked one first, turns away from it into the other.
// The bounded escape closes in on neither, and no move it makes is cut by i4sim's SAFETY STOP:
// clear_box_move() with its gap of 0.05 mm and flush of 0.001 mm.
TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {
    const auto i4sim_mover = [](Vec2 position, Motion motion) {
        Body body = mover_at(position, motion);
        body.half_extents = {69.25f, 69.25f};
        return body;
    };
    constexpr float touch = 138.5f, safety_gap = 0.05f, safety_flush = 0.001f;
    const Body above = i4sim_mover({0, touch + 0.19f}, Motion::dynamic),
               parked = i4sim_mover({138.549805f, -138.499023f}, Motion::fixed);
    const auto separation = [&](Vec2 position, const Body &other) {
        const Vec2 apart = position - other.position;
        return std::max(std::abs(apart.x), std::abs(apart.y)) - touch;
    };
    for (const float rate : {200.f, 1600.f})
        for (const bool parked_first : {false, true}) {
            CAPTURE(rate);
            CAPTURE(parked_first);
            const std::array<Body, 2> neighbors =
                parked_first ? std::array<Body, 2>{parked, above} : std::array<Body, 2>{above, parked};
            struct Closest {
                float above, parked;
                int cut;
            };
            const auto closest = [&](SteerAvoidance avoidance) {
                const Steering settings = mover_steering(rate, avoidance);
                Body agent = i4sim_mover({0, 0}, Motion::controlled);
                Closest result{std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), 0};
                for (int i = 0; i < int(rate / 5); ++i) {
                    const Vec2 acceleration = steer(agent, Vec2{263, 302} * 10.f, neighbors, settings);
                    agent.velocity = integrate_velocity(agent.velocity, acceleration, 1, settings.max_speed);
                    for (const Body &other : neighbors)
                        if (clear_box_move(agent.position - other.position, agent.velocity, {touch, touch},
                                           safety_gap, safety_flush, FlushExit::at_touch) != agent.velocity)
                            ++result.cut;
                    agent.position += agent.velocity;
                    result.above = std::min(result.above, separation(agent.position, above));
                    result.parked = std::min(result.parked, separation(agent.position, parked));
                }
                return result;
            };
            const Closest bounded = closest(SteerAvoidance::bounded_escape);
            CHECK(bounded.above >= separation({0, 0}, above) - 0.0001f);
            CHECK(bounded.parked >= separation({0, 0}, parked) - 0.0001f);
            CHECK(bounded.cut == 0);
            if (parked_first) {
                const Closest escape = closest(SteerAvoidance::escape);
                CHECK(escape.above < 0);
                CHECK(escape.cut > 0);
            }
        }
}

namespace {
/// A mover of i4sim's size, 113 by 113 mm, at `position`.
Body i4sim_mover(Vec2 position, Motion motion = Motion::controlled) {
    Body body = mover_at(position, motion);
    body.half_extents = {56.5f, 56.5f};
    return body;
}

/// The gap, in mm, between two i4sim movers at `a` and `b`, along the axis on which they are apart.
float i4sim_gap(Vec2 a, Vec2 b) {
    return std::max(std::abs(a.x - b.x), std::abs(a.y - b.y)) - 113;
}

/// i4sim's mover flat against a wall within the clearance of a standing neighbor (Kinetra-Lab#244,
/// 4320x2400, seed 1, 1600 steps per second, Improved, t = 225.7 s): the mover at (905.450, 56.502)
/// on a wall along y = 0; a neighbor of a moving kind standing 1.969 mm to its left, its goal
/// beyond; a parked one 0.05 mm to its right. What the mover did over one second at `rate`.
struct Clearance {
    /// When it had first moved 1 mm, in seconds; negative if it never did.
    float freed = -1;
    /// The highest it rose, in mm, and where it ended.
    float highest = 0;
    Vec2 end;
    /// The smallest gaps to the standing and the parked neighbor, in mm.
    float standing = std::numeric_limits<float>::max(), parked = std::numeric_limits<float>::max();
    /// Updates whose move i4sim's SAFETY STOP cut: clear_box_move() with its gap of 0.05 mm and
    /// flush of 0.001 mm.
    int cut = 0;
};

Clearance leave_clearance(float rate, bool parked_first) {
    const Steering settings = mover_steering(rate, SteerAvoidance::bounded_escape);
    Body agent = i4sim_mover({905.450f, 56.502f});
    const Body standing = i4sim_mover({790.481f, 56.501f}, Motion::dynamic),
               parked = i4sim_mover({905.450f + 113.05f, 56.5f}, Motion::fixed);
    const std::array<Body, 2> neighbors =
        parked_first ? std::array<Body, 2>{parked, standing} : std::array<Body, 2>{standing, parked};
    // Its desired velocity, (-399.7, 16.2) mm/s.
    const Vec2 start = agent.position, target = start + Vec2{-399.7f, 16.2f} * 2.5f;
    Clearance result;
    for (int i = 0; i < int(rate); ++i) {
        agent.velocity = integrate_velocity(agent.velocity, steer(agent, target, neighbors, settings), 1,
                                            settings.max_speed);
        for (const Body &other : neighbors) {
            const Vec2 move = clear_box_move(agent.position - other.position, agent.velocity, {113, 113},
                                             0.05f, 0.001f, FlushExit::at_touch);
            result.cut += move != agent.velocity;
            agent.velocity = move;
        }
        // The wall, which steer() does not see: i4sim's borders stop the move into it.
        agent.velocity.y = std::max(agent.velocity.y, 56.5f - agent.position.y);
        agent.position += agent.velocity;
        result.standing = std::min(result.standing, i4sim_gap(agent.position, standing.position));
        result.parked = std::min(result.parked, i4sim_gap(agent.position, parked.position));
        result.highest = std::max(result.highest, agent.position.y);
        if (result.freed < 0 && distance(agent.position, start) > 1)
            result.freed = float(i + 1) / rate;
    }
    result.end = agent.position;
    return result;
}

/// Two movers of i4sim's size within each other's clearance, both standing and both steering, A
/// from the origin to `a_target`, B from `b_start` to `b_target`, so that they pass each other.
struct Crossing {
    const char *name;
    Vec2 b_start, a_target, b_target;
};

/// The crossings: i4sim's movers that stood ~2 mm apart, at t = 139.4 s in the same run, and danced
/// with period two, and two more ways for two movers to stand.
constexpr std::array<Crossing, 3> crossings{{
    {"head-on, 2 mm apart", {115, 20}, {400, 0}, {-285, 20}},
    {"diagonally, 1 mm apart", {100, 114}, {400, 114}, {-300, 0}},
    {"side by side, 0.5 mm apart", {113.5f, 60}, {400, 0}, {-300, 60}},
}};

/// What a crossing did over three seconds at `rate` steps per second.
struct Crossed {
    /// Updates in which the acceleration of either mover turned against its one of the update
    /// before, both beyond a quarter of the cap: the turn back of a dance of period two.
    int reversals = 0;
    /// When A first passed B along x, in seconds; negative if it never did.
    float passed = -1;
    /// The smallest gap between them, in mm, and whether both ended at their targets.
    float closest = std::numeric_limits<float>::max();
    bool arrived = false;
};

Crossed cross(const Crossing &crossing, float rate, SteerAvoidance avoidance) {
    const Steering settings = mover_steering(rate, avoidance);
    Body a = i4sim_mover({0, 0}), b = i4sim_mover(crossing.b_start);
    const float quarter = settings.max_acceleration / 4;
    const auto turned = [&](Vec2 now, Vec2 before) {
        return length(now) > quarter && length(before) > quarter && dot(now, before) < -quarter * quarter;
    };
    Crossed result;
    Vec2 last_a, last_b;
    for (int i = 0; i < int(3 * rate); ++i) {
        const Vec2 to_a = steer(a, crossing.a_target, std::span{&b, 1}, settings),
                   to_b = steer(b, crossing.b_target, std::span{&a, 1}, settings);
        result.reversals += turned(to_a, last_a) || turned(to_b, last_b);
        last_a = to_a;
        last_b = to_b;
        a.velocity = integrate_velocity(a.velocity, to_a, 1, settings.max_speed);
        b.velocity = integrate_velocity(b.velocity, to_b, 1, settings.max_speed);
        a.position += a.velocity;
        b.position += b.velocity;
        result.closest = std::min(result.closest, i4sim_gap(a.position, b.position));
        if (result.passed < 0 && a.position.x > b.position.x)
            result.passed = float(i + 1) / rate;
    }
    result.arrived =
        distance(a.position, crossing.a_target) < 1 && distance(b.position, crossing.b_target) < 1;
    return result;
}
} // namespace

// The bounded escape cut seek and the escape to the share before the edge of the look ahead, an
// edge already behind a mover within the clearance: zero, and the mover stood for seconds. It now
// slides along the faces it is within and passes along the side of its goal, away from the wall
// that steer() does not see.
TEST_CASE("the bounded escape leaves the clearance between two neighbors instead of standing") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f})
        for (const bool parked_first : {false, true}) {
            CAPTURE(rate);
            CAPTURE(parked_first);
            const Clearance clearance = leave_clearance(rate, parked_first);
            CHECK(clearance.freed > 0);
            CHECK(clearance.freed <= 0.02f);
            // Never closer to either neighbor, and no move cut by SAFETY STOP.
            CHECK(clearance.standing >= 1.969f - 0.001f);
            CHECK(clearance.parked >= 0.05f - 0.001f);
            CHECK(clearance.cut == 0);
            // Up along the standing neighbor, over it and past it toward the goal.
            CHECK(clearance.highest >= 56.501f + 113 + 2);
            CHECK(clearance.end.x < 790.481f);
        }
}

namespace {
/// steer() as i4sim's Improved profile calls it at `rate` steps per second (mover_steering.cpp):
/// mover_steering() with i4sim's slowing radius, 0.45 times a mover's diagonal for its last
/// waypoint and 3 mm before.
Steering i4sim_steering(float rate, float slow_radius) {
    Steering settings = mover_steering(rate, SteerAvoidance::bounded_escape);
    settings.slow_radius = slow_radius;
    return settings;
}

/// The gap, in mm, between two boxes, along the axis on which they are apart.
float box_gap(const Body &a, const Body &b) {
    const Vec2 apart = a.position - b.position;
    return std::max(std::abs(apart.x) - a.half_extents.x - b.half_extents.x,
                    std::abs(apart.y) - a.half_extents.y - b.half_extents.y);
}
} // namespace

// Case 1 as i4sim dumped it (4320x2400, seed 1, Improved, tick 361,120 at 1600 steps per second,
// mover 2), its velocities converted to `rate`: the mover's goal, its last waypoint, lies where a
// neighbor of a moving kind stands, 1.969 mm to its left, so a parked one 0.05 mm to its right and
// the wall below leave it the way up. Before this it stood for 7.6 s, in that neighbor's way. It
// now leaves the clearance up along the neighbor and waits over it, closer to neither on the way
// and uncut by SAFETY STOP.
TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const float per_step = 1600 / rate;
        const Steering settings = i4sim_steering(rate, length(Vec2{113, 113}) * 0.45f);
        Body agent = i4sim_mover({905.450012f, 56.5020065f});
        agent.velocity = Vec2{0, -0.000133752823f} * per_step;
        Body on_goal = i4sim_mover({790.480896f, 56.5009995f}, Motion::dynamic);
        on_goal.velocity = Vec2{1.61060816e-05f, 0} * per_step;
        const std::array<Body, 3> neighbors{i4sim_mover({664.5f, 61.5f}, Motion::fixed), on_goal,
                                            i4sim_mover({1018.5f, 61.5f}, Motion::fixed)};
        const Vec2 start = agent.position;
        std::array<float, 3> closest;
        for (std::size_t i = 0; i < 3; ++i)
            closest[i] = box_gap(agent, neighbors[i]);
        float freed = -1, highest = 0;
        int cut = 0;
        for (int i = 0; i < int(rate / 2); ++i) {
            agent.velocity = integrate_velocity(
                agent.velocity, steer(agent, {782.5f, 61.5f}, neighbors, settings), 1, settings.max_speed);
            for (const Body &other : neighbors) {
                const Vec2 move = clear_box_move(agent.position - other.position, agent.velocity, {113, 113},
                                                 0.05f, 0.001f, FlushExit::at_touch);
                cut += move != agent.velocity;
                agent.velocity = move;
            }
            agent.velocity.y = std::max(agent.velocity.y, 56.5f - agent.position.y);
            agent.position += agent.velocity;
            // Never closer to the two within whose clearance it starts.
            for (std::size_t n = 1; n < 3; ++n)
                CHECK(box_gap(agent, neighbors[n]) >= closest[n] - 0.001f);
            highest = std::max(highest, agent.position.y);
            if (freed < 0 && distance(agent.position, start) > 1)
                freed = float(i + 1) / rate;
        }
        CHECK(freed > 0);
        CHECK(freed <= 0.02f);
        CHECK(cut == 0);
        CHECK(highest >= 56.5f + 113 + 2);
    }
}

// Case 2 as i4sim dumped it (seed 1, tick 27,880 at 200 steps per second, t = 139.4 s): movers 4
// and 8, 1.77 mm apart, each with its goal within the other's clearance, mover 4 under a wall,
// mover 8 with a third mover in reach; their velocities from the dance, converted to `rate`.
// Before this their accelerations changed sign 178 to 1,341 times in the next second; now, after
// the first correction of the velocities the dance left them, never, and they come to rest.
TEST_CASE("i4sim's two dancing movers stop turning back between updates and come to rest") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const float per_step = 200 / rate;
        const Steering settings_a = i4sim_steering(rate, length(Vec2{113, 113}) * 0.45f),
                       settings_b = i4sim_steering(rate, 3);
        Body a = i4sim_mover({3128.42603f, 903.376709f}), b = i4sim_mover({3244.19849f, 834.751953f}),
             c = i4sim_mover({3731.99878f, 1017.84369f});
        b.half_extents = {57.5f, 77.5f};
        c.half_extents = {63.5f, 63.5f};
        a.velocity = Vec2{0.150684685f, -0.0615512952f} * per_step;
        b.velocity = Vec2{-0.228897095f, 0.286074936f} * per_step;
        c.velocity = Vec2{-0.37908715f, 1.9637444f} * per_step;
        const float quarter = settings_a.max_acceleration / 4;
        const auto turned = [&](Vec2 now, Vec2 before) {
            return length(now) > quarter && length(before) > quarter && dot(now, before) < -quarter * quarter;
        };
        Vec2 last_a, last_b;
        int reversals = 0;
        for (int i = 0; i < int(rate); ++i) {
            const std::array<Body, 2> around_b{a, c};
            const Vec2 to_a = steer(a, {3200.5f, 879.5f}, std::span{&b, 1}, settings_a),
                       to_b = steer(b, {3240, 840}, around_b, settings_b);
            if (i >= int(rate / 50))
                reversals += turned(to_a, last_a) || turned(to_b, last_b);
            last_a = to_a;
            last_b = to_b;
            a.velocity = integrate_velocity(a.velocity, to_a, 1, settings_a.max_speed);
            // The wall over mover 4, which steer() does not see.
            a.velocity.y = std::min(a.velocity.y, 960 - 56.5f - a.position.y);
            b.velocity = integrate_velocity(b.velocity, to_b, 1, settings_b.max_speed);
            a.position += a.velocity;
            b.position += b.velocity;
            CHECK(box_gap(a, b) > 1.7f);
        }
        CHECK(reversals == 0);
        // The goal of each lies within the other's clearance: both stand at the edge, their
        // velocities relaxed to zero. Before the fix of Kinetra-Lab#244's crossing, each kept the
        // velocity the dance left it, and they drifted past each other, short of both goals.
        CHECK(length(a.velocity) < 1e-6f);
        CHECK(length(b.velocity) < 1e-6f);
    }
}

// Neighbors within the clearance on every side close every way out: the agent stands, as it must,
// and closes in on none of them.
TEST_CASE("the bounded escape stands where neighbors within the clearance close every way out") {
    for (const float rate : {200.f, 1600.f}) {
        CAPTURE(rate);
        const Steering settings = mover_steering(rate, SteerAvoidance::bounded_escape);
        Body agent = i4sim_mover({0, 0});
        const std::array<Body, 4> neighbors{
            i4sim_mover({-114.5f, 0}, Motion::fixed), i4sim_mover({113.5f, 0}, Motion::dynamic),
            i4sim_mover({0, 114}, Motion::fixed), i4sim_mover({0, -113.2f}, Motion::fixed)};
        for (int i = 0; i < int(rate / 2); ++i) {
            const Vec2 acceleration = steer(agent, {-500, 30}, neighbors, settings);
            CHECK(acceleration == Vec2{});
            agent.velocity = integrate_velocity(agent.velocity, acceleration, 1, settings.max_speed);
            agent.position += agent.velocity;
        }
        CHECK(agent.position == Vec2{});
    }
}

// Each of two movers corrected as if the other kept its velocity: both turned away, saw the way
// clear the next update and turned back, the acceleration changing sign every update at a·dt
// (i4sim, seed 1, t = 139.4 s, movers 4 and 8). Against a body that may move each now takes half.
// The bounded escape before this turned back 121 to 1,255 times in these crossings, more the finer
// the step, and passed in 0.33 to 0.69 s; the escape still turns back.
TEST_CASE("two movers within each other's clearance pass without turning back between updates") {
    for (const auto &crossing : crossings)
        for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
            CAPTURE(crossing.name);
            CAPTURE(rate);
            const Crossed bounded = cross(crossing, rate, SteerAvoidance::bounded_escape);
            CHECK(bounded.reversals == 0);
            CHECK(bounded.passed > 0);
            CHECK(bounded.arrived);
            CHECK(bounded.closest >= i4sim_gap({0, 0}, crossing.b_start) - 0.001f);
            CHECK(cross(crossing, rate, SteerAvoidance::escape).reversals > 50);
        }
}

namespace {
/// A mover within the clearance of a neighbor that drives away from it (Kinetra-Lab#244, 4320x2400,
/// seed 7, 200 steps per second, t = 251.6 s, movers 12 and 16), both steering: the neighbor
/// 1.3 mm above, driving up at 250 mm/s toward a goal far above; the mover, held back by i4sim's
/// SAFETY STOP, still moving up at `approach` mm/s, its desired velocity `desired_way` mm/s.
/// `first`, when given, a neighbor the mover lies within the clearance of too and that its look
/// ahead lists first. What happened over a quarter second at `rate` steps per second.
struct DrivenAway {
    /// Updates, within the neighbor's clearance, whose acceleration of the mover pointed toward
    /// it, and across the mover's desired direction.
    int toward = 0, across = 0;
    /// The most the gap to the neighbor, and to `first`, shrank in one update, in mm.
    float shrank = 0, shrank_first = 0;
    /// Updates in which the neighbor's acceleration across its way turned against the one before
    /// and that one against the one before it, each beyond a quarter of the cap: a dance of
    /// period two.
    int period_two = 0;
    /// Updates whose move i4sim's SAFETY STOP cut.
    int cut = 0;
    /// When the mover's velocity first came within 1 mm/s of `desired_way`, in seconds;
    /// negative if it never did.
    float desired_at = -1;
};

DrivenAway drive_away(float rate, Vec2 approach, Vec2 neighbor_at, Vec2 desired_way, const Body *first) {
    const Steering settings = mover_steering(rate, SteerAvoidance::bounded_escape);
    Body mover = i4sim_mover({0, 0}), neighbor = i4sim_mover(neighbor_at);
    mover.velocity = approach / rate;
    neighbor.velocity = Vec2{0, 250} / rate;
    const Vec2 target = normalized(desired_way) * 5000, neighbor_target = neighbor_at + Vec2{0, 5000};
    std::vector<Body> around;
    if (first)
        around.push_back(*first);
    around.push_back(neighbor);
    const float quarter = settings.max_acceleration / 4;
    const auto side = [&](float across) { return std::abs(across) > quarter ? (across > 0 ? 1 : -1) : 0; };
    DrivenAway result;
    std::array<int, 2> sides{};
    float gap = i4sim_gap(mover.position, neighbor.position), gap_first = first ? box_gap(mover, *first) : 0;
    for (int i = 0; i < int(rate / 4); ++i) {
        around.back() = neighbor;
        const Vec2 to_mover = steer(mover, target, std::span<const Body>(around), settings),
                   to_neighbor = steer(neighbor, neighbor_target, std::span{&mover, 1}, settings);
        if (gap < settings.clearance) {
            result.toward += to_mover.y > 0;
            result.across += first == nullptr && to_mover.x != 0;
        }
        const int now = side(to_neighbor.x);
        result.period_two += now != 0 && sides[0] == -now && sides[1] == now;
        sides = {now, sides[0]};
        mover.velocity = integrate_velocity(mover.velocity, to_mover, 1, settings.max_speed);
        neighbor.velocity = integrate_velocity(neighbor.velocity, to_neighbor, 1, settings.max_speed);
        for (const Body &other : around) {
            const Vec2 move = clear_box_move(mover.position - other.position, mover.velocity, {113, 113},
                                             0.05f, 0.001f, FlushExit::at_touch);
            result.cut += move != mover.velocity;
            mover.velocity = move;
        }
        mover.position += mover.velocity;
        neighbor.position += neighbor.velocity;
        const float now_gap = i4sim_gap(mover.position, neighbor.position);
        result.shrank = std::max(result.shrank, gap - now_gap);
        gap = now_gap;
        if (first) {
            const float now_first = box_gap(mover, *first);
            result.shrank_first = std::max(result.shrank_first, gap_first - now_first);
            gap_first = now_first;
        }
        if (result.desired_at < 0 && distance(mover.velocity * rate, desired_way) < 1)
            result.desired_at = float(i + 1) / rate;
    }
    return result;
}
} // namespace

// i4sim's mover 12 within the clearance of mover 16, which drove away from it (Kinetra-Lab#244,
// seed 7, t = 251.6 s; 22 of the run's 42 SAFETY STOPs). The escape aimed away and along at top
// speed and tested against the neighbor's velocity, so the mover went across its own way; with a
// second neighbor within its clearance listed first, the escape from that one pushed it after the
// neighbor that drove away. The mover now follows its seek, never toward the neighbor and never
// closer to it, and against a neighbor that drives away it takes the whole correction itself.
TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {
    // Before: 1 to 10 updates across the desired direction, more the finer the step.
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const DrivenAway result = drive_away(rate, {0, 200}, {40, 114.3f}, {0, -400}, nullptr);
        CHECK(result.toward == 0);
        CHECK(result.across == 0);
        CHECK(result.shrank <= 0);
        CHECK(result.period_two == 0);
        CHECK(result.cut == 0);
        // From 200 mm/s up to 400 mm/s down at the cap takes 25 ms.
        CHECK(result.desired_at > 0);
        CHECK(result.desired_at <= 0.05f);
    }
    // A standing neighbor 0.5 mm below, listed first, whose escape points up. Before: 1 or 2
    // updates toward the neighbor that drives away.
    const Body below = i4sim_mover({85, -113.5f}, Motion::dynamic);
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const DrivenAway result = drive_away(rate, {60, 0}, {-15, 114.8f}, {100, -4000}, &below);
        CHECK(result.toward == 0);
        CHECK(result.shrank <= 0);
        CHECK(result.shrank_first <= 0);
        CHECK(result.period_two == 0);
        CHECK(result.cut == 0);
    }
}

// In i4sim the bounded escape waited more the finer the step: 303 goal-hours at 1600 steps per
// second against 5.5 for the escape. The crossings pass, and the mover between two neighbors comes
// free, in the same time at every step: within two updates at 200 steps per second (measured: 6 ms
// apart at most to pass, 1.3 ms to come free).
TEST_CASE("the bounded escape takes no longer to pass or to leave the clearance at a finer step") {
    for (const auto &crossing : crossings) {
        CAPTURE(crossing.name);
        const float at_200 = cross(crossing, 200, SteerAvoidance::bounded_escape).passed;
        INFO("passed at 200: " << at_200);
        for (const float rate : {400.f, 800.f, 1600.f}) {
            CAPTURE(rate);
            CHECK(std::abs(cross(crossing, rate, SteerAvoidance::bounded_escape).passed - at_200) <= 0.01f);
        }
    }
    const float freed_at_200 = leave_clearance(200, false).freed;
    for (const float rate : {400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        CHECK(std::abs(leave_clearance(rate, false).freed - freed_at_200) <= 0.005f);
    }
}

TEST_CASE("the bounded escape takes the same path at 200 and at 1600 steps per second") {
    // Every 1/200 s, the paths of the passing scenes at both steps lie within 5.5 mm of each
    // other on a 120 mm mover (3.2 to 5.0 mm here, the escape's 4.0 to 7.2 mm), and they keep
    // the 2 mm clearance from a box that does not steer. Without the cut of seek at the edge,
    // seek would step a whole update into the cone after each cut escape, and the paths would
    // part by 14 to 100 mm.
    for (const auto &scene : passing_scenes) {
        CAPTURE(scene.name);
        const Passing coarse = pass(scene, 200, SteerAvoidance::bounded_escape),
                      fine = pass(scene, 1600, SteerAvoidance::bounded_escape);
        REQUIRE(coarse.path.size() == fine.path.size());
        float largest = 0;
        for (std::size_t i = 0; i < coarse.path.size(); ++i)
            largest = std::max(largest, distance(coarse.path[i], fine.path[i]));
        INFO("bounded " << largest);
        CHECK(largest <= 5.5f);
        if (scene.motion != Motion::controlled)
            CHECK(coarse.closest >= 1.99f);
    }
    // In front of the fixed neighbor the mover comes to rest in the same place at every step,
    // where the escape's chatter leaves it centimetres apart.
    const Vec2 at_200 = approach(200, SteerAvoidance::bounded_escape).end;
    for (const float rate : {400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        CHECK(distance(approach(rate, SteerAvoidance::bounded_escape).end, at_200) < 0.01f);
    }
    CHECK(distance(approach(1600, SteerAvoidance::escape).end, approach(200, SteerAvoidance::escape).end) >
          5);
}

namespace {
/// A wall along y = 0 under i4sim's movers, from x = -2000 to 4000 mm.
constexpr std::array<Segment, 1> floor_wall{{{{-2000, 0}, {4000, 0}}}};

/// What a mover of i4sim's size did that starts flat against the floor wall, 0.001 mm above it, at
/// `start` and seeks `target` among the fixed `neighbors` for `seconds` at `rate` steps per second,
/// with the walls `walls` given to steer() or none. The floor stops its move into it, as i4sim's
/// borders do.
struct Floor {
    /// When it had first moved 1 mm, in seconds; negative if it never did.
    float freed = -1;
    /// The smallest gap to any neighbor, in mm, and where it ended.
    float closest = std::numeric_limits<float>::max();
    Vec2 end;
    /// The lowest x it reached, in mm.
    float lowest_x = std::numeric_limits<float>::max();
};

Floor on_floor(float rate, Vec2 start, Vec2 target, std::span<const Body> neighbors,
               std::span<const Segment> walls, float seconds) {
    const Steering settings = i4sim_steering(rate, length(Vec2{113, 113}) * 0.45f);
    Body agent = i4sim_mover(start);
    Floor result;
    for (int i = 0; i < int(seconds * rate); ++i) {
        agent.velocity = integrate_velocity(agent.velocity, steer(agent, target, neighbors, settings, walls),
                                            1, settings.max_speed);
        agent.velocity.y = std::max(agent.velocity.y, 56.5f - agent.position.y);
        agent.position += agent.velocity;
        for (const Body &other : neighbors)
            result.closest = std::min(result.closest, box_gap(agent, other));
        result.lowest_x = std::min(result.lowest_x, agent.position.x);
        if (result.freed < 0 && distance(agent.position, start) > 1)
            result.freed = float(i + 1) / rate;
    }
    result.end = agent.position;
    return result;
}
} // namespace

// i4sim's mover flat against a wall at exactly the clearance of a parked neighbor taller than it
// (Kinetra-Lab#244): the side of its goal from the neighbor's center runs into the wall, which
// steer() did not see, and the mover stood. With the wall it takes the other side, up over the
// neighbor and past it to its goal, never closer than the clearance.
TEST_CASE("the bounded escape takes the side a wall leaves open past a parked neighbor") {
    Body parked = i4sim_mover({500 + 56.5f + 2 + 80, 80}, Motion::fixed);
    parked.half_extents = {80, 80};
    const std::array<Body, 1> neighbors{parked};
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Floor blind = on_floor(rate, {500, 56.501f}, {900, 56.5f}, neighbors, {}, 3);
        CHECK(blind.end.x < 500);
        const Floor seeing = on_floor(rate, {500, 56.501f}, {900, 56.5f}, neighbors, floor_wall, 3);
        CHECK(seeing.freed > 0);
        CHECK(seeing.freed <= 0.02f);
        CHECK(seeing.closest >= 2 - 0.001f);
        CHECK(distance(seeing.end, {900, 56.5f}) < 1);
    }
}

// The same mover with a fixed block over it, also at the clearance: both sides along the parked
// neighbor are closed, by the wall and by the block. It backs off from the neighbor, where it
// stood before, and closes in on neither.
TEST_CASE("the bounded escape backs off where a wall and a neighbor close every side") {
    Body parked = i4sim_mover({500 + 56.5f + 2 + 80, 80}, Motion::fixed);
    parked.half_extents = {80, 80};
    const Body above = i4sim_mover({500, 56.501f + 113 + 2}, Motion::fixed);
    const std::array<Body, 2> neighbors{parked, above};
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Floor blind = on_floor(rate, {500, 56.501f}, {900, 56.5f}, neighbors, {}, 1);
        CHECK(blind.lowest_x > 500 - 2);
        const Floor seeing = on_floor(rate, {500, 56.501f}, {900, 56.5f}, neighbors, floor_wall, 1);
        CHECK(seeing.freed > 0);
        CHECK(seeing.freed <= 0.02f);
        CHECK(seeing.lowest_x < 500 - 50);
        CHECK(seeing.closest >= 2 - 0.001f);
    }
}

namespace {
/// A corridor of i4sim 240 mm wide between walls along y = 0 and y = 240, from x = 0 to 1000 mm.
constexpr std::array<Segment, 2> corridor{{{{0, 0}, {1000, 0}}, {{0, 240}, {1000, 240}}}};

/// Two movers head-on in the corridor, 155 and 113 mm wide, too wide to pass each other in it:
/// A from (300, 120) to x = 1600, B from (700, 120) to x = -600, both steering, at `rate` steps
/// per second. `jacobi` steers both from the same state, in the order `a_first` names; otherwise
/// the first moves before the second steers. The walls stop the moves into them, as i4sim's
/// borders do, while a mover lies along the corridor.
struct Corridor {
    /// When A first passed B along x, in seconds; negative if it never did.
    float passed = -1;
    /// The largest x that A, and the smallest that B, reached before they passed, in mm.
    float a_farthest = -std::numeric_limits<float>::max(), b_farthest = std::numeric_limits<float>::max();
    /// The smallest gap between them, in mm, and where both ended.
    float closest = std::numeric_limits<float>::max();
    Vec2 a_end, b_end;
};

/// Cuts the move of `body`, an unturned box, so that it crosses none of `walls`, each horizontal
/// or vertical: a box beside a wall stops at it, a box level with one stops at its end, as i4sim's
/// borders stop moves.
void stop_at(Body &body, std::span<const Segment> walls) {
    for (const Segment &wall : walls) {
        // `u` along the wall, `v` across it: a vertical wall swaps the axes.
        const bool vertical = wall.start.x == wall.end.x;
        const auto u = [&](Vec2 p) { return vertical ? p.y : p.x; };
        const auto v = [&](Vec2 p) { return vertical ? p.x : p.y; };
        float &move_u = vertical ? body.velocity.y : body.velocity.x;
        float &move_v = vertical ? body.velocity.x : body.velocity.y;
        const float hu = u(body.half_extents), hv = v(body.half_extents), line = v(wall.start);
        const float low = std::min(u(wall.start), u(wall.end)), high = std::max(u(wall.start), u(wall.end));
        const Vec2 to = body.position + body.velocity;
        if (!(u(to) + hu > low && u(to) - hu < high && v(to) + hv > line && v(to) - hv < line))
            continue;
        if (v(body.position) + hv <= line)
            move_v = line - hv - v(body.position);
        else if (v(body.position) - hv >= line)
            move_v = line + hv - v(body.position);
        else if (u(body.position) + hu <= low)
            move_u = low - hu - u(body.position);
        else
            move_u = high + hu - u(body.position);
    }
}

Corridor head_on(float rate, bool jacobi, bool a_first, std::span<const Segment> walls) {
    const Steering settings = i4sim_steering(rate, 3);
    Body a = i4sim_mover({300, 120}), b = i4sim_mover({700, 120});
    a.half_extents = {77.5f, 77.5f};
    const Vec2 a_target{1600, 120}, b_target{-600, 120};
    const auto move = [&](Body &body, Vec2 acceleration) {
        body.velocity = integrate_velocity(body.velocity, acceleration, 1, settings.max_speed);
        stop_at(body, corridor);
        body.position += body.velocity;
    };
    const auto steer_one = [&](const Body &body, Vec2 target, const Body &other) {
        return steer(body, target, std::span{&other, 1}, settings, walls);
    };
    Corridor result;
    for (int i = 0; i < int(4 * rate); ++i) {
        if (jacobi) {
            const Vec2 to_a = a_first ? steer_one(a, a_target, b) : Vec2{};
            const Vec2 to_b = steer_one(b, b_target, a);
            const Vec2 to_a_last = a_first ? to_a : steer_one(a, a_target, b);
            move(a, to_a_last);
            move(b, to_b);
        } else if (a_first) {
            move(a, steer_one(a, a_target, b));
            move(b, steer_one(b, b_target, a));
        } else {
            move(b, steer_one(b, b_target, a));
            move(a, steer_one(a, a_target, b));
        }
        result.closest = std::min(result.closest, box_gap(a, b));
        if (result.passed < 0) {
            result.a_farthest = std::max(result.a_farthest, a.position.x);
            result.b_farthest = std::min(result.b_farthest, b.position.x);
            if (a.position.x > b.position.x)
                result.passed = float(i + 1) / rate;
        }
    }
    result.a_end = a.position;
    result.b_end = b.position;
    return result;
}
} // namespace

// Two movers of 155 and 113 mm head-on in a corridor of 240 mm (Kinetra-Lab#244): each turned to
// its side, into its wall, which steer() did not see, and both stood for seconds. With the walls
// every side is closed to both; A, the lexicographically smaller position, backs off out of the
// corridor and steps aside, and B keeps to its goal and passes it. Steered from the same state,
// the result does not depend on which mover steers first, bit for bit; moved one after the other,
// the same mover gives way in either order.
TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Corridor blind = head_on(rate, true, true, {});
        CHECK(blind.passed < 0);
        const Corridor seeing = head_on(rate, true, true, corridor);
        CHECK(seeing.passed > 0);
        CHECK(seeing.passed <= 3);
        // Never closer than the clearance, and B at its goal.
        CHECK(seeing.closest >= 2 - 0.001f);
        CHECK(distance(seeing.b_end, {-600, 120}) < 1);
        // A gives way: it stops where they meet and backs out, while B goes on through the corridor.
        CHECK(seeing.a_farthest < 400);
        CHECK(seeing.b_farthest < 0);
        const Corridor swapped = head_on(rate, true, false, corridor);
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.a_end) ==
              std::bit_cast<std::array<float, 2>>(seeing.a_end));
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.b_end) ==
              std::bit_cast<std::array<float, 2>>(seeing.b_end));
        CHECK(swapped.passed == seeing.passed);
        for (const bool a_first : {true, false}) {
            CAPTURE(a_first);
            const Corridor sequential = head_on(rate, false, a_first, corridor);
            CHECK(sequential.passed > 0);
            CHECK(sequential.passed <= 3);
            CHECK(sequential.closest >= 2 - 0.001f);
            CHECK(sequential.a_farthest < 400);
            CHECK(sequential.b_farthest < 0);
        }
    }
}

// A mover flush along a wall, 0.001 mm off it or touching it, with no obstacle in reach: the wall
// changes nothing, bit for bit, and the mover reaches its goal.
TEST_CASE("the bounded escape steers a mover flush along a wall as without it") {
    for (const float rate : {200.f, 1600.f})
        for (const float y : {56.5f, 56.501f}) {
            CAPTURE(rate);
            CAPTURE(y);
            const Floor blind = on_floor(rate, {100, y}, {900, y}, {}, {}, 3);
            const Floor seeing = on_floor(rate, {100, y}, {900, y}, {}, floor_wall, 3);
            CHECK(std::bit_cast<std::array<float, 2>>(seeing.end) ==
                  std::bit_cast<std::array<float, 2>>(blind.end));
            CHECK(distance(seeing.end, {900, y}) < 1);
        }
}

namespace {
/// A crossing of i4sim's movers: four arms 200 mm wide around (700, 700), wider than one mover of
/// 113 mm and too narrow for two side by side; y grows to the south. The south arm is a dead end
/// at y = 1200. Each wall horizontal or vertical.
constexpr std::array<Segment, 9> plus_walls{{
    {{0, 600}, {600, 600}},
    {{0, 800}, {600, 800}}, // the west arm
    {{800, 600}, {1400, 600}},
    {{800, 800}, {1400, 800}}, // the east arm
    {{600, 0}, {600, 600}},
    {{800, 0}, {800, 600}}, // the north arm
    {{600, 800}, {600, 1200}},
    {{800, 800}, {800, 1200}},
    {{600, 1200}, {800, 1200}}, // the south arm and its dead end
}};

/// Two movers of i4sim's size meet in the middle of the crossing, both steering from the same state
/// with the crossing's walls at `rate` steps per second: A from the west arm to (1100, 700) in the
/// east arm, B from the north arm to (700, 856.5), where the south arm begins. The walls stop each
/// move into them, and i4sim's SAFETY STOP each move into the other mover; `a_first` moves A first.
/// What they did over five seconds.
struct Crossroads {
    /// When each first came within 1 mm of its goal, in seconds; negative if it never did.
    float a_arrived = -1, b_arrived = -1;
    /// The farthest south A's center reached, in mm, and the smallest gap between them.
    float a_south = -std::numeric_limits<float>::max(), closest = std::numeric_limits<float>::max();
    Vec2 a_end, b_end;
};

Crossroads crossroads(float rate, bool a_first) {
    const Steering settings = i4sim_steering(rate, length(Vec2{113, 113}) * 0.45f);
    Body a = i4sim_mover({200, 700}), b = i4sim_mover({700, 200});
    const Vec2 a_target{1100, 700}, b_target{700, 856.5f};
    const auto move = [&](Body &body, Vec2 acceleration, const Body &other) {
        body.velocity = integrate_velocity(body.velocity, acceleration, 1, settings.max_speed);
        stop_at(body, plus_walls);
        body.velocity = clear_box_move(body.position - other.position, body.velocity, {113, 113}, 0.05f,
                                       0.001f, FlushExit::at_touch);
        body.position += body.velocity;
    };
    Crossroads result;
    for (int i = 0; i < int(5 * rate); ++i) {
        const Vec2 to_a = steer(a, a_target, std::span{&b, 1}, settings, plus_walls),
                   to_b = steer(b, b_target, std::span{&a, 1}, settings, plus_walls);
        if (a_first) {
            move(a, to_a, b);
            move(b, to_b, a);
        } else {
            move(b, to_b, a);
            move(a, to_a, b);
        }
        result.a_south = std::max(result.a_south, a.position.y);
        if (box_gap(a, b) < result.closest && box_gap(a, b) < 2)
            MESSAGE("dip ", i, " ", box_gap(a, b), " a ", a.position.x, ",", a.position.y, " v ",
                    a.velocity.x, ",", a.velocity.y, " b ", b.position.x, ",", b.position.y, " v ",
                    b.velocity.x, ",", b.velocity.y);
        result.closest = std::min(result.closest, box_gap(a, b));
        const float time = float(i + 1) / rate;
        if (result.a_arrived < 0 && distance(a.position, a_target) < 1)
            result.a_arrived = time;
        if (result.b_arrived < 0 && distance(b.position, b_target) < 1)
            result.b_arrived = time;
    }
    result.a_end = a.position;
    result.b_end = b.position;
    return result;
}
} // namespace

// i4sim's "a manual goal ends shuttling for that mover only" (Kinetra-Lab#244, step 11): two movers
// meet in a crossing, and every side is closed to both. The tie-break had A, the smaller position,
// back off, straight away from B: south, into the arm B heads for, ahead of it. B parked at its
// goal in the mouth of that arm, and A stood shut in behind it, 160 mm beneath, for good. A can
// back off nowhere but that arm, while B can back off the way it came: B now gives way, and A
// never enters the arm, and both reach their goals. Both decide from the same two bodies, so the
// result does not depend on which one moves first.
TEST_CASE(
    "the bounded escape backs off out of a crossing the way it came, not into the arm the other takes") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Crossroads crossing = crossroads(rate, true);
        CHECK(crossing.b_arrived > 0);
        CHECK(crossing.a_arrived > 0);
        CHECK(crossing.a_arrived <= 4);
        CHECK(distance(crossing.a_end, {1100, 700}) < 1);
        CHECK(distance(crossing.b_end, {700, 856.5f}) < 1);
        // A's box never crosses y = 800, the mouth of the south arm, and never closer than the
        // clearance.
        CHECK(crossing.a_south <= 800 - 56.5f);
        CHECK(crossing.closest >= 2 - 0.001f);
        const Crossroads swapped = crossroads(rate, false);
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.a_end) ==
              std::bit_cast<std::array<float, 2>>(crossing.a_end));
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.b_end) ==
              std::bit_cast<std::array<float, 2>>(crossing.b_end));
        CHECK(swapped.a_arrived == crossing.a_arrived);
    }
}

namespace {
/// steer() as Kinetra-Lab's i4sim calls it at 200 steps per second, in mm and steps: the exact
/// relaxation over one step, relative rounding guards, a look ahead of 32 steps and, with
/// `arrival` for a last waypoint, i4sim's slowing radius, else 3 mm.
Steering lab_steering(bool arrival) {
    Steering s;
    s.max_speed = 2;
    s.max_acceleration = 0.6f;
    s.response_time = 1;
    s.relaxation = Relaxation::exact;
    s.step = 1;
    s.lookahead = 32;
    s.clearance = 2;
    s.rectangular_clearance = true;
    s.travel_speed = 0.2f;
    s.slow_radius = arrival ? length(Vec2{113, 113}) * 0.45f : 3;
    s.stop_radius = 0.01f;
    s.tolerances = ToleranceMode::relative;
    s.avoidance = SteerAvoidance::bounded_escape;
    return s;
}

/// The walls i4sim gives steer() in its crossing showcase, junction-crossing.json: the edges of
/// the forbidden corners along the south arm. The cross is plus_walls' with arms out to the floor's
/// edges at 0 and 1400 mm.
constexpr std::array<Segment, 4> lab_walls{{{{0, 800}, {600, 800}},
                                            {{800, 800}, {1400, 800}},
                                            {{600, 800}, {600, 1400}},
                                            {{800, 800}, {800, 1400}}}};

/// The edges of the cross that stop moves, and the floor's.
constexpr std::array<Segment, 12> lab_stops{{{{0, 600}, {600, 600}},
                                             {{0, 800}, {600, 800}},
                                             {{800, 600}, {1400, 600}},
                                             {{800, 800}, {1400, 800}},
                                             {{600, 0}, {600, 600}},
                                             {{800, 0}, {800, 600}},
                                             {{600, 800}, {600, 1400}},
                                             {{800, 800}, {800, 1400}},
                                             {{0, 0}, {1400, 0}},
                                             {{0, 1400}, {1400, 1400}},
                                             {{0, 0}, {0, 1400}},
                                             {{1400, 0}, {1400, 1400}}}};
} // namespace

// i4sim's crossing at tick 2905 (Kinetra-Lab#244, junction-crossing.json, Improved, 200 steps per
// second): A, 28.6 mm into the south arm, seeks the middle of the cross, its route's next waypoint,
// which lies within the widened bounds of B; B, in the middle, heads into that arm toward its goal.
// A's goal within B's bounds made the escape keep A's velocity less the part B closed in by, and
// so A backed off along B's heading, 0.124 mm/step² into the arm, and ended shut in under B. It
// now brakes, and from that state, steered as i4sim steers, both reach their goals: A back north
// through the cross to the east arm, B down the south arm.
TEST_CASE(
    "i4sim's mover whose waypoint lies within a neighbor's clearance does not back off along its heading") {
    Body a = i4sim_mover({668.353149f, 828.639832f}), b = i4sim_mover({700.505859f, 700.617065f});
    a.velocity = {-0.014529f, 0.043189f};
    b.velocity = {1.209076f, 0.239274f};
    const Vec2 front{700, 700}, a_goal{1100, 700}, b_goal{700, 1100};
    const SteerForces first = steer_forces(a, front, std::span{&b, 1}, lab_steering(false), lab_walls);
    CHECK(first.acceleration.y <= 0);
    bool at_front = false;
    float south = a.position.y;
    for (int i = 0; i < 4 * 200; ++i) {
        const Vec2 to_a = steer(a, at_front ? a_goal : front, std::span{&b, 1}, lab_steering(at_front),
                                lab_walls),
                   to_b = steer(b, b_goal, std::span{&a, 1}, lab_steering(true), lab_walls);
        for (const auto &[body, acceleration, other] : {std::tuple{&a, to_a, &b}, std::tuple{&b, to_b, &a}}) {
            body->velocity = integrate_velocity(body->velocity, acceleration, 1, 2);
            stop_at(*body, lab_stops);
            body->velocity = clear_box_move(body->position - other->position, body->velocity, {113, 113},
                                            0.05f, 0.001f, FlushExit::at_touch);
            body->position += body->velocity;
        }
        // The route's next waypoint, once A reaches the middle of the cross.
        at_front = at_front || distance(a.position, front) < 5;
        south = std::max(south, a.position.y);
    }
    CHECK(south <= 828.639832f + 0.1f);
    CHECK(distance(a.position, a_goal) < 1);
    CHECK(distance(b.position, b_goal) < 1);
}

// i4sim's A from tick 750 to 2900 of the same run: its waypoint within the widened bounds of B,
// which drifts north, A drifted along at (-0.0145, -0.0069) mm/step for 11 s, as steer() returned
// zero, the velocity it had less a part that closed in on B, which was none. An agent that rests
// at the edge of those bounds now stands: its velocity relaxes to zero, no update beyond the
// acceleration cap.
TEST_CASE(
    "the bounded escape stands at the edge of a neighbor whose clearance holds the goal, without drifting") {
    const Steering settings = lab_steering(false);
    Body a = i4sim_mover({670.590576f, 829.645203f}), b = i4sim_mover({700.505859f, 700.617065f});
    a.velocity = b.velocity = {-0.014529f, -0.006853f};
    for (int i = 0; i < 100; ++i) {
        const Vec2 acceleration = steer(a, {700, 700}, std::span{&b, 1}, settings, lab_walls);
        CHECK(length(acceleration) <= settings.max_acceleration);
        a.velocity = integrate_velocity(a.velocity, acceleration, 1, settings.max_speed);
        a.position += a.velocity;
        b.position += b.velocity;
    }
    CHECK(length(a.velocity) < 1e-6f);
}

namespace {
/// steer() as Kinetra-Lab's i4sim calls it at `rate` steps per second: lab_steering()'s exact
/// relaxation and relative rounding guards with mover_steering()'s rates, i4sim's slowing radius for
/// a mover of 155 mm on its last waypoint.
Steering lab_steering_at(float rate) {
    Steering s = mover_steering(rate, SteerAvoidance::bounded_escape);
    s.relaxation = Relaxation::exact;
    s.tolerances = ToleranceMode::relative;
    s.slow_radius = length(Vec2{155, 155}) * 0.45f;
    return s;
}

/// A crossing for i4sim's movers of 155 mm, which steer() sees and which stop moves: a north and a
/// south arm 310 mm wide, x from 715 to 1025, too narrow for two side by side, and a west-east arm
/// from y = 640 to 812 that holds one; the south arm is a dead end at y = 1000.
constexpr std::array<Segment, 10> lane_walls{{{{715, 0}, {715, 640}},
                                              {{1025, 0}, {1025, 640}},
                                              {{0, 640}, {715, 640}},
                                              {{1025, 640}, {1600, 640}},
                                              {{0, 812}, {715, 812}},
                                              {{1025, 812}, {1600, 812}},
                                              {{715, 812}, {715, 1000}},
                                              {{1025, 812}, {1025, 1000}},
                                              {{715, 1000}, {1025, 1000}},
                                              {{0, 0}, {1600, 0}}}};

/// What i4sim's movers 8 and 9 did in the crossing of lane_walls over eight seconds at `rate` steps
/// per second, both steering from the same state, with each other's goal given to steer() where
/// `goals`: A from (856.02, 725.46) to (802.5, 877.5), within the widened bounds of B; B from
/// (870.44, 882.5) north to (870, 473), through A. The walls stop each move into them, and i4sim's
/// SAFETY STOP each move into the other mover; `a_first` moves A first.
struct Waiting {
    /// When each first came within 1 mm of its goal, in seconds; negative if it never did.
    float a_arrived = -1, b_arrived = -1;
    /// The smallest gap between them, in mm.
    float closest = std::numeric_limits<float>::max();
    Vec2 a_end, b_end;
};

Waiting goal_within_neighbor(float rate, bool goals, bool a_first) {
    const Steering settings = lab_steering_at(rate);
    Body a = mover_at({856.02f, 725.46f}), b = mover_at({870.44f, 882.5f});
    a.half_extents = b.half_extents = {77.5f, 77.5f};
    const Vec2 a_target{802.5f, 877.5f}, b_target{870, 473};
    const auto move = [&](Body &body, Vec2 acceleration, const Body &other) {
        body.velocity = integrate_velocity(body.velocity, acceleration, 1, settings.max_speed);
        stop_at(body, lane_walls);
        body.velocity = clear_box_move(body.position - other.position, body.velocity, {155, 155}, 0.05f,
                                       0.001f, FlushExit::at_touch);
        body.position += body.velocity;
    };
    const std::span<const Vec2> a_goals = goals ? std::span{&b_target, 1} : std::span<const Vec2>{},
                                b_goals = goals ? std::span{&a_target, 1} : std::span<const Vec2>{};
    Waiting result;
    for (int i = 0; i < int(8 * rate); ++i) {
        const Vec2 to_a = steer(a, a_target, std::span{&b, 1}, settings, lane_walls, a_goals),
                   to_b = steer(b, b_target, std::span{&a, 1}, settings, lane_walls, b_goals);
        if (a_first) {
            move(a, to_a, b);
            move(b, to_b, a);
        } else {
            move(b, to_b, a);
            move(a, to_a, b);
        }
        result.closest = std::min(result.closest, box_gap(a, b));
        const float time = float(i + 1) / rate;
        if (result.a_arrived < 0 && distance(a.position, a_target) < 1)
            result.a_arrived = time;
        if (result.b_arrived < 0 && distance(b.position, b_target) < 1)
            result.b_arrived = time;
    }
    result.a_end = a.position;
    result.b_end = b.position;
    return result;
}
} // namespace

// i4sim's movers 8 and 9 (Kinetra-Lab#244 step 11, test-environment, seed 1, 200 steps per second,
// t = 584.4 to 600 s): A's goal lies within the widened bounds of B, and B heads north through A.
// A stood at the edge of those bounds, waiting for its goal, B stood in front of A, its sides and
// its way back closed by the arm's walls, and both stood to the end of the run. Given B's goal, A
// steps out of B's lane into the west-east arm, B passes north, and A then reaches its goal; without
// it, both still stand. Both decide from the same state, so the order of the moves changes nothing.
TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Waiting blind = goal_within_neighbor(rate, false, true);
        CHECK(blind.a_arrived < 0);
        CHECK(blind.b_arrived < 0);
        const Waiting seeing = goal_within_neighbor(rate, true, true);
        CHECK(seeing.b_arrived > 0);
        CHECK(seeing.a_arrived > seeing.b_arrived);
        CHECK(seeing.a_arrived <= 4);
        CHECK(distance(seeing.a_end, {802.5f, 877.5f}) < 1);
        CHECK(distance(seeing.b_end, {870, 473}) < 1);
        CHECK(seeing.closest >= 2 - 0.001f);
        const Waiting swapped = goal_within_neighbor(rate, true, false);
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.a_end) ==
              std::bit_cast<std::array<float, 2>>(seeing.a_end));
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.b_end) ==
              std::bit_cast<std::array<float, 2>>(seeing.b_end));
        CHECK(swapped.a_arrived == seeing.a_arrived);
    }
}

namespace {
/// What i4sim's mover 8 did over six seconds at `rate` steps per second with its waypoint (840, 600)
/// within the widened bounds of mover 9, parked at (870, 473): from its stand 32 mm west of 9 it
/// steers for the waypoint, given to steer() as `final_target` says, with i4sim's slowing radius of
/// 3 mm before the last waypoint, and passes it within 40 mm, as deep as the waypoint lies within
/// those bounds plus 8 mm; then it steers for its goal (1250, 700), past 9. i4sim's SAFETY STOP
/// (clear_box_move()) cuts each move.
struct WaypointPass {
    /// Seconds until it passed the waypoint and reached its goal, or -1 where it did not.
    float passed = -1, arrived = -1;
    /// The smallest gap to 9, in mm, and whether the stop cut a move.
    float closest = std::numeric_limits<float>::max();
    int cut = 0;
    Vec2 end;
};

WaypointPass waypoint_within_neighbor(float rate, bool final_target) {
    Steering on_the_way = lab_steering_at(rate);
    on_the_way.slow_radius = 3;
    on_the_way.final_target = final_target;
    const Steering at_goal = lab_steering_at(rate);
    Body agent = mover_at({682.901733f, 398.452271f}), parked = mover_at({870, 473}, Motion::fixed);
    agent.half_extents = parked.half_extents = {77.5f, 77.5f};
    const Vec2 waypoint{840, 600}, goal{1250, 700};
    constexpr float reach = 40;
    const std::span<const Body> neighbors{&parked, 1};
    WaypointPass result;
    for (int i = 0; i < int(6 * rate); ++i) {
        const bool passed = result.passed >= 0;
        const Vec2 acceleration =
            passed ? steer(agent, goal, neighbors, at_goal) : steer(agent, waypoint, neighbors, on_the_way);
        agent.velocity = integrate_velocity(agent.velocity, acceleration, 1, on_the_way.max_speed);
        const Vec2 move = clear_box_move(agent.position - parked.position, agent.velocity, {155, 155}, 0.05f,
                                         0.001f, FlushExit::at_touch);
        result.cut += move != agent.velocity;
        agent.velocity = move;
        agent.position += agent.velocity;
        result.closest = std::min(result.closest, box_gap(agent, parked));
        const float time = float(i + 1) / rate;
        if (!passed && distance(agent.position, waypoint) < reach)
            result.passed = time;
        if (result.arrived < 0 && distance(agent.position, goal) < 1)
            result.arrived = time;
    }
    result.end = agent.position;
    return result;
}
} // namespace

// i4sim's mover 8 (Kinetra-Lab#244 step 11, test-environment, seed 1, 200 steps per second,
// t = 289.3 to 294.4 s): its route's next waypoint, the target steer() took, lay within the widened
// bounds of mover 9, parked, and the mover stood at their edge, 34 mm from 9, until the route was
// planned again. Told that the waypoint is not where the trip ends, it goes around 9 to the nearest
// point it can reach, passes the waypoint and reaches its goal, never within the clearance of 9 and
// uncut by the stop. As the trip's end, the waypoint still holds it at the edge, as before.
TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const WaypointPass waypoint = waypoint_within_neighbor(rate, false);
        CHECK(waypoint.passed > 0);
        CHECK(waypoint.passed <= 1.5f);
        CHECK(waypoint.arrived > waypoint.passed);
        CHECK(waypoint.arrived <= 3.5f);
        CHECK(waypoint.closest >= 2 - 0.001f);
        CHECK(waypoint.cut == 0);
        const WaypointPass end = waypoint_within_neighbor(rate, true);
        CHECK(end.passed < 0);
        CHECK(end.end.x <= 870 - 155 - 2);
        CHECK(end.closest >= 2 - 0.001f);
    }
}

namespace {
/// What i4sim's mover 8 did over eight seconds at `rate` steps per second, from its stand 32 mm west
/// of mover 9, parked at (870, 473), with `neighbors` parked around it, all given to steer() in
/// `order`: as waypoint_within_neighbor() with `final_target` false, it steers for `waypoint` until
/// it passes within `reach`, then for `goal`. The stop cuts each move against every neighbor in their
/// own order, whatever order steer() takes, so that only steer() sees the order.
struct OrderedPass {
    float passed = -1, arrived = -1;
    float closest = std::numeric_limits<float>::max();
    int cut = 0;
    /// The agent's position after every update.
    std::vector<Vec2> path;
};

OrderedPass waypoint_among(float rate, std::span<const Body> neighbors, std::span<const std::size_t> order,
                           Vec2 waypoint, float reach, Vec2 goal) {
    Steering on_the_way = lab_steering_at(rate);
    on_the_way.slow_radius = 3;
    on_the_way.final_target = false;
    const Steering at_goal = lab_steering_at(rate);
    Body agent = mover_at({682.901733f, 398.452271f});
    agent.half_extents = {77.5f, 77.5f};
    std::vector<Body> given;
    for (const std::size_t i : order)
        given.push_back(neighbors[i]);
    OrderedPass result;
    for (int i = 0; i < int(8 * rate); ++i) {
        const bool passed = result.passed >= 0;
        const Vec2 acceleration =
            passed ? steer(agent, goal, given, at_goal) : steer(agent, waypoint, given, on_the_way);
        agent.velocity = integrate_velocity(agent.velocity, acceleration, 1, on_the_way.max_speed);
        for (const Body &neighbor : neighbors) {
            const Vec2 move = clear_box_move(agent.position - neighbor.position, agent.velocity, {155, 155},
                                             0.05f, 0.001f, FlushExit::at_touch);
            result.cut += move != agent.velocity;
            agent.velocity = move;
        }
        agent.position += agent.velocity;
        result.path.push_back(agent.position);
        for (const Body &neighbor : neighbors)
            result.closest = std::min(result.closest, box_gap(agent, neighbor));
        const float time = float(i + 1) / rate;
        if (!passed && distance(agent.position, waypoint) < reach)
            result.passed = time;
        if (result.arrived < 0 && distance(agent.position, goal) < 1)
            result.arrived = time;
    }
    return result;
}

/// Whether two runs of waypoint_among() took the same path, bit for bit, and passed and arrived at
/// the same update.
bool same_pass(const OrderedPass &x, const OrderedPass &y) {
    return x.passed == y.passed && x.arrived == y.arrived && x.cut == y.cut &&
           std::equal(x.path.begin(), x.path.end(), y.path.begin(), y.path.end(),
                      [](Vec2 p, Vec2 q) { return same(p.x, q.x) && same(p.y, q.y); });
}

/// A mover of i4sim's size, 155 by 155 mm, parked at `position`.
Body parked_at(Vec2 position) {
    Body body = mover_at(position, Motion::fixed);
    body.half_extents = {77.5f, 77.5f};
    return body;
}

/// Every order of `count` neighbors: the indices of each permutation.
std::vector<std::vector<std::size_t>> orders_of(std::size_t count) {
    std::vector<std::size_t> order(count);
    for (std::size_t i = 0; i < count; ++i)
        order[i] = i;
    std::vector<std::vector<std::size_t>> orders;
    do
        orders.push_back(order);
    while (std::next_permutation(order.begin(), order.end()));
    return orders;
}
} // namespace

// i4sim's metamorphic test "movers in reverse order keep every pressure scenario" (Kinetra-Lab,
// pressure-lane-intrusion, 200 steps per second) failed once steer() moved a waypoint out of the
// widened bounds that hold it: as the order of the movers reversed, the same three arrived after
// 5.800 and 6.890 s, their paths up to 439 mm apart. Mover 8's waypoint within the bounds of 9, as in
// the scene above, now with two more parked neighbors, one of which holds the waypoint too: whatever
// order steer() takes them in, the mover takes the same path, bit for bit, at every rate; it passes
// the waypoint, reaches its goal and never enters the clearance of any of them.
TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        // The scene above, with a neighbor away from the waypoint, east of the way to the goal.
        const std::array<Body, 2> beside{parked_at({870, 473}), parked_at({1100, 250})};
        // Two neighbors whose bounds both hold the waypoint, 127 mm apart, too close for the mover
        // to pass between: their faces toward it lie within the other's bounds, and the mover heads
        // past the west face of 9, 127 mm from the waypoint, clear of both.
        const std::array<Body, 3> holding{parked_at({870, 473}), parked_at({880, 755}),
                                          parked_at({1100, 250})};
        const auto check_scene = [&](std::span<const Body> neighbors, float reach, Vec2 goal) {
            std::vector<OrderedPass> runs;
            for (const std::vector<std::size_t> &order : orders_of(neighbors.size()))
                runs.push_back(waypoint_among(rate, neighbors, order, {840, 600}, reach, goal));
            const OrderedPass &first = runs.front();
            CHECK(first.passed > 0);
            CHECK(first.arrived > first.passed);
            CHECK(first.closest >= 2 - 0.001f);
            CHECK(first.cut == 0);
            for (const OrderedPass &run : runs)
                CHECK(same_pass(run, first));
        };
        check_scene(beside, 40, {1250, 700});
        check_scene(holding, 135, {400, 800});
    }
}

// i4sim's pressure-lane-intrusion at 200 steps per second, just before tick 267, where the runs with
// the movers in either order part (Kinetra c03604d): mover 0 heads east for a passing target that
// lies within the widened bounds of both movers 1 and 2. Moved out of one after the other, in their
// order, the target ended past the top face of 2 with neighbors [1, 2], desired (1.95903623,
// 0.402711987), and past the west face of 1 with [2, 1], desired (1.95868111, 0.404436141); the
// target, given by i4sim's predictive passing, is rebuilt from those two directions, (1329, 650).
// Both orders now steer alike, bit for bit, for a waypoint and for the trip's end.
TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {
    const auto mover = [](Vec2 position, Vec2 velocity) {
        Body body = mover_at(position);
        body.half_extents = {56.5f, 56.5f};
        body.velocity = velocity;
        return body;
    };
    const Body agent = mover({956.852966f, 645.626648f}, {1.96042573f, 0.39586851f});
    const Body one = mover({1442.35632f, 764.6073f}, {-2, 0.000260211615f}),
               two = mover({1323.69727f, 607.117554f}, {0.183466315f, 0.840736568f});
    const Vec2 target{1329, 650};
    const std::array<Body, 2> forward{one, two}, reverse{two, one};
    const std::array<Vec2, 2> forward_goals{Vec2{1500, 700}, Vec2{1330, 636}},
        reverse_goals{forward_goals[1], forward_goals[0]};
    for (const bool final_target : {false, true}) {
        CAPTURE(final_target);
        Steering settings = lab_steering_at(200);
        settings.final_target = final_target;
        const SteerForces x = steer_forces(agent, target, forward, settings, {}, forward_goals);
        const SteerForces y = steer_forces(agent, target, reverse, settings, {}, reverse_goals);
        CHECK(same(x.desired.x, y.desired.x));
        CHECK(same(x.desired.y, y.desired.y));
        CHECK(same(x.acceleration.x, y.acceleration.x));
        CHECK(same(x.acceleration.y, y.acceleration.y));
    }
}

// Where stepping aside frees no way, the goals change nothing, bit for bit, and the agent waits at
// the edge as before: an arm that closes both sides, a neighbor whose own goal lies short of the
// agent, one with no goal of its own, a fixed one, and a wall across the neighbor's way. With an arm
// open on one side, the agent takes that side, even the farther one. Where the neighbor's goal lies
// within the agent's widened bounds while the agent's lies within the neighbor's, the smaller of the
// two steps aside, on equal sizes the one that gives way by position, and the other waits.
TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {
    const Steering settings = lab_steering_at(200);
    Body a = mover_at({856.02f, 725.46f}), b = mover_at({870.44f, 882.5f});
    a.half_extents = b.half_extents = {77.5f, 77.5f};
    const Vec2 a_target{802.5f, 877.5f}, north{870, 473};
    const auto acceleration = [&](const Body &other, std::span<const Segment> walls,
                                  std::span<const Vec2> goals) {
        return steer(a, a_target, std::span{&other, 1}, settings, walls, goals);
    };
    const auto same = [](Vec2 x, Vec2 y) {
        return std::bit_cast<std::array<float, 2>>(x) == std::bit_cast<std::array<float, 2>>(y);
    };
    // Open: A steps west, the nearer side, out of B's way north.
    const Vec2 stepped = acceleration(b, lane_walls, std::span{&north, 1});
    CHECK(stepped.x < -settings.max_acceleration / 2);
    CHECK(std::abs(stepped.y) <= settings.max_acceleration / 1000);
    CHECK(length(acceleration(b, lane_walls, {})) == 0);
    // A in a lane of its own, walls along both its sides: it stands.
    constexpr std::array<Segment, 2> shut{{{{778, 0}, {778, 1000}}, {{935, 0}, {935, 1000}}}};
    CHECK(same(acceleration(b, shut, std::span{&north, 1}), acceleration(b, shut, {})));
    // Only the east open: A takes it.
    constexpr std::array<Segment, 1> west{{{{778, 0}, {778, 1000}}}};
    CHECK(acceleration(b, west, std::span{&north, 1}).x > settings.max_acceleration / 2);
    // B's goal short of A: B needs no way past it.
    for (const Vec2 goal : {Vec2{870, 800}, Vec2{870.44f, 882.5f}})
        CHECK(same(acceleration(b, lane_walls, std::span{&goal, 1}), acceleration(b, lane_walls, {})));
    // B's goal within A's widened bounds, as A's within B's: A, as large as B and west of it, gives
    // way by position and steps aside; B, from its own side, finds no way out of A's lane in the
    // arm and stands. A smaller B gives way, but the arm's walls leave it no way out, so A steps
    // aside all the same.
    const Vec2 within_a{870, 700};
    CHECK(acceleration(b, lane_walls, std::span{&within_a, 1}).x < -settings.max_acceleration / 2);
    CHECK(same(steer(b, within_a, std::span{&a, 1}, settings, lane_walls, std::span{&a_target, 1}),
               steer(b, within_a, std::span{&a, 1}, settings, lane_walls, {})));
    Body smaller = b;
    smaller.half_extents = {77.f, 77.f};
    CHECK(acceleration(smaller, lane_walls, std::span{&within_a, 1}).x < -settings.max_acceleration / 2);
    // A wall across B's way north, between B and A.
    constexpr std::array<Segment, 1> across{{{{700, 804}, {1100, 804}}}};
    CHECK(same(acceleration(b, across, std::span{&north, 1}), acceleration(b, across, {})));
    // A fixed B never moves out of the way it holds.
    Body fixed = b;
    fixed.motion = Motion::fixed;
    CHECK(same(acceleration(fixed, lane_walls, std::span{&north, 1}), acceleration(fixed, lane_walls, {})));
    // Goals neither empty nor one per obstacle, or not finite, are rejected.
    const std::array<Vec2, 2> two{north, north};
    CHECK_THROWS_AS(acceleration(b, lane_walls, two), std::invalid_argument);
    const Vec2 nowhere{std::numeric_limits<float>::infinity(), 0};
    CHECK_THROWS_AS(acceleration(b, lane_walls, std::span{&nowhere, 1}), std::invalid_argument);
}

namespace {
/// i4sim's movers 8 (A) and 9 (B) at tick 116,880 (Kinetra-Lab#244 step 11, test-environment, seed
/// 1, Improved, 200 steps per second, t = 584.4 s), as i4sim dumped them, steered at `rate` steps
/// per second with the walls i4sim gives each and with the neighbors in its order: mover 4 driving
/// away, movers 6, 7 and 10 parked. A seeks (802.5, 877.5), within B's widened bounds, flat against
/// the wall at x = 720 to its west, mover 10 east of it; B, flat against the wall at y = 960, seeks
/// (870, 473), north through A. The walls stop each move into them and i4sim's SAFETY STOP each move
/// of one into the other; mover 4 keeps its velocity. What they did over eight seconds.
Waiting dumped_pair(float rate, bool goals) {
    const float per_step = 200 / rate;
    const Steering settings = lab_steering_at(rate);
    Body a = mover_at({858.273743f, 723.495239f}), b = mover_at({870.44165f, 882.499023f}),
         four = i4sim_mover({716.405762f, 548.922974f});
    const Body six = i4sim_mover({1257.5f, 179.5f}, Motion::fixed),
               seven = i4sim_mover({1375.5f, 179.5f}, Motion::fixed);
    Body ten = mover_at({1132.5f, 877.5f}, Motion::fixed);
    a.half_extents = b.half_extents = ten.half_extents = {77.5f, 77.5f};
    a.velocity = Vec2{-0.0767222717f, 0.0669477358f} * per_step;
    b.velocity = Vec2{-0.000308708579f, 0} * per_step;
    four.velocity = Vec2{-1.79291725f, 0.886254966f} * per_step;
    const Vec2 a_target{802.5f, 877.5f}, b_target{870, 473};
    constexpr std::array<Segment, 2> a_walls{{{{480, 720}, {720, 720}}, {{720, 720}, {720, 960}}}},
        b_walls{{{{720, 960}, {1680, 960}}, {{720, 720}, {720, 960}}}};
    constexpr std::array<Segment, 3> stops{
        {{{480, 720}, {720, 720}}, {{720, 720}, {720, 960}}, {{720, 960}, {1680, 960}}}};
    const auto move = [&](Body &body, Vec2 acceleration, const Body &other) {
        body.velocity = integrate_velocity(body.velocity, acceleration, 1, settings.max_speed);
        stop_at(body, stops);
        body.velocity = clear_box_move(body.position - other.position, body.velocity, {155, 155}, 0.05f,
                                       0.001f, FlushExit::at_touch);
        body.position += body.velocity;
    };
    Waiting result;
    for (int i = 0; i < int(8 * rate); ++i) {
        // Mover 4 heads on along its velocity; the parked ones nowhere.
        const Vec2 ahead = four.position + four.velocity * rate;
        const std::array<Body, 5> around_a{four, six, seven, b, ten};
        const std::array<Vec2, 5> a_goals{ahead, six.position, seven.position, b_target, ten.position};
        const std::array<Body, 3> around_b{four, a, ten};
        const std::array<Vec2, 3> b_goals{ahead, a_target, ten.position};
        const Vec2 to_a = steer(a, a_target, around_a, settings, a_walls,
                                goals ? std::span<const Vec2>{a_goals} : std::span<const Vec2>{}),
                   to_b = steer(b, b_target, around_b, settings, b_walls,
                                goals ? std::span<const Vec2>{b_goals} : std::span<const Vec2>{});
        move(a, to_a, b);
        move(b, to_b, a);
        four.position += four.velocity;
        result.closest = std::min({result.closest, box_gap(a, b), box_gap(a, ten), box_gap(b, ten)});
        const float time = float(i + 1) / rate;
        if (result.a_arrived < 0 && distance(a.position, a_target) < 1)
            result.a_arrived = time;
        if (result.b_arrived < 0 && distance(b.position, b_target) < 1)
            result.b_arrived = time;
    }
    result.a_end = a.position;
    result.b_end = b.position;
    return result;
}
} // namespace

// The dumped state itself: A cannot step aside where it stands, the wall at x = 720 closing its
// west and mover 10 its east, and stood; B, every side and its way back closed, aimed straight away
// from A, into the wall at y = 960, which stopped it. Given the goals, A steps east out of B's lane
// toward a point a little ahead along it, past the wall's end and clear of mover 10 and mover 4, B
// passes north and A then reaches its goal.
TEST_CASE(
    "i4sim's mover whose goal lies within a neighbor that heads through it leads it out and steps aside") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Waiting blind = dumped_pair(rate, false);
        CHECK(blind.a_arrived < 0);
        CHECK(blind.b_arrived < 0);
        const Waiting seeing = dumped_pair(rate, true);
        CHECK(seeing.b_arrived > 0);
        CHECK(seeing.b_arrived <= 3);
        CHECK(seeing.a_arrived > seeing.b_arrived);
        CHECK(seeing.a_arrived <= 6);
        CHECK(seeing.closest >= 2 - 0.001f);
    }
}

namespace {
/// What two movers did over six seconds at `rate` steps per second where each one's goal lies within
/// the other's widened bounds: i4sim's movers 25 and 93 (Kinetra-Lab#244 step 11, 8640x4800, seed
/// 12, 1600 steps per second, t = 103 s), 2 mm apart on x, as i4sim dumped them, 25 heading east
/// for (3360, 4320) and 93 west for (3040, 4320). Both steer from the same state; 25 moves first
/// where `small_first`, else 93, and i4sim's SAFETY STOP cuts each move of one into the other.
struct Mutual {
    Waiting waiting;
    Vec2 velocity_25, velocity_93;
};

Mutual mutual_goals(float rate, bool goals, bool small_first) {
    const float per_step = 1600 / rate;
    const Steering settings = lab_steering_at(rate);
    Body small = mover_at({3127.45483f, 4186.44531f}), large = mover_at({3270.45728f, 4194.41406f});
    small.half_extents = {63.5f, 63.5f};
    large.half_extents = {77.5f, 117.5f};
    // Both stood, their velocities relaxed to a subnormal rest.
    small.velocity = large.velocity = Vec2{5.60519386e-45f, 5.60519386e-45f} * per_step;
    const Vec2 small_goal{3360, 4320}, large_goal{3040, 4320};
    const Vec2 extent = small.half_extents + large.half_extents;
    const auto toward = [&](const Body &body, Vec2 goal, const Body &other, Vec2 other_goal) {
        return steer(body, goal, std::span{&other, 1}, settings, {},
                     goals ? std::span{&other_goal, 1} : std::span<const Vec2>{});
    };
    const auto move = [&](Body &body, Vec2 acceleration, const Body &other) {
        body.velocity = integrate_velocity(body.velocity, acceleration, 1, settings.max_speed);
        body.velocity = clear_box_move(body.position, other.position, body.velocity, extent, 0.05f);
        body.position += body.velocity;
    };
    Mutual result;
    Waiting &w = result.waiting;
    for (int i = 0; i < int(6 * rate); ++i) {
        const Vec2 to_small = toward(small, small_goal, large, large_goal),
                   to_large = toward(large, large_goal, small, small_goal);
        if (small_first) {
            move(small, to_small, large);
            move(large, to_large, small);
        } else {
            move(large, to_large, small);
            move(small, to_small, large);
        }
        w.closest = std::min(w.closest, box_gap(small, large));
        const float time = float(i + 1) / rate;
        if (w.a_arrived < 0 && distance(small.position, small_goal) < 1)
            w.a_arrived = time;
        if (w.b_arrived < 0 && distance(large.position, large_goal) < 1)
            w.b_arrived = time;
    }
    w.a_end = small.position;
    w.b_end = large.position;
    result.velocity_25 = small.velocity;
    result.velocity_93 = large.velocity;
    return result;
}
} // namespace

// i4sim's movers 25 and 93 stood for 500 s, 2 mm apart, each waiting for a goal within the other's
// widened bounds; a second pair did the same. Given the goals, both standing, each steps out of
// the other's lane, 25 reaches its goal and 93 its own, both within 2.5 s; whichever of the two is
// listed and moved first, both end where they did, bit for bit. Without the goals both still stand, their
// velocities at zero, not at a subnormal rest.
TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {
    for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {
        CAPTURE(rate);
        const Mutual blind = mutual_goals(rate, false, true);
        CHECK(blind.waiting.a_arrived < 0);
        CHECK(blind.waiting.b_arrived < 0);
        CHECK(blind.velocity_25 == Vec2{});
        CHECK(blind.velocity_93 == Vec2{});
        const Mutual seeing = mutual_goals(rate, true, true);
        CHECK(seeing.waiting.a_arrived > 0);
        CHECK(seeing.waiting.a_arrived <= 2.5f);
        CHECK(seeing.waiting.b_arrived > 0);
        CHECK(seeing.waiting.b_arrived <= 2.5f);
        CHECK(seeing.waiting.closest >= 2 - 0.001f);
        for (const float v :
             {seeing.velocity_25.x, seeing.velocity_25.y, seeing.velocity_93.x, seeing.velocity_93.y})
            CHECK(std::fpclassify(v) != FP_SUBNORMAL);
        const Mutual swapped = mutual_goals(rate, true, false);
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.waiting.a_end) ==
              std::bit_cast<std::array<float, 2>>(seeing.waiting.a_end));
        CHECK(std::bit_cast<std::array<float, 2>>(swapped.waiting.b_end) ==
              std::bit_cast<std::array<float, 2>>(seeing.waiting.b_end));
        CHECK(swapped.waiting.a_arrived == seeing.waiting.a_arrived);
        CHECK(swapped.waiting.b_arrived == seeing.waiting.b_arrived);
    }
}

// A velocity relaxing to zero ends at zero: where the update would leave a component subnormal, the
// acceleration is minus that velocity, and a normal or zero velocity keeps its acceleration.
TEST_CASE("steer ends a velocity that would turn subnormal at zero") {
    const Steering settings = lab_steering_at(1600);
    Body body = mover_at({0, 0});
    body.velocity = {5.60519386e-45f, -1e-40f};
    const Vec2 acceleration = steer(body, body.position, {}, settings);
    CHECK(integrate_velocity(body.velocity, acceleration, 1, settings.max_speed) == Vec2{});
    body.velocity = {0, 0};
    CHECK(steer(body, body.position, {}, settings) == Vec2{});
    body.velocity = {0.5f, 0};
    CHECK(steer(body, body.position, {}, settings).x < 0);
}

namespace {
/// i4sim's movers 77 (B) and 5 (A) before tick 189,280 (Kinetra-Lab#244 step 11, 8640x4800, seed
/// 25, Improved, 1600 steps per second, t = 118.3 s), as i4sim dumped them, with i4sim's settings
/// for a waypoint (a slowing radius of 3 mm). B seeks its route's next waypoint, 15 mm east, with
/// mover 11 parked 62 mm beyond it, the border 58 mm south of it and A north-west of it; A waits
/// for its goal (7200, 480), within B's widened bounds. Movers 13 and 89, far north, keep their
/// velocity. What they did over `seconds`, both steered from the same state, each given every
/// neighbor's goal, i4sim's SAFETY STOP cutting each move of one into the other.
struct BeyondWaypoint {
    Vec2 first;
    float b_passed = -1, a_arrived = -1;
    float closest = std::numeric_limits<float>::max();
};

BeyondWaypoint parked_beyond_waypoint(float seconds) {
    Steering s;
    s.max_speed = 0.25f;
    s.max_acceleration = 0.009375f;
    s.response_time = 8;
    s.relaxation = Relaxation::exact;
    s.step = 1;
    s.slow_radius = 3;
    s.stop_radius = 0.01f;
    s.lookahead = 256;
    s.clearance = 2;
    s.rectangular_clearance = true;
    s.travel_speed = 0.025f;
    s.tolerances = ToleranceMode::relative;
    s.avoidance = SteerAvoidance::bounded_escape;
    Steering on_the_way = s;
    on_the_way.final_target = false;
    Body b = mover_at({7321.73535f, 455.211639f}), a = mover_at({7199.83594f, 592.167664f});
    Body eleven = mover_at({7520, 480}, Motion::fixed), thirteen = mover_at({6900.13281f, 1102.73035f}),
         eighty_nine = mover_at({7237.52832f, 1120.27039f});
    b.half_extents = eighty_nine.half_extents = {77.5f, 77.5f};
    a.half_extents = eleven.half_extents = thirteen.half_extents = {56.5f, 56.5f};
    b.velocity = {-0.0423884355f, 0.000123439124f};
    a.velocity = {-5.60519386e-45f, 5.60519386e-45f};
    thirteen.velocity = {-0.189753532f, 0.162768543f};
    eighty_nine.velocity = {0.249999836f, -0.000239240719f};
    const Vec2 waypoint{7336.83594f, 455.167664f}, a_goal{7200, 480}, thirteen_goal{6880, 1120},
        eighty_nine_goal{7520, 1120};
    constexpr std::array<Segment, 1> border{{{{320, 320}, {8320, 320}}}};
    const Vec2 extent = a.half_extents + b.half_extents;
    BeyondWaypoint result;
    for (int i = 0; i < int(seconds * 1600); ++i) {
        const std::array<Body, 4> around_b{a, eleven, thirteen, eighty_nine},
            around_a{b, eleven, thirteen, eighty_nine};
        const std::array<Vec2, 4> b_goals{a_goal, eleven.position, thirteen_goal, eighty_nine_goal},
            a_goals{waypoint, eleven.position, thirteen_goal, eighty_nine_goal};
        const Vec2 to_b = steer(b, waypoint, around_b, on_the_way, border, b_goals),
                   to_a = steer(a, a_goal, around_a, s, border, a_goals);
        if (i == 0)
            result.first = to_b;
        b.velocity = integrate_velocity(b.velocity, to_b, 1, s.max_speed);
        b.velocity = clear_box_move(b.position, a.position, b.velocity, extent, 0.05f);
        b.position += b.velocity;
        a.velocity = integrate_velocity(a.velocity, to_a, 1, s.max_speed);
        a.velocity = clear_box_move(a.position, b.position, a.velocity, extent, 0.05f);
        a.position += a.velocity;
        thirteen.position += thirteen.velocity;
        eighty_nine.position += eighty_nine.velocity;
        result.closest = std::min(result.closest, box_gap(a, b));
        const float time = float(i + 1) / 1600;
        if (result.b_passed < 0 && distance(b.position, waypoint) < 1)
            result.b_passed = time;
        if (result.a_arrived < 0 && distance(a.position, a_goal) < 1)
            result.a_arrived = time;
    }
    return result;
}
} // namespace

// i4sim's mover 77 stood for 500 s before its waypoint: the look ahead along its desired velocity met
// mover 11, parked beyond the waypoint, which closed the way east, the border the south and mover 5
// the north-west, so it backed off west, toward the goal of 5, which waited for it. A standing
// obstacle met no sooner than the waypoint blocks no way to it: 77 reaches its waypoint, and 5 its
// goal after.
TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {
    const BeyondWaypoint run = parked_beyond_waypoint(4);
    CHECK(run.first.x > 0);
    CHECK(run.b_passed > 0);
    CHECK(run.b_passed <= 1);
    CHECK(run.a_arrived > run.b_passed);
    CHECK(run.a_arrived <= 4);
    CHECK(run.closest >= 2 - 0.001f);
}

namespace {
/// i4sim's movers 9 (A) and 8 (B) in the corner of test-environment (Kinetra-Lab#244 step 11,
/// Improved), as i4sim dumped them at `rate` steps per second, each given its neighbors, their goals
/// and its walls: A seeks (967.5, 877.5), within B's widened bounds; B seeks its waypoint (840, 600),
/// within A's, with i4sim's slowing radius of 3 mm, flush against the wall at y = 960 near the wall
/// at x = 720, and once it passes within `reach` of it, its goal (870, 473). Mover 10 is parked east
/// of B; the other neighbors keep their velocity. The walls stop each move into them and i4sim's
/// SAFETY STOP each move of one into the other.
struct Cornered {
    float rate;
    Vec2 a, b, b_velocity;
    /// The neighbors each is given besides the other, with their goals, and A's walls.
    std::vector<Body> a_others, b_others;
    std::vector<Vec2> a_goals, b_goals;
    std::vector<Segment> a_walls;
};

/// What the movers of `scene` did over `seconds`.
Waiting cornered_pair(const Cornered &scene, float seconds) {
    const float rate = scene.rate;
    const Steering settings = lab_steering_at(rate);
    Steering on_the_way = settings;
    on_the_way.slow_radius = 3;
    on_the_way.final_target = false;
    Body a = mover_at(scene.a), b = mover_at(scene.b);
    a.half_extents = b.half_extents = {77.5f, 77.5f};
    b.velocity = scene.b_velocity;
    Body ten = mover_at({1132.5f, 877.5f}, Motion::fixed);
    ten.half_extents = {77.5f, 77.5f};
    const Vec2 a_target{967.5f, 877.5f}, waypoint{840, 600}, b_goal{870, 473};
    constexpr float reach = 40;
    constexpr std::array<Segment, 2> b_walls{{{{720, 960}, {1680, 960}}, {{720, 720}, {720, 960}}}};
    constexpr std::array<Segment, 3> stops{
        {{{480, 720}, {720, 720}}, {{720, 720}, {720, 960}}, {{720, 960}, {1680, 960}}}};
    const auto move = [&](Body &body, Vec2 acceleration, const Body &other) {
        body.velocity = integrate_velocity(body.velocity, acceleration, 1, settings.max_speed);
        stop_at(body, stops);
        body.velocity = clear_box_move(body.position, other.position, body.velocity, {155, 155}, 0.05f);
        body.position += body.velocity;
    };
    std::vector<Body> a_others = scene.a_others, b_others = scene.b_others;
    bool passed = false;
    Waiting result;
    for (int i = 0; i < int(seconds * rate); ++i) {
        const Vec2 b_target = passed ? b_goal : waypoint;
        std::vector<Body> around_a = a_others, around_b = b_others;
        std::vector<Vec2> a_goals = scene.a_goals, b_goals = scene.b_goals;
        around_a.insert(around_a.end(), {b, ten});
        a_goals.insert(a_goals.end(), {b_target, ten.position});
        around_b.insert(around_b.end(), {a, ten});
        b_goals.insert(b_goals.end(), {a_target, ten.position});
        const Vec2 to_a = steer(a, a_target, around_a, settings, scene.a_walls, a_goals),
                   to_b = steer(b, b_target, around_b, passed ? settings : on_the_way, b_walls, b_goals);
        move(a, to_a, b);
        move(b, to_b, a);
        for (std::vector<Body> *others : {&a_others, &b_others})
            for (Body &other : *others)
                other.position += other.velocity;
        passed = passed || distance(b.position, waypoint) < reach;
        result.closest = std::min({result.closest, box_gap(a, b), box_gap(a, ten), box_gap(b, ten)});
        const float time = float(i + 1) / rate;
        if (result.a_arrived < 0 && distance(a.position, a_target) < 1)
            result.a_arrived = time;
        if (result.b_arrived < 0 && distance(b.position, b_goal) < 1)
            result.b_arrived = time;
    }
    result.a_end = a.position;
    result.b_end = b.position;
    return result;
}

/// Seed 6 at 1600 steps per second, before tick 330,000 (t = 206.25 s): B 8.4 mm west of A, mover 4
/// parked west, movers 6 and 7 far north-east; A has the walls of the west arm.
Cornered seed_6() {
    const Body four = i4sim_mover({562.5f, 625}, Motion::fixed),
               six = i4sim_mover({1257.5f, 179.5f}, Motion::fixed),
               seven = i4sim_mover({1375.5f, 179.5f}, Motion::fixed);
    return {1600,
            {896.858704f, 700.774536f},
            {888.497498f, 882.499023f},
            {4.22697485e-06f, 0},
            {four, six, seven},
            {four},
            {four.position, six.position, seven.position},
            {four.position},
            {{{480, 720}, {720, 720}}, {{720, 720}, {720, 960}}}};
}

/// Seed 27 at 800 steps per second, before tick 160,000 (t = 200 s): B 23 mm west of A, mover 5
/// driving east far north of them, movers 4, 6 and 7 parked there; A has no walls.
Cornered seed_27() {
    const float per_step = 800.f / 800;
    Body five = i4sim_mover({1061.31873f, 294.541504f});
    five.velocity = Vec2{0.390434265f, -0.000326870009f} * per_step;
    const Body four = i4sim_mover({1021.5f, 179.5f}, Motion::fixed),
               six = i4sim_mover({1257.5f, 179.5f}, Motion::fixed),
               seven = i4sim_mover({1375.5f, 179.5f}, Motion::fixed);
    const Vec2 five_goal{1137.5f, 295.5f};
    return {800,
            {926.752563f, 719.088013f},
            {903.553467f, 882.499023f},
            {-3.49487709e-06f, 0},
            {four, five, six, seven},
            {five},
            {four.position, five_goal, six.position, seven.position},
            {five_goal},
            {}};
}
} // namespace

// i4sim's movers 8 and 9 stood to the end of the run, each heading for a goal within the other's
// widened bounds: at seed 6 from 203.7 s, 27 mm apart, at seed 27 from 152.6 s, 8 mm apart. 8, which
// gives way by position, flush against the wall at y = 960 with mover 9 north of it, could step aside
// nowhere, and 9 waited for it: at seed 6 for want of room, at seed 27 for the walls of the corner,
// which 9 is not given, so that 9 saw a way out for 8. 8 heads for a waypoint, moved out of the bounds
// of 9, and would not have stepped aside along it either. The other steps aside unless it sees the
// one that gives way already move out of its way, and carries the step on until it is out of the
// lane: 9 steps east, 8 passes north to its waypoint and its goal, and 9 then reaches its own.
TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {
    for (const Cornered &scene : {seed_6(), seed_27()}) {
        CAPTURE(scene.rate);
        const Waiting run = cornered_pair(scene, 8);
        CHECK(run.b_arrived > 0);
        CHECK(run.b_arrived <= 3);
        CHECK(run.a_arrived > run.b_arrived);
        CHECK(run.a_arrived <= 6);
        CHECK(run.closest >= 2 - 0.001f);
    }
}
