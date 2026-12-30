#include <kinetra/runtime/ui/end_screen.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/status_strip.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/ui/touch_target.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra::ui {
namespace {
constexpr float fit_tolerance = 0.5f;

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

float table_height(const Frame &frame, const EndTable &table) {
    if (table.rows.empty())
        return 0;
    const Metrics &metrics = frame.theme().metrics;
    const auto count = static_cast<float>(table.rows.size());
    return line_height(frame, TextRole::small) +
           (count * metrics.row_height + (count - 1) * metrics.gap / 2) * frame.scale();
}

Rect table_view(const Frame &frame, const EndTable &table, Rect room, bool narrow) {
    if (!table.view)
        return {room.corner, {}};
    const float width = narrow ? room.size.x : view_width(frame, *table.view, room.size.x);
    const float height = table_height(frame, table);
    const float above =
        line_height(frame, TextRole::small) + (narrow && height > 0 ? height + part_gap(frame) : 0.f);
    const float wanted = view_height(*table.view, width);
    const float shown = std::min(wanted, room.size.y - above);
    if (!(shown > 0) || shown + fit_tolerance < std::min(wanted, plot_height(frame)))
        return {room.corner, {}};
    return {room.corner + Vec2{room.size.x - width, above}, {width, shown}};
}

std::vector<float> table_columns(const Frame &frame, const EndTable &table) {
    std::vector<float> widths;
    for (const EndTableRow &row : table.rows) {
        widths.resize(std::max(widths.size(), row.cells.size()), 0.f);
        for (std::size_t i = 0; i < row.cells.size(); ++i)
            widths[i] = std::max(widths[i], drawn_width(frame, TextRole::body, row.cells[i]));
    }
    if (!widths.empty())
        widths.front() = fill;
    return widths;
}

EndTableLayout table_layout(const Frame &frame, const EndTable &table, Rect room, bool narrow) {
    EndTableLayout layout;
    layout.view_frame = table_view(frame, table, room, narrow);
    const bool beside = !narrow && layout.view_frame.size.y > 0;
    const float width =
        beside ? std::max(0.f, layout.view_frame.left() - part_gap(frame) - room.left()) : room.size.x;
    layout.table = {room.corner, {width, table_height(frame, table)}};
    if (table.rows.empty())
        return layout;

    const Metrics &metrics = frame.theme().metrics;
    const float scale = frame.scale();
    const float label = line_height(frame, TextRole::small);
    const Rect body{room.corner + Vec2{0, label}, {width, layout.table.size.y - label}};
    const std::vector<float> heights(table.rows.size(), metrics.row_height * scale);
    layout.rows = rows(body, heights, metrics.gap * scale / 2);
    layout.columns =
        columns(inset(body, Vec2{metrics.padding * scale, 0}), table_columns(frame, table), part_gap(frame));
    return layout;
}

float table_section_height(const EndTableLayout &layout) {
    return std::max(layout.table.bottom(), layout.view_frame.bottom()) - layout.table.top();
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
    if (const auto *table = std::get_if<EndTable>(&section))
        return table_section_height(
            table_layout(frame, *table, {{}, {width, std::numeric_limits<float>::infinity()}}, narrow));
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

struct Heading {
    float title_width{};
    float title_height{};
    Rect control{};
    Rect refusal{};
    float height{};
    bool complete{true};
};

Heading heading_of(const Frame &frame, const EndScreen &screen, float width, float room) {
    const float gap = part_gap(frame);
    const Vec2 badge = badge_size(frame, screen.badge);
    Heading heading;
    heading.title_width = screen.badge.empty() ? width : std::max(0.f, width - badge.x - gap);
    heading.title_height = std::max(text_height(frame.theme(), TextRole::title) * frame.scale(), badge.y);
    heading.height = heading.title_height;
    if (!screen.title_control)
        return heading;
    const Vec2 asked = screen.title_control->size;
    if (!std::isfinite(asked.x) || !std::isfinite(asked.y) || asked.x <= 0 || asked.y <= 0)
        return heading;

    const float title = drawn_width(frame, TextRole::title, screen.title);
    const float control_left = title + card_padding(frame);
    const bool beside = control_left + asked.x <= heading.title_width;
    const float row = std::max(heading.title_height, asked.y);
    const float with_control = beside ? row : heading.title_height + gap + asked.y;
    if (with_control > room + fit_tolerance) {
        heading.complete = false;
        return heading;
    }
    if (beside) {
        heading.title_width = title;
        heading.title_height = row;
        heading.control = {{control_left, (row - asked.y) / 2}, asked};
    } else
        heading.control = {{0, heading.title_height + gap}, {std::min(asked.x, width), asked.y}};
    heading.height = with_control;
    if (!screen.title_control->refusal)
        return heading;
    const float line = line_height(frame, TextRole::small);
    heading.complete = heading.height + gap + line <= room + fit_tolerance;
    if (heading.complete) {
        heading.refusal = {{0, heading.height + gap}, {width, line}};
        heading.height += gap + line;
    }
    return heading;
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

void draw_table(Frame &frame, const EndTable &table, const EndTableLayout &layout) {
    Runtime &runtime = *frame.runtime();
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    if (table.view && layout.view_frame.size.y > 0) {
        draw_text(runtime, theme, TextRole::small, table.view->label,
                  layout.view_frame.corner - Vec2{0, line_height(frame, TextRole::small)}, scale,
                  theme.colors.dim);
        draw_frame(runtime, layout.view_frame, control_frame(theme, false), scale);
    }
    if (table.rows.empty())
        return;
    draw_text(runtime, theme, TextRole::small, table.label, layout.table.corner, scale, theme.colors.dim);
    const TextMeasure measure = [&](std::string_view text) {
        return drawn_width(frame, TextRole::body, text);
    };
    const float text = text_height(theme, TextRole::body) * scale;
    for (std::size_t i = 0; i < table.rows.size(); ++i) {
        const EndTableRow &row = table.rows[i];
        const Rect rect = layout.rows[i];
        draw_frame(runtime, rect, {.fill = theme.colors.button}, scale);
        if (!row.dim)
            draw_frame(runtime, {rect.corner, {theme.metrics.gap * scale / 2, rect.size.y}},
                       {.fill = theme.colors.accent}, scale);
        for (std::size_t j = 0; j < row.cells.size(); ++j) {
            const Rect column = layout.columns[j];
            const std::string cell = elided(row.cells[j], column.size.x + fit_tolerance, measure);
            const float x = j == 0 ? column.left() : column.right() - measure(cell);
            draw_text(runtime, theme, TextRole::body, cell, {x, rect.center().y - text / 2}, scale,
                      row.dim ? theme.colors.dim : theme.colors.bright);
        }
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

    const Heading heading =
        heading_of(frame, screen, inner_width, area.size.y - 2 * padding - bottom_height - gap);

    float wanted = 2 * padding + heading.height + bottom_height + gap;
    if (subtitle_height > 0)
        wanted += gap + subtitle_height;
    for (const float height : heights)
        wanted += gap + height;
    const Vec2 card_size{card_width, std::min(area.size.y, wanted)};
    layout.card = {area.center() - card_size / 2, card_size};

    const float left = layout.card.left() + padding;
    float y = layout.card.top() + padding;
    layout.title = {
        {left, y},
        {heading.title_width, std::min(heading.title_height, std::max(0.f, layout.card.bottom() - y))}};
    if (!screen.badge.empty())
        layout.badge = {{left + inner_width - badge.x, y + (heading.title_height - badge.y) / 2}, badge};
    layout.title_control = {Vec2{left, y} + heading.control.corner, heading.control.size};
    layout.refusal = {Vec2{left, y} + heading.refusal.corner, heading.refusal.size};
    y += heading.height;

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

    const auto fits = [&](float top, float height) { return top + gap + height <= limit + fit_tolerance; };
    const auto place = [&](float height) {
        const Rect rect{{left, y + gap}, {inner_width, height}};
        y += gap + height;
        return rect;
    };
    const bool subtitle_left_out = subtitle_height > 0 && (!heading.complete || !fits(y, subtitle_height));
    if (subtitle_height > 0)
        layout.subtitle = subtitle_left_out ? Rect{{left, y}, {inner_width, 0}} : place(subtitle_height);

    std::vector<float> least = heights;
    for (std::size_t i = 0; i < screen.sections.size(); ++i)
        if (const auto *table = std::get_if<EndTable>(&screen.sections[i]))
            least[i] = table_height(frame, *table);
    std::size_t kept = 0;
    float bottom = y;
    while (heading.complete && !subtitle_left_out && kept < least.size() && fits(bottom, least[kept]))
        bottom += gap + least[kept++];
    float spare = kept == least.size() ? std::max(0.f, limit - bottom) : 0.f;
    for (std::size_t i = 0; i < screen.sections.size(); ++i) {
        layout.tables.emplace_back();
        if (i >= kept) {
            layout.sections.push_back({{left, y}, {inner_width, 0}});
            continue;
        }
        float height = heights[i];
        if (const auto *table = std::get_if<EndTable>(&screen.sections[i])) {
            const Rect room{{left, y + gap}, {inner_width, least[i] + spare}};
            EndTableLayout parts = table_layout(frame, *table, room, narrow);
            height = table_section_height(parts);
            spare = height + fit_tolerance < heights[i] ? 0.f : std::max(0.f, spare - (height - least[i]));
            if (height > 0)
                layout.tables.back() = std::move(parts);
        }
        layout.sections.push_back(place(height));
    }
    for (std::size_t i = 0; i < screen.sections.size(); ++i) {
        const Rect rect = layout.sections[i];
        if (const Rect view = layout.tables[i].view_frame; view.size.y > 0) {
            layout.views.push_back(view_inside(frame, view));
            continue;
        }
        const auto *series = std::get_if<EndSeries>(&screen.sections[i]);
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

bool end_screen(Frame &frame, Rect area, const EndScreen &screen, EndScreenState &state,
                std::span<const Rect> above) {
    const EndScreenLayout layout = end_screen_layout(frame, area, screen);
    const bool narrow = layout.card.size.x < screen.narrow_width;
    frame.explain(layout.card, screen.card);

    const Actions<> actions = ui_actions(frame.input());
    const Vec2 pointer = actions.point.position;
    const bool taken_above = touch_hit(above, pointer, touch_minimum(frame.input())).has_value();
    const auto take_action = [&] {
        if (!taken_above)
            return button(frame, layout.action, screen.action, screen.card);
        const Rect covered = frame.cover({pointer - Vec2{1, 1}, {2, 2}});
        const bool taken = button(frame, layout.action, screen.action, screen.card);
        frame.cover(covered);
        return taken;
    };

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
            else if (const auto *table = std::get_if<EndTable>(&section))
                draw_table(frame, *table, layout.tables[i]);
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
        pressed = take_action();
        if (layout.hint.size.y > 0) {
            const float hint_text = text_height(theme, TextRole::small) * scale;
            draw_text(*runtime, theme, TextRole::small, screen.hint,
                      {layout.hint.center().x - drawn_width(frame, TextRole::small, screen.hint) / 2,
                       layout.hint.top() + (layout.hint.size.y - hint_text) / 2},
                      scale, theme.colors.dim);
        }
    } else
        pressed = take_action();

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

    const WidgetId backdrop = frame.id("end screen", screen.card);
    const bool clicked = actions.point.started && !taken_above && frame.hovered(area, backdrop);
    if (clicked)
        frame.activate(backdrop);
    return state.unlocked() && (((pressed || clicked) && !locked_tap) || actions[UiAction::confirm].started);
}

}
