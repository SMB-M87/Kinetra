#include "kinetra/network/mqtt_topic.h"

#include <cstdint>

namespace kinetra::mqtt {

namespace {

struct Sequence {
    std::size_t bytes{};
    std::uint32_t lead_bits{};
    std::uint32_t lowest{};
};

Sequence sequence_of(std::uint8_t lead) {
    if (lead < 0x80)
        return {1, lead, 1};
    if ((lead & 0xe0) == 0xc0)
        return {2, lead & 0x1fu, 0x80};
    if ((lead & 0xf0) == 0xe0)
        return {3, lead & 0x0fu, 0x800};
    if ((lead & 0xf8) == 0xf0)
        return {4, lead & 0x07u, 0x10000};
    return {};
}

bool code_point_valid(std::uint32_t code, std::uint32_t lowest) {
    const bool surrogate = code >= 0xd800 && code <= 0xdfff;
    return code >= lowest && code <= 0x10ffff && !surrogate;
}

class Levels {
  public:
    explicit Levels(std::string_view text) : rest_(text) {}

    bool finished() const { return finished_; }
    std::string_view next() {
        const auto slash = rest_.find('/');
        const auto level = rest_.substr(0, slash);
        if (slash == std::string_view::npos)
            finished_ = true;
        else
            rest_.remove_prefix(slash + 1);
        return level;
    }

  private:
    std::string_view rest_;
    bool finished_{};
};

}

bool text_valid(std::string_view text) {
    if (text.size() > max_string_bytes)
        return false;
    while (!text.empty()) {
        const auto sequence = sequence_of(static_cast<std::uint8_t>(text.front()));
        if (sequence.bytes == 0 || sequence.bytes > text.size())
            return false;
        auto code = sequence.lead_bits;
        for (const char c : text.substr(1, sequence.bytes - 1)) {
            const auto byte = static_cast<std::uint8_t>(c);
            if ((byte & 0xc0) != 0x80)
                return false;
            code = code << 6 | (byte & 0x3fu);
        }
        if (!code_point_valid(code, sequence.lowest))
            return false;
        text.remove_prefix(sequence.bytes);
    }
    return true;
}

bool topic_name_valid(std::string_view name) {
    return !name.empty() && name.find_first_of("+#") == std::string_view::npos && text_valid(name);
}

bool topic_filter_valid(std::string_view filter) {
    if (filter.empty() || !text_valid(filter))
        return false;
    for (Levels levels(filter); !levels.finished();) {
        const auto level = levels.next();
        if (level.size() > 1 && level.find_first_of("+#") != std::string_view::npos)
            return false;
        if (level == "#" && !levels.finished())
            return false;
    }
    return true;
}

bool topic_matches(std::string_view filter, std::string_view name) {
    if (!topic_filter_valid(filter) || !topic_name_valid(name))
        return false;
    if (name.front() == '$' && (filter.front() == '+' || filter.front() == '#'))
        return false;
    Levels wanted(filter);
    Levels given(name);
    while (!wanted.finished()) {
        const auto level = wanted.next();
        if (level == "#")
            return true;
        if (given.finished())
            return false;
        const auto part = given.next();
        if (level != "+" && level != part)
            return false;
    }
    return given.finished();
}

}
