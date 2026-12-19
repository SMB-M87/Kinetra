#include <kinetra/simulation/state_text.h>

#include <kinetra/simulation/clock.h>
#include <kinetra/simulation/contacts.h>
#include <kinetra/simulation/make_way.h>
#include <kinetra/simulation/occupancy_raster.h>
#include <kinetra/simulation/passing_coordinator.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/progress_windows.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/right_of_way.h>
#include <kinetra/simulation/route_follower.h>
#include <kinetra/simulation/stall_detector.h>
#include <kinetra/simulation/steering.h>
#include <kinetra/simulation/traffic.h>
#include <kinetra/simulation/weighted_grid.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace kinetra {
namespace {

[[noreturn]] void invalid(const std::string &what) {
    throw std::runtime_error("Invalid state: " + what);
}

void write_pairs(StateWriter &out, std::string_view tag, const std::vector<ContactPair> &pairs) {
    out.count(tag, pairs.size());
    for (const auto &pair : pairs)
        out.line(tag) << pair.first << pair.second;
}

std::vector<ContactPair> read_pairs(StateReader &in, std::string_view tag) {
    std::vector<ContactPair> pairs(in.count(tag));
    for (auto &pair : pairs) {
        in.line(tag) >> pair.first >> pair.second;
        if (pair.first >= pair.second)
            invalid(std::string(tag) + " pair out of order");
    }
    if (std::adjacent_find(pairs.begin(), pairs.end(), [](auto a, auto b) { return !(a < b); }) !=
        pairs.end())
        invalid(std::string(tag) + " pairs not sorted");
    return pairs;
}

void write_box(StateWriter &out, Aabb box) {
    out << box.min << box.max;
}
Aabb read_box(StateReader &in) {
    Aabb box;
    box.min = in.value<Vec2>();
    box.max = in.value<Vec2>();
    return box;
}

void write_diagnosis(StateWriter &out, const std::optional<StallDiagnosis> &diagnosis) {
    out << diagnosis.has_value();
    if (diagnosis)
        out << diagnosis->detected_at << diagnosis->reason << diagnosis->blocker;
}
std::optional<StallDiagnosis> read_diagnosis(StateReader &in) {
    if (!in.value<bool>())
        return std::nullopt;
    StallDiagnosis diagnosis;
    diagnosis.detected_at = in.value<std::uint64_t>();
    diagnosis.reason = in.choice(StallReason::unknown);
    in >> diagnosis.blocker;
    return diagnosis;
}

double finite_nonnegative(double value, const char *what) {
    if (!std::isfinite(value) || value < 0)
        invalid(what);
    return value;
}

}

void ContactTracker::store_state(StateWriter &out) const {
    write_pairs(out, "contact.touching", touching_);
    write_pairs(out, "contact.started", started_);
    write_pairs(out, "contact.ended", ended_);
}
void ContactTracker::restore_state(StateReader &in) {
    auto touching = read_pairs(in, "contact.touching");
    auto started = read_pairs(in, "contact.started");
    auto ended = read_pairs(in, "contact.ended");
    touching_ = std::move(touching);
    started_ = std::move(started);
    ended_ = std::move(ended);
    previous_.clear();
}

void RightOfWay::store_state(StateWriter &out) const {
    out.count("row.grants", grants_.size());
    for (const auto &grant : grants_) {
        out.line("row.grant") << grant.has_value();
        if (grant)
            out << grant->until << grant->destination << grant->granted.neighbor << grant->granted.reason;
    }
}
void RightOfWay::restore_state(StateReader &in, std::size_t movers) {
    std::vector<std::optional<Grant>> grants(in.count("row.grants", movers));
    for (auto &grant : grants) {
        if (!in.line("row.grant").value<bool>())
            continue;
        Grant read{};
        in >> read.until >> read.destination >> read.granted.neighbor;
        read.granted.reason = in.choice(StallReason::unknown);
        if (read.granted.neighbor >= grants.size())
            invalid("row.grant names a neighbor past the movers");
        grant = read;
    }
    grants_ = std::move(grants);
}

void MakeWay::store_state(StateWriter &out) const {
    out.count("makeway.trips", trips_.size());
    for (const auto &trip : trips_) {
        out.line("makeway.trip") << trip.has_value();
        if (trip)
            out << trip->beneficiary << trip->destination << trip->deadline << trip->phase << trip->outcome
                << trip->route_invalidated;
    }
    out.count("makeway.attempts", attempts_.size());
    for (const auto &attempt : attempts_)
        out.line("makeway.attempt") << attempt.episode << attempt.retry_at << attempt.searches;
}
void MakeWay::restore_state(StateReader &in, std::size_t movers) {
    std::vector<std::optional<Trip>> trips(in.count("makeway.trips", movers));
    for (auto &trip : trips) {
        if (!in.line("makeway.trip").value<bool>())
            continue;
        Trip read{};
        in >> read.beneficiary >> read.destination >> read.deadline;
        read.phase = in.choice(Phase::returning);
        if (in.value<bool>())
            read.outcome = in.choice(MakeWayEnd::obstructed);
        in >> read.route_invalidated;
        if (read.beneficiary >= trips.size())
            invalid("makeway.trip names a beneficiary past the movers");
        trip = read;
    }
    std::vector<Attempt> attempts(in.count("makeway.attempts", movers));
    if (attempts.size() != trips.size())
        invalid("makeway.attempts and makeway.trips differ in count");
    for (auto &attempt : attempts)
        in.line("makeway.attempt") >> attempt.episode >> attempt.retry_at >> attempt.searches;
    trips_ = std::move(trips);
    attempts_ = std::move(attempts);
}

void StallDetector::store_state(StateWriter &out) const {
    out.count("stall.tracks", tracks_.size());
    for (const auto &track : tracks_) {
        out.line("stall.track") << track.started << track.goal << track.anchor << track.axis
                                << track.forward_peak << track.reversals << track.observations
                                << track.last_no_progress;
        write_diagnosis(out, track.episode);
    }
}
void StallDetector::restore_state(StateReader &in, std::size_t movers) {
    std::vector<Track> tracks(in.count("stall.tracks", movers));
    for (auto &track : tracks) {
        in.line("stall.track") >> track.started >> track.goal >> track.anchor >> track.axis >>
            track.forward_peak >> track.reversals >> track.observations >> track.last_no_progress;
        track.episode = read_diagnosis(in);
        if (track.episode && track.episode->blocker && *track.episode->blocker >= tracks.size())
            invalid("stall.track names a blocker past the movers");
    }
    tracks_ = std::move(tracks);
}

void ProgressWindows::store_state(StateWriter &out) const {
    out.line("progress.windows") << window_ << now_ << total_;
    out.count("progress.tracks", tracks_.size());
    for (const auto &track : tracks_)
        out.line("progress.track") << track.start << track.destination << track.holds << track.waiting
                                   << track.current;
}
void ProgressWindows::restore_state(StateReader &in) {
    std::optional<std::int64_t> window;
    double now{};
    std::uint64_t total{};
    in.line("progress.windows") >> window >> now >> total;
    if (!std::isfinite(now))
        invalid("progress.windows time");
    std::vector<Track> tracks(in.count("progress.tracks"));
    for (auto &track : tracks)
        in.line("progress.track") >> track.start >> track.destination >> track.holds >> track.waiting >>
            track.current;
    window_ = window;
    now_ = now;
    total_ = total;
    tracks_ = std::move(tracks);
}

void RouteFollower::store_state(StateWriter &out) const {
    out.line("route.follow") << goal_ << replan_in_;
    out.list("route.point", route_);
}
void RouteFollower::restore_state(StateReader &in) {
    std::optional<Vec2> goal;
    float replan_in{};
    in.line("route.follow") >> goal >> replan_in;
    auto route = in.list<Vec2>("route.point");
    if ((goal && !finite(*goal)) || std::isnan(replan_in))
        invalid("route.follow");
    for (const Vec2 waypoint : route)
        if (!finite(waypoint))
            invalid("route.point");
    goal_ = goal;
    replan_in_ = replan_in;
    route_ = std::move(route);
}

void PassingCoordinator::store_state(StateWriter &out) const {
    out.line("passing.state") << next_plan_ << step_;
    out.list("passing.retry", retry_);
    out.count("passing.plans", plans_.size());
    for (const auto &plan : plans_) {
        out.line("passing.plan") << plan.id << plan.movers[0] << plan.movers[1];
        for (const auto &lane : plan.lanes)
            out << lane.entry << lane.exit;
        out << plan.crossing << plan.best_remaining << plan.progress_at;
        for (std::size_t side = 0; side < 2; ++side)
            out << plan.waiting[side] << plan.waiting_since[side] << plan.intruded_at[side]
                << plan.hold[side];
        out.count("passing.space", plan.space.size());
        for (const auto box : plan.space)
            write_box(out.line("passing.space"), box);
    }
}
void PassingCoordinator::restore_state(StateReader &in) {
    std::uint64_t next_plan{}, step{};
    in.line("passing.state") >> next_plan >> step;
    auto retry = in.list<std::uint64_t>("passing.retry");
    std::vector<Plan> plans(in.count("passing.plans"));
    for (auto &plan : plans) {
        in.line("passing.plan") >> plan.id >> plan.movers[0] >> plan.movers[1];
        for (auto &lane : plan.lanes)
            in >> lane.entry >> lane.exit;
        in >> plan.crossing >> plan.best_remaining >> plan.progress_at;
        for (std::size_t side = 0; side < 2; ++side)
            in >> plan.waiting[side] >> plan.waiting_since[side] >> plan.intruded_at[side] >> plan.hold[side];
        if (plan.id == 0 || plan.id >= next_plan || plan.movers[0] == plan.movers[1])
            invalid("passing.plan");
        plan.space.resize(in.count("passing.space"));
        for (auto &box : plan.space)
            box = read_box(in.line("passing.space"));
    }
    next_plan_ = next_plan;
    step_ = step;
    retry_ = std::move(retry);
    plans_ = std::move(plans);
}

void TrafficGate::store_state(StateWriter &out) const {
    out.line("gate.admitted") << admitted_;
    out.list("gate.queue", queue_);
}
void TrafficGate::restore_state(StateReader &in) {
    std::optional<std::uint64_t> admitted;
    in.line("gate.admitted") >> admitted;
    auto queue = in.list<std::uint64_t>("gate.queue");
    admitted_ = admitted;
    queue_ = std::move(queue);
}

void WeightedGrid::store_state(StateWriter &out) const {
    out.line("grid.size") << width_ << height_;
    out.line("grid.blocked");
    for (const auto cell : blocked_)
        out << (cell != 0);
    out.line("grid.weights");
    for (const auto weight : weights_)
        out << weight;
}
void WeightedGrid::restore_state(StateReader &in) {
    int width{}, height{};
    in.line("grid.size") >> width >> height;
    if (width != width_ || height != height_)
        invalid("grid.size differs from the grid's");
    std::vector<unsigned char> blocked(blocked_.size());
    in.line("grid.blocked");
    for (auto &cell : blocked)
        cell = in.value<bool>() ? 1 : 0;
    std::vector<float> weights(weights_.size());
    in.line("grid.weights");
    for (auto &weight : weights) {
        weight = in.value<float>();
        if (!std::isfinite(weight) || weight < 0)
            invalid("grid.weights");
    }
    in.end_line();
    blocked_ = std::move(blocked);
    weights_ = std::move(weights);
}

void FixedClock::store_state(StateWriter &out) const {
    out.line("clock.fixed") << accumulator_;
}
void FixedClock::restore_state(StateReader &in) {
    accumulator_ = finite_nonnegative(in.line("clock.fixed").value<double>(), "clock.fixed");
}
void TickClock::store_state(StateWriter &out) const {
    out.line("clock.tick") << rate_ << owed_;
}
void TickClock::restore_state(StateReader &in) {
    const double rate = in.line("clock.tick").value<double>();
    const double owed = finite_nonnegative(in.value<double>(), "clock.tick owed");
    if (!std::isfinite(rate) || rate <= 0)
        invalid("clock.tick rate");
    rate_ = rate;
    owed_ = owed;
}
void RunClock::store_state(StateWriter &out) const {
    out.line("clock.run") << ticks_ << ran_ << resumed_;
    clock_.store_state(out);
}
void RunClock::restore_state(StateReader &in) {
    std::uint64_t ticks{};
    bool ran{}, resumed{};
    in.line("clock.run") >> ticks >> ran >> resumed;
    clock_.restore_state(in);
    ticks_ = ticks;
    ran_ = ran;
    resumed_ = resumed;
}

void store_state(StateWriter &out, const Body &body) {
    out.line("body") << body.shape << body.motion << body.position << body.velocity << body.acceleration
                     << body.half_extents << body.radius << body.angle << body.angular_velocity << body.mass
                     << body.restitution << body.friction;
    out.list("body.vertex", body.vertices);
}
void restore_state(StateReader &in, Body &body) {
    Body read;
    in.line("body");
    read.shape = in.choice(Shape::polygon);
    read.motion = in.choice(Motion::dynamic);
    in >> read.position >> read.velocity >> read.acceleration >> read.half_extents >> read.radius >>
        read.angle >> read.angular_velocity >> read.mass >> read.restitution >> read.friction;
    read.vertices = in.list<Vec2>("body.vertex");
    body = std::move(read);
}

namespace {
constexpr std::size_t twister_size = std::mt19937::state_size;
constexpr std::size_t twister_shift = std::mt19937::shift_size;
constexpr std::uint32_t twister_upper = 0x80000000U;
constexpr std::uint32_t twister_lower = 0x7fffffffU;
constexpr auto twister_matrix = static_cast<std::uint32_t>(std::mt19937::xor_mask);
using TwisterWords = std::array<std::uint32_t, twister_size>;

std::uint32_t tempered(std::uint32_t word) {
    word ^= word >> 11U;
    word ^= (word << 7U) & 0x9d2c5680U;
    word ^= (word << 15U) & 0xefc60000U;
    return word ^ (word >> 18U);
}

std::uint32_t untempered(std::uint32_t output) {
    output ^= output >> 18U;
    output ^= (output << 15U) & 0xefc60000U;
    std::uint32_t word = output;
    for (int i = 0; i < 5; ++i)
        word = output ^ ((word << 7U) & 0x9d2c5680U);
    output = word;
    for (int i = 0; i < 3; ++i)
        word = output ^ (word >> 11U);
    return word;
}

std::uint32_t twisted(std::uint32_t high, std::uint32_t low) {
    const std::uint32_t y = (high & twister_upper) | (low & twister_lower);
    return (y >> 1U) ^ ((y & 1U) != 0 ? twister_matrix : 0U);
}

TwisterWords next_batch(const TwisterWords &batch) {
    TwisterWords next{};
    for (std::size_t k = 0; k < twister_size; ++k) {
        const std::uint32_t low = k + 1 < twister_size ? batch[k + 1] : next[0];
        const std::uint32_t far = k + twister_shift < twister_size ? batch[k + twister_shift]
                                                                   : next[k + twister_shift - twister_size];
        next[k] = far ^ twisted(batch[k], low);
    }
    return next;
}

TwisterWords previous_batch(const TwisterWords &batch) {
    TwisterWords old{};
    const auto take = [&old](std::size_t k, std::uint32_t added) {
        const bool odd = (added & twister_upper) != 0;
        const std::uint32_t y = ((odd ? added ^ twister_matrix : added) << 1U) | (odd ? 1U : 0U);
        old[k] |= y & twister_upper;
        if (k + 1 < twister_size)
            old[k + 1] |= y & twister_lower;
    };
    for (std::size_t k = twister_size - twister_shift; k < twister_size; ++k)
        take(k, batch[k] ^ batch[k + twister_shift - twister_size]);
    for (std::size_t k = 0; k < twister_size - twister_shift; ++k)
        take(k, batch[k] ^ old[k + twister_shift]);
    return old;
}

std::string words_text(const TwisterWords &words) {
    std::string text;
    for (const auto word : words) {
        if (!text.empty())
            text += ' ';
        text += std::to_string(word);
    }
    return text;
}

bool draws(std::mt19937 engine, const TwisterWords &batch, const TwisterWords &next) {
    for (const auto *words : {&batch, &next})
        for (const auto word : *words)
            if (engine() != tempered(word))
                return false;
    return true;
}
}

void store_state(StateWriter &out, std::string_view tag, const std::mt19937 &engine) {
    std::mt19937 copy = engine;
    std::vector<std::uint64_t> words(twister_size);
    for (auto &word : words)
        word = untempered(static_cast<std::uint32_t>(copy()));
    out.list(tag, words);
}

void restore_state(StateReader &in, std::string_view tag, std::mt19937 &engine) {
    const auto read = in.list<std::uint64_t>(tag, twister_size);
    if (read.size() != twister_size)
        invalid(std::string(tag) + " is not a random engine");
    TwisterWords batch{};
    for (std::size_t k = 0; k < twister_size; ++k) {
        if (read[k] > std::numeric_limits<std::uint32_t>::max())
            invalid(std::string(tag) + " is not a random engine");
        batch[k] = static_cast<std::uint32_t>(read[k]);
    }
    const TwisterWords next = next_batch(batch);
    const std::string current = words_text(batch);
    const std::string previous = words_text(previous_batch(batch));
    for (const auto &text :
         {current, current + " 0", previous, previous + " " + std::to_string(twister_size)}) {
        std::istringstream numbers(text);
        std::mt19937 candidate;
        std::string rest;
        if ((numbers >> candidate) && !(numbers >> rest) && draws(candidate, batch, next)) {
            engine = candidate;
            return;
        }
    }
    invalid(std::string(tag) + " is not a random engine this standard library can hold");
}

void World::store_state(StateWriter &out) const {
    out.line("world") << gravity << rotational_sweep << contact_settings.penetration_slop
                      << contact_settings.bounce_speed << contact_settings.coincident_distance
                      << contact_settings.clip_depth << contact_settings.sweep_length_floor
                      << contact_settings.closing_speed_floor << contact_settings.tolerances
                      << candidate_pairs_ << sweep_budget_exhausted_;
    out.count("world.bodies", bodies_.size());
    for (std::size_t i = 0; i < bodies_.size(); ++i) {
        out.line("world.body") << handles_[i].slot << handles_[i].generation << bool(asleep_[i]);
        kinetra::store_state(out, bodies_[i]);
    }
    out.count("world.slots", slots_.size());
    for (const auto &slot : slots_)
        out.line("world.slot") << slot.index << slot.generation;
    out.list("world.free", free_slots_);
}
void World::restore_state(StateReader &in) {
    Vec2 read_gravity{};
    ContactSettings settings{};
    std::size_t pairs{};
    bool exhausted{};
    in.line("world") >> read_gravity;
    const auto sweep = in.choice(RotationalSweep::on);
    in >> settings.penetration_slop >> settings.bounce_speed >> settings.coincident_distance >>
        settings.clip_depth >> settings.sweep_length_floor >> settings.closing_speed_floor;
    settings.tolerances = in.choice(ToleranceMode::relative);
    in >> pairs >> exhausted;
    if (!std::isfinite(read_gravity.x) || !std::isfinite(read_gravity.y))
        invalid("world gravity");
    try {
        validate(settings);
    } catch (const std::invalid_argument &error) {
        invalid(std::string("world contact settings: ") + error.what());
    }
    const std::size_t count = in.count("world.bodies");
    std::vector<Body> bodies(count);
    std::vector<BodyHandle> handles(count);
    std::vector<bool> asleep(count);
    for (std::size_t i = 0; i < count; ++i) {
        in.line("world.body") >> handles[i].slot >> handles[i].generation;
        asleep[i] = in.value<bool>();
        kinetra::restore_state(in, bodies[i]);
        try {
            validate(bodies[i]);
        } catch (const std::invalid_argument &error) {
            invalid(std::string("world body: ") + error.what());
        }
    }
    std::vector<Slot> slots(in.count("world.slots"));
    for (auto &slot : slots)
        in.line("world.slot") >> slot.index >> slot.generation;
    auto free_slots = in.list<std::uint32_t>("world.free");
    std::vector<bool> used(slots.size());
    for (std::size_t i = 0; i < count; ++i) {
        const auto handle = handles[i];
        if (handle.slot >= slots.size() || handle.generation == 0 || slots[handle.slot].index != i ||
            slots[handle.slot].generation != handle.generation || used[handle.slot])
            invalid("world.body handle disagrees with its slot");
        used[handle.slot] = true;
    }
    for (std::size_t slot = 0; slot < slots.size(); ++slot)
        if (!used[slot] && slots[slot].index != vacant)
            invalid("world.slot holds no body but names one");
    std::vector<bool> free(slots.size());
    for (const auto slot : free_slots) {
        if (slot >= slots.size() || used[slot] || free[slot] || slots[slot].generation == 0 ||
            slots[slot].generation == std::numeric_limits<std::uint32_t>::max())
            invalid("world.free names a slot that is not free");
        free[slot] = true;
    }
    gravity = read_gravity;
    rotational_sweep = sweep;
    contact_settings = settings;
    bodies_ = std::move(bodies);
    handles_ = std::move(handles);
    asleep_ = std::move(asleep);
    slots_ = std::move(slots);
    free_slots_ = std::move(free_slots);
    frozen_.clear();
    fixed_bodies_.clear();
    fixed_index_valid_ = false;
    candidate_pairs_ = pairs;
    sweep_budget_exhausted_ = exhausted;
}

void OccupancyRaster::store_state(StateWriter &out) const {
    out.line("raster") << revision_;
    out.list("raster.cells", cells_);
}
void OccupancyRaster::restore_state(StateReader &in) {
    const auto revision = in.line("raster").value<std::uint64_t>();
    auto cells = in.list<int>("raster.cells", cells_.size());
    if (cells.size() != cells_.size())
        invalid("raster.cells differ in count from the raster's");
    for (std::size_t at = 0; at < cells.size(); ++at)
        navigation_.block(int(at), cells[at] != 0);
    cells_ = std::move(cells);
    revision_ = revision;
}

void store_state(StateWriter &out, const SteeringForces &forces) {
    out.line("forces") << forces.border << forces.collision << forces.predictive << forces.seek
                       << forces.acceleration << forces.desired << forces.encounter.has_value();
    if (forces.encounter)
        out << forces.encounter->neighbor << forces.encounter->time << forces.encounter->agent
            << forces.encounter->other;
}
void restore_state(StateReader &in, SteeringForces &forces) {
    SteeringForces read;
    in.line("forces") >> read.border >> read.collision >> read.predictive >> read.seek >> read.acceleration >>
        read.desired;
    if (in.value<bool>()) {
        Encounter encounter;
        in >> encounter.neighbor >> encounter.time >> encounter.agent >> encounter.other;
        read.encounter = encounter;
    }
    forces = read;
}

}
