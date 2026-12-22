#pragma once

#include <kinetra/runtime/bitmap_text.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::hud {
inline constexpr float text_scale = 1.5f;
inline constexpr float line_height = 20;
inline constexpr float margin = 10;
inline constexpr Color statistics_color{1, 1, 0};
inline constexpr Color error_color{1, 0.25f, 0.25f};
inline constexpr std::string_view cut_mark = "...";

constexpr float line_width(float width) {
    const float available = (width - 2 * margin) / text_scale;
    return available < 0 ? 0 : available;
}

constexpr float line_top(Vec2 viewport, int line) {
    return viewport.y - static_cast<float>(line) * line_height;
}

constexpr int lines_below(Vec2 viewport, float top) {
    const float space = (viewport.y - top) / line_height;
    return space < 1 ? 0 : static_cast<int>(space);
}

inline std::vector<std::string_view> wrap(std::string_view text, float max_width) {
    if (!(max_width > 0))
        throw std::invalid_argument("HUD text needs a positive line width");
    const auto trimmed = [](std::string_view part) {
        while (!part.empty() && part.back() == ' ')
            part.remove_suffix(1);
        return part;
    };
    std::vector<std::string_view> lines;
    while (!text.empty()) {
        std::size_t fits = fitting_prefix(text, max_width).size();
        std::string_view line;
        std::size_t used = fits;
        if (fits == text.size()) {
            line = trimmed(text);
        } else if (const auto space = text.rfind(' ', fits); space != std::string_view::npos) {
            line = trimmed(text.substr(0, space));
            used = space;
        }
        if (line.empty() && used != text.size()) {
            if (fits == 0)
                font::next_code_point(text, fits);
            line = text.substr(0, fits);
            used = fits;
        }
        if (!line.empty())
            lines.push_back(line);
        text.remove_prefix(used);
        while (!text.empty() && text.front() == ' ')
            text.remove_prefix(1);
    }
    return lines;
}

inline std::vector<std::string> error_lines(std::string_view message, float max_width, int max_lines) {
    const auto wrapped = wrap(message, max_width);
    const auto shown = std::min(wrapped.size(), static_cast<std::size_t>(std::max(0, max_lines)));
    std::vector<std::string> lines(wrapped.begin(), wrapped.begin() + static_cast<std::ptrdiff_t>(shown));
    if (shown < wrapped.size() && shown > 0) {
        auto &last = lines.back();
        const auto mark = fitting_prefix(cut_mark, max_width);
        last = std::string(fitting_prefix(last, max_width - text_width(mark))) + std::string(mark);
    }
    return lines;
}

inline void draw_line(Runtime &runtime, std::string_view text, int line, Color color) {
    draw_text(runtime, text, {margin, line_top(runtime.camera.viewport, line)}, text_scale, color);
}

inline int draw_error(Runtime &runtime, std::string_view message, int line, int max_lines) {
    runtime.renderer().require_screen("An error");
    const float width = line_width(runtime.camera.viewport.x);
    if (!(width > 0))
        return 0;
    const auto lines = error_lines(message, width, max_lines);
    const auto count = static_cast<int>(lines.size());
    for (int i = 0; i < count; ++i)
        draw_line(runtime, lines[static_cast<std::size_t>(i)], line + count - 1 - i, error_color);
    return count;
}
}
