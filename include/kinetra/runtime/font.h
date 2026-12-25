#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string_view>

namespace kinetra {

struct FontGlyph {
    char32_t code;
    std::int16_t advance;
    std::int16_t left, top;
    std::uint16_t width, height, x, y;
};

struct KerningPair {
    char32_t left, right;
    std::int16_t adjust;
};

namespace detail {
#include <kinetra/runtime/detail/font_metrics.inc>
}

namespace font {
inline constexpr float cap_height = 7;
inline constexpr float pixels_per_unit = cap_height / static_cast<float>(detail::font_cap_height);
inline constexpr float pixels_per_atlas_pixel = pixels_per_unit *
                                                static_cast<float>(detail::font_units_per_em) /
                                                static_cast<float>(detail::font_em_pixels);
inline constexpr float descent = cap_height - static_cast<float>(detail::font_descender) * pixels_per_unit;
inline constexpr char32_t replacement = U'?';

constexpr char32_t next_code_point(std::string_view text, std::size_t &at) {
    constexpr char32_t invalid = 0xFFFD;
    const auto byte = [&](std::size_t i) { return static_cast<unsigned char>(text[i]); };
    const unsigned char lead = byte(at);
    if (lead < 0x80) {
        ++at;
        return lead;
    }
    std::size_t length = 0;
    char32_t value = 0, minimum = 0;
    if ((lead & 0xE0) == 0xC0) {
        length = 2, value = lead & 0x1Fu, minimum = 0x80;
    } else if ((lead & 0xF0) == 0xE0) {
        length = 3, value = lead & 0x0Fu, minimum = 0x800;
    } else if ((lead & 0xF8) == 0xF0) {
        length = 4, value = lead & 0x07u, minimum = 0x10000;
    } else {
        ++at;
        return invalid;
    }
    if (text.size() - at < length) {
        ++at;
        return invalid;
    }
    for (std::size_t i = 1; i < length; ++i) {
        if ((byte(at + i) & 0xC0) != 0x80) {
            ++at;
            return invalid;
        }
        value = (value << 6) | (byte(at + i) & 0x3Fu);
    }
    if (value < minimum || value > 0x10FFFF || (value >= 0xD800 && value <= 0xDFFF)) {
        ++at;
        return invalid;
    }
    at += length;
    return value;
}

constexpr const FontGlyph &glyph(char32_t code) {
    const auto find = [](char32_t wanted) {
        std::size_t low = 0, high = std::size(detail::font_glyphs);
        while (low < high) {
            const std::size_t middle = (low + high) / 2;
            if (detail::font_glyphs[middle].code < wanted)
                low = middle + 1;
            else
                high = middle;
        }
        return low < std::size(detail::font_glyphs) && detail::font_glyphs[low].code == wanted
                   ? low
                   : std::size(detail::font_glyphs);
    };
    const std::size_t found = find(code);
    return detail::font_glyphs[found < std::size(detail::font_glyphs) ? found : find(replacement)];
}

constexpr int kerning(char32_t left, char32_t right) {
    std::size_t low = 0, high = std::size(detail::font_kerning);
    while (low < high) {
        const std::size_t middle = (low + high) / 2;
        const auto &pair = detail::font_kerning[middle];
        if (pair.left < left || (pair.left == left && pair.right < right))
            low = middle + 1;
        else
            high = middle;
    }
    return low < std::size(detail::font_kerning) && detail::font_kerning[low].left == left &&
                   detail::font_kerning[low].right == right
               ? detail::font_kerning[low].adjust
               : 0;
}
}

constexpr float text_width(std::string_view text) {
    int units = 0;
    char32_t previous = 0;
    for (std::size_t at = 0; at < text.size();) {
        const char32_t code = font::glyph(font::next_code_point(text, at)).code;
        if (previous)
            units += font::kerning(previous, code);
        units += font::glyph(code).advance;
        previous = code;
    }
    return static_cast<float>(units) * font::pixels_per_unit;
}

constexpr std::string_view fitting_prefix(std::string_view text, float max_width) {
    int units = 0;
    char32_t previous = 0;
    std::size_t fits = 0;
    for (std::size_t at = 0; at < text.size();) {
        const char32_t code = font::glyph(font::next_code_point(text, at)).code;
        units += (previous ? font::kerning(previous, code) : 0) + font::glyph(code).advance;
        if (static_cast<float>(units) * font::pixels_per_unit > max_width)
            break;
        fits = at;
        previous = code;
    }
    return text.substr(0, fits);
}

}
