# Comments of include/kinetra/runtime/help_view.h

Raw material, not published: the comments removed from `include/kinetra/runtime/help_view.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Appearance of the help panel. Sizes are panel pixels, scaled so that `reference_view`
````

Before: `struct HelpStyle {`

## Line 14

````cpp
/// fills the window (at most 2x).
````

Before: `struct HelpStyle {`

## Line 16

````cpp
/// Window size in panel pixels at scale 1.
````

Before: `Vec2 reference_view{300, 210};`

## Line 18

````cpp
/// Expanded panel width; `expanded_height` zero sizes the height to the lines.
````

Before: `float width{286}, expanded_height{};`

## Line 20

````cpp
/// Top-left corner of the panel and of the first text line.
````

Before: `Vec2 origin{4, 4}, text_origin{10, 10};`

## Line 22

````cpp
/// Single line shown while collapsed.
````

Before: `std::string_view collapsed{"H: SHOW CONTROLS"};`

## Line 24

````cpp
/// Panel width while collapsed.
````

Before: `float collapsed_width{108};`

## Line 26

````cpp
/// Panel color.
````

Before: `Color background{0.025f, 0.035f, 0.06f};`

## Line 28

````cpp
/// Color of the lines, and of the first line (or the collapsed line).
````

Before: `Color text{0.9f, 0.93f, 1.f}, heading{0.55f, 1.f, 0.35f};`

## Line 30

````cpp
/// Id of the help panel's explain card (kinetra/view/ui/explain.h); empty for none.
````

Before: `std::string_view card{};`

## Line 34

````cpp
/// Screen pixels per panel pixel of the help panel in `viewport`: `style.reference_view` fills
````

Before: `inline float help_scale(Vec2 viewport, const HelpStyle &style = {}) {`

## Line 35

````cpp
/// it, at most 2x.
````

Before: `inline float help_scale(Vec2 viewport, const HelpStyle &style = {}) {`

## Line 40

````cpp
/// The help panel's rectangle in logical window pixels for `viewport`, showing `lines` lines
````

Before: `inline ui::Rect help_rect(Vec2 viewport, std::size_t lines, bool expanded, const HelpStyle &style = {}) {`

## Line 41

````cpp
/// when `expanded` and the collapsed line otherwise.
````

Before: `inline ui::Rect help_rect(Vec2 viewport, std::size_t lines, bool expanded, const HelpStyle &style = {}) {`

## Line 50

````cpp
/// Screen-space help content may include category headings and application sections.
````

Before: `inline void draw_help(Runtime &runtime, std::span<const std::string_view> lines, bool expanded,`

## Line 51

````cpp
/// Draw after world content; application bindings remain independent of the renderer.
````

Before: `inline void draw_help(Runtime &runtime, std::span<const std::string_view> lines, bool expanded,`

## Line 52

````cpp
///
````

Before: `inline void draw_help(Runtime &runtime, std::span<const std::string_view> lines, bool expanded,`

## Line 53

````cpp
/// Draws `lines` (10 panel pixels apart) when `expanded`, otherwise only the collapsed
````

Before: `inline void draw_help(Runtime &runtime, std::span<const std::string_view> lines, bool expanded,`

## Line 54

````cpp
/// line. The first line uses the heading color. The views must stay valid during the call.
````

Before: `inline void draw_help(Runtime &runtime, std::span<const std::string_view> lines, bool expanded,`

## Line 68

````cpp
/// Registers with `frame`, for explain mode, the help panel that draw_help() draws with the
````

Before: `inline void explain_help(ui::Frame &frame, Vec2 viewport, std::size_t lines, bool expanded,`

## Line 69

````cpp
/// same arguments, with `style.card`.
````

Before: `inline void explain_help(ui::Frame &frame, Vec2 viewport, std::size_t lines, bool expanded,`

## Line 74

````cpp
/// Optional visibility controller for applications using the default H binding.
````

Before: `struct HelpOverlay {`

## Line 76

````cpp
/// Whether the full help shows.
````

Before: `bool expanded{};`

## Line 78

````cpp
/// Toggles `expanded` when UiAction::help (H) starts this frame.
````

Before: `void update(const Input &input) {`

## Line 83

````cpp
/// Draws the help in its current state; see draw_help().
````

Before: `void draw(Runtime &runtime, std::span<const std::string_view> lines, const HelpStyle &style = {}) const {`

## Line 87

````cpp
/// Registers the help panel in its current state; see explain_help().
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, std::size_t lines, const HelpStyle &style = {}) const {`

## Line 92

````cpp
// namespace kinetra
````
