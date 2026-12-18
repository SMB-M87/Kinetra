# Comments of tests/runtime_tests.cpp

Raw material, not published: the comments removed from `tests/runtime_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Graphics tests for the SDL2/OpenGL runtime and the session and launcher loops. They
````

Before: `#include <SDL2/SDL.h>`

## Line 2

````cpp
// open real windows, so they run only with KINETRA_TEST_GRAPHICS. Only one Runtime may
````

Before: `#include <SDL2/SDL.h>`

## Line 3

````cpp
// exist at a time; each case owns its own and closes it before the next case starts.
````

Before: `#include <SDL2/SDL.h>`

## Line 48

````cpp
/// Whether pushing an SDL2 text event crashes this SDL. On Windows, MSYS2's sdl2-compat 2.32.74,
````

Before: `bool pushed_text_crashes([[maybe_unused]] const SDL_version &linked) {`

## Line 49

````cpp
/// which runs SDL2 programs on SDL3, crashed inside SDL3's SDL_PushEvent on one (CI's Windows
````

Before: `bool pushed_text_crashes([[maybe_unused]] const SDL_version &linked) {`

## Line 50

````cpp
/// job, 2026-11-30). sdl2-compat reports patch 50 or later; SDL2's own releases end at 2.32.10.
````

Before: `bool pushed_text_crashes([[maybe_unused]] const SDL_version &linked) {`

## Line 51

````cpp
/// Text typed there arrives as SDL3's own events, which a test cannot push this way.
````

Before: `bool pushed_text_crashes([[maybe_unused]] const SDL_version &linked) {`

## Line 66

````cpp
/// One thing a keyboard, a mouse or the window does, sent both ways: to SDL as the event the
````

Before: `struct DeviceAction {`

## Line 67

````cpp
/// window reads, and to a SyntheticInput as the call a script makes.
````

Before: `struct DeviceAction {`

## Line 93

````cpp
/// Whole notches only: a fractional step cannot be pushed through sdl2-compat.
````

Before: `DeviceAction wheel_action(int notches) {`

## Line 123

````cpp
/// Session that records its calls and raises `request` from advance number `request_at` on.
````

Before: `struct ScriptedSession final : Session {`

## Line 131

````cpp
/// Called once, in the advance that raises the request.
````

Before: `std::function<void()> on_request;`

## Line 133

````cpp
/// Called in every render, before the frame is drawn.
````

Before: `std::function<void(Runtime &)> on_render;`

## Line 165

````cpp
/// Launcher registration whose factory hands out one ScriptedSession and records it.
````

Before: `struct ScriptedApplication {`

## Line 170

````cpp
/// Configuration names of the registration; none by default.
````

Before: `std::vector<std::string> configurations;`

## Line 173

````cpp
/// Previews the launcher asked for while the window's pointer rested on the card; the
````

Before: `int previews{};`

## Line 174

````cpp
/// registration opts out of them, so `created` counts started sessions only, wherever a
````

Before: `int previews{};`

## Line 175

````cpp
/// windowed run leaves the real pointer.
````

Before: `int previews{};`

## Line 177

````cpp
/// The configuration index of every session created, in order.
````

Before: `std::vector<std::size_t> started;`

## Line 179

````cpp
/// Handed to every session as ScriptedSession::on_request.
````

Before: `std::function<void()> on_request;`

## Line 181

````cpp
/// Handed to every session as ScriptedSession::on_render.
````

Before: `std::function<void(Runtime &)> on_render;`

## Line 183

````cpp
/// Called by the factory before it creates a session.
````

Before: `std::function<void()> on_create;`

## Line 185

````cpp
/// The registration's theme.
````

Before: `std::optional<ui::Theme> theme;`

## Line 187

````cpp
/// The registration's refresh hook; none by default.
````

Before: `std::function<LaunchChoice()> refresh;`

## Line 210

````cpp
// namespace
````

Before: `TEST_CASE("a SyntheticInput gives the Input the window fills for the same events") {`

## Line 225

````cpp
// Every frame: what happens before its poll. An empty frame shows what stays and what
````

Before: `const std::vector<std::vector<DeviceAction>> frames{`

## Line 226

````cpp
// is reported once; a press and a release in one frame are a tap or a click.
````

Before: `const std::vector<std::vector<DeviceAction>> frames{`

## Line 253

````cpp
// The window reads the pointer from the mouse itself, which no event can place here.
````

Before: `const Input scripted = device.move_to(window.mouse).next_frame();`

## Line 268

````cpp
/// Pushes a finger event at logical pixel `position` of a window `size` wide and high.
````

Before: `void finger(Uint32 type, SDL_FingerID id, Vec2 position, Vec2 size) {`

## Line 277

````cpp
// namespace
````

Before: `TEST_CASE("poll() reads SDL's finger events as the fingers a SyntheticInput scripts") {`

## Line 282

````cpp
// the window's logical size
````

Before: `SyntheticInput device;`

## Line 302

````cpp
// Touch neither clicks nor moves the mouse's button: one tap is read once.
````

Before: `CHECK_FALSE(window.clicked);`

## Line 338

````cpp
// SDL's mouse state moves, as a touch-made motion moves it; only the event's `which` says
````

Before: `SDL_WarpMouseInWindow(window, 200, 150);`

## Line 339

````cpp
// that touch made it.
````

Before: `SDL_WarpMouseInWindow(window, 200, 150);`

## Line 358

````cpp
// The mouse's own motion still moves it, to where SDL has it.
````

Before: `motion.motion.which = 0;`

## Line 368

````cpp
// the pointer's first position is no move
````

Before: `press(SDLK_RETURN);`

## Line 377

````cpp
// kept: no event this frame
````

Before: `SDL_Event event{};`

## Line 423

````cpp
// A press and release within one poll is still a press.
````

Before: `push_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT, true);`

## Line 431

````cpp
// The stick holding the same direction keeps it down without a second press.
````

Before: `axis(SDL_CONTROLLER_AXIS_LEFTY, 30000);`

## Line 448

````cpp
// An unplugged controller lets go of what it held.
````

Before: `button(SDL_CONTROLLER_BUTTON_DPAD_UP, true);`

## Line 511

````cpp
// Text events add up within a frame, and the next poll starts empty.
````

Before: `SDL_version linked{};`

## Line 538

````cpp
// Fill the mouse events as SDL fills real ones, with whole notches in `y` and the exact
````

Before: `event = {};`

## Line 539

````cpp
// delta in `preciseY`. sdl2-compat (Arch, WSL2) returns a pushed wheel event with `y`
````

Before: `event = {};`

## Line 540

````cpp
// replaced by its `mouseY` (0 here) and `preciseY` set from `y`, so this check fails
````

Before: `event = {};`

## Line 541

````cpp
// there when poll() reads `y`. A fractional step cannot be pushed through sdl2-compat.
````

Before: `event = {};`

## Line 580

````cpp
// The pixel just above the window's center, as OpenGL's bottom-up row 120 was.
````

Before: `auto pixels = runtime.reader().frame().pixel(160, 119);`

## Line 590

````cpp
// An arrow scales with the world: at 5 and at 50 pixels per unit the same arrow, 20 and 2
````

Before: `for (const float zoom : {5.f, 50.f}) {`

## Line 591

````cpp
// units long for a reference as long, lies on the same 100 pixels from the window's
````

Before: `for (const float zoom : {5.f, 50.f}) {`

## Line 592

````cpp
// center (160, 120), so the same pixels show it.
````

Before: `for (const float zoom : {5.f, 50.f}) {`

## Line 596

````cpp
// A velocity: a shaft 4 pixels wide and a filled head about 15 pixels long and 12 wide,
````

Before: `runtime.begin({0, 0, 0, 1});`

## Line 597

````cpp
// from the tip at (260, 120).
````

Before: `runtime.begin({0, 0, 0, 1});`

## Line 611

````cpp
// A force: a shaft 6 pixels wide and a filled head, 24 pixels long and 20 wide.
````

Before: `runtime.begin({0, 0, 0, 1});`

## Line 621

````cpp
// A tenth of the value is a tenth of the arrow: nothing is stretched to a shortest length.
````

Before: `runtime.begin({0, 0, 0, 1});`

## Line 628

````cpp
// No value, no arrow.
````

Before: `runtime.begin({0, 0, 0, 1});`

## Line 634

````cpp
// Far zoomed out a shaft would be a fifth of a pixel wide: it is drawn one pixel wide.
````

Before: `runtime.camera.pixels_per_unit = 1;`

## Line 642

````cpp
// Read a full circle back to verify both coverage and a fractional-alpha edge.
````

Before: `runtime.camera.pixels_per_unit = 50;`

## Line 647

````cpp
// Rows from the top; the circle is symmetric about the window's center, so the distances
````

Before: `const auto &image = runtime.reader().frame().rgba;`

## Line 648

````cpp
// below are the same as with OpenGL's bottom-up rows.
````

Before: `const auto &image = runtime.reader().frame().rgba;`

## Line 667

````cpp
// Resize the real window in both directions; synthetic events alone
````

Before: `for (const auto size : {Vec2{640, 360}, Vec2{200, 150}}) {`

## Line 668

````cpp
// would not exercise the logical size and drawable size queries.
````

Before: `for (const auto size : {Vec2{640, 360}, Vec2{200, 150}}) {`

## Line 690

````cpp
// The pixel just above and left of the center. SDL's offscreen driver keeps the
````

Before: `pixels = frame.pixel(width / 2 - 1, height / 2 - 1);`

## Line 691

````cpp
// surface of the window's first size, so the frame beyond 320 x 240 is undefined there,
````

Before: `pixels = frame.pixel(width / 2 - 1, height / 2 - 1);`

## Line 692

````cpp
// and the center of the 640 x 360 window lies just outside it.
````

Before: `pixels = frame.pixel(width / 2 - 1, height / 2 - 1);`

## Line 711

````cpp
// Frames before read_back(true) are not kept.
````

Before: `runtime.reader().read_back(true);`

## Line 713

````cpp
// Switched on, but no end() since.
````

Before: `const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(point); };`

## Line 714

````cpp
// A red box in the top-left quarter and a translucent one in the bottom-right, on blue.
````

Before: `const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(point); };`

## Line 743

````cpp
// The next read-back frame replaces the stored one in place.
````

Before: `runtime.begin({0, 1, 0, 1});`

## Line 748

````cpp
// Already on: the frame stays.
````

Before: `CHECK_NOTHROW(runtime.reader().frame());`

## Line 770

````cpp
// A square, shadowless panel frame draws exactly what the overlays' own pieces draw: the
````

Before: `auto square = ui::default_theme();`

## Line 771

````cpp
// default theme (style "Calm") with its corners squared and its shadow taken away.
````

Before: `auto square = ui::default_theme();`

## Line 785

````cpp
// A rounded corner leaves the rectangle's corner pixel to the background.
````

Before: `const ui::FrameStyle rounded{.fill = {1, 0, 0, 1}, .radius = 20};`

## Line 794

````cpp
// A border rings the fill on every side, also round a rounded corner.
````

Before: `const ui::FrameStyle bordered{`

## Line 804

````cpp
// A hard shadow shows below the panel; a blurred one fades out across its edge.
````

Before: `ui::FrameStyle shadowed{.fill = {1, 0, 0, 1}, .shadow = {0, 0, 0, 1}, .shadow_offset = {0, 10}};`

## Line 815

````cpp
// The shadow's edge: half way through its fade.
````

Before: `CHECK(edge[2] > 60);`

## Line 820

````cpp
// A titled panel's title bar follows the body's rounded top: at scale 2 the corner pixel
````

Before: `runtime.begin({0, 0, 1, 1});`

## Line 821

````cpp
// outside the arc is not title-bar colored (a square bar would stick out past the outline).
````

Before: `runtime.begin({0, 0, 1, 1});`

## Line 826

````cpp
// An icon draws its set pixels in the given color at its scale: check_on is a filled 5x5
````

Before: `runtime.begin({0, 0, 1, 1});`

## Line 827

````cpp
// square in rows 1 to 5, so at scale 2 from (60, 60) the pixel (65, 65) is set and (65, 61) not.
````

Before: `runtime.begin({0, 0, 1, 1});`

## Line 833

````cpp
// Text by role in a pixel theme is the bitmap font: the top-left pixel of "E" at scale 2
````

Before: `auto pixel_theme = ui::default_theme();`

## Line 834

````cpp
// (title size 2 at scale 1) is set, the pixel right of its 10-pixel row is not, in the role's color
````

Before: `auto pixel_theme = ui::default_theme();`

## Line 835

````cpp
// unless one is given.
````

Before: `auto pixel_theme = ui::default_theme();`

## Line 843

````cpp
// A faded polygon needs pairs of points: a band edge without its outer point is refused.
````

Before: `runtime.begin({0, 0, 1, 1});`

## Line 874

````cpp
// no touch yet: hidden
````

Before: `device.touch_tap(1, {160, 60});`

## Line 877

````cpp
// the stick's knob
````

Before: `CHECK(at(states[0].center - Vec2{states[0].radius - 1, states[0].radius - 1}) == background);`

## Line 878

````cpp
// the button
````

Before: `CHECK(at(states[0].center - Vec2{states[0].radius - 1, states[0].radius - 1}) == background);`

## Line 879

````cpp
// Round in a theme with rounded corners: the stick's bounding corner stays empty.
````

Before: `CHECK(at(states[0].center - Vec2{states[0].radius - 1, states[0].radius - 1}) == background);`

## Line 883

````cpp
// a key hides them
````

Before: `SettingsOverlay settings({});`

## Line 885

````cpp
// The SETTINGS button draws the gear in front of its word: the gear's middle pixel is set.
````

Before: `SettingsOverlay settings({});`

## Line 905

````cpp
// Within one step of a byte: the conversion of a channel may round either way.
````

Before: `const auto shows = [&](Vec2 point, Color color) {`

## Line 934

````cpp
// The surface is slightly see-through: over the black background it shows darkened.
````

Before: `const Color surface{c.surface.r * c.surface.a, c.surface.g * c.surface.a, c.surface.b * c.surface.a};`

## Line 937

````cpp
// The title bar keeps inside the rounded border: the pixel just inside the corner is not it.
````

Before: `CHECK_FALSE(shows(outer.corner + Vec2{1, 1}, c.title_bar));`

## Line 941

````cpp
// The theme rounds its corners, so the edges are checked half way along the top.
````

Before: `CHECK(shows(run.corner + Vec2{run.size.x / 2, 0}, c.border));`

## Line 945

````cpp
// The slider is filled with the accent up to its value, half way, and not beyond.
````

Before: `CHECK(shows(speed.corner + Vec2{speed.size.x / 2 - 4, 2}, c.accent));`

## Line 948

````cpp
// The selected row is banded; the others keep the list's own fill.
````

Before: `CHECK(shows(ui::list_row(frame, rows, state, 1).corner + Vec2{190, 3}, c.band));`

## Line 991

````cpp
// A text field with the keys is lit: the accent edges it.
````

Before: `CHECK(shows(field.corner + Vec2{field.size.x / 2, 0}, c.accent));`

## Line 995

````cpp
// The legend's first row shows its swatch; the bar is filled a quarter of the way.
````

Before: `const ui::Rect row = ui::legend_row(frame, legend, legend_state, 0);`

## Line 1044

````cpp
// Outside the card the white picture is darkened to 45 %; the badge is filled in the accent.
````

Before: `CHECK(shows({2, 2}, {0.45f, 0.45f, 0.45f}));`

## Line 1051

````cpp
/// Whether the current context is OpenGL ES (a KINETRA_GLES3 build) rather than desktop OpenGL.
````

Before: `bool context_is_es() {`

## Line 1056

````cpp
// namespace
````

Before: `TEST_CASE("the Runtime draws through its build's OpenGL API: ES 3.0 with KINETRA_GLES3, 3.3 core otherwise") {`

## Line 1071

````cpp
// The shape shader compiles in the build's GLSL; the other tests draw text and images.
````

Before: `runtime.begin({0, 0, 0, 1});`

## Line 1079

````cpp
// An odd width: at an alignment of 8, OpenGL would pad each 4 * 161-byte row to 648.
````

Before: `Runtime runtime("Kinetra read-back pack state", 161, 121);`

## Line 1083

````cpp
// State a caller may leave behind. Each piece alone would make glReadPixels overrun its
````

Before: `GLuint pack_buffer{};`

## Line 1084

````cpp
// destination, shift the rows, or write into the pack buffer instead of the frame.
````

Before: `GLuint pack_buffer{};`

## Line 1095

````cpp
// The window's read buffer, other than the drawn one; OpenGL ES allows only GL_BACK and GL_NONE.
````

Before: `const GLenum window_read_buffer = context_is_es() ? GL_NONE : GL_FRONT;`

## Line 1098

````cpp
// A framebuffer object bound for reading, with its own read buffer: the read must take the
````

Before: `GLuint framebuffer{}, color{};`

## Line 1099

````cpp
// window's frame, and give the object and both read buffers back unchanged.
````

Before: `GLuint framebuffer{}, color{};`

## Line 1109

````cpp
// A red box at the top-left corner, on blue: a shifted read would move it.
````

Before: `const auto units = runtime.camera.pixels_per_unit;`

## Line 1161

````cpp
// A fixed history makes the bars predictable: every frame within one 60 Hz refresh.
````

Before: `FrameTimes times;`

## Line 1168

````cpp
// Read the bar area's bottom row, just above the bars' base, from the presented frame.
````

Before: `const Vec2 origin = FrameTimeGraph::origin(runtime.camera.viewport);`

## Line 1189

````cpp
// Longer than any empty frame takes, so a measured frame cannot be mistaken for it.
````

Before: `constexpr double fixed = 1;`

## Line 1208

````cpp
/// Whether the frame the last end() read back shows `expected` at logical screen pixel
````

Before: `bool presented(const Runtime &runtime, Vec2 point, Color expected) {`

## Line 1209

````cpp
/// `point` (Y down), within rounding. The case must have called reader().read_back(true).
````

Before: `bool presented(const Runtime &runtime, Vec2 point, Color expected) {`

## Line 1220

````cpp
/// The pixels of the frame in `box` (logical pixels) within `tolerance` of `color` on every
````

Before: `int inked(const Runtime &runtime, Aabb box, Color color, float tolerance = 48) {`

## Line 1221

````cpp
/// channel. Text is antialiased, so its tests look for ink in the area a glyph covers instead
````

Before: `int inked(const Runtime &runtime, Aabb box, Color color, float tolerance = 48) {`

## Line 1222

````cpp
/// of at one pixel.
````

Before: `int inked(const Runtime &runtime, Aabb box, Color color, float tolerance = 48) {`

## Line 1241

````cpp
/// The box of the text that draw_text() draws from `origin` at `scale`: from the origin, as
````

Before: `Aabb text_box(Vec2 origin, std::string_view text, float scale) {`

## Line 1242

````cpp
/// wide as text_width(), and the capitals' height.
````

Before: `Aabb text_box(Vec2 origin, std::string_view text, float scale) {`

## Line 1246

````cpp
// namespace
````

Before: `TEST_CASE("RGBA images keep their row order and blend between ordinary shapes") {`

## Line 1265

````cpp
// Filter the opaque/transparent boundary.
````

Before: `CHECK(presented(runtime, {230, 190}, {0, 0, 1}));`

## Line 1280

````cpp
// The brightest red of the frame in `box`: the ink of a glyph at its strongest.
````

Before: `const auto brightest = [&](Aabb box) {`

## Line 1324

````cpp
// Clamped to 0 to 1, and a nonfinite factor refused without changing the opacity.
````

Before: `{`

## Line 1341

````cpp
// Straight alpha: red at half coverage.
````

Before: `const auto opaque = std::make_shared<const RgbaImage>(1, 1, white);`

## Line 1355

````cpp
// A refused factor inside a scope leaves the scope's opacity.
````

Before: `CHECK_THROWS_AS(ScopedOpacity(runtime.renderer(), INFINITY), std::invalid_argument);`

## Line 1361

````cpp
// Half of the white over half of the blue.
````

Before: `CHECK(presented(runtime, {40, 40}, {0.5f, 0.5f, 1}));`

## Line 1363

````cpp
// The half-covering red at half opacity: a quarter red over three quarters of the blue.
````

Before: `CHECK(presented(runtime, {100, 40}, {0.25f, 0, 0.75f}));`

## Line 1377

````cpp
// The brightest value of `channel` in the frame within `area`.
````

Before: `const auto brightest = [&](Aabb area, std::size_t channel) {`

## Line 1388

````cpp
// Blue ink in a red outline, so the red channel holds the outline alone.
````

Before: `const auto draw = [&](float opacity) {`

## Line 1432

````cpp
// Over black, a color of alpha a at opacity o shows as its channels times a times o.
````

Before: `const auto over_black = [](Color color, float opacity) {`

## Line 1447

````cpp
// The scene in world units at four pixels each, then translated and 250 times larger: the
````

Before: `struct Frame {`

## Line 1448

````cpp
// same pixels either way.
````

Before: `struct Frame {`

## Line 1467

````cpp
// Upright: 3 wide and 8 high on each side.
````

Before: `Body triangle;`

## Line 1473

````cpp
// Its tip points to -X, at x = 14.
````

Before: `const auto shown = [&](Vec2 point, Color color) {`

## Line 1496

````cpp
// The headings run from each center to its extent along the turned X axis.
````

Before: `CHECK_MESSAGE(shown({-16, 10}, headings ? heading : circle_color), "the circle's heading");`

## Line 1525

````cpp
// This fixed-function state is invalid in the core profile.
````

Before: `CHECK_THROWS_AS(runtime.renderer().image(second, corner, size), std::runtime_error);`

## Line 1537

````cpp
/// Brightness 0 to 255 of the red channel along drawable row `y` from drawable column `from`
````

Before: `std::vector<int> scanline(const Runtime &runtime, int y, int from, int to) {`

## Line 1538

````cpp
/// to `to`.
````

Before: `std::vector<int> scanline(const Runtime &runtime, int y, int from, int to) {`

## Line 1546

````cpp
/// The runs of `row` brighter than half.
````

Before: `int ink_runs(const std::vector<int> &row) {`

## Line 1553

````cpp
// namespace
````

Before: `TEST_CASE("a forced text fallback draws and measures in the bitmap font, and lifts again") {`

## Line 1563

````cpp
// Right-aligned to x = 300 by drawn_text_width(): the bitmap text ends there, and starts
````

Before: `constexpr float scale = 2, right = 300;`

## Line 1564

````cpp
// where its own width says.
````

Before: `constexpr float scale = 2, right = 300;`

## Line 1589

````cpp
// With the distance field available, text is measured as the UI font draws it.
````

Before: `CHECK(drawn_text_width(runtime, "Wide value") == text_width("Wide value"));`

## Line 1603

````cpp
// A row through the upper half of the capital, above the H's bar: two stems.
````

Before: `const auto upper = scanline(runtime, drawable(origin.y + 0.25f * font::cap_height * scale),`

## Line 1610

````cpp
// The acute accent stands above the x-height, over the e.
````

Before: `const Aabb accent{origin + Vec2{h, -0.2f * font::cap_height * scale},`

## Line 1636

````cpp
// Pixels that are neither background nor stem: the antialiased edges of the two stems.
````

Before: `const auto soft =`

## Line 1683

````cpp
/// The parts of the menu's card in slot `slot`, as LaunchMenu::draw() draws it in `runtime`.
````

Before: `ui::PictureCardLayout drawn_card(const LaunchMenu &menu, const Runtime &runtime, std::size_t slot) {`

## Line 1691

````cpp
// namespace
````

Before: `TEST_CASE("the menu's cards draw their pictures, and the overlay grows over the focused one") {`

## Line 1715

````cpp
// The overlay is wider than its card, so it covers the first card's picture at its right edge.
````

Before: `const Vec2 covered{overlay->panel.left() + 2, overlay->picture.center().y};`

## Line 1722

````cpp
/// Session that clears its frame to `background` and draws a blue box of a third of its view
````

Before: `struct PaintingSession final : Session {`

## Line 1723

````cpp
/// at the camera's center.
````

Before: `struct PaintingSession final : Session {`

## Line 1737

````cpp
// namespace
````

Before: `TEST_CASE("draw_into draws a session's frame into a rectangle and leaves the rest of the frame") {`

## Line 1752

````cpp
// After it the frame draws over the whole window again, unclipped.
````

Before: `runtime.renderer().box(runtime.camera.screen_to_world({600, 340}),`

## Line 1817

````cpp
// The pointer leaves the card: the overlay goes, and the preview with it.
````

Before: `menu.update(device.move_to({2, viewport.y - 2}).next_frame(), viewport);`

## Line 1845

````cpp
// The frame goes on unclipped, and another draw_into() is allowed.
````

Before: `runtime.renderer().box(runtime.camera.screen_to_world({600, 340}),`

## Line 1875

````cpp
/// Session that records the theme's surface color and the frames it renders.
````

Before: `struct ThemeSession final : Session {`

## Line 1888

````cpp
// namespace
````

Before: `TEST_CASE("draw_preview draws nothing before the first frame, then in the application's theme") {`

## Line 1984

````cpp
// Inside a button, clear of its border and of its centered label.
````

Before: `const auto button = [&](const ui::Rect &rect) {`

## Line 2006

````cpp
// Two lines at 640 pixels: a long run of E, then a short word. The short second line shows
````

Before: `std::string error;`

## Line 2007

````cpp
// which line is drawn where.
````

Before: `std::string error;`

## Line 2016

````cpp
// The text box of line `i`, as error_panel::draw places it.
````

Before: `const auto line_box = [&](int i, std::string_view text) {`

## Line 2021

````cpp
// The part of each line's band past the short second line's end.
````

Before: `const auto past_second = [&](int i) {`

## Line 2053

````cpp
// Two lines at 640 pixels: a long run of E, then a short word.
````

Before: `std::string message;`

## Line 2084

````cpp
// The point maps to the whole screen pixel (180, 140); a leader two pixels wide covers the
````

Before: `const Vec2 at{10, -10};`

## Line 2085

````cpp
// pixels on both sides of x = 180.
````

Before: `const Vec2 at{10, -10};`

## Line 2096

````cpp
// The first label's text is centered on x = 180 with its top at 124, the second one step of
````

Before: `const float width = text_width("EE");`

## Line 2097

````cpp
// 14 higher.
````

Before: `const float width = text_width("EE");`

## Line 2142

````cpp
// The area of the first character of line `line` in the label column (0) or the value
````

Before: `const auto cell = [](Aabb panel, int line, int column) {`

## Line 2143

````cpp
// column (1), as the inspector lays them out: text at scale 1 from (8, 28), lines 13 apart,
````

Before: `const auto cell = [](Aabb panel, int line, int column) {`

## Line 2144

````cpp
// values from the middle of the text area.
````

Before: `const auto cell = [](Aabb panel, int line, int column) {`

## Line 2165

````cpp
// The first visible line here is a continuation of the long value, without its label.
````

Before: `CHECK(blank(cell(box, 0, 0)));`

## Line 2177

````cpp
// Four rows now fit. They start with a continuation and still end at LAST.
````

Before: `CHECK(blank(cell(larger, 0, 0)));`

## Line 2201

````cpp
// The check sits left of the close button: its mark's first column, rows 1 to 5, is lit
````

Before: `const Vec2 lock{box.max.x - 3 - 18 - 4 - 54, box.min.y + 3};`

## Line 2202

````cpp
// in both states. The mark is placed on whole pixels around the title bar's middle.
````

Before: `const Vec2 lock{box.max.x - 3 - 18 - 4 - 54, box.min.y + 3};`

## Line 2212

````cpp
// Without a lock: no mark, and a click there is only a click on the title bar.
````

Before: `draw();`

## Line 2219

````cpp
// Off, then on: the mark in its color, and a click toggles without closing.
````

Before: `snapshot.lock = false;`

## Line 2230

````cpp
// The close button still closes and toggles nothing.
````

Before: `pointer.move_to({box.max.x - 12, box.min.y + 12});`

## Line 2264

````cpp
// One frame's input reaches both panels, as in a session.
````

Before: `SyntheticInput pointer;`

## Line 2292

````cpp
// A point of the panel, given in panel pixels.
````

Before: `const auto at = [&](float x, float y) { return menu.screen_point(runtime.camera.viewport, {x, y}); };`

## Line 2314

````cpp
// The row under the pointer lights up when a click would do something.
````

Before: `menu.pointer = menu.row_point(runtime.camera.viewport, 3, 120);`

## Line 2353

````cpp
// The leave button centers its label: a wider label starts left of where LAUNCHER does.
````

Before: `const float launcher_left = SettingsOverlay::leave_x - text_width("LAUNCHER") / 2;`

## Line 2358

````cpp
// A label of wide letters, 66 font pixels against LAUNCHER's 54.
````

Before: `SettingsOverlay difficulty({ToggleRow{"STATISTICS", &statistics}, ToggleRow{"DEBUG MODE", &debug},`

## Line 2419

````cpp
// Three pixels inside a button, as the SETTINGS check at {6, 6} is.
````

Before: `constexpr float inside = SettingsOverlay::toolbar_inset + 3;`

## Line 2498

````cpp
// The first timed frame may start the limiter's series; every later one waits for its
````

Before: `CHECK(runtime.pacer().frame_times().size() == frames - 1);`

## Line 2499

````cpp
// deadline, so the frames cannot average less than one interval.
````

Before: `CHECK(runtime.pacer().frame_times().size() == frames - 1);`

## Line 2591

````cpp
// The surface's red in every frame a session draws, and when the menu starts a session: the
````

Before: `std::vector<float> drawn, menu;`

## Line 2592

````cpp
// factory runs inside the loop, in the theme the menu had.
````

Before: `std::vector<float> drawn, menu;`

## Line 2599

````cpp
// The first session draws frames 1 and 2 and asks for the menu in frame 3, which the menu
````

Before: `application.request = SessionRequest::menu;`

## Line 2600

````cpp
// draws. Enter, pressed then, makes the menu start the second session in frame 4.
````

Before: `application.request = SessionRequest::menu;`

## Line 2631

````cpp
// The first session draws frame 1 and asks for its page in frame 2, which the menu
````

Before: `application.on_request = [&] {`

## Line 2632

````cpp
// draws. Enter, pressed then, reaches the menu in frame 3 and starts the configuration
````

Before: `application.on_request = [&] {`

## Line 2633

````cpp
// the page selected, whose session draws that frame.
````

Before: `application.on_request = [&] {`

## Line 2652

````cpp
// LARGE is gone by the time its session returns: the page clamps to SMALL.
````

Before: `application.refresh = [&] {`

## Line 2666

````cpp
// From the application list, Enter opens the card's configuration page: one refresh, no session.
````

Before: `application.request = SessionRequest::none;`

## Line 2691

````cpp
// Restored at the end, so later cases see the environment the suite started with. The
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2692

````cpp
// dummy driver opens on the first play() that can be heard, so available() tells whether
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2693

````cpp
// the launcher played one (see the audio case below).
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2721

````cpp
// Off every card, so the overlay hovers nothing: the system's own pointer can
````

Before: `SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), 1, 1);`

## Line 2722

````cpp
// rest over the card where the window opens (Windows CI's does).
````

Before: `SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), 1, 1);`

## Line 2740

````cpp
// SDL2 has no unsetenv; SDL reads an empty driver name as none given.
````

Before: `SDL_setenv("SDL_AUDIODRIVER", "", 1);`

## Line 2745

````cpp
// SMB-M87/Kinetra-Lab#946: the overlay growing over a new card is the menu's hover.
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2770

````cpp
// SDL2 has no unsetenv; SDL reads an empty driver name as none given.
````

Before: `SDL_setenv("SDL_AUDIODRIVER", "", 1);`

## Line 2775

````cpp
// SMB-M87/Kinetra#463: a start, a click that starts nothing, and the focus reaching a card
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2776

````cpp
// each play a UI sound by themselves. The dummy driver opens on the first play() that can be
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2777

````cpp
// heard, so available() tells whether the launcher played one.
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2840

````cpp
// SDL2 has no unsetenv; SDL reads an empty driver name as none given.
````

Before: `SDL_setenv("SDL_AUDIODRIVER", "", 1);`

## Line 2845

````cpp
// SMB-M87/Kinetra-Lab#946: with the felt set chosen, UI sounds are on by default again. The
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2846

````cpp
// application here never calls Audio::apply(), so the Runtime's own defaults decide.
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2871

````cpp
// SDL2 has no unsetenv; SDL reads an empty driver name as none given.
````

Before: `SDL_setenv("SDL_AUDIODRIVER", "", 1);`

## Line 2876

````cpp
// SMB-M87/Kinetra#416: game sounds stay as they are; only the UI kit's sounds look at `ui`.
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2895

````cpp
// SDL2 has no unsetenv; SDL reads an empty driver name as none given.
````

Before: `SDL_setenv("SDL_AUDIODRIVER", "", 1);`

## Line 2976

````cpp
// Restored at the end, so later cases see the environment the suite started with.
````

Before: `const char *const previous = SDL_getenv("SDL_AUDIODRIVER");`

## Line 2979

````cpp
// SDL reads SDL_AUDIODRIVER when the audio subsystem starts, which is at the first play().
````

Before: `SUBCASE("SDL's dummy driver opens on the first play()") {`

## Line 3013

````cpp
// SDL2 has no unsetenv; SDL reads an empty driver name as none given.
````

Before: `SDL_setenv("SDL_AUDIODRIVER", "", 1);`
