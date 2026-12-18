# Comments of labs/i4sim/src/presentation/hud.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/presentation/hud.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
/// HUD lines the statistics keep, shown or not, so the message does not jump when they toggle.
````

Before: `constexpr int statistics_lines = 2;`

## Line 24

````cpp
/// An i4sim message is a sentence, or a path with its parse error, which four lines hold at
````

Before: `constexpr int max_message_lines = 4;`

## Line 25

````cpp
/// a common window width. A longer one is cut; its full text is on stderr and in the status.
````

Before: `constexpr int max_message_lines = 4;`

## Line 27

````cpp
/// Empty HUD line between the inspection and the description, as before the message moved here.
````

Before: `constexpr int description_gap = 2;`

## Line 30

````cpp
/// One number of a statistics line with its words, such as `CONTACTS 3`.
````

Before: `template <typename... Parts> std::string counter(const Parts &...parts) {`

## Line 37

````cpp
/// Run totals, with the counters of the coordination features that are on.
````

Before: `std::vector<HudCounter> totals_counters(const Simulation &simulation, double measured_ups) {`

## Line 40

````cpp
// Reached, then asked for, as in Demo.
````

Before: `std::vector<HudCounter> counters{`

## Line 41

````cpp
// Times show in seconds, never in ticks: the step is a numerical choice, not part of the factory.
````

Before: `std::vector<HudCounter> counters{`

## Line 57

````cpp
/// Run state and motion settings, with the wait counters of the traffic policies that are on.
````

Before: `std::vector<HudCounter> motion_counters(const Simulation &simulation) {`

## Line 84

````cpp
/// The counters as one line, a space between each two.
````

Before: `std::string line_text(const std::vector<HudCounter> &counters) {`

## Line 99

````cpp
/// Height of a HUD line at `place`'s scale.
````

Before: `float line_height(const HudPlace &place) {`

## Line 104

````cpp
/// Where HUD text `text` on line `line` lies, its left `before` the text before it on that line.
````

Before: `kinetra::ui::Rect text_rect(Vec2 viewport, const HudPlace &place, int line, std::string_view before,`

## Line 112

````cpp
/// Draws `text` on HUD line `line` at `place`.
````

Before: `void draw_line(Runtime &runtime, const HudPlace &place, std::string_view text, int line, Color color) {`

## Line 117

````cpp
/// Registers each counter of a statistics line on HUD line `line`.
````

Before: `void explain_counters(kinetra::ui::Frame &frame, Vec2 viewport, const HudPlace &place, int line,`

## Line 126

````cpp
// namespace
````

Before: `kinetra::ui::TouchControls<FactoryAction> touch_controls() {`

## Line 154

````cpp
// Between the inner edges of the left corner's controls and the right corner's.
````

Before: `float left = 0, right = viewport.x;`

## Line 162

````cpp
// A message wraps, so it counts at most as wide as the room holds at full scale: a long
````

Before: `if (!content.message.empty())`

## Line 163

````cpp
// one starts at the room's left and wraps at its right, never in a narrow middle.
````

Before: `if (!content.message.empty())`

## Line 167

````cpp
// The lines start where the widest is centered; a message wraps at the room's right.
````

Before: `const float start = std::max(left + hud::margin, (left + right - widest * scale) / 2);`

## Line 184

````cpp
/// The lines `message` takes at `place`: wrapped to its width, at most max_message_lines; none
````

Before: `std::vector<std::string> message_lines(const HudPlace &place, std::string_view message) {`

## Line 185

````cpp
/// for an empty message or a line too narrow for text.
````

Before: `std::vector<std::string> message_lines(const HudPlace &place, std::string_view message) {`

## Line 191

````cpp
// namespace
````

Before: `void draw_hud(Runtime &runtime, const Simulation &simulation, const HudContent &content) {`

## Line 200

````cpp
// The message's line comes from hud_lines(), so its test covers where the message is drawn:
````

Before: `const auto message = message_lines(place, content.message);`

## Line 201

````cpp
// its last line directly above the statistics, the lines before it above.
````

Before: `const auto message = message_lines(place, content.message);`

## Line 212

````cpp
// In the theme's value color: it stands out from the statistics without reading as an error.
````

Before: `draw_line(runtime, place, content.description, lines.description, runtime.theme().colors.value);`

## Line 239

````cpp
// The touch controls, over the HUD, as the session draws them (touch_controls()).
````

Before: `if (content.controls && content.controls->shown()) {`

## Line 258

````cpp
// In the lab's look (i4sim::theme(), which the session gives the Runtime): its accent, surface
````

Before: `const auto &colors = runtime.theme().colors;`

## Line 259

````cpp
// and text.
````

Before: `const auto &colors = runtime.theme().colors;`

## Line 265

````cpp
// The row: the play mark (14 pixels wide), 8 pixels, RUN at scale 2 and, when the box has
````

Before: `constexpr std::string_view hint = "CLICK OR SPACE";`

## Line 266

````cpp
// room for it with 14 pixels on each side, 12 pixels and the hint at scale 1; a box narrowed
````

Before: `constexpr std::string_view hint = "CLICK OR SPACE";`

## Line 267

````cpp
// for a small viewport shows the mark and RUN alone. The row is centered in the box.
````

Before: `constexpr std::string_view hint = "CLICK OR SPACE";`

## Line 274

````cpp
// The play mark: a triangle 16 pixels high, pointing right.
````

Before: `const Vec2 tip{left + mark_width, box.min.y + size.y / 2};`

## Line 280

````cpp
// RUN at scale 2 (14 pixels high) and the hint at scale 1 beside it, both centered on the
````

Before: `const float run_left = left + mark_width + run_gap;`

## Line 281

````cpp
// mark.
````

Before: `const float run_left = left + mark_width + run_gap;`

## Line 288

````cpp
// namespace i4sim
````
