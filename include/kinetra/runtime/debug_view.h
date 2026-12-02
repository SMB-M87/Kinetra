#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdio>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/view/debug_arrow.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/label_stack.h>
#include <kinetra/view/trail.h>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {
/// Whether this frame's input is the debug shortcut, Shift+Ctrl: true on the frame the
/// second of the two keys goes down, in either order. A key that is pressed and released
/// within one frame counts as down for that frame.
inline bool debug_chord(const Input &input) {
    const bool shift = input.down(Key::shift) || input.hit(Key::shift);
    const bool control = input.down(Key::control) || input.hit(Key::control);
    return (input.hit(Key::control) && shift) || (input.hit(Key::shift) && control);
}

/// Shared screen-space debug controls: a panel that draws DebugEntry rows and maps clicks to
/// them. Layout is identical for drawing and picking; all pointer input inside the panel is
/// consumed, including held fire.
///
/// A row with a `set` function takes a typed number: digits typed while the pointer is on
/// the row start it, and the row shows them with a cursor in place of its value. Backspace
/// removes the last digit, Enter passes the number to `set`, and Escape, moving the pointer
/// off the row, or hiding the menu discards it, so a half-typed number never applies. While
/// a number is typed the menu takes the keyboard: keys_captured() tells the caller to
/// ignore this frame's keys.
///
/// Positions are logical window pixels. The layout constants below are panel pixels, which
/// scale() converts to screen pixels. The panel is not opened by a key of its own:
/// SettingsOverlay::update_debug() shows and hides it, and so may any other owner through
/// `visible`.
struct DebugMenu {
    /// Width of the panel, in panel pixels.
    static constexpr float panel_width = 216;
    /// Height of the title bar above the first row, in panel pixels.
    static constexpr float heading_height = 20;
    /// Height of one row, in panel pixels.
    static constexpr float row_height = 16;
    /// Distance from the panel's left and right edge to its content, in panel pixels.
    static constexpr float text_margin = 6;
    /// Distance from the top of a row to its text, in panel pixels.
    static constexpr float text_top = 4;
    /// Indentation per nesting level, and the width of the column that holds a row's state
    /// mark before its label, in panel pixels.
    static constexpr float indent = 10, mark_width = 10;
    /// Distance from the viewport's top-right corner to the default panel position, in
    /// panel pixels.
    static constexpr float screen_margin = 8;
    /// Width of a `[-]` or `[+]` button and the gap between the two, in panel pixels.
    static constexpr float stepper_width = 14, stepper_gap = 2;
    /// Left edge of the `[+]` button, flush with the right margin, in panel pixels.
    static constexpr float increase_left = panel_width - text_margin - stepper_width;
    /// Left edge of the `[-]` button, in panel pixels.
    static constexpr float decrease_left = increase_left - stepper_gap - stepper_width;
    /// Side of a row's color swatch at the right margin, in panel pixels.
    static constexpr float swatch_size = 7;
    /// Space below the last row, in panel pixels.
    static constexpr float bottom_padding = 4;
    /// Most digits a typed number holds; further digits are ignored. Seven reach a million.
    static constexpr std::size_t max_typed_digits = 7;

    /// Whether the panel shows.
    bool visible{};
    /// Last pointer position, used for hover highlighting in draw().
    Vec2 pointer{-1, -1};
    /// Negative x preserves the default right-aligned layout. Otherwise use fixed screen pixels.
    Vec2 screen_origin{-1, -1};
    /// Top-left corner of the panel for `viewport`: `screen_origin`, or near the top-right
    /// corner by default.
    Vec2 origin(Vec2 viewport) const {
        const float size = scale(viewport);
        return screen_origin.x < 0
                   ? Vec2{viewport.x - (panel_width + screen_margin) * size, screen_margin * size}
                   : screen_origin;
    }
    /// Screen pixels per panel pixel for a viewport: at most 1.5, and smaller on a low window,
    /// so about as many rows fit a 540-pixel window as an 800-pixel one.
    static float scale(Vec2 viewport) { return std::min({1.5f, viewport.x / 300.f, viewport.y / 420.f}); }
    /// Top edge of row `row` below the panel's top, in panel pixels.
    static constexpr float row_top(std::size_t row) {
        return heading_height + static_cast<float>(row) * row_height;
    }
    /// Height of a panel with `rows` rows, in panel pixels.
    static constexpr float height(std::size_t rows) { return row_top(rows) + bottom_padding; }
    /// Left edge of the label of a row at nesting level `depth`, in panel pixels. The state
    /// mark sits `mark_width` before it.
    static constexpr float label_left(int depth) {
        return text_margin + static_cast<float>(std::max(depth, 0)) * indent + mark_width;
    }
    /// Screen position, in logical window pixels, of `point`, given in panel pixels from the
    /// panel's top-left corner, for `viewport`. Drawing and picking map through it, so a test or
    /// a tool that clicks or reads the screen at a point it gives hits what the panel draws there.
    Vec2 screen_point(Vec2 viewport, Vec2 point) const { return origin(viewport) + point * scale(viewport); }
    /// Where a click runs row `row`'s action, in logical window pixels: half way down the row, at
    /// the left edge of a section heading's label (`label_left(0)`). That is on the label part of
    /// every row, whatever its depth, left of its buttons; the pointer there also takes digits
    /// typed for a row with `set`. A row past the last one gives a point below the panel, where a
    /// click is not the menu's. A tool or a test finds a row by it instead of copying the layout.
    Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }
    /// The point half way down row `row` at panel x coordinate `x`, in logical window pixels: for
    /// a click on a part of the row, such as the middle of its `[+]` button
    /// (`increase_left + stepper_width / 2`).
    Vec2 row_point(Vec2 viewport, std::size_t row, float x) const {
        return screen_point(viewport, {x, row_top(row) + row_height / 2});
    }

    /// Applies one frame of input: typing over a row with a `set` function, and a click on a
    /// row, which runs its `[-]` or `[+]` function or its action. Returns true when the
    /// pointer is over the visible panel, so the caller must ignore that pointer input; see
    /// keys_captured() for the keys.
    bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {
        pointer = input.mouse;
        const Vec2 point = (input.mouse - origin(viewport)) / scale(viewport);
        const bool captured = visible && point.x >= 0 && point.x <= panel_width && point.y >= 0 &&
                              point.y < height(entries.size());
        const auto row =
            captured && point.y >= heading_height && point.y < row_top(entries.size())
                ? std::optional(static_cast<std::size_t>((point.y - heading_height) / row_height))
                : std::nullopt;
        keys_captured_ = type(input, row, entries);
        if (input.clicked && row) {
            const auto &entry = entries[*row];
            switch (part_at(entry, point.x)) {
            case RowPart::decrease:
                entry.decrease();
                break;
            case RowPart::increase:
                entry.increase();
                break;
            case RowPart::label:
                if (entry.action)
                    entry.action();
                break;
            }
        }
        return captured;
    }

    /// Whether the last update() used the keyboard, because a number was being typed at its
    /// start or at its end, or a digit started one: the caller must ignore that frame's keys
    /// and text, so a digit, Enter or Escape does not also reach the application.
    bool keys_captured() const { return keys_captured_; }
    /// Whether a typed number waits for Enter.
    bool typing() const { return !typed_.empty(); }
    /// Discards a typed number. Call it when the menu stops being updated while it is hidden,
    /// so the number does not reappear when it shows again.
    void discard_typing() {
        typed_.clear();
        keys_captured_ = false;
    }

    /// Draws the panel in screen space when visible; pass the same entries as to update().
    void draw(Runtime &runtime, std::span<const DebugEntry> entries) const {
        if (!visible)
            return;
        const Vec2 viewport = runtime.camera.viewport;
        const float size = scale(viewport);
        const Vec2 origin = this->origin(viewport);
        // Screen position of a point given in panel pixels, on a whole pixel.
        const auto at = [&](float x, float y) { return overlay::snapped(screen_point(viewport, {x, y})); };
        overlay::draw_panel(runtime, origin, Vec2{panel_width, height(entries.size())} * size,
                            heading_height * size, "DEBUG", "SHIFT+CTRL", size);
        const Vec2 point = (pointer - origin) / size;
        for (std::size_t row = 0; row < entries.size(); ++row) {
            const auto &entry = entries[row];
            const float top = row_top(row);
            const bool on_row =
                point.x >= 0 && point.x <= panel_width && point.y >= top && point.y < top + row_height;
            const RowPart hovered = part_at(entry, point.x);
            const bool heading = entry.kind == DebugEntryKind::group && entry.depth == 0;
            const bool lit = on_row && hovered == RowPart::label && static_cast<bool>(entry.action);
            // The band stays inside the outline, which is one panel pixel wide.
            if (lit || heading)
                overlay::draw_rectangle(runtime, at(1, top), Vec2{panel_width - 2, row_height} * size,
                                        lit ? overlay::band_color : overlay::section_color);
            if (entry.rule_above)
                overlay::draw_rectangle(runtime, at(text_margin, top),
                                        {(panel_width - 2 * text_margin) * size, std::max(1.f, size)},
                                        overlay::rule_color);
            const float label = label_left(entry.depth);
            const bool active = entry.active && entry.active();
            draw_mark(runtime, entry.kind, active, at(label - mark_width, top + text_top), size);
            // Dim text is for a row that only shows something; a row with buttons or one that
            // takes a typed number is live.
            const bool adjustable = entry.increase || entry.decrease;
            const bool typed_here = typing() && row == typed_row_ && entry.label == typed_label_;
            draw_text(runtime, entry.label, at(label, top + text_top), size,
                      lit || heading                            ? overlay::bright_color
                      : entry.action || adjustable || entry.set ? overlay::text_color
                                                                : overlay::dim_color);
            float right = panel_width - text_margin;
            if (adjustable) {
                const Vec2 button{stepper_width * size, (row_height - 4) * size};
                if (entry.decrease)
                    overlay::draw_sign_button(runtime, at(decrease_left, top + 2), button, '-', size,
                                              on_row && hovered == RowPart::decrease);
                if (entry.increase)
                    overlay::draw_sign_button(runtime, at(increase_left, top + 2), button, '+', size,
                                              on_row && hovered == RowPart::increase);
                right = decrease_left - text_margin;
            }
            if (entry.swatch) {
                right -= swatch_size;
                overlay::draw_rectangle(runtime, at(right, top + text_top),
                                        Vec2{swatch_size, swatch_size} * size, *entry.swatch);
                right -= text_margin;
            }
            if (typed_here) {
                // The cursor marks the digits as not yet applied.
                const std::string value = typed_ + "_";
                draw_text(runtime, value, at(right - text_width(value), top + text_top), size,
                          overlay::bright_color);
            } else if (entry.value) {
                const std::string value = entry.value();
                draw_text(runtime, value, at(right - text_width(value), top + text_top), size,
                          overlay::value_color);
            }
        }
    }

  private:
    /// Digits typed over row `typed_row_`, not yet applied; empty while nothing is typed. The
    /// row's label is kept as well, because the rows are built anew every frame and an
    /// opened section can move another row to the same index.
    std::string typed_, typed_label_;
    std::size_t typed_row_{};
    /// What keys_captured() returns.
    bool keys_captured_{};

    /// The typing part of update(): `row` is the row under the pointer, if any. Returns
    /// whether the keyboard belonged to the menu this frame.
    bool type(const Input &input, std::optional<std::size_t> row, std::span<const DebugEntry> entries) {
        bool used = typing();
        const bool on_typed_row = row && *row == typed_row_ && entries[*row].label == typed_label_;
        if (typing() && (!on_typed_row || !entries[*row].set || input.hit(Key::escape))) {
            typed_.clear();
            return used;
        }
        if (!row || !entries[*row].set)
            return used;
        for (const char c : input.text) {
            if (c < '0' || c > '9')
                continue;
            if (!typing()) {
                typed_row_ = *row;
                typed_label_ = entries[*row].label;
            }
            if (typed_.size() < max_typed_digits)
                typed_ += c;
            used = true;
        }
        if (!typing())
            return used;
        if (input.hit(Key::backspace)) {
            typed_.pop_back();
        } else if (input.hit(Key::enter)) {
            const auto value = std::stoull(typed_);
            typed_.clear();
            entries[*row].set(value);
        }
        return used;
    }

    /// The part of a row a click or the pointer is on.
    enum class RowPart { label, decrease, increase };
    /// The part of `entry`'s row at panel x coordinate `x`. The gap between the two buttons
    /// is split between them and the `[+]` zone runs to the panel edge, so a near miss still
    /// hits the button it is closest to. A row without a button keeps that zone as label.
    static RowPart part_at(const DebugEntry &entry, float x) {
        const float middle = increase_left - stepper_gap / 2;
        if (entry.increase && x >= middle)
            return RowPart::increase;
        if (entry.decrease && x >= decrease_left - stepper_gap / 2 && x < middle)
            return RowPart::decrease;
        return RowPart::label;
    }
    /// Draws the state mark of a row of `kind` at screen position `corner`; a button has none.
    static void draw_mark(Runtime &runtime, DebugEntryKind kind, bool active, Vec2 corner, float size) {
        switch (kind) {
        case DebugEntryKind::button:
            break;
        case DebugEntryKind::check:
            draw_glyph(runtime, active ? overlay::check_on : overlay::check_off, corner, size,
                       active ? overlay::on_color : overlay::dim_color);
            break;
        case DebugEntryKind::choice:
            draw_glyph(runtime, active ? overlay::radio_on : overlay::radio_off, corner, size,
                       active ? overlay::on_color : overlay::dim_color);
            break;
        case DebugEntryKind::group:
            draw_glyph(runtime, active ? overlay::arrow_open : overlay::arrow_closed, corner, size,
                       overlay::accent_color);
            break;
        }
    }
};

/// The entries of a debug menu for one frame's update: `build()` while `menu` shows, and
/// none while it is hidden, when it takes no click and draws nothing. The entries are built
/// again on the frame after the shortcut shows the menu.
template <std::invocable Build>
std::vector<DebugEntry> entries_while_visible(const DebugMenu &menu, Build &&build) {
    return menu.visible ? std::forward<Build>(build)() : std::vector<DebugEntry>{};
}

/// Draw collision outlines at a stable two-pixel width without covering the body.
///
/// Circle outline in world coordinates, as 32 line segments.
inline void draw_debug_circle(Runtime &runtime, Vec2 center, float radius, Color color) {
    constexpr int segments = 32;
    for (int i = 0; i < segments; ++i) {
        const float a = static_cast<float>(i) * 6.283185307f / static_cast<float>(segments),
                    b = static_cast<float>(i + 1) * 6.283185307f / static_cast<float>(segments);
        runtime.line(center + Vec2{std::cos(a), std::sin(a)} * radius,
                     center + Vec2{std::cos(b), std::sin(b)} * radius, 2.f / runtime.camera.pixels_per_unit,
                     color);
    }
}
/// Outline of a box with half extents `half`, rotated by `angle` radians, at a two-pixel
/// width; world coordinates.
inline void draw_debug_box(Runtime &runtime, Vec2 center, Vec2 half, float angle, Color color) {
    const std::array<Vec2, 4> corners{
        {{-half.x, -half.y}, {half.x, -half.y}, {half.x, half.y}, {-half.x, half.y}}};
    for (std::size_t i = 0; i < corners.size(); ++i)
        runtime.line(center + rotated(corners[i], angle), center + rotated(corners[(i + 1) % 4], angle),
                     2.f / runtime.camera.pixels_per_unit, color);
}

/// Draws `arrow` (debug_arrow.h): its shaft, then its head as two lines or a filled triangle.
inline void draw_debug_arrow(Runtime &runtime, const DebugArrow &arrow, Color color) {
    runtime.line(arrow.start, arrow.shaft_end, arrow.width, color);
    if (arrow.filled_head) {
        const Vec2 head[]{arrow.tip, arrow.left, arrow.right};
        runtime.polygon(head, color);
        return;
    }
    runtime.line(arrow.tip, arrow.right, arrow.width, color);
    runtime.line(arrow.tip, arrow.left, arrow.width, color);
}

/// Draws `vector` as an arrow from `position` to `position + vector` in `style`, with strokes
/// for a `reference` length (debug_arrow.h): the arrow scales with the world, so it looks the
/// same at every zoom, and a zero vector draws nothing. Pass arrow_vector(value, limit,
/// reference) to draw a value as its share of a limit.
inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,
                             const ArrowStyle &style) {
    if (const auto arrow = debug_arrow(position, vector, reference, runtime.camera.pixels_per_unit, style))
        draw_debug_arrow(runtime, *arrow, color);
}

/// Draws the polyline from `start` through `route` in `color`, `width_pixels` wide on screen
/// at every zoom: a route of a debug layer. `to_world` maps a point of the caller's own
/// space (legacy pixels, a factory floor with y down) to the runtime's world; pass
/// std::identity when they are the same.
template <typename ToWorld>
void draw_debug_route(Runtime &runtime, Vec2 start, std::span<const Vec2> route, float width_pixels,
                      Color color, ToWorld to_world) {
    const float width = runtime.camera.world_length(width_pixels);
    for (const auto waypoint : route) {
        runtime.line(to_world(start), to_world(waypoint), width, color);
        start = waypoint;
    }
}

/// Draws `trail` as a polyline `width_pixels` wide on screen at every zoom, in `color` at its
/// newest point and fading to transparent at its oldest, so the direction of travel reads
/// without arrows. `to_world` maps the trail's points to the runtime's world, as in
/// draw_debug_route(). A trail of fewer than two points draws nothing.
template <typename ToWorld>
void draw_debug_trail(Runtime &runtime, const Trail &trail, Color color, float width_pixels,
                      ToWorld to_world) {
    const auto points = trail.points();
    const auto times = trail.times();
    if (points.size() < 2)
        return;
    const float width = runtime.camera.world_length(width_pixels);
    const double newest = times.back();
    for (std::size_t i = 1; i < points.size(); ++i) {
        const double age = newest - times[i];
        Color faded = color;
        faded.a = color.a * static_cast<float>(std::clamp(1 - age / trail.seconds(), 0.0, 1.0));
        runtime.line(to_world(points[i - 1]), to_world(points[i]), width, faded);
    }
}

/// Draws `text` in the bitmap font beside the world point `at`: its top-left corner lies
/// `offset` logical screen pixels from that point's place on screen, on whole pixels, so the
/// label keeps its size at every zoom. For a short value next to what it describes, such
/// as the time until a predicted contact.
inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,
                             Vec2 offset = {6, -10}) {
    draw_text(runtime, text, overlay::snapped(runtime.camera.world_to_screen(at) + offset), 1, color);
}

/// How DebugLabels draws its labels. Sizes are logical screen pixels at every zoom; the
/// defaults are the look of Kinetra-Lab's i4sim name labels.
struct DebugLabelStyle {
    /// Where the labels go (label_stack.h).
    LabelStackStyle stack{};
    /// Size of a font pixel in screen pixels (draw_text); above 0.
    float scale = 1;
    /// Colors of the text, of the box behind it and of the leader line to the anchor.
    Color text{1, 1, 1}, background{0.025f, 0.035f, 0.06f}, leader{0.7f, 0.7f, 0.7f};
    /// Width of the leader line; not negative.
    float leader_width = 1;
    /// How far the box behind the text reaches beyond it: left and right, above, and below.
    /// Not negative.
    float pad_side = 3, pad_above = 3, pad_below = 4;
};

/// Draws text labels above world points for one frame, stacked by a LabelStack so that no
/// label covers an earlier one: each label is a box behind its text and a leader line from
/// the point to the middle of the text's bottom edge, under its own box. Labels are drawn in
/// the order added, so the leader of a label that moved up crosses the labels below it. A
/// label is as wide as its characters' cells, six font pixels each, and seven font pixels
/// high (bitmap_text.h).
///
/// Borrows `runtime`, whose camera it reads on every add(); make one per frame, after the
/// camera is set. Not thread-safe.
class DebugLabels {
  public:
    /// Throws std::invalid_argument for an invalid stack style (LabelStack), a scale that is
    /// not finite and above zero, or a leader width or padding that is not finite and at
    /// least zero.
    explicit DebugLabels(Runtime &runtime, DebugLabelStyle style = {})
        : runtime_(runtime), style_(style), stack_(style.stack) {
        const auto size = [](float value) { return std::isfinite(value) && value >= 0; };
        if (!std::isfinite(style.scale) || style.scale <= 0 || !size(style.leader_width) ||
            !size(style.pad_side) || !size(style.pad_above) || !size(style.pad_below))
            throw std::invalid_argument("Invalid debug label style");
    }

    /// Draws `text` above the world point `at`, moved up until it is clear of the labels this
    /// object drew before. Throws std::invalid_argument for a point that the camera maps to
    /// no finite screen point, drawing nothing.
    void add(std::string_view text, Vec2 at) {
        const auto &camera = runtime_.camera;
        const Vec2 anchor = camera.world_to_screen(at);
        const float width = static_cast<float>(text.size()) * 6 * style_.scale;
        const float height = 7 * style_.scale;
        const Vec2 label = stack_.place(anchor, {width, height});
        // The leader goes first, so the box hides the part of it that runs under the text.
        runtime_.line(camera.screen_to_world(anchor), camera.screen_to_world(label + Vec2{width / 2, height}),
                      camera.world_length(style_.leader_width), style_.leader);
        // Center and half height of the padded box; whole numbers with the defaults, so the
        // sums keep the bits of the constants i4sim wrote by hand.
        const float middle = (height + style_.pad_below - style_.pad_above) / 2;
        const float half = (height + style_.pad_above + style_.pad_below) / 2;
        runtime_.box(camera.screen_to_world(label + Vec2{width / 2, middle}),
                     Vec2{width / 2 + style_.pad_side, half} / camera.pixels_per_unit, 0, style_.background);
        draw_text(runtime_, text, label, style_.scale, style_.text);
    }

    /// Where the labels drawn so far are (LabelStack::placed).
    const LabelStack &stack() const { return stack_; }

  private:
    Runtime &runtime_;
    DebugLabelStyle style_;
    LabelStack stack_;
};

/// Draws the part of `line`, a line `width` world units wide from `line[0]` to `line[1]`,
/// that lies within `radius` of its start, edges included: a body's own line drawn over
/// that body up to its edge (polyline_within).
inline void draw_debug_line_within(Runtime &runtime, std::array<Vec2, 2> line, float width, float radius,
                                   Color color) {
    const std::array<Vec2, 1> end{line[1]};
    const auto points = polyline_within(line[0], end, radius - width / 2);
    for (std::size_t i = 1; i < points.size(); ++i)
        runtime.line(points[i - 1], points[i], width, color);
}

/// Draws the part of the arrow that draw_debug_arrow() draws for the same `position`, `vector`,
/// `reference` and `style` that lies within `radius` of `position`: the whole arrow when it
/// ends inside, otherwise its shaft up to the edge.
inline void draw_debug_arrow_within(Runtime &runtime, Vec2 position, Vec2 vector, float reference,
                                    float radius, Color color, const ArrowStyle &style) {
    const auto arrow = debug_arrow(position, vector, reference, runtime.camera.pixels_per_unit, style);
    if (!arrow)
        return;
    if (arrow->length() <= radius - arrow->width / 2) {
        draw_debug_arrow(runtime, *arrow, color);
        return;
    }
    draw_debug_line_within(runtime, {arrow->start, arrow->tip}, arrow->width, radius, color);
}

/// Layout of the frame-time graph in logical screen pixels.
struct FrameTimeGraph {
    /// Height of the bar area; a bar this tall is `ceiling_ms` or longer.
    static constexpr float height = 60;
    /// Height including the background and captions, in logical pixels.
    static constexpr float total_height = height + 32;
    /// Frame time at the top of the bar area, in milliseconds.
    static constexpr float ceiling_ms = 50;
    /// Reference lines: one and two refreshes of a 60 Hz display.
    static constexpr float one_refresh_ms = 1000.f / 60, two_refreshes_ms = 2000.f / 60;
    /// Width of the graph: one pixel per frame held.
    static constexpr float width = float(FrameTimes::capacity);
    /// Top-left corner for `viewport`: the top-right corner, 12 pixels in. Kinetra-Lab keeps
    /// its toolbar and debug menu on the left and its statistics at the bottom.
    static Vec2 origin(Vec2 viewport) { return {viewport.x - width - 12, 8}; }
};

/// Draws `times` as a bar graph, newest on the right, with lines at 16.7 and 33.3 ms, and
/// below it the average and worst frame and how `runtime` paces frames (Runtime::pacing()),
/// in screen space at `origin` (logical pixels). A positive `scale` sizes the entire graph.
/// Bars up to one 60 Hz refresh (plus 5 % timer jitter) are green, up to two yellow, longer ones red.
inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {
    const auto &camera = runtime.camera;
    const float pixels_per_ms = FrameTimeGraph::height / FrameTimeGraph::ceiling_ms;
    // Screen-space rectangle from its top-left corner and size, like draw_text.
    const auto rectangle = [&](Vec2 corner, Vec2 size, Color color) {
        corner = origin + corner * scale;
        size = size * scale;
        runtime.box(camera.screen_to_world(corner + size / 2), size / 2 / camera.pixels_per_unit, 0, color);
    };
    rectangle({-4, -4}, {FrameTimeGraph::width + 8, FrameTimeGraph::total_height}, {0, 0, 0, 0.55f});
    const float bottom = FrameTimeGraph::height;
    const float first = FrameTimeGraph::width - float(times.size());
    for (std::size_t i = 0; i < times.size(); ++i) {
        const float ms = float(times[i] * 1000);
        const float bar = std::min(ms, FrameTimeGraph::ceiling_ms) * pixels_per_ms;
        const Color color = ms <= FrameTimeGraph::one_refresh_ms * 1.05f     ? Color{0.3f, 0.9f, 0.4f}
                            : ms <= FrameTimeGraph::two_refreshes_ms * 1.05f ? Color{1, 0.85f, 0.2f}
                                                                             : Color{1, 0.3f, 0.25f};
        rectangle({first + float(i), bottom - bar}, {1, bar}, color);
    }
    for (const float ms : {FrameTimeGraph::one_refresh_ms, FrameTimeGraph::two_refreshes_ms})
        rectangle({0, bottom - ms * pixels_per_ms}, {FrameTimeGraph::width, 1}, {1, 1, 1, 0.45f});
    char text[64];
    std::snprintf(text, sizeof text, "FRAME AVG %.1f MS WORST %.1f MS", times.average() * 1000,
                  times.worst() * 1000);
    draw_text(runtime, text, origin + Vec2{0, bottom + 4} * scale, scale, {1, 1, 1});
    // What spaces the frames decides how to read the bars: VSync gives even ones, a limiter
    // nearly even ones, and uncapped frames are as short as drawing allows.
    const int rate = static_cast<int>(std::lround(1 / runtime.frame_interval()));
    switch (runtime.pacing()) {
    case FramePacing::vsync:
        std::snprintf(text, sizeof text, "PACING VSYNC");
        break;
    case FramePacing::limited:
        std::snprintf(text, sizeof text, "PACING LIMIT %d HZ", rate);
        break;
    case FramePacing::uncapped:
        std::snprintf(text, sizeof text, "PACING UNCAPPED");
        break;
    }
    draw_text(runtime, text, origin + Vec2{0, bottom + 16} * scale, scale, {0.7f, 0.8f, 1});
}

/// Draws the frame-time graph at its default top-right position.
inline void draw_frame_times(Runtime &runtime, const FrameTimes &times) {
    draw_frame_times(runtime, times, FrameTimeGraph::origin(runtime.camera.viewport));
}
} // namespace kinetra
