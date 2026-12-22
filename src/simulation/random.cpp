#include <kinetra/simulation/random.h>

#include <algorithm>
#include <cstddef>
#include <locale>
#include <sstream>

namespace kinetra {
namespace {

constexpr std::size_t word_count = std::mt19937::state_size;
constexpr std::size_t shift = std::mt19937::shift_size;
constexpr std::uint32_t upper_bit = 0x80000000U;
constexpr std::uint32_t lower_bits = 0x7fffffffU;
constexpr auto twist_matrix = static_cast<std::uint32_t>(std::mt19937::xor_mask);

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

std::uint32_t untwisted(std::uint32_t added) {
    const bool odd = (added & upper_bit) != 0;
    return ((odd ? added ^ twist_matrix : added) << 1U) | (odd ? 1U : 0U);
}

EngineWords previous_batch(const EngineWords &batch) {
    EngineWords old{};
    const auto take = [&old](std::size_t k, std::uint32_t added) {
        const std::uint32_t y = untwisted(added);
        old[k] |= y & upper_bit;
        if (k + 1 < word_count)
            old[k + 1] |= y & lower_bits;
    };
    for (std::size_t k = word_count - shift; k < word_count; ++k)
        take(k, batch[k] ^ batch[k + shift - word_count]);
    for (std::size_t k = 0; k < word_count - shift; ++k)
        take(k, batch[k] ^ old[k + shift]);
    return old;
}

std::optional<std::uint32_t> seed_of(const EngineWords &last) {
    constexpr auto multiplier = static_cast<std::uint32_t>(std::mt19937::initialization_multiplier);
    for (std::uint32_t i = 2; i < word_count; ++i)
        if (last[i] != multiplier * (last[i - 1] ^ (last[i - 1] >> 30U)) + i)
            return std::nullopt;
    std::uint32_t inverse = multiplier;
    for (int i = 0; i < 4; ++i)
        inverse *= 2U - multiplier * inverse;
    const std::uint32_t mixed = (last[1] - 1U) * inverse;
    const std::uint32_t seed = mixed ^ (mixed >> 30U);
    return ((seed ^ last.front()) & upper_bit) == 0 ? std::optional(seed) : std::nullopt;
}

bool draw_alike(const EngineWords &one, const EngineWords &other) {
    return ((one.front() ^ other.front()) & upper_bit) == 0 &&
           std::equal(one.begin() + 1, one.end(), other.begin() + 1);
}

bool draws_only_zero(const EngineWords &last) {
    return (last.front() & upper_bit) == 0 &&
           std::all_of(last.begin() + 1, last.end(), [](std::uint32_t word) { return word == 0; });
}

}

EngineWords last_words(const std::mt19937 &engine) {
    EngineWords last = previous_batch(next_words(engine));
    last.front() |= untwisted(last.back() ^ last[shift - 1]) & lower_bits;
    last.front() = seed_of(last).value_or(last.front());
    return last;
}

EngineWords next_words(const std::mt19937 &engine) {
    std::mt19937 copy = engine;
    EngineWords words{};
    for (auto &word : words)
        word = untempered(static_cast<std::uint32_t>(copy()));
    return words;
}

std::optional<std::mt19937> engine_after(const EngineWords &last) {
    if (draws_only_zero(last))
        return std::nullopt;
    std::stringstream text;
    text.imbue(std::locale::classic());
    for (const auto word : last)
        text << word << ' ';
    text << word_count;
    std::mt19937 engine;
    text >> engine;
    if (next_words(engine) == last)
        engine.discard(word_count);
    if (!text || !draw_alike(previous_batch(next_words(engine)), last))
        throw std::logic_error("This standard library reads a random engine in an unknown form");
    return engine;
}

std::optional<std::mt19937> engine_before(const EngineWords &next) {
    auto engine = engine_after(previous_batch(next));
    if (engine && next_words(*engine) != next)
        return std::nullopt;
    return engine;
}

}
