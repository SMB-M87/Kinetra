#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/font.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <cmath>
#include <iterator>
#include <stdexcept>
#include <string_view>

namespace kinetra {
namespace {
// Layout in logical panel pixels. A row's position is the top edge of its text; the row is
// clickable, and lights up, in a band around it.
constexpr float title_height = 22;
constexpr float first_row_y = 33;
constexpr float row_spacing = 18;
constexpr float band_above = 5;
constexpr float band_below = row_spacing - band_above;
// Extra space before the first help section, and between a section's last line and the
// next row.
constexpr float section_gap = 4;
constexpr float line_spacing = 12;
constexpr float lines_gap = 4;
// From where the next row would be to the text of the action buttons, with the rule between.
constexpr float actions_gap = 12;
constexpr float rule_above_actions = 11;
constexpr float bottom_margin = 22;
constexpr float button_height = 18;
// Columns: the state mark, and the label with the help lines below it.
constexpr float mark_x = 12;
constexpr float label_x = 24;
// The zoom buttons, like the steppers of a debug-menu row.
constexpr float stepper_width = 14;

/// A button of the action row: clickable and drawn `width` wide around `center`.
struct Button {
    std::string_view text;
    float center, width;
    constexpr float left() const { return center - width / 2; }
    constexpr float right() const { return center + width / 2; }
};
// The leave button's text is the application's; its width fits the longest LeaveAction label.
constexpr float leave_width = 72;
// The widest leave label in font pixels: the button inside its border, about ten capitals.
constexpr float leave_label_limit = leave_width - 4;
static_assert(text_width("LAUNCHER") <= leave_label_limit, "the default leave label must fit its button");
constexpr Button resume_button{"RESUME", SettingsOverlay::resume_x, 56};
constexpr Button exit_button{"EXIT", SettingsOverlay::exit_x, 40};

/// Screen position of `point`, in panel pixels, on a panel of half size `half` centered in
/// `viewport`: the one mapping that drawing, picking and SettingsOverlay::screen_point() share.
Vec2 panel_to_screen(Vec2 viewport, Vec2 half, Vec2 point) {
    return viewport / 2 + (point - half) * SettingsOverlay::scale(viewport);
}

/// The leave button for a label; the label is borrowed for the button's use.
Button leave_button_for(std::string_view label) {
    return {label, SettingsOverlay::leave_x, leave_width};
}

/// A toolbar button between `left` and `right`, in logical window pixels.
ui::Rect toolbar_rect(float left, float right) {
    using Overlay = SettingsOverlay;
    return {
        {left + Overlay::toolbar_inset, Overlay::toolbar_inset},
        {right - left - 2 * Overlay::toolbar_inset, Overlay::toolbar_height - 2 * Overlay::toolbar_inset}};
}

bool in_band(Vec2 point, float y) {
    return point.y >= y - band_above && point.y < y + band_below;
}
bool on_toolbar(Vec2 mouse, float left, float right) {
    return mouse.x >= left && mouse.x < right && mouse.y >= 0 && mouse.y < SettingsOverlay::toolbar_height;
}
bool is_section(const SettingsRow &row) {
    return std::holds_alternative<HelpSection>(row);
}
/// Width of `text` in font pixels as the overlay may draw it: the wider of the UI font and the
/// bitmap font that draw_text() falls back to, so wrapped text fits in either.
float info_width(std::string_view text) {
    return std::max(text_width(text), bitmap_text_width(text));
}
/// `text` in lines at most `width` font pixels wide: broken at spaces, and inside a word only
/// where one word is wider than a line, as a long file path is.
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
        // A word wider than a line goes in pieces of whole code points, at least one each, so
        // a name such as José in a path is never cut inside its UTF-8 sequence.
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
/// The right edge of an action row's button, in panel pixels.
float action_button_right(const ActionRow &row) {
    return SettingsOverlay::action_left + text_width(row.label) + SettingsOverlay::action_padding;
}
// From the button to the text beside it.
constexpr float info_gap = 6;
// The informing text ends here, as the rule of the action row does.
constexpr float info_right = SettingsOverlay::panel_width - SettingsOverlay::action_left;

/// The value a press at panel x coordinate `x` gives a slider row over `range`.
float slider_at(float x, ui::SliderRange range) {
    const float across = std::clamp((x - SettingsOverlay::slider_left) /
                                        (SettingsOverlay::slider_right - SettingsOverlay::slider_left),
                                    0.f, 1.f);
    return ui::slider_value(range.min + across * (std::max(range.min, range.max) - range.min), range);
}

/// One step of a slider over `range`: its step, or a twentieth of the range without steps.
float slider_notch(ui::SliderRange range) {
    return range.step > 0 ? range.step : (std::max(range.min, range.max) - range.min) / 20;
}

/// Which zoom button panel x coordinate `x` is on: -1 for out, 1 for in, 0 for neither.
/// Each zone is its button and half the gap to the other one.
int zoom_button_at(float x) {
    const float middle = (SettingsOverlay::zoom_out_x + SettingsOverlay::zoom_in_x) / 2;
    if (x < SettingsOverlay::zoom_out_x - stepper_width / 2 ||
        x > SettingsOverlay::zoom_in_x + stepper_width / 2)
        return 0;
    return x < middle ? -1 : 1;
}
} // namespace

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

float SettingsOverlay::scale(Vec2 viewport) {
    // 228 x 440 fits the tallest Lab panel, i4sim's with both help sections open, MY DATA's rows
    // and VOLUME (425 high; 407 when measured in SMB-M87/Kinetra-Lab#975, before the VOLUME row of
    // SMB-M87/Kinetra#355), and a margin. The scale never depends on the expanded state, so
    // opening a section does not resize the panel.
    return std::min({2.f, viewport.x / 228.f, viewport.y / 440.f});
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
    // One past the last row: where the next row would be.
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
    return panel_to_screen(viewport, half_extent(), point);
}

Vec2 SettingsOverlay::row_point(Vec2 viewport, std::size_t index) const {
    return row_point(viewport, index, label_x);
}

Vec2 SettingsOverlay::row_point(Vec2 viewport, std::size_t index, float x) const {
    // The middle of the band, so the point stays on the row whichever way its edges round.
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

void SettingsOverlay::apply(std::size_t index, float x, Camera2D &camera) {
    if (const auto *zoom_row = std::get_if<ZoomRow>(&rows_[index])) {
        const ZoomLimits limits = zoom_row->limits();
        if (const int direction = zoom_button_at(x))
            zoom(camera, static_cast<float>(direction), limits);
    } else if (const auto *toggle = std::get_if<ToggleRow>(&rows_[index]))
        *toggle->value = !*toggle->value;
    else if (const auto *slider = std::get_if<SliderRow>(&rows_[index])) {
        if (x >= slider_left && x < slider_right) {
            *slider->value = slider_at(x, slider->range);
            dragging_ = index;
        }
    } else if (const auto *action = std::get_if<ActionRow>(&rows_[index])) {
        if (x >= action_left && x < action_button_right(*action))
            action->on_press();
    } else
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
    } else if (const auto *action = std::get_if<ActionRow>(&rows_[focus_])) {
        if (ui[UiAction::confirm].started)
            action->on_press();
    } else if (ui[UiAction::confirm].started)
        // As a click on the label.
        apply(focus_, label_x, camera);
}

bool SettingsOverlay::update(const Input &input, Camera2D &camera) {
    const Actions<> ui = ui_actions(input);
    pointer_ = ui.point.position;
    const bool was_visible = visible_;
    // Ctrl acts when it is released, so Ctrl followed by Shift is still the debug shortcut
    // and never opens this panel first. A press whose key is not held, as scripted input
    // sends it, is a complete tap. Shift is no action: it only keeps the tap from counting.
    const bool shift = input.down(Key::shift) || input.hit(Key::shift);
    if (ui[UiAction::settings].started)
        control_armed_ = !shift;
    else if (shift || input.focus_lost)
        // A window that loses focus releases Ctrl without the user letting go of it, as when
        // a system shortcut that starts with Ctrl takes the focus away.
        control_armed_ = false;
    const bool tapped = control_armed_ && !ui[UiAction::settings].held;
    if (tapped)
        control_armed_ = false;
    if (tapped ||
        (!visible_ && ui.point.started && on_toolbar(ui.point.position, 0, settings_button_right))) {
        visible_ = !visible_;
        focus_ = no_focus;
        dragging_ = no_focus;
        return modal_ = was_visible || visible_;
    }
    modal_ = was_visible || visible_;
    if (dragging_ != no_focus) {
        // A drag ends when the button is released or the panel closes; while it lasts, the
        // pointer sets the value wherever it is, also beyond the bar.
        if (!visible_ || !ui.point.held || ui.point.started)
            dragging_ = no_focus;
        else {
            const auto &slider = std::get<SliderRow>(rows_[dragging_]);
            const Vec2 point =
                (ui.point.position - camera.viewport / 2) / scale(camera.viewport) + half_extent();
            *slider.value = slider_at(point.x, slider.range);
            return modal_;
        }
    }
    // A frame with a click takes the click alone, on the rows as drawn last frame: a confirm in
    // the same frame could move them, or press the same button a second time.
    if (visible_ && !ui.point.started)
        navigate(ui, camera);
    if (!visible_ || !ui.point.started)
        return modal_;
    // Positions are taken before this click changes any section, as drawn last frame.
    const auto positions = layout();
    const float actions = positions.back() + actions_gap;
    const Vec2 half{panel_width / 2, (actions + bottom_margin) / 2};
    // The inverse of panel_to_screen().
    const Vec2 point = (ui.point.position - camera.viewport / 2) / scale(camera.viewport) + half;
    if (point.x < 0 || point.x > panel_width)
        return true;
    auto on = [&](const Button &button) { return point.x >= button.left() && point.x < button.right(); };
    if (in_band(point, actions)) {
        if (on(leave_button_for(leave_.label))) {
            request_ = leave_.request;
            // The panel closes as the session leaves: a session that serves the request
            // itself, such as one with its own configuration page, shows that page next.
            visible_ = false;
        } else if (on(resume_button))
            visible_ = false;
        else if (on(exit_button))
            request_ = SessionRequest::exit;
        return true;
    }
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        if (!in_band(point, positions[i]))
            continue;
        apply(i, point.x, camera);
        break;
    }
    return true;
}

bool SettingsOverlay::update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,
                                   std::span<const DebugEntry> entries) {
    menu.screen_origin = debug_menu_origin;
    debug_open_ = false;
    if (modal_ || !debug_mode_) {
        menu.visible = false;
        menu.discard_typing();
        return false;
    }
    if (debug_chord(input)) {
        // The shortcut is also the way into the debug mode, so it never needs the panel.
        menu.visible = !*debug_mode_ || !menu.visible;
        *debug_mode_ = true;
    }
    if (!*debug_mode_) {
        menu.visible = false;
        menu.discard_typing();
        return false;
    }
    bool captured = menu.update(input, viewport, entries);
    const PointState point = ui_actions(input).point;
    if (on_toolbar(point.position, help_button_right, debug_button_right)) {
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
        const auto button = [&](std::string_view text, float left, float right, bool lit) {
            ui::draw_text_button(runtime, theme, toolbar_rect(left, right), text, 1, lit);
        };
        ui::draw_icon_text_button(runtime, theme, toolbar_rect(0, settings_button_right), ui::Icon::gear,
                                  "SETTINGS", 1, on_toolbar(pointer_, 0, settings_button_right));
        if (debug_mode_ && *debug_mode_)
            button("DEBUG", help_button_right, debug_button_right,
                   debug_open_ || on_toolbar(pointer_, help_button_right, debug_button_right));
        return;
    }
    const auto positions = layout();
    const float actions = positions.back() + actions_gap;
    const Vec2 half{panel_width / 2, (actions + bottom_margin) / 2};
    const float size = scale(camera.viewport);
    const Vec2 origin = panel_to_screen(camera.viewport, half, {0, 0});
    // Screen position of a point given in panel pixels, on a whole pixel.
    const auto at = [&](float x, float y) {
        const Vec2 point = panel_to_screen(camera.viewport, half, {x, y});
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
        // A zoom row is two buttons and an action row one; the others are clickable as a
        // whole. The row with the keyboard focus is lit whatever it holds.
        const bool lit = (on_row && !zoom_row && !action && !slider) || i == focus_;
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
            // Lit, as under the pointer: the focus looks like a hover, not a press.
            const bool lit_button = i == focus_ || (on_row && point.x >= action_left && point.x < right);
            ui::draw_text_button(
                runtime, theme,
                {at(action_left, y - band_above + 1), Vec2{right - action_left, row_spacing - 2} * size},
                action->label, size, lit_button);
            const Vec2 origin_info = info_origin(i);
            for (std::size_t k = 0; k < info_[i].lines.size(); ++k)
                text(info_[i].lines[k],
                     at(origin_info.x, origin_info.y + line_spacing * static_cast<float>(k)), colors.dim);
        } else if (slider) {
            // Lit, as the UI kit's slider is, under the pointer or while dragged; the focus
            // lights the row's band, as for the other rows.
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
        frame.explain(toolbar_rect(0, settings_button_right), cards.settings_button);
        if (debug_mode_ && *debug_mode_)
            frame.explain(toolbar_rect(help_button_right, debug_button_right), cards.debug_button);
        return;
    }
    const auto positions = layout();
    const float actions = positions.back() + actions_gap;
    const Vec2 half{panel_width / 2, (actions + bottom_margin) / 2};
    const float size = scale(viewport);
    // Screen rectangle of a rectangle given in panel pixels.
    const auto rect = [&](float x, float y, float width, float height) {
        return ui::Rect{panel_to_screen(viewport, half, {x, y}), Vec2{width, height} * size};
    };
    frame.explain(rect(0, 0, panel_width, 2 * half.y), cards.panel);
    // A row reaches down to the next row's band, so a help section's lines belong to it.
    for (std::size_t i = 0; i < rows_.size(); ++i)
        frame.explain(rect(0, positions[i] - band_above, panel_width, positions[i + 1] - positions[i]),
                      std::visit([](const auto &row) -> std::string_view { return row.card; }, rows_[i]));
    const float button_top = actions - (button_height - 7) / 2;
    const Button buttons[]{leave_button_for(leave_.label), resume_button, exit_button};
    const std::string_view ids[]{cards.leave, cards.resume, cards.exit};
    for (std::size_t i = 0; i < std::size(buttons); ++i)
        frame.explain(rect(buttons[i].left(), button_top, buttons[i].width, button_height), ids[i]);
}

} // namespace kinetra
