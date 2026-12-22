#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/font.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/ui/density.h>
#include <kinetra/view/ui/touch_target.h>
#include <kinetra/view/view_switch.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {
namespace {
constexpr float title_height = 22;
constexpr float first_row_y = 33;
constexpr float row_spacing = 18;
constexpr float band_above = 5;
constexpr float band_below = row_spacing - band_above;
constexpr float section_gap = 4;
constexpr float line_spacing = 12;
constexpr float lines_gap = 4;
constexpr float actions_gap = 12;
constexpr float rule_above_actions = 11;
constexpr float bottom_margin = 22;
constexpr float fitted_height = 440;
constexpr float tall_panel_margin = 2;
constexpr float button_height = 18;
constexpr float mark_x = 12;
constexpr float label_x = 24;
constexpr float stepper_width = 14;

struct Button {
    std::string_view text;
    float center, width;
    constexpr float left() const { return center - width / 2; }
    constexpr float right() const { return center + width / 2; }
};
constexpr float leave_width = 72;
constexpr float leave_label_limit = leave_width - 4;
static_assert(text_width("LAUNCHER") <= leave_label_limit, "the default leave label must fit its button");
constexpr Button resume_button{"RESUME", SettingsOverlay::resume_x, 56};
constexpr Button exit_button{"EXIT", SettingsOverlay::exit_x, 40};

Vec2 panel_to_screen(Vec2 viewport, float density, Vec2 half, Vec2 point) {
    return viewport / 2 + (point - half) * SettingsOverlay::scale(viewport, density, 2 * half.y);
}

Button leave_button_for(std::string_view label) {
    return {label, SettingsOverlay::leave_x, leave_width};
}

constexpr ui::Rect settings_cell = SettingsOverlay::toolbar_cell(0, SettingsOverlay::settings_button_right);

ui::Rect toolbar_rect(ui::Rect cell) {
    const Vec2 inset{SettingsOverlay::toolbar_inset, SettingsOverlay::toolbar_inset};
    return {cell.corner + inset, cell.size - inset * 2};
}

bool in_band(Vec2 point, float y) {
    return point.y >= y - band_above && point.y < y + band_below;
}
bool is_section(const SettingsRow &row) {
    return std::holds_alternative<HelpSection>(row);
}
float info_width(std::string_view text) {
    return std::max(text_width(text), bitmap_text_width(text));
}
std::vector<std::string> wrap(std::string_view text, float width) {
    std::vector<std::string> lines;
    std::string line;
    const auto fits = [&](std::string_view candidate) { return info_width(candidate) <= width; };
    std::size_t start = 0;
    while (start < text.size()) {
        std::size_t end = text.find(' ', start);
        if (end == std::string_view::npos)
            end = text.size();
        std::string_view word = text.substr(start, end - start);
        start = end + 1;
        if (word.empty())
            continue;
        if (!line.empty() && fits(line + ' ' + std::string(word))) {
            line += ' ';
            line += word;
            continue;
        }
        if (!line.empty())
            lines.push_back(std::move(line));
        line.clear();
        while (!fits(word)) {
            std::size_t cut = 0;
            font::next_code_point(word, cut);
            while (cut < word.size()) {
                std::size_t after = cut;
                font::next_code_point(word, after);
                if (!fits(word.substr(0, after)))
                    break;
                cut = after;
            }
            lines.emplace_back(word.substr(0, cut));
            word.remove_prefix(cut);
        }
        line = word;
    }
    if (!line.empty())
        lines.push_back(std::move(line));
    return lines;
}
float action_button_right(const ActionRow &row) {
    return SettingsOverlay::action_left + text_width(row.label) + SettingsOverlay::action_padding;
}
constexpr float info_gap = 6;
constexpr float info_right = SettingsOverlay::panel_width - SettingsOverlay::action_left;

float slider_at(float x, ui::SliderRange range) {
    const float across = std::clamp((x - SettingsOverlay::slider_left) /
                                        (SettingsOverlay::slider_right - SettingsOverlay::slider_left),
                                    0.f, 1.f);
    return ui::slider_value(range.min + across * (std::max(range.min, range.max) - range.min), range);
}

constexpr float option_padding = 10;
constexpr float option_gap = 3;

float option_width(const ChoiceRow &row) {
    float widest = 0;
    for (const std::string &option : row.options)
        widest = std::max(widest, text_width(option));
    return widest + option_padding;
}

float option_left(const ChoiceRow &row, std::size_t option) {
    const float pitch = option_width(row) + option_gap;
    return SettingsOverlay::slider_right + option_gap -
           pitch * static_cast<float>(row.options.size() - option);
}

void choose_next(const ChoiceRow &row) {
    const std::size_t next = row.chosen() + 1;
    row.choose(next < row.options.size() ? next : 0);
}

float slider_notch(ui::SliderRange range) {
    return range.step > 0 ? range.step : (std::max(range.min, range.max) - range.min) / 20;
}

enum class Part { row, choice, zoom_out, zoom_in, leave, resume, exit };

struct Target {
    ui::Rect rect;
    std::size_t row;
    Part part;
    std::size_t option{};
};

ui::Rect band_rect(float y, float left, float right) {
    return {{left, y - band_above}, {right - left, row_spacing}};
}

std::vector<Target> tap_targets(std::span<const SettingsRow> rows, std::span<const float> positions,
                                float actions, std::string_view leave) {
    std::vector<Target> targets;
    const float middle = (SettingsOverlay::zoom_out_x + SettingsOverlay::zoom_in_x) / 2;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto add = [&](float left, float right, Part part) {
            targets.push_back({band_rect(positions[i], left, right), i, part});
        };
        if (std::holds_alternative<ZoomRow>(rows[i])) {
            add(SettingsOverlay::zoom_out_x - stepper_width / 2, middle, Part::zoom_out);
            add(middle, SettingsOverlay::zoom_in_x + stepper_width / 2, Part::zoom_in);
        } else if (const auto *choice = std::get_if<ChoiceRow>(&rows[i])) {
            for (std::size_t k = 0; k < choice->options.size(); ++k) {
                const float left = option_left(*choice, k);
                add(left, left + option_width(*choice), Part::choice);
                targets.back().option = k;
            }
        } else if (std::holds_alternative<SliderRow>(rows[i]))
            add(SettingsOverlay::slider_left, SettingsOverlay::slider_right, Part::row);
        else if (const auto *action = std::get_if<ActionRow>(&rows[i]))
            add(SettingsOverlay::action_left, action_button_right(*action), Part::row);
        else
            add(0, SettingsOverlay::panel_width, Part::row);
    }
    const std::array buttons{std::pair{leave_button_for(leave), Part::leave},
                             std::pair{resume_button, Part::resume}, std::pair{exit_button, Part::exit}};
    for (const auto &[button, part] : buttons)
        targets.push_back(
            {band_rect(actions, button.left(), button.right()), SettingsOverlay::no_focus, part});
    return targets;
}

int zoom_button_at(float x) {
    const float middle = (SettingsOverlay::zoom_out_x + SettingsOverlay::zoom_in_x) / 2;
    if (x < SettingsOverlay::zoom_out_x - stepper_width / 2 ||
        x > SettingsOverlay::zoom_in_x + stepper_width / 2)
        return 0;
    return x < middle ? -1 : 1;
}
}

ChoiceRow view_row(ViewSettings &settings) {
    ChoiceRow row{.label = "VIEW",
                  .options = {},
                  .chosen =
                      [&settings] {
                          return static_cast<std::size_t>(std::ranges::find(view_modes, settings.mode) -
                                                          view_modes.begin());
                      },
                  .choose = [&settings](std::size_t option) { settings.mode = view_modes.at(option); },
                  .next = UiAction::next_view,
                  .card = "kinetra.settings.view"};
    for (const ViewMode mode : view_modes)
        row.options.emplace_back(view_name(mode));
    return row;
}

SettingsOverlay::SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode, LeaveAction leave)
    : rows_(std::move(rows)), leave_(std::move(leave)), expanded_(rows_.size(), false),
      debug_mode_(debug_mode) {
    if (leave_.label.empty() || text_width(leave_.label) > leave_label_limit)
        throw std::invalid_argument("Leave button label must be 1 character to 68 font pixels wide");
    if (leave_.request != SessionRequest::menu && leave_.request != SessionRequest::configurations)
        throw std::invalid_argument("Leave button must request the menu or the configurations");
    bool sections = false;
    for (const auto &row : rows_) {
        if (is_section(row))
            sections = true;
        else if (sections)
            throw std::invalid_argument("Settings rows must precede help sections");
        if (const auto *zoom = std::get_if<ZoomRow>(&row); zoom && !zoom->limits)
            throw std::invalid_argument("Zoom row without limits");
        if (const auto *toggle = std::get_if<ToggleRow>(&row); toggle && !toggle->value)
            throw std::invalid_argument("Toggle row without a flag");
        if (const auto *slider = std::get_if<SliderRow>(&row); slider && !slider->value)
            throw std::invalid_argument("Slider row without a value");
        if (const auto *choice = std::get_if<ChoiceRow>(&row)) {
            if (!choice->chosen || !choice->choose)
                throw std::invalid_argument("Choice row without chosen or choose");
            if (choice->options.size() < 2 ||
                std::ranges::any_of(choice->options, [](const auto &option) { return option.empty(); }))
                throw std::invalid_argument("Choice row needs 2 options or more, each with a name");
            if (label_x + text_width(choice->label) + option_gap > option_left(*choice, 0))
                throw std::invalid_argument("Choice row's label and options do not fit the panel's width");
        }
        Info info;
        if (const auto *action = std::get_if<ActionRow>(&row)) {
            if (!action->on_press)
                throw std::invalid_argument("Action row without on_press");
            if (action->label.empty() || text_width(action->label) > action_label_limit)
                throw std::invalid_argument("Action row label must be 1 character to 92 font pixels wide");
            const float beside = info_right - (action_button_right(*action) + info_gap);
            if (!action->info.empty() && info_width(action->info) <= beside) {
                info.lines.push_back(action->info);
                info.beside = true;
            } else if (!action->info.empty())
                info.lines = wrap(action->info, info_right - action_left);
        }
        info_.push_back(std::move(info));
    }
}

float SettingsOverlay::scale(Vec2 viewport, float density, float panel_height) {
    const float height = panel_height > fitted_height ? panel_height + 2 * tall_panel_margin : fitted_height;
    return ui::fit_scale(viewport, {228, height}, 2, density);
}

std::vector<float> SettingsOverlay::layout() const {
    std::vector<float> positions;
    positions.reserve(rows_.size() + 1);
    float y = first_row_y;
    bool sections = false;
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        const auto *section = std::get_if<HelpSection>(&rows_[i]);
        if (section && !sections) {
            y += section_gap;
            sections = true;
        }
        positions.push_back(y);
        y += row_spacing;
        if (section && expanded_[i] && !section->lines.empty())
            y += line_spacing * static_cast<float>(section->lines.size()) + lines_gap;
        if (!info_[i].beside && !info_[i].lines.empty())
            y += line_spacing * static_cast<float>(info_[i].lines.size()) + lines_gap;
    }
    positions.push_back(y);
    return positions;
}

float SettingsOverlay::actions_y() const {
    return layout().back() + actions_gap;
}

Vec2 SettingsOverlay::half_extent() const {
    return {panel_width / 2, (actions_y() + bottom_margin) / 2};
}

float SettingsOverlay::row_y(std::size_t index) const {
    if (index >= rows_.size())
        throw std::out_of_range("Settings row out of range");
    return layout()[index];
}

Vec2 SettingsOverlay::screen_point(Vec2 viewport, Vec2 point) const {
    return panel_to_screen(viewport, density_, half_extent(), point);
}

Vec2 SettingsOverlay::row_point(Vec2 viewport, std::size_t index) const {
    return row_point(viewport, index, label_x);
}

Vec2 SettingsOverlay::row_point(Vec2 viewport, std::size_t index, float x) const {
    return screen_point(viewport, {x, row_y(index) + (band_below - band_above) / 2});
}

bool SettingsOverlay::expanded(std::size_t index) const {
    return expanded_.at(index);
}

const std::vector<std::string> &SettingsOverlay::info_lines(std::size_t index) const {
    return info_.at(index).lines;
}

Vec2 SettingsOverlay::info_origin(std::size_t index) const {
    const float y = row_y(index);
    if (info_[index].beside)
        return {action_right(index) + info_gap, y};
    return {action_left, y + row_spacing};
}

float SettingsOverlay::action_right(std::size_t index) const {
    const auto *action = std::get_if<ActionRow>(&rows_.at(index));
    return action ? action_button_right(*action) : 0;
}

ui::Rect SettingsOverlay::choice_rect(std::size_t index, std::size_t option) const {
    const auto &choice = std::get<ChoiceRow>(rows_.at(index));
    if (option >= choice.options.size())
        throw std::out_of_range("Choice option out of range");
    return {{option_left(choice, option), row_y(index) - band_above + 1},
            {option_width(choice), row_spacing - 2}};
}

void SettingsOverlay::apply(std::size_t index, float x) {
    if (const auto *toggle = std::get_if<ToggleRow>(&rows_[index]))
        *toggle->value = !*toggle->value;
    else if (const auto *slider = std::get_if<SliderRow>(&rows_[index])) {
        *slider->value = slider_at(x, slider->range);
        dragging_ = index;
    } else if (const auto *action = std::get_if<ActionRow>(&rows_[index]))
        action->on_press();
    else if (is_section(rows_[index]))
        expanded_[index] = !expanded_[index];
}

void SettingsOverlay::navigate(const Actions<> &ui, Camera2D &camera) {
    const std::size_t count = rows_.size();
    if (count == 0)
        return;
    if (ui[UiAction::down].started)
        focus_ = focus_ == no_focus || focus_ + 1 >= count ? 0 : focus_ + 1;
    else if (ui[UiAction::up].started)
        focus_ = focus_ == no_focus || focus_ == 0 ? count - 1 : focus_ - 1;
    if (focus_ == no_focus)
        return;
    if (const auto *zoom_row = std::get_if<ZoomRow>(&rows_[focus_])) {
        const int direction = ui[UiAction::right].started ? 1 : ui[UiAction::left].started ? -1 : 0;
        if (direction)
            zoom(camera, static_cast<float>(direction), zoom_row->limits());
    } else if (const auto *slider = std::get_if<SliderRow>(&rows_[focus_])) {
        const int direction = ui[UiAction::right].started ? 1 : ui[UiAction::left].started ? -1 : 0;
        if (direction)
            *slider->value = ui::slider_value(
                *slider->value + static_cast<float>(direction) * slider_notch(slider->range), slider->range);
    } else if (const auto *choice = std::get_if<ChoiceRow>(&rows_[focus_])) {
        const std::size_t chosen = choice->chosen();
        if (ui[UiAction::confirm].started)
            choose_next(*choice);
        else if (ui[UiAction::right].started && chosen + 1 < choice->options.size())
            choice->choose(chosen + 1);
        else if (ui[UiAction::left].started && chosen > 0)
            choice->choose(chosen - 1);
    } else if (const auto *action = std::get_if<ActionRow>(&rows_[focus_])) {
        if (ui[UiAction::confirm].started)
            action->on_press();
    } else if (ui[UiAction::confirm].started)
        apply(focus_, label_x);
}

bool SettingsOverlay::update(const Input &input, Camera2D &camera) {
    const Actions<> ui = ui_actions(input);
    density_ = input.density;
    pointer_ = ui.point.position;
    for (const auto &row : rows_)
        if (const auto *choice = std::get_if<ChoiceRow>(&row);
            choice && choice->next && ui[*choice->next].started && !input.focus_lost)
            choose_next(*choice);
    const bool was_visible = visible_;
    const bool shift = input.down(Key::shift) || input.hit(Key::shift);
    if (ui[UiAction::settings].started)
        control_armed_ = !shift;
    else if (shift || input.focus_lost)
        control_armed_ = false;
    const bool tapped = control_armed_ && !ui[UiAction::settings].held;
    if (tapped)
        control_armed_ = false;
    const auto pressed =
        !visible_ && ui.point.started
            ? toolbar_at(ui.point.position, ui::pointing_device(input), density_, gif_, debug_button())
            : std::nullopt;
    gif_pressed_ = pressed == ToolbarButton::gif;
    const bool same_press = gif_held_ && !ui.point.started;
    gif_held_ = gif_pressed_ || (same_press && ui.point.held);
    pointer_taken_ = gif_held_ || same_press;
    if (tapped || pressed == ToolbarButton::settings) {
        visible_ = !visible_;
        focus_ = no_focus;
        dragging_ = no_focus;
        drag_finger_.reset();
        return modal_ = was_visible || visible_;
    }
    modal_ = was_visible || visible_;
    const auto positions = layout();
    const float actions = positions.back() + actions_gap;
    const Vec2 half{panel_width / 2, (actions + bottom_margin) / 2};
    const float size = scale(camera.viewport, density_, 2 * half.y);
    const auto to_panel = [&](Vec2 screen) { return (screen - camera.viewport / 2) / size + half; };
    const auto targets = tap_targets(rows_, positions, actions, leave_.label);
    const auto hit_at = [&](Vec2 point) -> std::optional<std::size_t> {
        std::optional<std::size_t> band;
        if (point.x >= 0 && point.x < panel_width) {
            for (std::size_t i = 0; i < rows_.size() && !band; ++i)
                if (in_band(point, positions[i]))
                    band = i;
            if (!band && in_band(point, actions))
                band = no_focus;
        }
        std::vector<ui::Rect> rects;
        rects.reserve(targets.size());
        for (const auto &target : targets)
            rects.push_back(!band || target.row == *band ? target.rect : ui::Rect{});
        return ui::touch_hit(rects, point, ui::touch_minimum(input) / size);
    };
    if (drag_finger_) {
        const auto finger = std::find_if(input.fingers.begin(), input.fingers.end(),
                                         [this](const Finger &each) { return each.id == *drag_finger_; });
        if (visible_ && finger != input.fingers.end() && dragging_ != no_focus) {
            const auto &slider = std::get<SliderRow>(rows_[dragging_]);
            *slider.value = slider_at(to_panel(finger->position).x, slider.range);
        }
        if (!visible_ || finger == input.fingers.end() || finger->ended) {
            drag_finger_.reset();
            dragging_ = no_focus;
        } else
            return modal_;
    }
    if (visible_ && input.fingers.size() == 1 && input.fingers.front().started &&
        !input.fingers.front().ended) {
        const Finger &finger = input.fingers.front();
        const Vec2 point = to_panel(finger.position);
        const auto hit = hit_at(point);
        if (hit && targets[*hit].part == Part::row &&
            std::holds_alternative<SliderRow>(rows_[targets[*hit].row])) {
            apply(targets[*hit].row, point.x);
            drag_finger_ = finger.id;
            return modal_;
        }
    }
    if (dragging_ != no_focus) {
        if (!visible_ || !ui.point.held || ui.point.started)
            dragging_ = no_focus;
        else {
            const auto &slider = std::get<SliderRow>(rows_[dragging_]);
            *slider.value = slider_at(to_panel(ui.point.position).x, slider.range);
            return modal_;
        }
    }
    if (visible_ && !ui.point.started)
        navigate(ui, camera);
    if (!visible_ || !ui.point.started)
        return modal_;
    const Vec2 point = to_panel(ui.point.position);
    const auto hit = hit_at(point);
    if (!hit)
        return true;
    const Target &target = targets[*hit];
    switch (target.part) {
    case Part::row:
        apply(target.row, point.x);
        break;
    case Part::choice:
        std::get<ChoiceRow>(rows_[target.row]).choose(target.option);
        break;
    case Part::zoom_out:
    case Part::zoom_in:
        zoom(camera, target.part == Part::zoom_in ? 1.f : -1.f,
             std::get<ZoomRow>(rows_[target.row]).limits());
        break;
    case Part::leave:
        request_ = leave_.request;
        visible_ = false;
        break;
    case Part::resume:
        visible_ = false;
        break;
    case Part::exit:
        request_ = SessionRequest::exit;
        break;
    }
    return true;
}

std::optional<ToolbarButton> SettingsOverlay::toolbar_at(Vec2 point, Device device, float density,
                                                         GifButton gif, DebugButton debug) {
    const auto targets = toolbar_targets(gif, debug);
    const auto hit = ui::touch_hit(targets, point, ui::touch_minimum(device, density));
    if (!hit)
        return std::nullopt;
    return std::array{ToolbarButton::settings, ToolbarButton::help, ToolbarButton::debug,
                      ToolbarButton::gif}[*hit];
}

bool SettingsOverlay::update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,
                                   std::span<const DebugEntry> entries) {
    density_ = input.density;
    menu.screen_origin = debug_menu_origin;
    debug_open_ = false;
    if (modal_ || !debug_mode_) {
        menu.visible = false;
        menu.discard_typing();
        return false;
    }
    if (debug_chord(input)) {
        menu.visible = !*debug_mode_ || !menu.visible;
        *debug_mode_ = true;
    }
    if (!*debug_mode_) {
        menu.visible = false;
        menu.discard_typing();
        return false;
    }
    bool captured = menu.update(input, viewport, entries);
    const Actions<> ui = ui_actions(input);
    const PointState point = ui.point;
    if (toolbar_at(point.position, ui::pointing_device(input), density_, gif_, debug_button()) ==
        ToolbarButton::debug) {
        if (point.started)
            menu.visible = !menu.visible;
        captured = true;
    }
    debug_open_ = menu.visible;
    return captured;
}

void SettingsOverlay::draw(Runtime &runtime) const {
    draw(runtime, ui::overlay_theme(runtime));
}

void SettingsOverlay::draw(Runtime &runtime, const ui::Theme &theme) const {
    const Camera2D &camera = runtime.camera;
    const auto &colors = theme.colors;
    if (!visible_) {
        const auto button = [&](std::string_view text, ui::Rect cell, bool lit) {
            ui::draw_text_button(runtime, theme, toolbar_rect(cell), text, 1, lit || cell.contains(pointer_));
        };
        ui::draw_icon_text_button(runtime, theme, toolbar_rect(settings_cell), ui::Icon::gear, "SETTINGS", 1,
                                  settings_cell.contains(pointer_));
        if (gif_ == GifButton::shown)
            button("GIF", gif_cell(gif_), false);
        if (debug_mode_ && *debug_mode_)
            button("DEBUG", debug_cell(gif_), debug_open_);
        return;
    }
    const auto positions = layout();
    const float actions = positions.back() + actions_gap;
    const Vec2 half{panel_width / 2, (actions + bottom_margin) / 2};
    const float size = scale(camera.viewport, density_, 2 * half.y);
    const Vec2 origin = panel_to_screen(camera.viewport, density_, half, {0, 0});
    const auto at = [&](float x, float y) {
        const Vec2 point = panel_to_screen(camera.viewport, density_, half, {x, y});
        return Vec2{std::round(point.x), std::round(point.y)};
    };
    const auto text = [&](std::string_view line, Vec2 corner, Color color) {
        ui::draw_text(runtime, theme, ui::TextRole::body, line, corner, size, color);
    };
    const auto mark = [&](ui::Icon icon, Vec2 corner, Color color) {
        ui::draw_icon(runtime, theme, icon, corner, size, color);
    };
    ui::draw_titled_panel(runtime, theme, {origin, half * (2 * size)}, title_height * size, "SETTINGS",
                          "CTRL", size);
    const Vec2 point = (pointer_ - origin) / size;
    const bool inside = point.x >= 0 && point.x <= panel_width;
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        const float y = positions[i];
        const bool on_row = inside && in_band(point, y);
        const bool zoom_row = std::holds_alternative<ZoomRow>(rows_[i]);
        const auto *action = std::get_if<ActionRow>(&rows_[i]);
        const auto *slider = std::get_if<SliderRow>(&rows_[i]);
        const auto *choice = std::get_if<ChoiceRow>(&rows_[i]);
        const bool lit = (on_row && !zoom_row && !action && !slider && !choice) || i == focus_;
        if (lit)
            ui::draw_frame(runtime, {at(1, y - band_above), Vec2{panel_width - 2, row_spacing} * size},
                           {.fill = colors.band}, size);
        const Color color = lit ? colors.bright : colors.text;
        if (zoom_row) {
            text("ZOOM", at(label_x, y), color);
            const int hovered = on_row ? zoom_button_at(point.x) : 0;
            const Vec2 button{stepper_width * size, (row_spacing - 4) * size};
            ui::draw_sign_button(runtime, theme,
                                 {at(zoom_out_x - stepper_width / 2, y - band_above + 2), button}, glyph('-'),
                                 size, hovered < 0);
            ui::draw_sign_button(runtime, theme,
                                 {at(zoom_in_x - stepper_width / 2, y - band_above + 2), button}, glyph('+'),
                                 size, hovered > 0);
        } else if (action) {
            const float right = action_button_right(*action);
            const bool lit_button = i == focus_ || (on_row && point.x >= action_left && point.x < right);
            ui::draw_text_button(
                runtime, theme,
                {at(action_left, y - band_above + 1), Vec2{right - action_left, row_spacing - 2} * size},
                action->label, size, lit_button);
            const Vec2 origin_info = info_origin(i);
            for (std::size_t k = 0; k < info_[i].lines.size(); ++k)
                text(info_[i].lines[k],
                     at(origin_info.x, origin_info.y + line_spacing * static_cast<float>(k)), colors.dim);
        } else if (choice) {
            text(choice->label, at(label_x, y), color);
            for (std::size_t k = 0; k < choice->options.size(); ++k) {
                const ui::Rect cell = choice_rect(i, k);
                const bool hovered = on_row && point.x >= cell.left() && point.x < cell.right();
                ui::FrameStyle style = ui::control_frame(theme, hovered);
                Color name = hovered ? colors.bright : colors.text;
                if (k == choice->chosen()) {
                    style.fill = colors.accent;
                    name = Color{colors.surface.r, colors.surface.g, colors.surface.b, 1};
                }
                ui::draw_text_button(runtime, theme, {at(cell.left(), cell.top()), cell.size * size},
                                     choice->options[k], size, style, name);
            }
        } else if (slider) {
            const bool lit_bar =
                i == dragging_ || (on_row && point.x >= slider_left && point.x < slider_right);
            ui::draw_slider(runtime, theme,
                            {at(slider_left, y - band_above + 1),
                             Vec2{slider_right - slider_left, row_spacing - 2} * size},
                            slider->label, *slider->value, slider->range, size, lit_bar);
        } else if (const auto *toggle = std::get_if<ToggleRow>(&rows_[i])) {
            const bool on = *toggle->value;
            mark(on ? ui::Icon::check_on : ui::Icon::check_off, at(mark_x, y), on ? colors.on : colors.dim);
            text(toggle->label, at(label_x, y), color);
        } else {
            const auto &section = std::get<HelpSection>(rows_[i]);
            mark(expanded_[i] ? ui::Icon::fold_open : ui::Icon::fold_closed, at(mark_x, y), colors.accent);
            text(section.label, at(label_x, y), color);
            if (expanded_[i])
                for (std::size_t k = 0; k < section.lines.size(); ++k)
                    text(section.lines[k],
                         at(label_x, y + row_spacing + line_spacing * static_cast<float>(k)), colors.dim);
        }
    }
    ui::draw_frame(
        runtime,
        {at(mark_x, actions - rule_above_actions), {(panel_width - 2 * mark_x) * size, std::max(1.f, size)}},
        {.fill = colors.rule}, size);
    const float button_top = actions - (button_height - 7) / 2;
    for (const auto &button : {leave_button_for(leave_.label), resume_button, exit_button})
        ui::draw_text_button(
            runtime, theme, {at(button.left(), button_top), Vec2{button.width, button_height} * size},
            button.text, size,
            inside && in_band(point, actions) && point.x >= button.left() && point.x < button.right());
}

void SettingsOverlay::explain(ui::Frame &frame, Vec2 viewport, const SettingsCards &cards) const {
    if (!visible_) {
        frame.explain(toolbar_rect(settings_cell), cards.settings_button);
        if (gif_ == GifButton::shown)
            frame.explain(toolbar_rect(gif_cell(gif_)), cards.gif_button);
        if (debug_mode_ && *debug_mode_)
            frame.explain(toolbar_rect(debug_cell(gif_)), cards.debug_button);
        return;
    }
    const auto positions = layout();
    const float actions = positions.back() + actions_gap;
    const Vec2 half{panel_width / 2, (actions + bottom_margin) / 2};
    const float size = scale(viewport, density_, 2 * half.y);
    const auto rect = [&](float x, float y, float width, float height) {
        return ui::Rect{panel_to_screen(viewport, density_, half, {x, y}), Vec2{width, height} * size};
    };
    frame.explain(rect(0, 0, panel_width, 2 * half.y), cards.panel);
    for (std::size_t i = 0; i < rows_.size(); ++i)
        frame.explain(rect(0, positions[i] - band_above, panel_width, positions[i + 1] - positions[i]),
                      std::visit([](const auto &row) -> std::string_view { return row.card; }, rows_[i]));
    const float button_top = actions - (button_height - 7) / 2;
    const Button buttons[]{leave_button_for(leave_.label), resume_button, exit_button};
    const std::string_view ids[]{cards.leave, cards.resume, cards.exit};
    for (std::size_t i = 0; i < std::size(buttons); ++i)
        frame.explain(rect(buttons[i].left(), button_top, buttons[i].width, button_height), ids[i]);
}

}
