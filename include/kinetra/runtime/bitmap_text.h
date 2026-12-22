#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/font.h>

#include <algorithm>
#include <array>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace kinetra {

using Glyph = std::array<unsigned char, 7>;

constexpr Glyph glyph(char c) {
    constexpr std::array<Glyph, 26> letters{
        {{14, 17, 17, 31, 17, 17, 17}, {30, 17, 17, 30, 17, 17, 30}, {14, 17, 16, 16, 16, 17, 14},
         {30, 17, 17, 17, 17, 17, 30}, {31, 16, 16, 30, 16, 16, 31}, {31, 16, 16, 30, 16, 16, 16},
         {14, 17, 16, 23, 17, 17, 15}, {17, 17, 17, 31, 17, 17, 17}, {14, 4, 4, 4, 4, 4, 14},
         {7, 2, 2, 2, 18, 18, 12},     {17, 18, 20, 24, 20, 18, 17}, {16, 16, 16, 16, 16, 16, 31},
         {17, 27, 21, 21, 17, 17, 17}, {17, 25, 21, 19, 17, 17, 17}, {14, 17, 17, 17, 17, 17, 14},
         {30, 17, 17, 30, 16, 16, 16}, {14, 17, 17, 17, 21, 18, 13}, {30, 17, 17, 30, 20, 18, 17},
         {15, 16, 16, 14, 1, 1, 30},   {31, 4, 4, 4, 4, 4, 4},       {17, 17, 17, 17, 17, 17, 14},
         {17, 17, 17, 17, 17, 10, 4},  {17, 17, 17, 21, 21, 21, 10}, {17, 17, 10, 4, 10, 17, 17},
         {17, 17, 10, 4, 4, 4, 4},     {31, 1, 2, 4, 8, 16, 31}}};
    constexpr std::array<Glyph, 10> digits{{{14, 17, 19, 21, 25, 17, 14},
                                            {4, 12, 4, 4, 4, 4, 14},
                                            {14, 17, 1, 2, 4, 8, 31},
                                            {30, 1, 1, 14, 1, 1, 30},
                                            {2, 6, 10, 18, 31, 2, 2},
                                            {31, 16, 16, 30, 1, 1, 30},
                                            {14, 16, 16, 30, 17, 17, 14},
                                            {31, 1, 2, 4, 8, 8, 8},
                                            {14, 17, 17, 14, 17, 17, 14},
                                            {14, 17, 17, 15, 1, 1, 14}}};
    if (c >= 'A' && c <= 'Z')
        return letters[static_cast<std::size_t>(c - 'A')];
    if (c >= 'a' && c <= 'z')
        return letters[static_cast<std::size_t>(c - 'a')];
    if (c >= '0' && c <= '9')
        return digits[static_cast<std::size_t>(c - '0')];
    switch (c) {
    case '/':
        return {1, 1, 2, 4, 8, 16, 16};
    case '+':
        return {0, 4, 4, 31, 4, 4, 0};
    case '[':
        return {14, 8, 8, 8, 8, 8, 14};
    case ']':
        return {14, 2, 2, 2, 2, 2, 14};
    case ':':
        return {0, 4, 4, 0, 4, 4, 0};
    case '-':
        return {0, 0, 0, 31, 0, 0, 0};
    case '_':
        return {0, 0, 0, 0, 0, 0, 31};
    case '.':
        return {0, 0, 0, 0, 0, 0, 4};
    case ',':
        return {0, 0, 0, 0, 0, 4, 8};
    case '*':
        return {0, 4, 21, 14, 21, 4, 0};
    case '{':
        return {6, 8, 8, 16, 8, 8, 6};
    case '}':
        return {12, 2, 2, 1, 2, 2, 12};
    case '(':
        return {2, 4, 8, 8, 8, 4, 2};
    case ')':
        return {8, 4, 2, 2, 2, 4, 8};
    case '\'':
        return {4, 4, 8, 0, 0, 0, 0};
    case '"':
        return {10, 10, 0, 0, 0, 0, 0};
    case ';':
        return {0, 4, 4, 0, 4, 4, 8};
    case '?':
        return {14, 17, 1, 2, 4, 0, 4};
    case '!':
        return {4, 4, 4, 4, 4, 0, 4};
    case '|':
        return {4, 4, 4, 4, 4, 4, 4};
    case '#':
        return {10, 10, 31, 10, 31, 10, 10};
    case '$':
        return {4, 15, 20, 14, 5, 30, 4};
    case '%':
        return {24, 25, 2, 4, 8, 19, 3};
    case '&':
        return {12, 18, 20, 8, 21, 18, 13};
    case '<':
        return {2, 4, 8, 16, 8, 4, 2};
    case '>':
        return {8, 4, 2, 1, 2, 4, 8};
    case '=':
        return {0, 0, 31, 0, 31, 0, 0};
    case '@':
        return {14, 17, 1, 13, 21, 21, 14};
    case '\\':
        return {16, 16, 8, 4, 2, 1, 1};
    case '^':
        return {4, 10, 17, 0, 0, 0, 0};
    case '`':
        return {8, 8, 4, 0, 0, 0, 0};
    case '~':
        return {0, 0, 8, 21, 2, 0, 0};
    default:
        return {};
    }
}

constexpr float bitmap_text_width(std::string_view text) {
    return text.empty() ? 0 : static_cast<float>(text.size()) * 6 - 1;
}

inline void draw_glyph(Runtime &runtime, const Glyph &rows, Vec2 origin, float scale, Color color) {
    for (int y = 0; y < 7; ++y)
        for (int x = 0; x < 5; ++x)
            if (rows[static_cast<std::size_t>(y)] & (1 << (4 - x))) {
                const Vec2 center = origin + Vec2{(static_cast<float>(x) + 0.5f) * scale,
                                                  (static_cast<float>(y) + 0.5f) * scale};
                runtime.renderer().box(runtime.camera.screen_to_world(center),
                                       Vec2{scale / 2, scale / 2} / runtime.camera.pixels_per_unit, 0, color);
            }
}

inline void draw_bitmap_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color) {
    if (runtime.renderer().in_scene())
        throw std::logic_error("Text belongs on the screen, after the scene");
    for (std::size_t column = 0; column < text.size(); ++column)
        draw_glyph(runtime, glyph(text[column]), origin + Vec2{static_cast<float>(column * 6) * scale, 0},
                   scale, color);
}

struct TextEffects {
    Color outline{0, 0, 0, 0};
    float outline_width{0.5f};
    Color shadow{0, 0, 0, 0};
    Vec2 shadow_offset{0.5f, 0.5f};
};

namespace detail {
inline std::vector<GlyphQuad> glyph_quads(const Camera2D &camera, std::string_view text, Vec2 origin,
                                          float scale) {
    std::vector<GlyphQuad> quads;
    quads.reserve(text.size());
    const float atlas = font::pixels_per_atlas_pixel * scale, unit = font::pixels_per_unit * scale;
    const float baseline = origin.y + font::cap_height * scale;
    float pen = origin.x;
    char32_t previous = 0;
    for (std::size_t at = 0; at < text.size();) {
        const FontGlyph &character = font::glyph(font::next_code_point(text, at));
        if (previous)
            pen += static_cast<float>(font::kerning(previous, character.code)) * unit;
        if (character.width) {
            const Vec2 top_left{pen + character.left * atlas, baseline + character.top * atlas};
            const Vec2 size =
                Vec2{static_cast<float>(character.width), static_cast<float>(character.height)} * atlas;
            const Vec2 texel{static_cast<float>(character.x), static_cast<float>(character.y)};
            quads.push_back(
                {camera.screen_to_world(top_left), camera.screen_to_world(top_left + size), texel,
                 texel + Vec2{static_cast<float>(character.width), static_cast<float>(character.height)}});
        }
        pen += static_cast<float>(character.advance) * unit;
        previous = character.code;
    }
    return quads;
}
}

inline void draw_text(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,
                      const TextEffects &effects = {}) {
    auto &renderer = runtime.renderer();
    if (!renderer.text_available()) {
        draw_bitmap_text(runtime, text, origin, scale, color);
        return;
    }
    const float outline = effects.outline.a > 0
                              ? std::min(effects.outline_width / font::pixels_per_atlas_pixel,
                                         static_cast<float>(detail::font_spread))
                              : 0.f;
    if (effects.shadow.a > 0)
        renderer.glyphs(
            detail::glyph_quads(runtime.camera, text, origin + effects.shadow_offset * scale, scale),
            effects.shadow, {effects.shadow, outline});
    renderer.glyphs(detail::glyph_quads(runtime.camera, text, origin, scale), color,
                    {effects.outline, outline});
}

inline float drawn_text_width(Runtime &runtime, std::string_view text) {
    return runtime.renderer().text_available() ? text_width(text) : bitmap_text_width(text);
}

}
