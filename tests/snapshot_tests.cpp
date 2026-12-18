// Contract tests for kinetra::Fingerprint (include/kinetra/simulation/fingerprint.h) and the
// snapshot contract, its header, the fingerprinting hook and the fault dump
// (include/kinetra/simulation/snapshot.h).
#include <kinetra/simulation/exact_text.h>
#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/pipeline.h>
#include <kinetra/simulation/snapshot.h>

#include <doctest/doctest.h>

#include <bit>
#include <cstdint>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using kinetra::Fingerprint;
using kinetra::SnapshotHeader;

namespace {

/// A small state that keeps the contract: a seeded walk of a point.
class Walk {
  public:
    explicit Walk(std::uint32_t seed) : seed_(seed), state_(seed) {}

    void tick() {
        state_ = state_ * 1664525u + 1013904223u;
        position_.x += float(state_ % 7) - 3;
        position_.y += float(state_ % 5) - 2;
        ++ticks_;
    }
    std::uint64_t ticks() const { return ticks_; }

    std::uint64_t fingerprint() const {
        Fingerprint hash;
        hash.add(seed_);
        hash.add(state_);
        hash.add(position_);
        hash.add(ticks_);
        return hash.value();
    }
    void store(std::ostream &out) const {
        kinetra::write_snapshot_header(out, {"walk", 1, ticks_, fingerprint()});
        out << seed_ << ' ' << state_ << ' ' << ticks_ << ' ' << std::bit_cast<std::uint32_t>(position_.x)
            << ' ' << std::bit_cast<std::uint32_t>(position_.y) << '\n';
    }
    static Walk restored(std::istream &in) {
        const auto header = kinetra::read_snapshot_header(in, "walk");
        if (header.version != 1)
            throw std::runtime_error("unknown walk version");
        Walk walk(0);
        std::uint32_t x = 0, y = 0;
        in >> walk.seed_ >> walk.state_ >> walk.ticks_ >> x >> y;
        if (!in)
            throw std::runtime_error("truncated walk");
        walk.position_ = {std::bit_cast<float>(x), std::bit_cast<float>(y)};
        kinetra::check_restored(header, walk);
        return walk;
    }

  private:
    std::uint32_t seed_;
    std::uint32_t state_;
    kinetra::Vec2 position_{};
    std::uint64_t ticks_{};
};

static_assert(kinetra::Snapshot<Walk>);
static_assert(kinetra::Fingerprinted<Walk>);
static_assert(!kinetra::Snapshot<Fingerprint>);

/// A state that cannot move, restored behind a pointer.
struct Pinned {
    Pinned() = default;
    Pinned(const Pinned &) = delete;
    Pinned &operator=(const Pinned &) = delete;
    std::uint64_t fingerprint() const { return 0; }
    void store(std::ostream &) const {}
    static std::unique_ptr<Pinned> restored(std::istream &) { return std::make_unique<Pinned>(); }
};
static_assert(kinetra::Snapshot<Pinned>);
/// One whose restored() gives something else is no snapshot.
struct Elsewhere {
    std::uint64_t fingerprint() const { return 0; }
    void store(std::ostream &) const {}
    static int restored(std::istream &) { return 0; }
};
static_assert(!kinetra::Snapshot<Elsewhere>);

/// The context and systems of a pipeline over a Walk.
struct Context {
    Walk &walk;
};
struct Step {
    void run(Context &context) { context.walk.tick(); }
};
struct Nothing {
    void run(Context &) {}
};

} // namespace

TEST_CASE("Fingerprint is FNV-1a over eight little-endian bytes per value") {
    Fingerprint empty;
    CHECK(empty.value() == 0xcbf29ce484222325u);
    // FNV-1a of the eight bytes 01 00 00 00 00 00 00 00, computed by hand from the definition.
    std::uint64_t expected = 0xcbf29ce484222325u;
    for (int byte = 0; byte < 8; ++byte) {
        expected ^= byte == 0 ? 1u : 0u;
        expected *= 0x100000001b3u;
    }
    Fingerprint one;
    one.add(std::uint64_t{1});
    CHECK(one.value() == expected);
}

TEST_CASE("Fingerprint adds every whole number and truth value as its std::uint64_t") {
    const auto of = [](auto value) {
        Fingerprint hash;
        hash.add(value);
        return hash.value();
    };
    CHECK(of(7) == of(std::uint64_t{7}));
    CHECK(of(std::uint8_t{7}) == of(std::uint64_t{7}));
    CHECK(of(true) == of(std::uint64_t{1}));
    CHECK(of(-1) == of(~std::uint64_t{0}));
    CHECK(of(std::int16_t{-2}) == of(std::uint64_t{0} - 2));
    CHECK(of(1.0f) == of(std::uint64_t{0x3f800000u}));
    CHECK(of(1.0) == of(std::uint64_t{0x3ff0000000000000u}));
    CHECK(of(0.0f) != of(-0.0f));
    CHECK(of(0.0) != of(-0.0));
}

TEST_CASE("Fingerprint adds a vector as x then y, and text with its length") {
    Fingerprint vector, parts;
    vector.add(kinetra::Vec2{1.5f, -2});
    parts.add(1.5f);
    parts.add(-2.0f);
    CHECK(vector.value() == parts.value());

    Fingerprint ab_c, a_bc;
    ab_c.add(std::string_view("ab"));
    ab_c.add(std::string_view("c"));
    a_bc.add(std::string_view("a"));
    a_bc.add(std::string_view("bc"));
    CHECK(ab_c.value() != a_bc.value());
    Fingerprint empty_text;
    empty_text.add(std::string_view());
    CHECK(empty_text.value() != Fingerprint().value());
}

TEST_CASE("first_difference finds where two runs part") {
    const std::vector<std::uint64_t> one{1, 2, 3, 4}, same{1, 2, 3, 4}, other{1, 2, 9, 4}, shorter{1, 2};
    CHECK_FALSE(kinetra::first_difference(one, same).has_value());
    CHECK(kinetra::first_difference(one, other) == 2);
    CHECK(kinetra::first_difference(one, shorter) == 2);
    CHECK(kinetra::first_difference(shorter, one) == 2);
    CHECK_FALSE(kinetra::first_difference({}, {}).has_value());
    CHECK(kinetra::first_difference({}, one) == 0);
}

TEST_CASE("A snapshot header is one line that reads back as written") {
    const SnapshotHeader header{"i4sim", 3, 12345, 0x00ab'cdef'0123'4567u};
    std::stringstream stream;
    kinetra::write_snapshot_header(stream, header);
    stream << "rest\n";
    CHECK(stream.str() == "kinetra-snapshot 1 i4sim 3 tick 12345 fingerprint 00abcdef01234567\nrest\n");
    CHECK(kinetra::read_snapshot_header(stream, "i4sim") == header);
    std::string rest;
    std::getline(stream, rest);
    CHECK(rest == "rest");
}

TEST_CASE("A snapshot header refuses a bad kind on writing") {
    std::ostringstream out;
    for (const char *kind : {"", "Evo", "a b", "x/y", "line\n"}) {
        CAPTURE(kind);
        CHECK_THROWS_AS(kinetra::write_snapshot_header(out, {kind, 1, 0, 0}), std::invalid_argument);
    }
    CHECK(out.str().empty());
}

TEST_CASE("Reading a snapshot header refuses what is not one of its kind") {
    const auto read = [](const std::string &text) {
        std::istringstream in(text);
        return kinetra::read_snapshot_header(in, "evo");
    };
    CHECK(read("kinetra-snapshot 1 evo 2 tick 5 fingerprint 0000000000000001\n").version == 2);
    for (const char *text : {
             "",
             "\n",
             "kinetra-snapshot 1 dotio 2 tick 5 fingerprint 0000000000000001",
             "kinetra-snapshot 2 evo 2 tick 5 fingerprint 0000000000000001",
             "kinetra-snapshot 1 evo two tick 5 fingerprint 0000000000000001",
             "kinetra-snapshot 1 evo 2 tick -5 fingerprint 0000000000000001",
             "kinetra-snapshot 1 evo 2 tick 5 fingerprint 1",
             "kinetra-snapshot 1 evo 2 tick 5 fingerprint 000000000000000g",
             "kinetra-snapshot 1 evo 2 tock 5 fingerprint 0000000000000001",
             "kinetra-snapshot 1 evo 2 tick 5 fingerprint 0000000000000001 more",
             "kinetra-snapshot 1 evo 2 tick 5",
             "snapshot 1 evo 2 tick 5 fingerprint 0000000000000001",
         }) {
        CAPTURE(text);
        CHECK_THROWS_AS(read(text), std::runtime_error);
    }
}

TEST_CASE("A stored state restores and goes on with the same fingerprints") {
    Walk walk(42);
    for (int i = 0; i < 100; ++i)
        walk.tick();
    std::stringstream stored;
    walk.store(stored);
    auto restored = Walk::restored(stored);
    CHECK(restored.fingerprint() == walk.fingerprint());
    for (int i = 0; i < 100; ++i) {
        walk.tick();
        restored.tick();
        REQUIRE(restored.fingerprint() == walk.fingerprint());
    }
}

TEST_CASE("check_restored refuses a state that differs from the stored one") {
    Walk walk(1);
    std::string text;
    {
        std::ostringstream out;
        walk.store(out);
        text = out.str();
    }
    // The state's own line changed after the header: the fingerprint no longer matches.
    text.replace(text.find('\n') + 1, 1, "2");
    std::istringstream in(text);
    CHECK_THROWS_AS(Walk::restored(in), std::runtime_error);
}

TEST_CASE("FingerprintHook is off until switched on and changes nothing in the run") {
    Walk plain(5), hooked(5);
    Context plain_context{plain}, hooked_context{hooked};
    kinetra::Pipeline<Context, Step, Nothing> one, other;
    kinetra::FingerprintHook<Walk, 2> hook(hooked);
    CHECK_FALSE(hook.on());
    one.run(plain_context);
    other.run(hooked_context, hook);
    CHECK_FALSE(hook.tick().has_value());
    hook.on(true);
    std::vector<std::uint64_t> plain_trail, hooked_trail;
    for (int i = 0; i < 20; ++i) {
        one.run(plain_context);
        other.run(hooked_context, hook);
        plain_trail.push_back(plain.fingerprint());
        hooked_trail.push_back(*hook.tick());
        CHECK(hook.system(0) == hook.system(1));
    }
    CHECK_FALSE(kinetra::first_difference(plain_trail, hooked_trail).has_value());
}

TEST_CASE("FingerprintHook keeps only the systems that ran in the last run") {
    Walk walk(9);
    Context context{walk};
    kinetra::Pipeline<Context, Step, Nothing> pipeline;
    kinetra::FingerprintHook<Walk, 2> hook(walk);
    hook.on(true);
    pipeline.run(context, hook);
    CHECK(hook.system(1).has_value());
    pipeline.disable(1);
    pipeline.run(context, hook);
    CHECK(hook.system(0) == walk.fingerprint());
    CHECK_FALSE(hook.system(1).has_value());
    CHECK(hook.tick() == walk.fingerprint());
    pipeline.enable(1);
    pipeline.disable(0);
    const auto before = walk.fingerprint();
    pipeline.run(context, hook);
    CHECK_FALSE(hook.system(0).has_value());
    CHECK(hook.tick() == before);
    pipeline.disable(1);
    pipeline.run(context, hook);
    CHECK_FALSE(hook.tick().has_value());
    CHECK_FALSE(hook.system(1).has_value());
    pipeline.enable(0);
    pipeline.enable(1);
    hook.on(false);
    pipeline.run(context, hook);
    CHECK_FALSE(hook.tick().has_value());
    CHECK_THROWS_AS(hook.system(2), std::out_of_range);
    CHECK_THROWS_AS(hook.after(2), std::out_of_range);
}

TEST_CASE("write_fault leaves the ring, the error and the state that restores") {
    kinetra::Log log(kinetra::LogLevel::trace);
    auto &ring = log.add_sink<kinetra::RingLogSink>(2);
    Walk walk(3);
    for (std::uint64_t tick = 0; tick < 5; ++tick) {
        log.set_time({tick, 0});
        log.info("test.walk", "step");
        walk.tick();
    }
    std::ostringstream records, snapshot;
    kinetra::write_fault("boom \"quoted\"", {5, 0}, ring, walk, records, snapshot);
    CHECK(records.str() == kinetra::to_json_line(ring.records()[0]) + "\n" +
                               kinetra::to_json_line(ring.records()[1]) + "\n" +
                               R"({"tick":5,"frame":0,"level":"error","category":"simulation.fault",)"
                               R"("message":"boom \"quoted\"","fields":{}})"
                               "\n");
    std::istringstream in(snapshot.str());
    CHECK(Walk::restored(in).fingerprint() == walk.fingerprint());
}

TEST_CASE("Exact text reads back to the same bits") {
    for (const float value : {0.0f, -0.0f, 1.5f, -3.25e-30f, std::numeric_limits<float>::infinity(),
                              std::numeric_limits<float>::denorm_min()}) {
        CAPTURE(value);
        const auto text = kinetra::float_text(value);
        CHECK(text.size() == 16);
        CHECK(std::bit_cast<std::uint32_t>(kinetra::float_of(text, "value")) ==
              std::bit_cast<std::uint32_t>(value));
    }
    for (const double value : {0.0, -0.0, 0.1, -1e300, std::numeric_limits<double>::quiet_NaN()}) {
        const auto text = kinetra::double_text(value);
        CHECK(std::bit_cast<std::uint64_t>(kinetra::double_of(text, "value")) ==
              std::bit_cast<std::uint64_t>(value));
    }
    CHECK(kinetra::hex_text(0x1fu) == "000000000000001f");
    CHECK(kinetra::point_text({1, -2}) == kinetra::float_text(1) + " " + kinetra::float_text(-2));
    CHECK(kinetra::number_of<int>("-42", "number") == -42);
    CHECK(kinetra::number_of<std::uint64_t>("ff", "number", 16) == 255u);
    CHECK(kinetra::flag_of("1"));
    CHECK_FALSE(kinetra::flag_of("0"));
    CHECK(kinetra::flag_text(true) == " 1");
    CHECK(kinetra::flag_text(false) == " 0");
}

TEST_CASE("Exact text refuses what it did not write, naming what was read") {
    CHECK_THROWS_WITH_AS(kinetra::number_of<int>("", "count"), doctest::Contains("count"),
                         std::runtime_error);
    CHECK_THROWS_AS(kinetra::number_of<int>("12x", "count"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::number_of<std::uint8_t>("256", "count"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::number_of<unsigned>("-1", "count"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::float_of("3f800000", "x"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::float_of("000000013f800000", "x"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::float_of("000000003f80000g", "x"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::double_of("3ff", "x"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::flag_of("2"), std::runtime_error);
    CHECK_THROWS_AS(kinetra::flag_of(""), std::runtime_error);
}

// Tests written by the tester session of SMB-M87/Kinetra#472, from the contract in the
// headers' summaries and issue #426, not from the implementation.

namespace {

/// Settings an application keeps outside the state, passed to restored().
struct Settings {
    int scale{};
};
/// A state that needs Settings to restore.
struct Scaled {
    std::uint64_t fingerprint() const { return 0; }
    void store(std::ostream &) const {}
    static Scaled restored(std::istream &, const Settings &) { return {}; }
};
static_assert(kinetra::Snapshot<Scaled, Settings>);
static_assert(!kinetra::Snapshot<Scaled>);
/// A state whose store() changes it keeps no contract: a store must leave the run as it was.
struct StoresMutably {
    std::uint64_t fingerprint() const { return 0; }
    void store(std::ostream &) {}
    static StoresMutably restored(std::istream &) { return {}; }
};
static_assert(!kinetra::Snapshot<StoresMutably>);
/// A fingerprint of fewer than 64 bits is no Fingerprinted.
struct NarrowHash {
    std::uint32_t fingerprint() const { return 0; }
};
static_assert(!kinetra::Fingerprinted<NarrowHash>);

/// A state whose store() writes part of itself and then throws.
struct BreaksOnStore {
    void store(std::ostream &out) const {
        out << "partial";
        throw std::logic_error("store failed");
    }
};

} // namespace

TEST_CASE("Fingerprint matches FNV-1a values computed outside the engine") {
    // Computed with Python's struct.pack('<Q') and the FNV-1a 64 definition, so a change of
    // byte order, prime, offset basis or of how a type widens shows here.
    Fingerprint wide;
    wide.add(std::uint64_t{0x0123456789abcdefu});
    CHECK(wide.value() == 0x37eb3f3347761c55u);

    Fingerprint mixed;
    mixed.add(-1);
    mixed.add(true);
    mixed.add(1.5f);
    mixed.add(-2.0);
    CHECK(mixed.value() == 0xa9a65d52c12d03c1u);

    Fingerprint text;
    text.add(std::string_view("abc"));
    CHECK(text.value() == 0x7ab247c6c0f88186u);

    Fingerprint vector;
    vector.add(kinetra::Vec2{0.25f, -4.0f});
    CHECK(vector.value() == 0x7b1691bd0222c79bu);
}

TEST_CASE("first_difference reports a difference inside the shorter run, not its length") {
    const std::vector<std::uint64_t> shorter{1, 9}, longer{1, 2, 3}, first{7, 2, 3};
    CHECK(kinetra::first_difference(shorter, longer) == 1);
    CHECK(kinetra::first_difference(longer, shorter) == 1);
    CHECK(kinetra::first_difference(first, longer) == 0);
}

TEST_CASE("A snapshot header keeps the largest numbers and every character a kind may hold") {
    const SnapshotHeader header{"az_09-.x", std::numeric_limits<std::uint32_t>::max(),
                                std::numeric_limits<std::uint64_t>::max(), ~std::uint64_t{0}};
    std::stringstream stream;
    kinetra::write_snapshot_header(stream, header);
    CHECK(stream.str() ==
          "kinetra-snapshot 1 az_09-.x 4294967295 tick 18446744073709551615 fingerprint ffffffffffffffff\n");
    CHECK(kinetra::read_snapshot_header(stream, "az_09-.x") == header);
}

TEST_CASE("Reading a snapshot header refuses a version or tick one past its range") {
    const auto read = [](const std::string &text) {
        std::istringstream in(text);
        return kinetra::read_snapshot_header(in, "evo");
    };
    CHECK_THROWS_AS(read("kinetra-snapshot 1 evo 4294967296 tick 5 fingerprint 0000000000000001\n"),
                    std::runtime_error);
    CHECK_THROWS_AS(read("kinetra-snapshot 1 evo 2 tick 18446744073709551616 fingerprint 0000000000000001\n"),
                    std::runtime_error);
    CHECK_THROWS_AS(read("kinetra-snapshot 1 evo 2 tick 5 fingerprint 00000000000000001\n"),
                    std::runtime_error);
}

TEST_CASE("FingerprintHook keeps the fingerprint after each system, not one per tick") {
    Walk walk(11), twin(11);
    Context context{walk};
    kinetra::Pipeline<Context, Step, Step> pipeline;
    kinetra::FingerprintHook<Walk, 2> hook(walk);
    hook.on(true);
    pipeline.run(context, hook);
    twin.tick();
    CHECK(hook.system(0) == twin.fingerprint());
    twin.tick();
    CHECK(hook.system(1) == twin.fingerprint());
    CHECK(hook.tick() == twin.fingerprint());
    CHECK(hook.system(0) != hook.system(1));
}

TEST_CASE("Switching FingerprintHook on again forgets the last run") {
    Walk walk(4);
    Context context{walk};
    kinetra::Pipeline<Context, Step, Nothing> pipeline;
    kinetra::FingerprintHook<Walk, 2> hook(walk);
    hook.on(true);
    pipeline.run(context, hook);
    REQUIRE(hook.tick().has_value());
    hook.on(true);
    CHECK_FALSE(hook.tick().has_value());
    CHECK_FALSE(hook.system(0).has_value());
    CHECK_THROWS_AS(hook.before(2), std::out_of_range);
}

TEST_CASE("Store, restore and run on gives every system's fingerprints of the run that went on") {
    Walk walk(77);
    Context context{walk};
    kinetra::Pipeline<Context, Step, Step> pipeline;
    for (int i = 0; i < 30; ++i)
        pipeline.run(context);
    std::stringstream stored;
    walk.store(stored);
    auto restored = Walk::restored(stored);
    Context restored_context{restored};
    kinetra::Pipeline<Context, Step, Step> restored_pipeline;
    kinetra::FingerprintHook<Walk, 2> hook(walk), restored_hook(restored);
    hook.on(true);
    restored_hook.on(true);
    for (int i = 0; i < 30; ++i) {
        pipeline.run(context, hook);
        restored_pipeline.run(restored_context, restored_hook);
        REQUIRE(hook.system(0) == restored_hook.system(0));
        REQUIRE(hook.system(1) == restored_hook.system(1));
    }
}

TEST_CASE("write_fault with an empty ring writes the error record alone") {
    const kinetra::RingLogSink ring(4);
    const Walk walk(2);
    std::ostringstream records, snapshot;
    kinetra::write_fault("no records", {7, 3}, ring, walk, records, snapshot);
    CHECK(records.str() == R"({"tick":7,"frame":3,"level":"error","category":"simulation.fault",)"
                           R"("message":"no records","fields":{}})"
                           "\n");
    std::istringstream in(snapshot.str());
    CHECK(Walk::restored(in).fingerprint() == walk.fingerprint());
}

TEST_CASE("write_fault keeps a fault message with a line break on one line") {
    const kinetra::RingLogSink ring(4);
    const Walk walk(2);
    std::ostringstream records, snapshot;
    kinetra::write_fault("first\nsecond", {1, 0}, ring, walk, records, snapshot);
    const std::string text = records.str();
    CHECK(text.find('\n') == text.size() - 1);
    CHECK(text.find(R"(first\nsecond)") != std::string::npos);
}

TEST_CASE("write_fault writes the log before a store that throws, and lets the throw through") {
    const kinetra::RingLogSink ring(4);
    std::ostringstream records, snapshot;
    CHECK_THROWS_AS(kinetra::write_fault("boom", {2, 0}, ring, BreaksOnStore{}, records, snapshot),
                    std::logic_error);
    CHECK(records.str().find(R"("category":"simulation.fault")") != std::string::npos);
    CHECK(snapshot.str() == "partial");
}

TEST_CASE("Exact text keeps quiet NaN payloads and signs bit for bit") {
    // Quiet NaNs only: WebAssembly may quiet a signaling NaN that passes through a value.
    for (const std::uint32_t bits : {0x7fc00abcu, 0xffc00000u, 0xff800000u, 0x80000001u}) {
        CAPTURE(bits);
        const auto text = kinetra::float_text(std::bit_cast<float>(bits));
        CHECK(std::bit_cast<std::uint32_t>(kinetra::float_of(text, "value")) == bits);
    }
    for (const std::uint64_t bits : {0xfff8000000000001u, 0x7ff8000000000abcu, 0x8000000000000000u}) {
        CAPTURE(bits);
        const auto text = kinetra::double_text(std::bit_cast<double>(bits));
        CHECK(std::bit_cast<std::uint64_t>(kinetra::double_of(text, "value")) == bits);
    }
    CHECK(kinetra::float_text(-1.0f) == "00000000bf800000");
    CHECK(kinetra::double_text(-1.0) == "bff0000000000000");
}
