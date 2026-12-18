# Comments of tests/ui_widgets_tests.cpp

Raw material, not published: the comments removed from `tests/ui_widgets_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the UI kit's widgets (include/kinetra/runtime/ui/frame.h and
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 2

````cpp
// widgets.h): a Frame without a Runtime draws nothing but answers input and registers cards,
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 3

````cpp
// so each case drives the widgets with a SyntheticInput, one Frame per frame.
````

Before: `#include <kinetra/runtime/ui/draw.h>`

## Line 28

````cpp
/// A device and the state that lasts between frames: what an application keeps.
````

Before: `struct Screen {`

## Line 34

````cpp
/// One frame with what the device holds: `draw` calls the widgets on the frame.
````

Before: `template <typename Draw> void frame(Draw draw) {`

## Line 43

````cpp
// namespace
````

Before: `TEST_CASE("a click on a button returns true on that frame only, a click beside it never") {`

## Line 55

````cpp
// Held down for more frames, and then released: no second press.
````

Before: `screen.frame(run);`

## Line 60

````cpp
// A quick click within one frame counts too.
````

Before: `screen.device.click();`

## Line 65

````cpp
// Just past the right edge and the bottom edge: the neighbor's pixels.
````

Before: `for (const Vec2 beside :`

## Line 117

````cpp
// A press a third of the way across: 3.33 lands on the step 3.5.
````

Before: `screen.device.move_to({rect.left() + rect.size.x / 3, rect.center().y}).press_button(MouseButton::left);`

## Line 122

````cpp
// Dragged beyond either end, also off the bar's rows: clamped.
````

Before: `screen.device.move_to({rect.right() + 150, rect.bottom() + 40});`

## Line 129

````cpp
// No change, no report.
````

Before: `screen.frame(draw);`

## Line 132

````cpp
// Released: moving the pointer no longer moves it.
````

Before: `screen.device.release_button(MouseButton::left);`

## Line 140

````cpp
// The wheel: one step per notch, clamped.
````

Before: `screen.device.scroll(3);`

## Line 147

````cpp
// A value off its steps is put on one even without input.
````

Before: `value = 7.3f;`

## Line 183

````cpp
// Release and the next press over the button reach one frame: clicked and still down.
````

Before: `screen.device.release_button(MouseButton::left).move_to(below.center()).press_button(MouseButton::left);`

## Line 215

````cpp
// Five rows of the theme's row height, and part of a sixth that is not shown.
````

Before: `const ui::Rect rect{{10, 10}, {120, 5 * theme.metrics.row_height + 9}};`

## Line 231

````cpp
// Keys do nothing until the list is clicked.
````

Before: `screen.device.tap(Key::down);`

## Line 243

````cpp
// Down past the last row shown scrolls one row at a time.
````

Before: `for (int i = 0; i < 4; ++i) {`

## Line 254

````cpp
// Up past the first row shown scrolls back.
````

Before: `for (int i = 0; i < 5; ++i) {`

## Line 261

````cpp
// Up at the first item and Down at the last stay there.
````

Before: `for (int i = 0; i < 30; ++i) {`

## Line 269

````cpp
// A click elsewhere takes the keys away.
````

Before: `screen.device.move_to({300, 300}).click();`

## Line 297

````cpp
// Beside the list the wheel is someone else's.
````

Before: `screen.device.move_to({200, 10}).scroll(-3);`

## Line 302

````cpp
// A shorter list moves a selection and a scroll past its end back onto it.
````

Before: `const std::vector<std::string> few(3, "ROW");`

## Line 321

````cpp
// up by a row and a half
````

Before: `screen.frame(draw);`

## Line 324

````cpp
// a drag selects nothing
````

Before: `screen.device.touch_move(1, start - Vec2{0, 2.f * row});`

## Line 325

````cpp
// the rest of the second row
````

Before: `screen.frame(draw);`

## Line 328

````cpp
// down by 2.4 rows: stops at the first item
````

Before: `screen.frame(draw);`

## Line 334

````cpp
// the third row shown
````

Before: `screen.frame(draw);`

## Line 358

````cpp
// The panel's content lies below its title row and inside its padding, at scale 2.
````

Before: `const float padding = theme.metrics.padding * 2, title = theme.metrics.row_height * 2;`

## Line 361

````cpp
// Without a title there is no title row.
````

Before: `CHECK(ui::panel(frame, outer, "", "test.panel") == ui::inset(outer, padding));`

## Line 366

````cpp
/// Whether `text` is whole, well-formed UTF-8: no code point split or broken.
````

Before: `bool whole_utf8(std::string_view text) {`

## Line 387

````cpp
// namespace
````

Before: `TEST_CASE("a text field takes keys after a press on it and edits by whole code points") {`

## Line 397

````cpp
// Without the keys, typing does nothing.
````

Before: `screen.device.type("x");`

## Line 406

````cpp
// h, é, €, 😀
````

Before: `screen.frame(draw);`

## Line 412

````cpp
// Backspace takes the four bytes of the emoji, then the three of the euro sign.
````

Before: `screen.device.tap(Key::backspace);`

## Line 420

````cpp
// Left steps over the two bytes of é; typing goes in before it.
````

Before: `screen.device.tap(Key::left);`

## Line 431

````cpp
// Broken bytes and control characters are dropped.
````

Before: `screen.device.type("\xff\xc3\t!");`

## Line 437

````cpp
// A press elsewhere lets go of the keys.
````

Before: `screen.device.move_to({5, 5}).click();`

## Line 458

````cpp
// A caret set inside a code point is moved onto its start.
````

Before: `state.caret = 1;`

## Line 462

````cpp
// Full: nothing went in.
````

Before: `CHECK(state.caret == 0);`

## Line 516

````cpp
// A word wider than a line is cut, at whole code points only.
````

Before: `const std::string word = "\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9";`

## Line 528

````cpp
// Newlines keep their lines; an empty text has none.
````

Before: `CHECK(ui::wrap_text(theme, ui::TextRole::body, "a\n\nb", 100) == std::vector<std::string>{"a", "", "b"});`

## Line 532

````cpp
// A line's leading spaces indent it and every line it wraps into.
````

Before: `const auto indented = ui::wrap_text(theme, ui::TextRole::body, "Keys:\n  " + text, width);`

## Line 544

````cpp
// A word cut into pieces keeps the indent on each piece.
````

Before: `const auto cut = ui::wrap_text(theme, ui::TextRole::body, "  " + word, 24);`

## Line 556

````cpp
// A line of only spaces stays an empty line.
````

Before: `CHECK(ui::wrap_text(theme, ui::TextRole::body, "a\n   \nb", 100) ==`

## Line 559

````cpp
// An indent that leaves no room for the first letter is dropped, also for a wide letter.
````

Before: `CHECK(ui::wrap_text(theme, ui::TextRole::body, "            ab", 12).front().front() != ' ');`

## Line 567

````cpp
// A narrower card needs more height, and registers its rectangle.
````

Before: `Screen screen;`

## Line 607

````cpp
// A press on a row turns it over.
````

Before: `screen.device.move_to(second.center()).click();`

## Line 614

````cpp
// A press on the title folds it: no rows are shown or registered, and none can be pressed.
````

Before: `screen.device.move_to({rect.left() + 50, rect.top() + 5}).click();`

## Line 653

````cpp
// Readable: the small role's text at the frame's scale, with room around it.
````

Before: `CHECK(near.size.y > ui::text_height(theme, ui::TextRole::small) * 2);`

## Line 700

````cpp
/// A world twice as wide as high on a map twice as wide as high, less the map's edge.
````

Before: `constexpr kinetra::Aabb map_world{{-100, -20}, {100, 80}};`

## Line 702

````cpp
// namespace
````

Before: `TEST_CASE("a minimap fits its world with the aspect kept, centered, and maps back") {`

## Line 707

````cpp
// A wide world on a square map: the width sets the scale, the height is centered.
````

Before: `constexpr ui::Rect square{{0, 0}, {120, 120}};`

## Line 714

````cpp
// Y up in the world is up on the map: the world's top edge has the smaller screen y.
````

Before: `CHECK(fit.to_screen(Vec2{0, 80}).y < fit.to_screen(Vec2{0, -20}).y);`

## Line 725

````cpp
// A world of one point, or of a line, still maps, and onto the map's center.
````

Before: `const auto point = ui::minimap_fit(frame, square, {{5, 5}, {5, 5}});`

## Line 737

````cpp
// The world's height fills the map: its top and bottom edges land on the map's own.
````

Before: `const auto fit = ui::minimap_fit(frame, map_rect, map_world);`

## Line 747

````cpp
// A map with no room left on an axis the world spans still maps at a positive scale.
````

Before: `const auto flat = ui::minimap_fit(frame, {{0, 0}, {4, 100}}, map_world);`

## Line 783

````cpp
// Dragged beyond the map: the world's edge.
````

Before: `screen.device.move_to({map_rect.right() + 300, map_rect.top() - 200});`

## Line 789

````cpp
// Released: nothing more.
````

Before: `screen.device.release_button(MouseButton::left);`

## Line 844

````cpp
// Held down: no second press.
````

Before: `screen.frame(controls);`
