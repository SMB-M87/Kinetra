#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/state_text.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <locale>
#include <optional>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace kinetra;

namespace {

constexpr std::uint32_t upper_bit = 0x80000000U;
constexpr std::uint32_t lower_bits = 0x7fffffffU;

std::mt19937 engine_drawn(std::uint32_t seed, int drawn) {
    std::mt19937 engine(seed);
    for (int i = 0; i < drawn; ++i)
        static_cast<void>(engine());
    return engine;
}

std::uint64_t fingerprint_of(const EngineWords &words) {
    Fingerprint fingerprint;
    for (const auto word : words)
        fingerprint.add(word);
    return fingerprint.value();
}

bool draw_alike(std::mt19937 one, std::mt19937 other) {
    for (int i = 0; i < 2000; ++i)
        if (one() != other())
            return false;
    return true;
}

std::string stored(const std::mt19937 &engine) {
    std::ostringstream out;
    {
        StateWriter writer(out);
        store_state(writer, "random", engine);
    }
    return out.str();
}

std::string stored_line(const EngineWords &words) {
    std::string line = "random " + std::to_string(words.size());
    for (const auto word : words)
        line += ' ' + std::to_string(word);
    return line + '\n';
}

bool restores(const std::string &text, std::mt19937 &engine) {
    std::istringstream in(text);
    StateReader reader(in);
    try {
        restore_state(reader, "random", engine);
    } catch (const std::runtime_error &) {
        return false;
    }
    return true;
}

bool refused_unchanged(const EngineWords &next) {
    std::mt19937 engine = engine_drawn(5, 10);
    const std::mt19937 before = engine;
    return !engine_before(next) && !restores(stored_line(next), engine) && engine == before;
}

void check_both_forms(std::uint32_t seed, int drawn) {
    CAPTURE(seed);
    CAPTURE(drawn);
    const std::mt19937 original = engine_drawn(seed, drawn);
    const EngineWords last = last_words(original);
    const EngineWords next = next_words(original);
    CHECK(original == engine_drawn(seed, drawn));

    const auto after = engine_after(last);
    REQUIRE(after.has_value());
    CHECK(last_words(*after) == last);
    CHECK(next_words(*after) == next);
    CHECK(draw_alike(*after, original));

    const auto before = engine_before(next);
    REQUIRE(before.has_value());
    CHECK(next_words(*before) == next);
    CHECK(draw_alike(*before, original));

    const std::string text = stored(original);
    CHECK(text == stored_line(next));
    std::mt19937 restored(99);
    REQUIRE(restores(text, restored));
    CHECK(stored(restored) == text);
    CHECK(draw_alike(restored, original));
}

class Grouped : public std::numpunct<char> {
  protected:
    char do_thousands_sep() const override { return '.'; }
    std::string do_grouping() const override { return "\3"; }
};

class GlobalLocale {
  public:
    explicit GlobalLocale(const std::locale &locale) : previous_(std::locale::global(locale)) {}
    ~GlobalLocale() { std::locale::global(previous_); }
    GlobalLocale(const GlobalLocale &) = delete;
    GlobalLocale &operator=(const GlobalLocale &) = delete;

  private:
    std::locale previous_;
};

}

TEST_CASE("an engine's words are the same on every standard library") {
    const EngineWords seeded_last = last_words(engine_drawn(7, 0));
    CHECK(seeded_last.front() == 7);
    CHECK(seeded_last.back() == 1352272845);
    CHECK(fingerprint_of(seeded_last) == 0x18d79a89ec9d70bf);
    const EngineWords seeded_next = next_words(engine_drawn(7, 0));
    CHECK(seeded_next.front() == 2022286329);
    CHECK(seeded_next.back() == 4033246365);
    CHECK(fingerprint_of(seeded_next) == 0xebf23c94272b8e1c);

    const EngineWords drawn_last = last_words(engine_drawn(7, 1000));
    CHECK(drawn_last.front() == 689561528);
    CHECK(drawn_last.back() == 427276584);
    CHECK(fingerprint_of(drawn_last) == 0x92baf35f05c95521);
    const EngineWords drawn_next = next_words(engine_drawn(7, 1000));
    CHECK(drawn_next.front() == 3853497283);
    CHECK(drawn_next.back() == 4071044092);
    CHECK(fingerprint_of(drawn_next) == 0xaee07714befa2b68);
}

TEST_CASE("an engine read back from its last or next words draws on alike") {
    for (const std::uint32_t seed : {0U, 7U, 4294967295U})
        for (const int drawn : {0, 1, 227, 396, 397, 623, 624, 625, 1000, 1247, 1248})
            check_both_forms(seed, drawn);
}

TEST_CASE("the last words are the next words of the engine 624 draws earlier") {
    for (const int drawn : {0, 1, 300, 624, 1000}) {
        CAPTURE(drawn);
        const EngineWords next = next_words(engine_drawn(7, drawn));
        const EngineWords last = last_words(engine_drawn(7, drawn + static_cast<int>(next.size())));
        CHECK(last == next);
    }
}

TEST_CASE("an engine that has not drawn keeps its seed through its last words") {
    const std::mt19937 fresh(7);
    const auto read = engine_after(last_words(fresh));
    REQUIRE(read.has_value());
    CHECK(*read == fresh);
}

TEST_CASE("the oldest of the last words keeps the bits no draw uses") {
    EngineWords last = last_words(engine_drawn(7, 1000));
    const EngineWords next = next_words(engine_drawn(7, 1000));
    last.front() ^= lower_bits;
    const auto engine = engine_after(last);
    REQUIRE(engine.has_value());
    CHECK(last_words(*engine) == last);
    CHECK(next_words(*engine) == next);
}

TEST_CASE("next words no engine draws are refused and leave the engine as it was") {
    EngineWords ones{};
    ones.fill(1);
    CHECK(refused_unchanged(ones));
    CHECK(engine_after(ones).has_value());

    const EngineWords drawn = next_words(engine_drawn(7, 1000));
    REQUIRE_FALSE(refused_unchanged(drawn));
    for (const std::uint32_t bit : {0U, 15U, 30U}) {
        CAPTURE(bit);
        EngineWords flipped = drawn;
        flipped.front() ^= 1U << bit;
        CHECK(refused_unchanged(flipped));
    }
}

TEST_CASE("an engine that would only ever draw zero is refused in both forms") {
    EngineWords words{};
    CHECK(refused_unchanged(words));
    CHECK_FALSE(engine_after(words).has_value());
    words.front() = lower_bits;
    CHECK_FALSE(engine_after(words).has_value());
    words.front() = upper_bit;
    CHECK(engine_after(words).has_value());
    words.front() = 0;
    words.back() = 1;
    CHECK(engine_after(words).has_value());
}

TEST_CASE("an engine's words do not follow a locale that groups digits") {
    const EngineWords last = last_words(engine_drawn(7, 1000));
    const GlobalLocale grouped(std::locale(std::locale::classic(), new Grouped));
    std::ostringstream number;
    number << 1000;
    REQUIRE(number.str() == "1.000");
    CHECK(last_words(engine_drawn(7, 1000)) == last);
    for (const int drawn : {0, 1000}) {
        const auto after = engine_after(last_words(engine_drawn(7, drawn)));
        const auto before = engine_before(next_words(engine_drawn(7, drawn)));
        REQUIRE(after.has_value());
        REQUIRE(before.has_value());
        CHECK(draw_alike(*after, engine_drawn(7, drawn)));
        CHECK(draw_alike(*before, engine_drawn(7, drawn)));
    }
}
