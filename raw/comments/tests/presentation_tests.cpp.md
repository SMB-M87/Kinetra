# Comments of tests/presentation_tests.cpp

Raw material, not published: the comments removed from `tests/presentation_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the header-only presentation helpers: the bitmap glyph table
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 2

````cpp
// (bitmap_text.h), the HUD lines and error wrapping (hud_text.h), camera zoom stepping (camera.h), the rate
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 3

````cpp
// counter, frame times and frame limiter (timing.h), angle interpolation (math.h), debug-menu rows
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 4

````cpp
// (debug_menu.h), rows that write through a setter (DebugSetter) and debug arrows (debug_arrow.h).
````

Before: `#include <kinetra/runtime/bitmap_text.h>`

## Line 85

````cpp
// Kinetra-Lab#845: Dotio draws in the pixel style, and "Press ? and rest the pointer on
````

Before: `CHECK(glyph('?') == Glyph{14, 17, 1, 2, 4, 0, 4});`

## Line 86

````cpp
// anything" lost its "?".
````

Before: `CHECK(glyph('?') == Glyph{14, 17, 1, 2, 4, 0, 4});`

## Line 119

````cpp
// nlohmann's message for a blueprint cut off after "{ \"name\": ".
````

Before: `const std::string_view diagnostic = "[json.exception.parse_error.101] parse error at line 1, column 11: "`

## Line 176

````cpp
// Binary fractions keep the window arithmetic exact.
````

Before: `for (int i = 0; i < 3; ++i) {`

## Line 232

````cpp
// From just below pi to just above -pi is a small step across pi, not a full turn back.
````

Before: `const float halfway = kinetra::lerp_angle(3.1f, -3.1f, 0.5f);`

## Line 253

````cpp
// A capital is font::cap_height font pixels tall, so its advance is of the same order.
````

Before: `CHECK(text_width("H") > 0.6f * kinetra::font::cap_height);`

## Line 303

````cpp
// Ten pixels of margin on each side at scale 1.5.
````

Before: `CHECK(hud::line_width(1280) == doctest::Approx(840));`

## Line 310

````cpp
// The checks every wrap must pass: no line wider than `width`, and the lines are the words of
````

Before: `void check_wrap(std::string_view text, float width) {`

## Line 311

````cpp
// `text` in order.
````

Before: `void check_wrap(std::string_view text, float width) {`

## Line 327

````cpp
// namespace
````

Before: `TEST_CASE("error text wraps at spaces and cuts words longer than a line") {`

## Line 596

````cpp
/// Settings that an owner hands out as a copy and validates before it applies them, as a
````

Before: `struct Motion {`

## Line 597

````cpp
/// simulation's motion settings: a speed above zero, and a horizon in whole steps.
````

Before: `struct Motion {`

## Line 604

````cpp
/// The owner of a Motion: it counts what it was given and rejects a speed that is not above
````

Before: `struct MotionOwner {`

## Line 605

````cpp
/// zero, keeping the old value and a message, as an application shows one.
````

Before: `struct MotionOwner {`

## Line 624

````cpp
// namespace
````

Before: `TEST_CASE("a setter's check row reads its member through get and writes the whole value through set") {`

## Line 630

````cpp
// The rows outlive the setter they were made from.
````

Before: `const auto setter = owner.setter();`

## Line 660

````cpp
// An edit with a rule of its own: whole steps, at least one.
````

Before: `auto horizon = setter.number(`

## Line 758

````cpp
// A force of 5 units for a reference of 2: longer than twice its head, so at full size.
````

Before: `const float reference = 2, ppu = 20;`

## Line 768

````cpp
// The filled head: 0.26 of the reference along each side at 0.4 rad, and the shaft stops
````

Before: `const float side = 0.26f * reference;`

## Line 769

````cpp
// at its base, so the shaft's end never pokes out of the tip.
````

Before: `const float side = 0.26f * reference;`

## Line 774

````cpp
// A velocity: a thinner shaft and a shorter filled head, 0.16 of the reference along each
````

Before: `const auto velocity = kinetra::debug_arrow({1, 1}, {3, 4}, reference, ppu, kinetra::velocity_arrow);`

## Line 775

````cpp
// side at 0.4 rad, which the shaft stops at.
````

Before: `const auto velocity = kinetra::debug_arrow({1, 1}, {3, 4}, reference, ppu, kinetra::velocity_arrow);`

## Line 785

````cpp
// The result of the forces is a force that stands out: wider, with a larger head.
````

Before: `const auto result = kinetra::debug_arrow({1, 1}, {3, 4}, reference, ppu, kinetra::result_arrow);`

## Line 791

````cpp
// No shortest length: a small value is a small arrow, and none is no arrow.
````

Before: `for (const auto &style : {kinetra::velocity_arrow, kinetra::force_arrow, kinetra::result_arrow}) {`

## Line 802

````cpp
// A reference of 10 units keeps every shaft wider than a pixel from 5 pixels per unit on.
````

Before: `for (const auto &style : {kinetra::velocity_arrow, kinetra::force_arrow, kinetra::result_arrow}) {`

## Line 812

````cpp
// Zoomed out until the shaft would be thinner than a pixel, it is one pixel wide,
````

Before: `const auto distant = kinetra::debug_arrow({-3, 2}, {6, 8}, 10, 0.5f, style);`

## Line 813

````cpp
// which a renderer still draws; the arrow's length and head stay as they are.
````

Before: `const auto distant = kinetra::debug_arrow({-3, 2}, {6, 8}, 10, 0.5f, style);`

## Line 821

````cpp
// The same arrow in other units and at another place: ten times the vector and the
````

Before: `const auto small = kinetra::debug_arrow({}, {0.3f, 0.4f}, 1.5f, 400, kinetra::force_arrow);`

## Line 822

````cpp
// reference is ten times the arrow.
````

Before: `const auto small = kinetra::debug_arrow({}, {0.3f, 0.4f}, 1.5f, 400, kinetra::force_arrow);`

## Line 836

````cpp
// The force head is 0.26 * 2 * cos(0.4) = 0.479 long, so an arrow under 0.958 shrinks.
````

Before: `const float full_head = 0.26f * reference * std::cos(0.4f);`

## Line 841

````cpp
// At exactly twice the head it is still at full size.
````

Before: `CHECK(full->width == doctest::Approx(0.06f * reference));`

## Line 844

````cpp
// Half as long: half the head, half the width, and the head still takes half the arrow.
````

Before: `CHECK(half->tip.x == doctest::Approx(full_head));`

## Line 849

````cpp
// The head of a velocity shrinks the same way and never starts behind the arrow.
````

Before: `const auto slow = kinetra::debug_arrow({}, {0.05f, 0}, reference, ppu, kinetra::velocity_arrow);`

## Line 861

````cpp
// At the limit one reference long, at half of it half as long, along the value.
````

Before: `CHECK(kinetra::length(kinetra::arrow_vector({0, 4}, 4, reference)) == doctest::Approx(reference));`

## Line 866

````cpp
// A value above the limit is not clipped: the excess shows.
````

Before: `CHECK(kinetra::length(kinetra::arrow_vector({6, 0}, 4, reference)) == doctest::Approx(1.5f * reference));`

## Line 868

````cpp
// Without a positive limit there is no share, and nothing to draw.
````

Before: `CHECK(kinetra::arrow_vector({6, 0}, 0, reference) == Vec2{});`

## Line 1135

````cpp
// Long enough for any clock to see, so the recorded cost is not zero.
````

Before: `const auto until = std::chrono::steady_clock::now() + std::chrono::milliseconds(2);`

## Line 1143

````cpp
// Four ticks took at least two milliseconds: at least half a millisecond each.
````

Before: `CHECK(budget.cost() >= 0.0005);`

## Line 1159

````cpp
// On the circle of radius 1: x stays 0.25, y = sqrt(1 - 0.25^2).
````

Before: `CHECK(points[2].x == doctest::Approx(0.25f));`

## Line 1166

````cpp
// The case above, moved by (4000, -2500) and scaled by 1000: a floor in millimeters.
````

Before: `const Vec2 start{4000, -2500};`

## Line 1225

````cpp
// A low window: the application's strip and the graph decide the bottom, not the middle.
````

Before: `const Vec2 low{1280, 300};`

## Line 1251

````cpp
// 400 pixels per second for a 60th of a second, in world units at 20 pixels per unit.
````

Before: `CHECK(kinetra::pan_step(camera, 1.0 / 60, 400) == static_cast<float>(1.0 / 60) * 400 / 20);`

## Line 1266

````cpp
// Eight points a second, at times that are exact in binary.
````

Before: `for (int step = 0; step <= 24; ++step)`

## Line 1269

````cpp
// At 3 s the points from 2 s on remain: nine of them, oldest first.
````

Before: `REQUIRE(trail.points().size() == 9);`

## Line 1274

````cpp
// The same time again replaces the newest point: a paused clock keeps one point.
````

Before: `trail.add(3.0, {31, 1});`

## Line 1278

````cpp
// A time before the newest, as after a restart, starts a new trail.
````

Before: `trail.add(0.5, {-1, -1});`

## Line 1282

````cpp
// Invalid input changes nothing.
````

Before: `CHECK_THROWS_AS(trail.add(std::numeric_limits<double>::infinity(), {}), std::invalid_argument);`

## Line 1308

````cpp
// The two fonts differ for this text, so a branch that measured with the wrong one fails.
````

Before: `static_assert(kinetra::text_width(text) != kinetra::bitmap_text_width(text));`
