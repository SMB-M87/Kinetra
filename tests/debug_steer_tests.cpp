// Contract tests for debug-row ids (include/kinetra/view/debug_menu.h) and for the system rows
// and swap records of include/kinetra/view/debug_steer.h.
#include <kinetra/simulation/log.h>
#include <kinetra/simulation/pipeline.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/debug_steer.h>

#include <doctest/doctest.h>

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

template <int Id> struct Counted {
    void run(std::array<int, 3> &runs) { ++runs[Id]; }
};
using ThreeSystems = kinetra::Pipeline<std::array<int, 3>, Counted<0>, Counted<1>, Counted<2>>;
/// The second system has no row: a setting is its switch. The third has a name of its own.
constexpr std::array<kinetra::SystemSwitch, 3> three_systems{
    {{"FIRST ONE", 0}, {"SECOND", 1, false}, {"THIRD", 2, true, "last"}}};

const kinetra::LogField *field(const kinetra::LogRecord &record, std::string_view key) {
    for (const auto &each : record.fields)
        if (each.key == key)
            return &each;
    return nullptr;
}

std::vector<std::string> keys(const kinetra::LogRecord &record) {
    std::vector<std::string> out;
    for (const auto &each : record.fields)
        out.push_back(each.key);
    return out;
}

} // namespace

TEST_CASE("debug ids are three or more lowercase parts joined by dots") {
    CHECK(kinetra::debug_id_valid("dotio.systems.move_enemies"));
    CHECK(kinetra::debug_id_valid("a.b.c.d2"));
    CHECK_FALSE(kinetra::debug_id_valid(""));
    CHECK_FALSE(kinetra::debug_id_valid("dotio.systems"));
    CHECK_FALSE(kinetra::debug_id_valid("dotio..move"));
    CHECK_FALSE(kinetra::debug_id_valid(".dotio.systems.move"));
    CHECK_FALSE(kinetra::debug_id_valid("dotio.systems.move."));
    CHECK_FALSE(kinetra::debug_id_valid("Dotio.systems.move"));
    CHECK_FALSE(kinetra::debug_id_valid("dotio.systems.move enemies"));
    CHECK_FALSE(kinetra::debug_id_valid("dotio.systems.move-enemies"));
}

TEST_CASE("debug_id_part makes an id part from a label") {
    CHECK(kinetra::debug_id_part("RESET PARAMETERS") == "reset_parameters");
    CHECK(kinetra::debug_id_part("UPS (1/s)") == "ups_1_s");
    CHECK(kinetra::debug_id_part("  Move -- Enemies  ") == "move_enemies");
    CHECK(kinetra::debug_id_part("A2B") == "a2b");
    CHECK(kinetra::debug_id_part("---").empty());
    CHECK(kinetra::debug_id_part("").empty());
    CHECK(kinetra::debug_id_valid("lab.section." + kinetra::debug_id_part("SINGLE TICK")));
}

TEST_CASE("duplicate_debug_ids names each repeated id once, and ignores rows without an id") {
    std::vector<kinetra::DebugEntry> rows{{.label = "A", .id = "lab.s.a"},
                                          {.label = "B", .id = "lab.s.b"},
                                          {.label = "C"},
                                          {.label = "D"},
                                          {.label = "A2", .id = "lab.s.a"},
                                          {.label = "A3", .id = "lab.s.a"},
                                          {.label = "B2", .id = "lab.s.b"}};
    CHECK(kinetra::duplicate_debug_ids(rows) == std::vector<std::string>{"lab.s.a", "lab.s.b"});
    rows.resize(4);
    CHECK(kinetra::duplicate_debug_ids(rows).empty());
    CHECK(kinetra::duplicate_debug_ids({}).empty());
}

TEST_CASE("a shared explain card is not a duplicate id") {
    const std::vector<kinetra::DebugEntry> rows{{.label = "A", .card = "lab.value.x", .id = "lab.s.a"},
                                                {.label = "B", .card = "lab.value.x", .id = "lab.s.b"}};
    CHECK(kinetra::duplicate_debug_ids(rows).empty());
}

TEST_CASE("find_debug_entry finds a row by id, and none for an empty or unknown id") {
    std::vector<kinetra::DebugEntry> rows{{.label = "NO ID"}, {.label = "B", .id = "lab.s.b"}};
    CHECK(kinetra::find_debug_entry(rows, "lab.s.b") == &rows[1]);
    CHECK(kinetra::find_debug_entry(rows, "lab.s.c") == nullptr);
    CHECK(kinetra::find_debug_entry(rows, "") == nullptr);
}

TEST_CASE("the systems rows switch a pipeline's systems, named by their table") {
    ThreeSystems pipeline;
    std::vector<kinetra::DebugEntry> rows;
    kinetra::add_system_rows(rows, pipeline, three_systems, "lab.systems");
    REQUIRE(rows.size() == 2);
    CHECK(kinetra::systems_section == "SYSTEMS");
    CHECK((rows[0].label == "FIRST ONE" && rows[1].label == "THIRD"));
    CHECK((rows[0].id == "lab.systems.first_one" && rows[1].id == "lab.systems.last"));
    for (const auto &row : rows)
        CHECK((row.kind == kinetra::DebugEntryKind::check && row.depth == 1 && row.active() &&
               kinetra::debug_id_valid(row.id)));
    CHECK(kinetra::systems_off(pipeline, three_systems).empty());
    CHECK(kinetra::systems_off_line({}).empty());

    rows[1].action();
    CHECK_FALSE(rows[1].active());
    std::array<int, 3> runs{};
    pipeline.run(runs);
    CHECK(runs == std::array<int, 3>{1, 1, 0});
    // A system without a row is still named when something switched it off, in tick order.
    pipeline.disable(1);
    const auto off = kinetra::systems_off(pipeline, three_systems);
    CHECK(off == std::vector<std::string_view>{"SECOND", "THIRD"});
    CHECK(kinetra::systems_off_line(off) == "systems off: SECOND, THIRD");

    kinetra::enable_systems(pipeline, three_systems);
    CHECK(pipeline.all_enabled());
}

TEST_CASE("without a prefix the systems rows have no id") {
    ThreeSystems pipeline;
    std::vector<kinetra::DebugEntry> rows;
    kinetra::add_system_rows(rows, pipeline, three_systems);
    for (const auto &row : rows)
        CHECK(row.id.empty());
}

TEST_CASE("a system is found and switched by its name") {
    CHECK(kinetra::system_name(three_systems[0]) == "first_one");
    CHECK(kinetra::system_name(three_systems[2]) == "last");
    CHECK(kinetra::system_index(three_systems, "second") == std::size_t{1});
    CHECK(kinetra::system_index(three_systems, "last") == std::size_t{2});
    // A system with a name of its own is not found by its label's part.
    CHECK_FALSE(kinetra::system_index(three_systems, "third"));

    ThreeSystems pipeline;
    CHECK(kinetra::switch_system(pipeline, three_systems, "second", false));
    CHECK_FALSE(pipeline.enabled(1));
    CHECK_FALSE(kinetra::switch_system(pipeline, three_systems, "fourth", false));
    CHECK(kinetra::systems_off(pipeline, three_systems) == std::vector<std::string_view>{"SECOND"});
    CHECK(kinetra::switch_system(pipeline, three_systems, "second", true));
    CHECK(pipeline.all_enabled());
}

TEST_CASE("a switch at tick N appears in the log at tick N with its old and new state") {
    ThreeSystems pipeline;
    kinetra::Log log(kinetra::LogLevel::info);
    auto &ring = log.add_sink<kinetra::RingLogSink>(16);
    std::vector<kinetra::DebugEntry> rows;
    kinetra::add_system_rows(rows, pipeline, three_systems, "lab.systems");
    kinetra::log_swaps(rows, log);

    std::array<int, 3> runs{};
    for (std::uint64_t tick = 0; tick < 10; ++tick) {
        log.set_time({.tick = tick, .frame = tick / 2});
        if (tick == 7)
            rows[0].action();
        pipeline.run(runs);
    }
    CHECK(runs == std::array<int, 3>{7, 10, 10});
    REQUIRE(ring.records().size() == 1);
    const auto &record = ring.records().front();
    CHECK(record.time.tick == 7);
    CHECK(record.time.frame == 3);
    CHECK(record.level == kinetra::LogLevel::info);
    CHECK(record.category == kinetra::swap_category);
    CHECK(record.message == "swap");
    CHECK(keys(record) == std::vector<std::string>{"id", "label", "op", "old", "new"});
    CHECK(field(record, "id")->value == kinetra::LogValue{std::string("lab.systems.first_one")});
    CHECK(field(record, "label")->value == kinetra::LogValue{std::string("FIRST ONE")});
    CHECK(field(record, "op")->value == kinetra::LogValue{std::string("action")});
    CHECK(field(record, "old")->value == kinetra::LogValue{true});
    CHECK(field(record, "new")->value == kinetra::LogValue{false});
}

TEST_CASE("set, increase and decrease are logged with the row's value before and after") {
    kinetra::Log log(kinetra::LogLevel::info);
    auto &ring = log.add_sink<kinetra::RingLogSink>(16);
    int count = 3;
    std::uint64_t rate = 60;
    std::vector<kinetra::DebugEntry> rows{
        kinetra::debug_count("COUNT", count, 0, 5),
        kinetra::debug_rate(
            "UPS", [&rate] { return rate; }, [&rate](std::uint64_t value) { rate = value; }, 1, 1000)};
    rows[0].id = "lab.sim.count";
    rows[1].id = "lab.sim.ups";
    kinetra::log_swaps(rows, log, "lab.swap");

    log.set_time({.tick = 4});
    rows[0].increase();
    rows[0].decrease();
    rows[1].set(5000);
    REQUIRE(ring.records().size() == 3);
    const auto &records = ring.records();
    CHECK(records[0].category == "lab.swap");
    CHECK(field(records[0], "op")->value == kinetra::LogValue{std::string("increase")});
    CHECK(field(records[0], "old")->value == kinetra::LogValue{std::string("3")});
    CHECK(field(records[0], "new")->value == kinetra::LogValue{std::string("4")});
    CHECK(field(records[1], "op")->value == kinetra::LogValue{std::string("decrease")});
    CHECK(field(records[1], "new")->value == kinetra::LogValue{std::string("3")});
    CHECK(keys(records[2]) == std::vector<std::string>{"id", "label", "op", "input", "old", "new"});
    CHECK(field(records[2], "id")->value == kinetra::LogValue{std::string("lab.sim.ups")});
    CHECK(field(records[2], "input")->value == kinetra::LogValue{std::uint64_t{5000}});
    CHECK(field(records[2], "old")->value == kinetra::LogValue{std::string("60")});
    // The new value is what the row shows after the call: the rate clamped to its maximum.
    CHECK(field(records[2], "new")->value == kinetra::LogValue{std::string("1000")});
    for (const auto &record : records)
        CHECK(record.time.tick == 4);
}

TEST_CASE("a button is logged without a state, and a heading not at all") {
    kinetra::Log log(kinetra::LogLevel::info);
    auto &ring = log.add_sink<kinetra::RingLogSink>(16);
    int resets = 0;
    kinetra::DebugFolds folds;
    std::vector<kinetra::DebugEntry> rows{folds.section("SIMULATION"),
                                          {.label = "RESET PARAMETERS",
                                           .action = [&resets] { ++resets; },
                                           .id = "lab.simulation.reset_parameters"}};
    kinetra::log_swaps(rows, log);
    rows[0].action();
    CHECK(folds.section_open("SIMULATION"));
    rows[1].action();
    CHECK(resets == 1);
    REQUIRE(ring.records().size() == 1);
    CHECK(keys(ring.records().front()) == std::vector<std::string>{"id", "label", "op"});
}

TEST_CASE("a call that throws writes no swap, and a log that is off only calls the row") {
    kinetra::Log log(kinetra::LogLevel::warn);
    auto &ring = log.add_sink<kinetra::RingLogSink>(16);
    int calls = 0;
    std::vector<kinetra::DebugEntry> rows{
        {.label = "THROWS", .action = [] { throw std::runtime_error("no"); }, .id = "lab.s.throws"},
        {.label = "COUNTS", .action = [&calls] { ++calls; }, .id = "lab.s.counts"}};
    kinetra::log_swaps(rows, log);
    CHECK_THROWS_AS(rows[0].action(), std::runtime_error);
    rows[1].action();
    CHECK(calls == 1);
    CHECK(ring.records().empty());

    log.set_level(kinetra::swap_category, kinetra::LogLevel::info);
    CHECK_THROWS_AS(rows[0].action(), std::runtime_error);
    CHECK(ring.records().empty());
    rows[1].action();
    CHECK(calls == 2);
    CHECK(ring.records().size() == 1);
}

TEST_CASE("rows without functions stay without them when wrapped") {
    kinetra::Log log;
    std::vector<kinetra::DebugEntry> rows{{.label = "SHOWS ONLY", .value = [] { return std::string("1"); }}};
    kinetra::log_swaps(rows, log);
    CHECK_FALSE(rows[0].action);
    CHECK_FALSE(rows[0].set);
    CHECK_FALSE(rows[0].increase);
    CHECK_FALSE(rows[0].decrease);
}
