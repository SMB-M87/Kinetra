// Contract tests for kinetra::DiagnosticRecord, kinetra::DiagnosticChoice and
// kinetra::RefillDiagnostics (include/kinetra/simulation/diagnostic_record.h).
#include <kinetra/simulation/diagnostic_record.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>

using kinetra::AidedBodies;
using kinetra::BodyHandle;
using kinetra::DiagnosticInputs;

namespace {
/// What one body's diagnosis took into account: where it was, the velocity it wanted and how
/// many neighbors it saw.
struct Aids {
    kinetra::Vec2 position{};
    kinetra::Vec2 wanted{};
    int neighbors{};
    friend bool operator==(const Aids &, const Aids &) = default;
};

/// The parts of one body's result.
struct Forces {
    kinetra::Vec2 seek{};
    kinetra::Vec2 avoidance{};
    friend bool operator==(const Forces &, const Forces &) = default;
};

using Record = kinetra::DiagnosticRecord<Aids, Forces>;
using Choice = kinetra::DiagnosticChoice<BodyHandle>;

/// A small simulation of movers in a World that steer toward a target and away from each
/// other, with a record of their diagnosis, as a lab's tick fills one.
struct Movers {
    kinetra::World world;
    std::vector<kinetra::Vec2> targets;
    Record record;
    /// Whether ticks keep what the steering read.
    bool keep{true};
    /// What the last tick's steering read, per index: the bodies and the targets.
    std::vector<kinetra::Body> kept_bodies;
    std::vector<kinetra::Vec2> kept_targets;
    std::vector<BodyHandle> kept_handles;
    int ticks{};
};

/// The tick's context, and the frame's.
struct Frame {
    Movers &movers;
};

/// Diagnoses the mover at index `index` of the kept inputs: its acceleration, and its forces
/// and aids as the record chooses.
kinetra::Vec2 diagnose(Movers &movers, std::size_t index) {
    const auto &body = movers.kept_bodies[index];
    const BodyHandle handle = movers.kept_handles[index];
    const kinetra::Vec2 seek = (movers.kept_targets[index] - body.position) * 0.5f - body.velocity;
    kinetra::Vec2 avoidance{};
    int neighbors = 0;
    for (std::size_t other = 0; other < movers.kept_bodies.size(); ++other) {
        const kinetra::Vec2 away = body.position - movers.kept_bodies[other].position;
        const float distance = kinetra::length(away);
        if (other == index || distance > 4)
            continue;
        ++neighbors;
        avoidance += away * (1 / (distance * distance + 0.25f));
    }
    if (movers.record.records_forces())
        movers.record.set_forces(handle, {seek, avoidance});
    if (movers.record.aided(handle))
        movers.record.start_aids(handle) = {body.position, seek + body.velocity, neighbors};
    return seek + avoidance;
}

/// The tick: reads every mover into the inputs, begins the record, steers every mover and
/// moves it by 0.1 s.
struct Steer {
    void run(Frame &frame) {
        auto &movers = frame.movers;
        movers.kept_bodies.assign(movers.world.bodies().begin(), movers.world.bodies().end());
        movers.kept_handles.clear();
        for (std::size_t i = 0; i < movers.world.bodies().size(); ++i)
            movers.kept_handles.push_back(movers.world.handle(i));
        movers.kept_targets = movers.targets;
        movers.record.begin(movers.kept_handles,
                            movers.keep ? DiagnosticInputs::kept : DiagnosticInputs::dropped);
        for (std::size_t i = 0; i < movers.kept_bodies.size(); ++i)
            movers.world.body(movers.kept_handles[i]).acceleration = diagnose(movers, i);
        movers.world.step(0.1f);
        ++movers.ticks;
    }
};

/// The replay of the last tick's steering from what it kept: diagnoses every mover that the
/// choice now diagnoses and moves nothing.
struct ReplaySteering {
    int runs{};
    Record &record(Frame &frame) { return frame.movers.record; }
    void run(Frame &frame) {
        ++runs;
        for (std::size_t i = 0; i < frame.movers.kept_bodies.size(); ++i)
            if (frame.movers.record.diagnosed(frame.movers.kept_handles[i]))
                (void)diagnose(frame.movers, i);
    }
};

/// Five movers in a cross that head through its middle, so that each one sees others.
Movers crossing_movers() {
    Movers movers;
    movers.world.gravity = {};
    const kinetra::Vec2 starts[] = {{-6, 0}, {6, 0.5f}, {0, -6}, {0.5f, 6}, {-4, -4}};
    for (const auto start : starts) {
        kinetra::Body body;
        body.position = start;
        body.radius = 0.4f;
        movers.world.insert(body);
        movers.targets.push_back(start * -1.f);
    }
    return movers;
}

/// Whether `record` holds for each handle exactly what `full`, filled in the same tick under
/// every force and aid, holds under the choice of `record`: the forces when it records
/// forces, the aids when it aids the body, nothing otherwise.
void check_matches(const Record &record, const Record &full, const std::vector<BodyHandle> &handles) {
    for (const auto handle : handles) {
        CAPTURE(handle.slot);
        REQUIRE(full.forces(handle) != nullptr);
        REQUIRE(full.aids(handle) != nullptr);
        if (record.records_forces()) {
            REQUIRE(record.forces(handle) != nullptr);
            CHECK(*record.forces(handle) == *full.forces(handle));
        } else {
            CHECK(record.forces(handle) == nullptr);
        }
        if (record.aided(handle)) {
            REQUIRE(record.aids(handle) != nullptr);
            CHECK(*record.aids(handle) == *full.aids(handle));
        } else {
            CHECK(record.aids(handle) == nullptr);
        }
    }
}

/// Throws on every run, after it recorded the aids of the first body.
struct FailingReplay {
    Record &record(Frame &frame) { return frame.movers.record; }
    void run(Frame &frame) {
        auto &record = frame.movers.record;
        if (record.aided(frame.movers.kept_handles[0]))
            record.start_aids(frame.movers.kept_handles[0]);
        throw std::runtime_error("replay failed");
    }
};

/// A hook that writes the systems it saw run.
struct LogHook {
    std::vector<std::string> log;
    void before(std::size_t index) { log.push_back("before " + std::to_string(index)); }
    void after(std::size_t index) { log.push_back("after " + std::to_string(index)); }
};

const std::vector<BodyHandle> three{{0, 1}, {1, 1}, {2, 1}};

/// Whether a record of type `R` offers forces() for key `K`.
template <class R, class K>
concept ReadsForces = requires(const R &record, K key) { record.forces(key); };
/// Whether a record of type `R` offers set_forces() for key `K` and forces `F`.
template <class R, class K, class F>
concept WritesForces = requires(R &record, K key, F forces) { record.set_forces(key, forces); };
} // namespace

TEST_CASE("a diagnostic choice aids the bodies it names and compares only the selection that counts") {
    const BodyHandle a{0, 1}, b{1, 1};
    Choice choice;
    CHECK_FALSE(choice.aids(a));
    choice.aided = AidedBodies::selected;
    CHECK_FALSE(choice.aids(a));
    choice.selected = b;
    CHECK(choice.aids(b));
    CHECK_FALSE(choice.aids(a));
    CHECK(choice.aided_body() == b);
    choice.aided = AidedBodies::all;
    CHECK(choice.aids(a));
    CHECK(choice.aids(b));
    CHECK_FALSE(choice.aided_body());

    // Under none and all the selection does not count; under selected it does, and an empty
    // one differs from a body.
    CHECK(Choice{false, AidedBodies::all, a} == Choice{false, AidedBodies::all, b});
    CHECK(Choice{false, AidedBodies::none, a} == Choice{});
    CHECK(Choice{false, AidedBodies::selected, a} != Choice{false, AidedBodies::selected, b});
    CHECK(Choice{false, AidedBodies::selected, a} != Choice{false, AidedBodies::selected, std::nullopt});
    CHECK(Choice{true, AidedBodies::all, a} != Choice{false, AidedBodies::all, a});
    CHECK(Choice{false, AidedBodies::selected, a} != Choice{false, AidedBodies::all, a});
}

TEST_CASE("a fill records per body only what the choice names") {
    Record record;
    CHECK(record.current());
    CHECK_FALSE(record.replayable());
    CHECK(record.aids(three[0]) == nullptr);

    // Forces of every body, the aids of the selected one.
    record.choose({true, AidedBodies::selected, three[1]});
    CHECK_FALSE(record.current());
    record.begin(three, DiagnosticInputs::dropped);
    CHECK(record.current());
    CHECK(record.filled() == Choice{true, AidedBodies::selected, three[1]});
    for (std::size_t i = 0; i < three.size(); ++i) {
        CHECK(record.diagnosed(three[i]));
        record.set_forces(three[i], {{float(i), 0}, {}});
    }
    CHECK_FALSE(record.aided(three[0]));
    CHECK(record.aided(three[1]));
    record.start_aids(three[1]).neighbors = 2;
    for (std::size_t i = 0; i < three.size(); ++i) {
        REQUIRE(record.forces(three[i]) != nullptr);
        CHECK(record.forces(three[i])->seek.x == float(i));
    }
    CHECK(record.aids(three[0]) == nullptr);
    REQUIRE(record.aids(three[1]) != nullptr);
    CHECK(record.aids(three[1])->neighbors == 2);
    CHECK(record.aids(three[2]) == nullptr);
    // A body outside the fill, beyond its slots or in a slot it left free, has nothing.
    CHECK(record.forces({7, 1}) == nullptr);
    CHECK(record.aids({7, 1}) == nullptr);

    // Aids only: no body is diagnosed but the selected one.
    record.choose({false, AidedBodies::selected, three[2]});
    record.begin(three, DiagnosticInputs::dropped);
    CHECK_FALSE(record.diagnosed(three[0]));
    CHECK(record.diagnosed(three[2]));
    CHECK(record.forces(three[0]) == nullptr);
    CHECK(record.aids(three[1]) == nullptr);

    // A new fill starts every entry empty.
    record.choose({true, AidedBodies::all, std::nullopt});
    record.begin(three, DiagnosticInputs::dropped);
    for (const auto body : three) {
        CHECK(record.aided(body));
        CHECK(record.forces(body) == nullptr);
        CHECK(record.aids(body) == nullptr);
    }

    // A copy is a second record.
    record.set_forces(three[0], {{1, 1}, {}});
    Record copy = record;
    copy.set_forces(three[0], {{2, 2}, {}});
    CHECK(record.forces(three[0])->seek.x == 1);
    CHECK(copy.forces(three[0])->seek.x == 2);
}

TEST_CASE("switching off is current at once; switching on or another selection waits for a fill") {
    Record record;
    record.choose({false, AidedBodies::selected, three[0]});
    record.begin(three, DiagnosticInputs::kept);
    record.start_aids(three[0]);
    CHECK(record.current());
    CHECK_FALSE(record.needs_refill());

    // Another selection, no selection, forces on, or every body need a fill.
    record.select(three[1]);
    CHECK_FALSE(record.current());
    CHECK(record.needs_refill());
    record.select(std::nullopt);
    CHECK_FALSE(record.current());
    record.select(three[0]);
    CHECK(record.current());
    record.record_forces(true);
    CHECK(record.needs_refill());
    record.record_forces(false);
    CHECK(record.current());
    record.record_aids(AidedBodies::all);
    CHECK(record.needs_refill());
    // What the fill recorded stays until the refill.
    CHECK(record.aids(three[0]) != nullptr);

    record.restart();
    CHECK(record.current());
    CHECK(record.filled().aided == AidedBodies::all);
    // Under all the selection does not count.
    record.select(three[2]);
    CHECK(record.current());

    // Switching forces off drops them at once and is current.
    record.record_forces(true);
    record.restart();
    record.set_forces(three[1], {});
    record.start_aids(three[1]);
    record.record_forces(false);
    CHECK(record.current());
    CHECK(record.forces(three[1]) == nullptr);
    CHECK(record.aids(three[1]) != nullptr);
    // So does switching aids off, whatever was selected.
    record.record_aids(AidedBodies::none);
    CHECK(record.current());
    CHECK(record.aids(three[1]) == nullptr);
    CHECK(record.filled() == Choice{});
    // Switching back on needs a fill again.
    record.record_aids(AidedBodies::selected);
    CHECK(record.needs_refill());
}

TEST_CASE("a record is filled again only from kept inputs, until the bodies change") {
    Record record;
    record.choose({false, AidedBodies::selected, three[0]});
    // Not kept: the record stays the fill's, for the old choice, and cannot restart.
    record.begin(three, DiagnosticInputs::dropped);
    record.start_aids(three[0]);
    record.select(three[1]);
    CHECK_FALSE(record.current());
    CHECK_FALSE(record.replayable());
    CHECK_FALSE(record.needs_refill());
    CHECK_THROWS_AS(record.restart(), std::logic_error);
    CHECK(record.aids(three[0]) != nullptr);

    // Kept: restart begins again for the same bodies, under the choice now.
    record.begin(std::views::all(three) | std::views::take(2), DiagnosticInputs::kept);
    CHECK(record.replayable());
    record.select(three[0]);
    CHECK(record.needs_refill());
    record.restart();
    CHECK(record.current());
    CHECK(record.replayable());
    CHECK_NOTHROW(record.start_aids(three[0]));
    // The third body was not in the kept fill.
    record.select(three[2]);
    record.restart();
    CHECK_THROWS_AS(record.start_aids(three[2]), std::invalid_argument);

    // A kept fill of no bodies can be filled again too.
    record.begin(std::vector<BodyHandle>{}, DiagnosticInputs::kept);
    record.select(three[1]);
    CHECK(record.needs_refill());
    record.restart();
    CHECK(record.current());

    // forget() drops the entries and the kept bodies; the choice and filled() stay.
    record.begin(three, DiagnosticInputs::kept);
    record.start_aids(three[1]);
    record.forget();
    CHECK(record.aids(three[1]) == nullptr);
    CHECK_FALSE(record.replayable());
    record.select(three[0]);
    CHECK_FALSE(record.needs_refill());
    CHECK(record.filled().aided_body() == three[1]);
    CHECK_THROWS_AS(record.restart(), std::logic_error);
}

TEST_CASE("after the bodies change, a handle finds only the body of the last fill") {
    kinetra::World world;
    std::vector<BodyHandle> handles;
    for (int i = 0; i < 4; ++i)
        handles.push_back(world.insert(kinetra::Body{}));
    Record record;
    record.choose({true, AidedBodies::all, std::nullopt});
    const auto fill = [&] {
        std::vector<BodyHandle> live;
        for (std::size_t i = 0; i < world.bodies().size(); ++i)
            live.push_back(world.handle(i));
        record.begin(live, DiagnosticInputs::kept);
        for (const auto body : live) {
            record.set_forces(body, {{float(body.slot), float(body.generation)}, {}});
            record.start_aids(body).neighbors = int(body.slot);
        }
        return live;
    };
    fill();
    // Removing body 1 and inserting another reuses slot 1 with a later generation; the
    // last body moves to index 1 and keeps its handle.
    world.remove(handles[1]);
    record.forget();
    CHECK(record.forces(handles[3]) == nullptr);
    const BodyHandle later = world.insert(kinetra::Body{});
    REQUIRE(later.slot == handles[1].slot);
    REQUIRE(later.generation != handles[1].generation);
    fill();
    CHECK(record.forces(handles[1]) == nullptr);
    CHECK(record.aids(handles[1]) == nullptr);
    REQUIRE(record.forces(later) != nullptr);
    CHECK(record.forces(later)->seek.y == float(later.generation));
    for (const auto body : {handles[0], handles[2], handles[3]}) {
        REQUIRE(record.aids(body) != nullptr);
        CHECK(record.aids(body)->neighbors == int(body.slot));
    }

    // A forged handle and a slot beyond the fill find nothing; so does a stale one after a
    // refill for another choice.
    CHECK(record.aids({1, 99}) == nullptr);
    CHECK(record.aids({40, 1}) == nullptr);
    record.choose({false, AidedBodies::selected, handles[1]});
    record.restart();
    CHECK_THROWS_AS(record.start_aids(handles[1]), std::invalid_argument);

    // Fewer bodies: the removed ones find nothing.
    world.remove(handles[2]);
    world.remove(handles[3]);
    record.choose({true, AidedBodies::all, std::nullopt});
    fill();
    CHECK(record.forces(handles[2]) == nullptr);
    CHECK(record.forces(handles[3]) == nullptr);
    CHECK(record.forces(handles[0]) != nullptr);
    CHECK(record.forces(later) != nullptr);
}

TEST_CASE("an index names a body when the application keeps its forces in its own bodies") {
    using IndexRecord = kinetra::DiagnosticRecord<Aids, kinetra::NoForces, std::size_t>;
    static_assert(!IndexRecord::keeps_forces);
    static_assert(!ReadsForces<IndexRecord, std::size_t>);
    static_assert(!WritesForces<IndexRecord, std::size_t, kinetra::NoForces>);
    static_assert(ReadsForces<Record, BodyHandle>);
    static_assert(WritesForces<Record, BodyHandle, Forces>);
    static_assert(Record::keeps_forces);

    IndexRecord record;
    record.choose({true, AidedBodies::selected, std::size_t{2}});
    record.begin(std::views::iota(std::size_t{0}, std::size_t{4}), DiagnosticInputs::kept);
    // Forces chosen: every body is diagnosed, though the record holds none of them.
    CHECK(record.diagnosed(0));
    CHECK_FALSE(record.aided(0));
    CHECK(record.aided(2));
    record.start_aids(2).neighbors = 5;
    CHECK(record.aids(0) == nullptr);
    REQUIRE(record.aids(2) != nullptr);
    CHECK(record.aids(2)->neighbors == 5);
    CHECK(record.aids(4) == nullptr);
    // The choice of forces is still kept and compared.
    record.record_forces(false);
    CHECK(record.current());
    record.record_forces(true);
    CHECK(record.needs_refill());
    record.select(std::size_t{3});
    record.restart();
    CHECK(record.aids(2) == nullptr);
    CHECK(record.aided(3));
    CHECK(record.filled().forces);
}

TEST_CASE("a diagnostic record rejects invalid input and changes nothing") {
    Record record;
    record.choose({true, AidedBodies::selected, three[0]});
    record.begin(three, DiagnosticInputs::kept);
    record.start_aids(three[0]).neighbors = 1;
    record.set_forces(three[0], {{3, 0}, {}});

    CHECK_THROWS_AS(record.record_aids(static_cast<AidedBodies>(7)), std::invalid_argument);
    CHECK_THROWS_AS(record.choose({false, static_cast<AidedBodies>(7), three[1]}), std::invalid_argument);
    CHECK_THROWS_AS(record.begin(three, static_cast<DiagnosticInputs>(7)), std::invalid_argument);
    // Aids of a body that is not aided or not in the fill, forces of a body outside the fill.
    CHECK_THROWS_AS(record.start_aids(three[1]), std::invalid_argument);
    CHECK_THROWS_AS(record.start_aids({0, 2}), std::invalid_argument);
    CHECK_THROWS_AS(record.set_forces({9, 1}, {}), std::invalid_argument);
    CHECK(record.choice() == Choice{true, AidedBodies::selected, three[0]});
    CHECK(record.current());
    CHECK(record.replayable());
    CHECK(record.aids(three[0])->neighbors == 1);
    CHECK(record.forces(three[0])->seek.x == 3);

    // Forces of a fill that does not record them.
    record.choose({false, AidedBodies::all, std::nullopt});
    record.restart();
    CHECK_THROWS_AS(record.set_forces(three[0], {}), std::invalid_argument);
    CHECK(record.forces(three[0]) == nullptr);
}

TEST_CASE("a refill while paused gives bit for bit what a tick under the choice records") {
    for (const bool keep : {true, false}) {
        CAPTURE(keep);
        Movers paused = crossing_movers();
        paused.keep = keep;
        kinetra::Pipeline<Frame, Steer> tick;
        kinetra::RefillDiagnostics<ReplaySteering> refill;
        Frame frame{paused};
        for (int i = 0; i < 12; ++i) {
            tick.run(frame);
            refill.run(frame);
            CHECK_FALSE(refill.refilled());
        }
        // The reference records everything in the same last tick.
        Movers full = paused;
        full.record.choose({true, AidedBodies::all, std::nullopt});
        Frame full_frame{full};
        tick.run(frame);
        tick.run(full_frame);
        const auto handles = paused.kept_handles;
        REQUIRE(handles.size() == 5);
        const auto bodies = paused.world.bodies();
        const std::vector<kinetra::Body> before(bodies.begin(), bodies.end());

        // Paused: no tick runs, only the frame's refill, through choices made one by one.
        const std::vector<Choice> choices{
            {false, AidedBodies::selected, handles[0]}, {false, AidedBodies::selected, handles[3]},
            {true, AidedBodies::selected, handles[3]},  {true, AidedBodies::all, std::nullopt},
            {false, AidedBodies::all, handles[1]},      {false, AidedBodies::selected, std::nullopt},
            {true, AidedBodies::none, std::nullopt},    {false, AidedBodies::none, std::nullopt},
            {true, AidedBodies::selected, handles[1]},
        };
        int refills = 0;
        for (const auto &choice : choices) {
            CAPTURE(int(choice.aided));
            CAPTURE(choice.forces);
            paused.record.choose(choice);
            const bool due = paused.record.needs_refill();
            CHECK(due == (keep && !paused.record.current()));
            refill.run(frame);
            CHECK(refill.refilled() == due);
            if (refill.refilled())
                ++refills;
            if (keep) {
                CHECK(paused.record.current());
                check_matches(paused.record, full.record, handles);
            }
            // A second frame with the same choice refills nothing.
            refill.run(frame);
            CHECK_FALSE(refill.refilled());
        }
        CHECK(refills == (keep ? 7 : 0));
        CHECK(refill.replay().runs == refills);
        // Nothing moved, and no tick ran.
        CHECK(paused.ticks == 13);
        for (std::size_t i = 0; i < before.size(); ++i) {
            CHECK(paused.world.bodies()[i].position == before[i].position);
            CHECK(paused.world.bodies()[i].velocity == before[i].velocity);
            CHECK(paused.world.bodies()[i].acceleration == before[i].acceleration);
        }

        // Resumed, the run goes on exactly as the reference, which recorded everything.
        for (int i = 0; i < 5; ++i) {
            tick.run(frame);
            tick.run(full_frame);
        }
        for (std::size_t i = 0; i < before.size(); ++i)
            CHECK(paused.world.bodies()[i].position == full.world.bodies()[i].position);
    }
}

TEST_CASE("a refill that throws leaves the record forgotten") {
    Movers movers = crossing_movers();
    Frame frame{movers};
    Steer{}.run(frame);
    movers.record.choose({false, AidedBodies::all, std::nullopt});
    kinetra::RefillDiagnostics<FailingReplay> refill;
    CHECK_THROWS_AS(refill.run(frame), std::runtime_error);
    CHECK(refill.refilled());
    CHECK_FALSE(movers.record.replayable());
    CHECK_FALSE(movers.record.needs_refill());
    for (const auto handle : movers.kept_handles)
        CHECK(movers.record.aids(handle) == nullptr);
    // The next tick fills it again.
    Steer{}.run(frame);
    CHECK(movers.record.aids(movers.kept_handles[0]) != nullptr);
    CHECK_NOTHROW(refill.run(frame));
    CHECK_FALSE(refill.refilled());
}

TEST_CASE("a refill is a step of a pipeline, with a hook around it") {
    Movers movers = crossing_movers();
    Frame frame{movers};
    Steer{}.run(frame);
    kinetra::Pipeline<Frame, kinetra::RefillDiagnostics<ReplaySteering>> steps;
    LogHook hook;
    movers.record.choose({true, AidedBodies::selected, movers.kept_handles[2]});
    steps.run(frame, hook);
    CHECK(steps.system<0>().refilled());
    CHECK(steps.system<0>().replay().runs == 1);
    CHECK(hook.log == std::vector<std::string>{"before 0", "after 0"});
    REQUIRE(movers.record.aids(movers.kept_handles[2]) != nullptr);
    CHECK(movers.record.forces(movers.kept_handles[0]) != nullptr);
    steps.run(frame);
    CHECK_FALSE(steps.system<0>().refilled());
}
