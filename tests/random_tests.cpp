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
#include <vector>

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

std::uint32_t word_after(std::uint32_t oldest, std::uint32_t second, std::uint32_t middle) {
    const std::uint32_t joined = (oldest & upper_bit) | (second & lower_bits);
    return middle ^ (joined >> 1U) ^ ((joined & 1U) != 0 ? 0x9908b0dfU : 0U);
}

void extend(std::vector<std::uint32_t> &sequence, std::size_t size) {
    while (sequence.size() < size) {
        const std::size_t oldest = sequence.size() - 624;
        sequence.push_back(word_after(sequence[oldest], sequence[oldest + 1], sequence[oldest + 397]));
    }
}

std::vector<std::uint32_t> standard_sequence(std::uint32_t seed, std::size_t size) {
    std::vector<std::uint32_t> sequence{seed};
    for (std::uint32_t i = 1; i < 624; ++i) {
        const std::uint32_t before = sequence.back();
        sequence.push_back(1812433253U * (before ^ (before >> 30U)) + i);
    }
    extend(sequence, size);
    return sequence;
}

EngineWords words_from(const std::vector<std::uint32_t> &sequence, std::size_t start) {
    EngineWords words{};
    for (std::size_t i = 0; i < words.size(); ++i)
        words[i] = sequence.at(start + i);
    return words;
}

EngineWords words_following(const EngineWords &last) {
    std::vector<std::uint32_t> sequence(last.begin(), last.end());
    extend(sequence, 2 * last.size());
    return words_from(sequence, last.size());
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

TEST_CASE("the bits of the oldest last word that no draw uses do not change the engine") {
    const EngineWords drawn = last_words(engine_drawn(7, 1000));
    const EngineWords next = next_words(engine_drawn(7, 1000));
    EngineWords last = drawn;
    last.front() ^= lower_bits;
    const auto engine = engine_after(last);
    REQUIRE(engine.has_value());
    CHECK(last_words(*engine) == drawn);
    CHECK(next_words(*engine) == next);
}

TEST_CASE("last words that only differ from a seed's by their top bit keep their own draws") {
    EngineWords last = last_words(engine_drawn(7, 0));
    last.front() ^= upper_bit;
    const auto engine = engine_after(last);
    REQUIRE(engine.has_value());
    const EngineWords next = next_words(*engine);
    CHECK(next != next_words(engine_drawn(7, 0)));
    const auto again = engine_after(last_words(*engine));
    REQUIRE(again.has_value());
    CHECK(next_words(*again) == next);
}

TEST_CASE("last words one top bit away from any seed's draw on by the recurrence, not as the seed") {
    for (const std::uint32_t seed : {0U, 1U, 5489U, upper_bit, 4294967295U}) {
        CAPTURE(seed);
        EngineWords last = last_words(engine_drawn(seed, 0));
        REQUIRE(last.front() == seed);
        last.front() ^= upper_bit;
        const auto engine = engine_after(last);
        REQUIRE(engine.has_value());
        CHECK(next_words(*engine) == words_following(last));
        const EngineWords read = last_words(*engine);
        CHECK((read.front() & upper_bit) == (last.front() & upper_bit));
        CHECK(std::equal(read.begin() + 1, read.end(), last.begin() + 1));
    }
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

TEST_CASE("an engine's words are those of the recurrence the C++ standard defines") {
    for (const std::uint32_t seed : {0U, 1U, 5489U, 4294967295U}) {
        const auto sequence = standard_sequence(seed, 1900 + 2 * EngineWords{}.size());
        for (const int drawn : {0, 1, 2, 227, 228, 622, 623, 624, 625, 1247, 1248, 1249, 1900}) {
            CAPTURE(seed);
            CAPTURE(drawn);
            const auto start = static_cast<std::size_t>(drawn);
            const std::mt19937 engine = engine_drawn(seed, drawn);
            CHECK(last_words(engine) == words_from(sequence, start));
            CHECK(next_words(engine) == words_from(sequence, start + EngineWords{}.size()));
        }
    }
}

TEST_CASE("an engine handed on through both forms still draws the standard's 10000th value") {
    std::mt19937 engine;
    std::uint32_t value = 0;
    for (int draw = 1; draw <= 10000; ++draw) {
        value = static_cast<std::uint32_t>(engine());
        if (draw % 101 != 0)
            continue;
        CAPTURE(draw);
        const auto handed_on =
            draw % 2 == 0 ? engine_after(last_words(engine)) : engine_before(next_words(engine));
        REQUIRE(handed_on.has_value());
        engine = *handed_on;
    }
    CHECK(value == 4123659995U);
}

TEST_CASE("any last words that are not all zero give the engine that draws on from them") {
    std::vector<EngineWords> cases;
    for (const std::uint32_t fill : {1U, upper_bit, lower_bits, 0xaaaaaaaaU, 0xffffffffU}) {
        EngineWords words{};
        words.fill(fill);
        cases.push_back(words);
    }
    for (const std::size_t place : {1U, 2U, 396U, 397U, 622U, 623U})
        for (const std::uint32_t word : {1U, upper_bit}) {
            EngineWords words{};
            words[place] = word;
            cases.push_back(words);
        }
    EngineWords only_top_bit{};
    only_top_bit.front() = upper_bit;
    cases.push_back(only_top_bit);
    for (std::size_t i = 0; i < cases.size(); ++i) {
        CAPTURE(i);
        const auto engine = engine_after(cases[i]);
        REQUIRE(engine.has_value());
        const EngineWords last = last_words(*engine);
        CHECK(((last.front() ^ cases[i].front()) & upper_bit) == 0);
        CHECK(std::equal(last.begin() + 1, last.end(), cases[i].begin() + 1));
        const EngineWords next = words_following(cases[i]);
        CHECK(next_words(*engine) == next);
        const auto again = engine_before(next);
        REQUIRE(again.has_value());
        CHECK(next_words(*again) == next);
    }
}

TEST_CASE("next words are refused for each bit that breaks the recurrence and for no other") {
    const EngineWords drawn = next_words(engine_drawn(7, 1000));
    const auto flipped = [&drawn](std::size_t place, std::uint32_t bit) {
        EngineWords words = drawn;
        words[place] ^= 1U << bit;
        return words;
    };
    const auto accepted_exactly = [](const EngineWords &words) {
        const auto engine = engine_before(words);
        return engine.has_value() && next_words(*engine) == words;
    };
    for (std::uint32_t bit = 0; bit < 32; ++bit) {
        CAPTURE(bit);
        CHECK(engine_before(flipped(0, bit)).has_value() == (bit == 31));
        CHECK(engine_before(flipped(396, bit)).has_value() == (bit == 30));
        CHECK(engine_before(flipped(623, bit)).has_value() == (bit == 30));
    }
    for (const std::size_t place : {1U, 226U, 227U, 395U, 397U, 622U})
        for (const std::uint32_t bit : {0U, 31U}) {
            CAPTURE(place);
            CAPTURE(bit);
            CHECK(accepted_exactly(flipped(place, bit)));
        }
}

TEST_CASE("a stored engine with a word too large or a word too few or too many leaves the engine as it was") {
    const std::mt19937 before = engine_drawn(5, 10);
    const EngineWords words = next_words(engine_drawn(7, 1000));
    const auto line_of = [&words](std::size_t count, std::uint64_t added) {
        std::string line = "random " + std::to_string(count);
        for (std::size_t i = 0; i < count; ++i)
            line += ' ' + std::to_string(words[i % words.size()] + (i + 1 == words.size() ? added : 0U));
        return line + '\n';
    };
    std::mt19937 engine = before;
    for (const std::string &text :
         {line_of(624, std::uint64_t{1} << 32U), line_of(623, 0), line_of(625, 0)}) {
        CHECK_FALSE(restores(text, engine));
        CHECK(engine == before);
    }
    CHECK(restores(line_of(624, 0), engine));
    CHECK(next_words(engine) == words);
}

TEST_CASE("engines stored one after the other are each read back in their place") {
    std::ostringstream out;
    {
        StateWriter writer(out);
        store_state(writer, "first", engine_drawn(1, 0));
        store_state(writer, "second", engine_drawn(2, 700));
        writer.line("after") << 42;
    }
    std::istringstream in(out.str());
    StateReader reader(in);
    std::mt19937 first;
    std::mt19937 second;
    restore_state(reader, "first", first);
    restore_state(reader, "second", second);
    CHECK(reader.line("after").value<int>() == 42);
    reader.end_line();
    CHECK(draw_alike(first, engine_drawn(1, 0)));
    CHECK(draw_alike(second, engine_drawn(2, 700)));
}

TEST_CASE("a stored engine that lacks a last word of zero is refused") {
    EngineWords words = next_words(engine_drawn(7, 1000));
    words[396] ^= words[623];
    words[623] = 0;
    const std::string line = stored_line(words);
    std::mt19937 engine;
    REQUIRE(restores(line, engine));
    CHECK(next_words(engine) == words);

    std::string shortened = line.substr(0, line.size() - std::string(" 0\n").size()) + '\n';
    shortened.replace(0, std::string("random 624").size(), "random 623");
    std::mt19937 kept = engine_drawn(5, 10);
    CHECK_FALSE(restores(shortened, kept));
    CHECK(kept == engine_drawn(5, 10));
}
