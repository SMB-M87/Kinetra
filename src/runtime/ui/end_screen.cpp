#include <kinetra/runtime/ui/end_screen.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/motion.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string_view>
#include <vector>

namespace kinetra::ui {
namespace {
float line_height(const Frame &frame, TextRole role) {
    return (text_height(frame.theme(), role) + frame.theme().metrics.gap) * frame.scale();
}

float drawn_width(const Frame &frame, TextRole role, std::string_view text) {
    const float width = frame.runtime() ? drawn_text_width(*frame.runtime(), frame.theme(), role, text)
                                        : text_width(frame.theme(), role, text);
    return width * frame.scale();
}

float card_padding(const Frame &frame) {
    return 2 * frame.theme().metrics.padding * frame.scale();
}

float part_gap(const Frame &frame) {
    return 2 * frame.theme().metrics.gap * frame.scale();
}

float wrap_width(const Frame &frame, float width) {
    return frame.scale() > 0 ? std::max(0.f, width) / frame.scale() : 0.f;
}

std::vector<std::string> wrapped(const Frame &frame, TextRole role, std::string_view text, float width) {
    return wrap_text(frame.theme(), role, text, wrap_width(frame, width));
}

float plot_height(const Frame &frame) {
    return 4 * frame.theme().metrics.row_height * frame.scale();
}

float view_width(const Frame &frame, const EndView &view, float width) {
    const float share = std::isfinite(view.share) ? std::clamp(view.share, 0.f, 1.f) : 0.f;
    return share * std::max(0.f, width - part_gap(frame));
}

float view_height(const EndView &view, float width) {
    return std::isfinite(view.aspect) && view.aspect > 0 ? width / view.aspect : 0.f;
}

float series_height(const Frame &frame, const EndSeries &series, float width, bool narrow) {
    const float label = line_height(frame, TextRole::small);
    if (!series.view)
        return label + plot_height(frame);
    if (narrow)
        return label + view_height(*series.view, width) + part_gap(frame) + label + plot_height(frame);
    return label +
           std::max(plot_height(frame), view_height(*series.view, view_width(frame, *series.view, width)));
}

struct SeriesParts {
    Vec2 view_label{};
    Rect view{};
    Vec2 label{};
    Rect plot{};
};

SeriesParts series_parts(const Frame &frame, Rect rect, const EndSeries &series, bool narrow) {
    const float label = line_height(frame, TextRole::small);
    const float body = std::max(0.f, rect.size.y - label);
    SeriesParts parts;
    if (!series.view) {
        parts.label = rect.corner;
        parts.plot = {{rect.left(), rect.top() + label}, {rect.size.x, body}};
        return parts;
    }
    parts.view_label = rect.corner;
    if (narrow) {
        parts.view = {{rect.left(), rect.top() + label},
                      {rect.size.x, std::min(body, view_height(*series.view, rect.size.x))}};
        const float below = parts.view.bottom() + part_gap(frame);
        parts.label = {rect.left(), below};
        parts.plot = {{rect.left(), below + label},
                      {rect.size.x, std::max(0.f, rect.bottom() - below - label)}};
        return parts;
    }
    const float width = view_width(frame, *series.view, rect.size.x);
    parts.view = {{rect.left(), rect.top() + label},
                  {width, std::min(body, view_height(*series.view, width))}};
    const float left = rect.left() + width + part_gap(frame);
    parts.label = {left, rect.top()};
    parts.plot = {{left, rect.top() + label}, {std::max(0.f, rect.right() - left), body}};
    return parts;
}

Rect view_inside(const Frame &frame, Rect view) {
    const Rect inside = inset(view, frame.theme().metrics.border_width * frame.scale());
    return {inside.corner, {std::max(0.f, inside.size.x), std::max(0.f, inside.size.y)}};
}

struct FigureGrid {
    std::size_t columns{1}, rows{0};
    float cell_height{0};
};

FigureGrid figure_grid(const Frame &frame, const EndFigures &figures, std::size_t columns) {
    FigureGrid grid;
    grid.columns = std::max<std::size_t>(1, columns);
    grid.rows = (figures.figures.size() + grid.columns - 1) / grid.columns;
    const bool compared = std::any_of(figures.figures.begin(), figures.figures.end(),
                                      [](const EndFigure &figure) { return !figure.comparison.empty(); });
    grid.cell_height = line_height(frame, TextRole::small) + line_height(frame, TextRole::heading) +
                       (compared ? line_height(frame, TextRole::small) : 0.f);
    return grid;
}

std::size_t columns_of(const EndFigures &figures, bool narrow) {
    const std::size_t wanted = std::max<std::size_t>(1, figures.columns);
    return narrow ? std::min<std::size_t>(2, wanted) : wanted;
}

float section_height(const Frame &frame, const EndSection &section, float width, bool narrow) {
    if (const auto *figures = std::get_if<EndFigures>(&section)) {
        const FigureGrid grid = figure_grid(frame, *figures, columns_of(*figures, narrow));
        if (grid.rows == 0)
            return 0;
        return static_cast<float>(grid.rows) * grid.cell_height +
               static_cast<float>(grid.rows - 1) * part_gap(frame);
    }
    if (const auto *series = std::get_if<EndSeries>(&section))
        return series_height(frame, *series, width, narrow);
    std::size_t lines = 0;
    for (const std::string &line : std::get<EndNotes>(section).lines)
        lines += std::max<std::size_t>(1, wrapped(frame, TextRole::small, line, width).size());
    return static_cast<float>(lines) * line_height(frame, TextRole::small);
}

Vec2 badge_size(const Frame &frame, std::string_view badge) {
    if (badge.empty())
        return {};
    const float pad = frame.theme().metrics.padding * frame.scale();
    return {drawn_width(frame, TextRole::small, badge) + 2 * pad,
            text_height(frame.theme(), TextRole::small) * frame.scale() + pad};
}

Vec2 action_size(const Frame &frame, std::string_view action) {
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const float width =
        std::max(drawn_width(frame, TextRole::body, action) + 4 * theme.metrics.padding * scale,
                 6 * theme.metrics.row_height * scale);
    return {width, theme.metrics.row_height * scale + theme.metrics.padding * scale};
}

void draw_lines(Frame &frame, Rect rect, TextRole role, const std::vector<std::string> &lines, Color color) {
    Runtime &runtime = *frame.runtime();
    const float line = line_height(frame, role);
    float y = rect.top();
    for (const std::string &text : lines) {
        if (y + text_height(frame.theme(), role) * frame.scale() > rect.bottom() + 0.5f)
            break;
        draw_text(runtime, frame.theme(), role, text, {rect.left(), y}, frame.scale(), color);
        y += line;
    }
}

Color trend_color(const Theme &theme, Trend trend) {
    switch (trend) {
    case Trend::better:
        return theme.colors.on;
    case Trend::worse:
        return theme.colors.danger;
    case Trend::none:
        break;
    }
    return theme.colors.dim;
}

void draw_figures(Frame &frame, Rect rect, const EndFigures &figures, std::size_t columns) {
    const FigureGrid grid = figure_grid(frame, figures, columns);
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const float gap = part_gap(frame);
    const float cell_width =
        (rect.size.x - static_cast<float>(grid.columns - 1) * gap) / static_cast<float>(grid.columns);
    for (std::size_t i = 0; i < figures.figures.size(); ++i) {
        const EndFigure &figure = figures.figures[i];
        const auto column = static_cast<float>(i % grid.columns);
        const auto row = static_cast<float>(i / grid.columns);
        const Rect cell{
            {rect.left() + column * (cell_width + gap), rect.top() + row * (grid.cell_height + gap)},
            {cell_width, grid.cell_height}};
        if (cell.bottom() > rect.bottom() + 0.5f)
            break;
        float y = cell.top();
        draw_text(*frame.runtime(), theme, TextRole::small, figure.label, {cell.left(), y}, scale,
                  theme.colors.dim);
        y += line_height(frame, TextRole::small);
        draw_text(*frame.runtime(), theme, TextRole::heading, figure.value, {cell.left(), y}, scale,
                  theme.colors.bright);
        y += line_height(frame, TextRole::heading);
        if (!figure.comparison.empty())
            draw_text(*frame.runtime(), theme, TextRole::small, figure.comparison, {cell.left(), y}, scale,
                      trend_color(theme, figure.trend));
    }
}

void draw_series(Frame &frame, Rect rect, const EndSeries &series, bool narrow) {
    Runtime &runtime = *frame.runtime();
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const SeriesParts parts = series_parts(frame, rect, series, narrow);
    if (series.view) {
        draw_text(runtime, theme, TextRole::small, series.view->label, parts.view_label, scale,
                  theme.colors.dim);
        if (parts.view.size.x > 0 && parts.view.size.y > 0)
            draw_frame(runtime, parts.view, control_frame(theme, false), scale);
    }
    draw_text(runtime, theme, TextRole::small, series.label, parts.label, scale, theme.colors.dim);
    const Rect plot = parts.plot;
    draw_frame(runtime, plot, control_frame(theme, false), scale);
    const Rect inner = inset(plot, std::max(2.f, theme.metrics.padding * scale / 2));
    const float width = std::max(1.f, 1.5f * scale) / runtime.camera.pixels_per_unit;
    if (series.samples.size() >= 2) {
        const float span = series.high - series.low;
        const auto at = [&](std::size_t i) {
            const float share =
                span > 0 ? std::clamp((series.samples[i] - series.low) / span, 0.f, 1.f) : 0.f;
            const float x = inner.left() + inner.size.x * static_cast<float>(i) /
                                               static_cast<float>(series.samples.size() - 1);
            return runtime.camera.screen_to_world({x, inner.bottom() - inner.size.y * share});
        };
        for (std::size_t i = 1; i < series.samples.size(); ++i)
            runtime.renderer().line(at(i - 1), at(i), width, theme.colors.value);
    }
    if (series.marker && std::isfinite(*series.marker)) {
        const float x = inner.left() + inner.size.x * std::clamp(*series.marker, 0.f, 1.f);
        runtime.renderer().line(runtime.camera.screen_to_world({x, plot.top()}),
                                runtime.camera.screen_to_world({x, plot.bottom()}), 2 * width,
                                theme.colors.accent);
    }
}
}

void EndScreenState::advance(double real_seconds) {
    if (std::isfinite(real_seconds) && real_seconds > 0)
        shown += real_seconds;
}

float EndScreenState::opacity(const Motion &motion) const {
    const double seconds = transition_seconds(fade, motion);
    if (!(seconds > 0))
        return 1;
    return static_cast<float>(std::clamp(shown / seconds, 0.0, 1.0));
}

EndScreenLayout end_screen_layout(const Frame &frame, Rect area, const EndScreen &screen) {
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const float padding = card_padding(frame);
    const float gap = part_gap(frame);
    EndScreenLayout layout;

    const float card_width = std::min(area.size.x, std::max(0.f, screen.max_width) * scale);
    const float inner_width = std::max(0.f, card_width - 2 * padding);
    const bool narrow = card_width < screen.narrow_width;

    const Vec2 badge = badge_size(frame, screen.badge);
    const float title_height = std::max(text_height(theme, TextRole::title) * scale, badge.y);
    const float subtitle_height =
        screen.subtitle.empty()
            ? 0.f
            : static_cast<float>(wrapped(frame, TextRole::body, screen.subtitle, inner_width).size()) *
                  line_height(frame, TextRole::body);
    std::vector<float> heights;
    for (const EndSection &section : screen.sections)
        heights.push_back(section_height(frame, section, inner_width, narrow));
    const Vec2 action = action_size(frame, screen.action);
    const float hint_height = screen.hint.empty() ? 0.f : line_height(frame, TextRole::small);
    const float bottom_height =
        action.y + (screen.hint.empty() ? 0.f : theme.metrics.gap * scale + hint_height);

    float wanted = 2 * padding + title_height + bottom_height + gap;
    if (subtitle_height > 0)
        wanted += gap + subtitle_height;
    for (const float height : heights)
        wanted += gap + height;
    const Vec2 card_size{card_width, std::min(area.size.y, wanted)};
    layout.card = {area.center() - card_size / 2, card_size};

    const float left = layout.card.left() + padding;
    float y = layout.card.top() + padding;
    const float title_width = screen.badge.empty() ? inner_width : std::max(0.f, inner_width - badge.x - gap);
    layout.title = {{left, y},
                    {title_width, std::min(title_height, std::max(0.f, layout.card.bottom() - y))}};
    if (!screen.badge.empty())
        layout.badge = {{left + inner_width - badge.x, y + (title_height - badge.y) / 2}, badge};
    y += title_height;

    float action_top = layout.card.bottom() - padding - bottom_height;
    bool hint_shown = !screen.hint.empty();
    Vec2 action_box{std::min(action.x, card_width), action.y};
    if (action_top < y) {
        hint_shown = false;
        action_top = std::max(layout.card.top(), layout.card.bottom() - action_box.y);
        action_box.y = std::min(action_box.y, layout.card.size.y);
    }
    layout.action = {{layout.card.center().x - action_box.x / 2, action_top}, action_box};
    if (screen.row) {
        const float row_gap = theme.metrics.gap * scale;
        float total = action_box.x;
        for (const float width : screen.row->widths)
            total += row_gap + std::max(0.f, width);
        float x = std::max(layout.card.left(), layout.card.center().x - total / 2);
        const std::size_t at = std::min(screen.row->action, screen.row->widths.size());
        for (std::size_t i = 0; i <= screen.row->widths.size(); ++i) {
            if (i == at) {
                layout.action.corner.x = x;
                x += action_box.x + row_gap;
            }
            if (i < screen.row->widths.size()) {
                const float width = std::max(0.f, screen.row->widths[i]);
                layout.row.push_back({{x, action_top}, {width, action_box.y}});
                x += width + row_gap;
            }
        }
    }
    if (hint_shown)
        layout.hint = {{left, action_top + action.y + theme.metrics.gap * scale}, {inner_width, hint_height}};
    else
        layout.hint = {{layout.card.left(), layout.action.bottom()}, {}};
    const float limit = action_top - gap;

    bool full = false;
    const auto place = [&](float height) {
        if (!full && y + gap + height <= limit + 0.5f) {
            const Rect rect{{left, y + gap}, {inner_width, height}};
            y += gap + height;
            return rect;
        }
        full = true;
        return Rect{{left, y}, {inner_width, 0}};
    };
    if (subtitle_height > 0)
        layout.subtitle = place(subtitle_height);
    for (const float height : heights)
        layout.sections.push_back(place(height));
    for (std::size_t i = 0; i < screen.sections.size(); ++i) {
        const auto *series = std::get_if<EndSeries>(&screen.sections[i]);
        const Rect rect = layout.sections[i];
        layout.views.push_back(series && series->view && rect.size.y > 0
                                   ? view_inside(frame, series_parts(frame, rect, *series, narrow).view)
                                   : Rect{rect.corner, {}});
    }

    layout.figure_columns = narrow ? 2 : 4;
    for (const EndSection &section : screen.sections)
        if (const auto *figures = std::get_if<EndFigures>(&section)) {
            layout.figure_columns = columns_of(*figures, narrow);
            break;
        }
    return layout;
}

bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state) {
    const EndScreenLayout layout = end_screen_layout(frame, area, screen);
    const bool narrow = layout.card.size.x < screen.narrow_width;
    frame.explain(layout.card, screen.card);

    bool pressed = false;
    if (Runtime *runtime = frame.runtime()) {
        ScopedOpacity fade(runtime->renderer(), state.opacity(frame.theme().motion));
        const Theme &theme = frame.theme();
        const float scale = frame.scale();
        if (screen.backdrop > 0)
            draw_frame(*runtime, area, {.fill = {0, 0, 0, std::min(1.f, screen.backdrop)}}, scale);
        draw_frame(*runtime, layout.card, panel_frame(theme), scale);
        const float title_text = text_height(theme, TextRole::title) * scale;
        draw_text(*runtime, theme, TextRole::title, screen.title,
                  {layout.title.left(), layout.title.center().y - title_text / 2}, scale);
        if (!screen.badge.empty()) {
            draw_frame(*runtime, layout.badge,
                       {.fill = theme.colors.accent, .radius = theme.metrics.corner_radius}, scale);
            const float badge_text = text_height(theme, TextRole::small) * scale;
            draw_text(*runtime, theme, TextRole::small, screen.badge,
                      {layout.badge.center().x - drawn_width(frame, TextRole::small, screen.badge) / 2,
                       layout.badge.center().y - badge_text / 2},
                      scale, theme.colors.surface);
        }
        if (layout.subtitle.size.y > 0)
            draw_lines(frame, layout.subtitle, TextRole::body,
                       wrapped(frame, TextRole::body, screen.subtitle, layout.subtitle.size.x),
                       theme.style(TextRole::body).color);
        for (std::size_t i = 0; i < screen.sections.size(); ++i) {
            const Rect rect = layout.sections[i];
            if (rect.size.y <= 0)
                continue;
            const EndSection &section = screen.sections[i];
            if (const auto *figures = std::get_if<EndFigures>(&section))
                draw_figures(frame, rect, *figures, columns_of(*figures, narrow));
            else if (const auto *series = std::get_if<EndSeries>(&section))
                draw_series(frame, rect, *series, narrow);
            else {
                std::vector<std::string> lines;
                for (const std::string &line : std::get<EndNotes>(section).lines) {
                    auto cut = wrapped(frame, TextRole::small, line, rect.size.x);
                    if (cut.empty())
                        cut.emplace_back();
                    lines.insert(lines.end(), cut.begin(), cut.end());
                }
                draw_lines(frame, rect, TextRole::small, lines, theme.colors.dim);
            }
        }
        pressed = button(frame, layout.action, screen.action, screen.card);
        if (layout.hint.size.y > 0) {
            const float hint_text = text_height(theme, TextRole::small) * scale;
            draw_text(*runtime, theme, TextRole::small, screen.hint,
                      {layout.hint.center().x - drawn_width(frame, TextRole::small, screen.hint) / 2,
                       layout.hint.top() + (layout.hint.size.y - hint_text) / 2},
                      scale, theme.colors.dim);
        }
    } else
        pressed = button(frame, layout.action, screen.action, screen.card);

    std::vector<std::int64_t> &locked = state.locked_fingers;
    bool locked_tap = false;
    for (const Finger &finger : frame.input().fingers) {
        const auto known = std::find(locked.begin(), locked.end(), finger.id);
        if (!state.unlocked()) {
            if (known == locked.end())
                locked.push_back(finger.id);
        } else if (known != locked.end() && finger.started)
            locked.erase(known);
        else if (known != locked.end() && finger.ended)
            locked_tap = true;
    }
    std::erase_if(locked, [&](std::int64_t id) {
        return std::none_of(frame.input().fingers.begin(), frame.input().fingers.end(),
                            [&](const Finger &finger) { return finger.id == id && finger.down; });
    });

    const Actions<> actions = ui_actions(frame.input());
    const WidgetId backdrop = frame.id("end screen", screen.card);
    const bool clicked = actions.point.started && frame.hovered(area, backdrop);
    if (clicked)
        frame.activate(backdrop);
    return state.unlocked() && (((pressed || clicked) && !locked_tap) || actions[UiAction::confirm].started);
}

}
