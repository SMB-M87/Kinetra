#pragma once

#include <kinetra/view/accessibility.h>
#include <kinetra/view/input.h>

#include <array>
#include <cstddef>

namespace kinetra::ui {

enum class TextRole {
    body,
    small,
    heading,
    title,
};
inline constexpr std::size_t text_role_count = 4;

enum class FontStyle {
    ui,
    pixel,
};

enum class Icon {
    fold_closed,
    fold_open,
    check_off,
    check_on,
    radio_off,
    radio_on,
    close,
    help,
    gear,
    pause,
    play,
    step,
};
inline constexpr std::size_t icon_count = 12;

using IconBitmap = std::array<unsigned char, 7>;

struct Palette {
    Color surface{}, title_bar{};
    Color border{}, rule{};
    Color band{}, section{};
    Color text{}, bright{}, dim{};
    Color accent{}, value{}, on{};
    Color button{};
    Color warning{}, danger{};
    std::array<Color, 8> categories{};
};

struct Metrics {
    float corner_radius{0};
    float border_width{1};
    float padding{6};
    float gap{4};
    float row_height{14};
    Color shadow{0, 0, 0, 0};
    Vec2 shadow_offset{0, 0};
    float shadow_blur{0};
};

struct Motion {
    float shake_scale{1};
    bool flashes{true};
    float transition_scale{1};
    float particle_scale{1};
};

inline constexpr Motion calm_motion{0, false, 0, 0};

struct TextStyle {
    float size{1};
    Color color{};
};

struct Theme {
    Palette colors{};
    Metrics metrics{};
    std::array<TextStyle, text_role_count> text{};
    FontStyle font{FontStyle::ui};
    std::array<IconBitmap, icon_count> icons{};
    Motion motion{};

    constexpr const TextStyle &style(TextRole role) const { return text[static_cast<std::size_t>(role)]; }
    constexpr const IconBitmap &icon(Icon which) const { return icons[static_cast<std::size_t>(which)]; }
};

constexpr Theme default_theme() {
    Theme theme;
    auto &c = theme.colors;
    c.surface = {0.067f, 0.082f, 0.118f, 0.96f};
    c.title_bar = {0.094f, 0.114f, 0.161f};
    c.border = {0.165f, 0.204f, 0.275f};
    c.rule = {0.118f, 0.145f, 0.196f};
    c.band = {0.122f, 0.180f, 0.263f};
    c.section = {0.082f, 0.102f, 0.145f};
    c.text = {0.80f, 0.84f, 0.90f};
    c.bright = {0.95f, 0.97f, 1};
    c.dim = {0.50f, 0.56f, 0.64f};
    c.accent = {0.42f, 0.66f, 0.92f};
    c.value = {0.62f, 0.80f, 0.95f};
    c.on = {0.45f, 0.80f, 0.62f};
    c.button = {0.102f, 0.129f, 0.180f};
    c.warning = {1, 0.78f, 0.25f};
    c.danger = {1, 0.38f, 0.33f};
    c.categories = {{{0.90f, 0.62f, 0.00f},
                     {0.34f, 0.71f, 0.91f},
                     {0.00f, 0.62f, 0.45f},
                     {0.94f, 0.89f, 0.26f},
                     {0.00f, 0.45f, 0.70f},
                     {0.84f, 0.37f, 0.00f},
                     {0.80f, 0.47f, 0.65f},
                     {0.60f, 1.00f, 1.00f}}};
    auto &m = theme.metrics;
    m.corner_radius = 3;
    m.border_width = 1;
    m.padding = 7;
    m.gap = 4;
    m.row_height = 15;
    m.shadow = {0, 0, 0, 0.45f};
    m.shadow_offset = {0, 2};
    m.shadow_blur = 8;
    theme.text = {{{1, c.text}, {0.85f, c.dim}, {1.1f, c.bright}, {2, c.bright}}};
    theme.icons = {{{0, 8, 12, 14, 12, 8, 0},
                    {0, 0, 31, 14, 4, 0, 0},
                    {0, 31, 17, 17, 17, 31, 0},
                    {0, 31, 31, 31, 31, 31, 0},
                    {0, 14, 17, 17, 17, 14, 0},
                    {0, 14, 31, 31, 31, 14, 0},
                    {0, 17, 10, 4, 10, 17, 0},
                    {14, 17, 1, 2, 4, 0, 4},
                    {0, 21, 14, 27, 14, 21, 0},
                    {0, 27, 27, 27, 27, 27, 0},
                    {16, 24, 28, 30, 28, 24, 16},
                    {0, 17, 25, 29, 25, 17, 0}}};
    return theme;
}

constexpr Theme theme_for(const Accessibility &settings, Theme theme = default_theme()) {
    if (settings.calm)
        theme.motion = calm_motion;
    return theme;
}

}
