// Window-free tests for the header-only presentation helpers: the bitmap glyph table
// (bitmap_text.h), the HUD lines and error wrapping (hud_text.h), camera zoom stepping (camera.h), the rate
// counter, frame times and frame limiter (timing.h), angle interpolation (math.h), debug-menu rows
// (debug_menu.h), rows that write through a setter (DebugSetter) and debug arrows (debug_arrow.h).
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/inspector_layout.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/simulation/math.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/debug_arrow.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/input.h>
#include <kinetra/view/inspector.h>
#include <kinetra/view/modal_pause.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/time_control.h>
#include <kinetra/view/timing.h>
#include <kinetra/view/trail.h>
#include <kinetra/view/zoom_control.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using kinetra::Glyph;
using kinetra::glyph;

TEST_CASE("headless inspector snapshots own ordered rows with formatted units") {
    const auto build = [] {
        std::string title = "MOVER";
        std::string speed = kinetra::inspector_number(1.23456, 4) + " MM/TICK";
        kinetra::InspectorSnapshot snapshot{
            title, {{"MOTION", {{"SPEED", speed}, {"GOAL", kinetra::inspector_vector({-2.5f, 3}, " MM")}}}}};
        title.assign("OTHER");
        speed.assign("STALE");
        return snapshot;
    };
    const auto snapshot = build();
    CHECK(snapshot.title == "MOVER");
    REQUIRE(snapshot.groups.size() == 1);
    CHECK(snapshot.groups.front().heading == "MOTION");
    const auto &rows = snapshot.groups.front().rows;
    REQUIRE(rows.size() == 2);
    CHECK(rows[0].label == "SPEED");
    CHECK(rows[0].value == "1.235 MM/TICK");
    CHECK(rows[1].label == "GOAL");
    CHECK(rows[1].value == "-2.5, 3 MM");
}

TEST_CASE("punctuation glyphs use the pixels i4sim drew by hand") {
    CHECK(glyph('-') == Glyph{0, 0, 0, 31, 0, 0, 0});
    CHECK(glyph('_') == Glyph{0, 0, 0, 0, 0, 0, 31});
    CHECK(glyph('.') == Glyph{0, 0, 0, 0, 0, 0, 4});
    CHECK(glyph(',') == Glyph{0, 0, 0, 0, 0, 4, 8});
    CHECK(glyph('*') == Glyph{0, 4, 21, 14, 21, 4, 0});
}

TEST_CASE("existing glyphs keep their pixels") {
    CHECK(glyph('A') == Glyph{14, 17, 17, 31, 17, 17, 17});
    CHECK(glyph('Z') == Glyph{31, 1, 2, 4, 8, 16, 31});
    CHECK(glyph('0') == Glyph{14, 17, 19, 21, 25, 17, 14});
    CHECK(glyph('9') == Glyph{14, 17, 17, 15, 1, 1, 14});
    CHECK(glyph('/') == Glyph{1, 1, 2, 4, 8, 16, 16});
    CHECK(glyph('+') == Glyph{0, 4, 4, 31, 4, 4, 0});
    CHECK(glyph('[') == Glyph{14, 8, 8, 8, 8, 8, 14});
    CHECK(glyph(']') == Glyph{14, 2, 2, 2, 2, 2, 14});
    CHECK(glyph(':') == Glyph{0, 4, 4, 0, 4, 4, 0});
}

TEST_CASE("Dotio's explain hint keeps its question mark") {
    // Kinetra-Lab#845: Dotio draws in the pixel style, and "Press ? and rest the pointer on
    // anything" lost its "?".
    CHECK(glyph('?') == Glyph{14, 17, 1, 2, 4, 0, 4});
}

TEST_CASE("every printable ASCII character but space has a glyph") {
    for (char c = '!'; c <= '~'; ++c) {
        CAPTURE(c);
        CHECK(glyph(c) != Glyph{});
    }
    CHECK(glyph(' ') == Glyph{});
}

TEST_CASE("every punctuation glyph differs from the others") {
    std::vector<char> marks;
    for (char c = '!'; c <= '~'; ++c)
        if (!std::isalnum(static_cast<unsigned char>(c)))
            marks.push_back(c);
    for (std::size_t i = 0; i < marks.size(); ++i)
        for (std::size_t j = i + 1; j < marks.size(); ++j) {
            CAPTURE(marks[i]);
            CAPTURE(marks[j]);
            CHECK(glyph(marks[i]) != glyph(marks[j]));
        }
}

TEST_CASE("lowercase letters draw with the uppercase glyph") {
    for (char c = 'a'; c <= 'z'; ++c) {
        CAPTURE(c);
        CHECK(glyph(c) == glyph(static_cast<char>(c - 'a' + 'A')));
    }
}

TEST_CASE("a parser diagnostic's punctuation has glyphs") {
    // nlohmann's message for a blueprint cut off after "{ \"name\": ".
    const std::string_view diagnostic = "[json.exception.parse_error.101] parse error at line 1, column 11: "
                                        "syntax error while parsing value - "
                                        "unexpected end of input; expected '[', '{', or a literal";
    for (char c : diagnostic) {
        CAPTURE(c);
        CHECK_MESSAGE((c == ' ' || glyph(c) != Glyph{}), "every printed character of the diagnostic shows");
    }
    for (char c : {'{', '}', '(', ')', '\'', '"', ';'}) {
        CAPTURE(c);
        CHECK(glyph(c) != Glyph{});
    }
    CHECK_MESSAGE(glyph('{') != glyph('['), "braces differ from brackets");
    CHECK_MESSAGE(glyph(';') != glyph(':'), "a semicolon differs from a colon");
}

TEST_CASE("unsupported characters are blank") {
    for (char c : {' ', '\n', '\t', '\0', '\x7f', '\xc3'}) {
        CAPTURE(static_cast<int>(c));
        CHECK(glyph(c) == Glyph{});
    }
}

TEST_CASE("glyph is usable at compile time") {
    static_assert(glyph('-')[3] == 31);
    static_assert(glyph('a') == glyph('A'));
}

TEST_CASE("zoom steps multiply by the zoom factor and clamp to the limits") {
    kinetra::Camera2D camera;
    camera.pixels_per_unit = 20;
    kinetra::zoom(camera, 1, {5, 100});
    CHECK(camera.pixels_per_unit == doctest::Approx(22));
    kinetra::zoom(camera, -2, {5, 100});
    CHECK(camera.pixels_per_unit == doctest::Approx(22 / 1.21));
    kinetra::zoom(camera, 100, {5, 100});
    CHECK(camera.pixels_per_unit == 100);
    kinetra::zoom(camera, -100, {5, 100});
    CHECK(camera.pixels_per_unit == 5);
}

TEST_CASE("zero zoom steps still apply new limits") {
    kinetra::Camera2D camera;
    camera.pixels_per_unit = 3;
    kinetra::zoom(camera, 0, {17, 100});
    CHECK(camera.pixels_per_unit == 17);
}

TEST_CASE("invalid zoom limits are rejected") {
    kinetra::Camera2D camera;
    CHECK_THROWS_AS(kinetra::zoom(camera, 1, {50, 25}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::zoom(camera, 1, {0, 25}), std::invalid_argument);
}

TEST_CASE("the rate counter publishes once per window") {
    kinetra::RateCounter frames(0.5);
    CHECK(frames.rate() == 0);
    // Binary fractions keep the window arithmetic exact.
    for (int i = 0; i < 3; ++i) {
        frames.count();
        frames.advance(0.125);
    }
    CHECK_MESSAGE(frames.rate() == 0, "no complete window yet");
    frames.count();
    frames.advance(0.125);
    CHECK(frames.rate() == doctest::Approx(8));
    frames.count(30);
    frames.advance(0.25);
    CHECK_MESSAGE(frames.rate() == doctest::Approx(8), "the rate holds until the next window closes");
    frames.advance(0.5);
    CHECK(frames.rate() == doctest::Approx(40));
}

TEST_CASE("the rate counter rejects invalid time") {
    CHECK_THROWS_AS(kinetra::RateCounter(0), std::invalid_argument);
    kinetra::RateCounter counter;
    CHECK_THROWS_AS(counter.advance(-1), std::invalid_argument);
}

TEST_CASE("frame times keep the newest frames in order") {
    kinetra::FrameTimes times;
    CHECK(times.size() == 0);
    CHECK(times.average() == 0);
    CHECK(times.worst() == 0);
    times.record(0.25);
    times.record(0.5);
    REQUIRE(times.size() == 2);
    CHECK(times[0] == 0.25);
    CHECK(times[1] == 0.5);
    CHECK(times.average() == doctest::Approx(0.375));
    CHECK(times.worst() == 0.5);
    CHECK_THROWS_AS(times[2], std::out_of_range);
}

TEST_CASE("frame times drop the oldest frame when full") {
    kinetra::FrameTimes times;
    for (std::size_t i = 0; i < kinetra::FrameTimes::capacity + 3; ++i)
        times.record(double(i));
    REQUIRE(times.size() == kinetra::FrameTimes::capacity);
    CHECK(times[0] == 3);
    CHECK(times[times.size() - 1] == double(kinetra::FrameTimes::capacity + 2));
    CHECK(times.worst() == double(kinetra::FrameTimes::capacity + 2));
}

TEST_CASE("frame times reject invalid durations") {
    kinetra::FrameTimes times;
    CHECK_THROWS_AS(times.record(-0.001), std::invalid_argument);
    CHECK_THROWS_AS(times.record(std::nan("")), std::invalid_argument);
    CHECK(times.size() == 0);
}

TEST_CASE("angle interpolation takes the shorter way around") {
    CHECK(kinetra::lerp_angle(0, 1, 0.25f) == doctest::Approx(0.25f));
    // From just below pi to just above -pi is a small step across pi, not a full turn back.
    const float halfway = kinetra::lerp_angle(3.1f, -3.1f, 0.5f);
    CHECK(std::abs(std::remainder(halfway - 3.14159265f, 6.28318531f)) < 1e-4f);
    CHECK(kinetra::lerp_angle(0.5f, 0.5f + 6.28318531f, 0.5f) == doctest::Approx(0.5f));
}

TEST_CASE("bitmap text width counts six pixels per character less the last gap") {
    CHECK(kinetra::bitmap_text_width("") == 0);
    CHECK(kinetra::bitmap_text_width("A") == 5);
    CHECK(kinetra::bitmap_text_width("DEBUG") == 29);
}

TEST_CASE("text width is proportional, kerned and usable at compile time") {
    using kinetra::text_width;
    CHECK(text_width("") == 0);
    CHECK(text_width("i") < text_width("n"));
    CHECK(text_width("n") < text_width("W"));
    CHECK_MESSAGE(text_width("0") == text_width("8"), "figures are tabular, so numbers do not jitter");
    CHECK_MESSAGE(text_width("AV") < text_width("A") + text_width("V"), "a kerned pair sits closer");
    CHECK(text_width("ab") == doctest::Approx(text_width("a") + text_width("b")));
    static_assert(kinetra::text_width("DEBUG") > 0);
    // A capital is font::cap_height font pixels tall, so its advance is of the same order.
    CHECK(text_width("H") > 0.6f * kinetra::font::cap_height);
    CHECK(text_width("H") < 1.4f * kinetra::font::cap_height);
}

TEST_CASE("text decodes UTF-8 and draws a replacement for what the font lacks") {
    namespace font = kinetra::font;
    std::size_t at = 0;
    CHECK(font::next_code_point("\xC3\xA9t\xC3\xA9", at) == U'\u00E9');
    CHECK(at == 2);
    CHECK(font::glyph(U'\u00E9').code == U'\u00E9');
    CHECK(font::glyph(U'\u20AC').code == U'\u20AC');
    CHECK_MESSAGE(kinetra::text_width("\xC3\xA9") == kinetra::text_width("\u00E9"), "one accented letter");
    CHECK_MESSAGE(kinetra::text_width("\xC3\xA9") < kinetra::text_width("??"), "not two bytes");
    CHECK_MESSAGE(font::glyph(U'\u4E2D').code == font::replacement, "a character outside the font");
    for (const std::string_view bad : {"\xC3", "\xFF", "\xC0\xAF", "\xED\xA0\x80", "\xE2\x82"}) {
        INFO("invalid UTF-8 of ", bad.size(), " bytes");
        at = 0;
        CHECK(font::next_code_point(bad, at) == U'\uFFFD');
        CHECK_MESSAGE(at == 1, "an invalid sequence moves one byte");
        CHECK(kinetra::text_width(bad) ==
              doctest::Approx(static_cast<float>(bad.size()) * kinetra::text_width("?")));
    }
}

TEST_CASE("the fitting prefix ends between code points") {
    using kinetra::fitting_prefix;
    using kinetra::text_width;
    CHECK(fitting_prefix("ABC", text_width("ABC")) == "ABC");
    CHECK(fitting_prefix("ABC", text_width("AB")) == "AB");
    CHECK(fitting_prefix("ABC", 0) == "");
    CHECK_MESSAGE(fitting_prefix("a\xC3\xA9", text_width("a") + 0.5f * text_width("\xC3\xA9")) == "a",
                  "half an accented letter does not fit");
}

TEST_CASE("HUD lines count up from the bottom of the viewport") {
    namespace hud = kinetra::hud;
    const kinetra::Vec2 viewport{1280, 720};
    CHECK(hud::line_top(viewport, 1) == 700);
    CHECK(hud::line_top(viewport, 3) == 660);
    CHECK_MESSAGE(hud::line_top(viewport, 1) + 7 * hud::text_scale <= viewport.y,
                  "line 1 is inside the window");
    CHECK(hud::lines_below(viewport, 660) == 3);
    CHECK(hud::lines_below(viewport, 661) == 2);
    CHECK(hud::lines_below(viewport, 720) == 0);
    CHECK(hud::lines_below(viewport, 800) == 0);
}

TEST_CASE("the HUD line width lies between the margins and is never negative") {
    namespace hud = kinetra::hud;
    // Ten pixels of margin on each side at scale 1.5.
    CHECK(hud::line_width(1280) == doctest::Approx(840));
    CHECK(hud::line_width(20) == 0);
    CHECK(hud::line_width(-5) == 0);
}

namespace {
// The checks every wrap must pass: no line wider than `width`, and the lines are the words of
// `text` in order.
void check_wrap(std::string_view text, float width) {
    const auto lines = kinetra::hud::wrap(text, width);
    std::string joined, words;
    for (const auto line : lines) {
        CHECK_MESSAGE((kinetra::text_width(line) <= width || kinetra::hud::wrap(line, 1e6f).size() == 1),
                      line);
        CHECK(!line.empty());
        joined += line;
    }
    for (const char c : text)
        if (c != ' ')
            words += c;
    std::erase(joined, ' ');
    CHECK(joined == words);
}
} // namespace

TEST_CASE("error text wraps at spaces and cuts words longer than a line") {
    using kinetra::text_width;
    using kinetra::hud::wrap;
    using Lines = std::vector<std::string_view>;
    CHECK(wrap("", 10).empty());
    CHECK((wrap("SHORT", text_width("SHORT")) == Lines{"SHORT"}));
    CHECK((wrap("GOAL REJECTED: MOVER BUSY", text_width("GOAL REJECTED:")) ==
           Lines{"GOAL REJECTED:", "MOVER BUSY"}));
    CHECK((wrap("ONE TWO THREE", text_width("ONE TWO")) == Lines{"ONE TWO", "THREE"}));
    const auto path = wrap("/A/VERY/LONG/PATH.JSON", text_width("/A/VERY/"));
    CHECK(path.front() == "/A/VERY/");
    CHECK(path.size() > 1);
    CHECK_MESSAGE((wrap(" LEADING", text_width(" LEAD")) == Lines{" LEAD", "ING"}),
                  "a space at the start gives no empty line");
    const float one_or_two = std::max(text_width("ONE"), text_width("TWO"));
    CHECK_MESSAGE((wrap("ONE  TWO", one_or_two) == Lines{"ONE", "TWO"}), "a run of spaces at a break goes");
    CHECK_MESSAGE((wrap("ONE   ", text_width("ONE")) == Lines{"ONE"}), "trailing spaces give no empty line");
    CHECK_MESSAGE((wrap("ONE  TWO", one_or_two + text_width(" ")) == Lines{"ONE", "TWO"}),
                  "a line keeps no space before its break");
    CHECK_MESSAGE(wrap("   ", 20).empty(), "only spaces give no line");
    CHECK_MESSAGE((wrap("W", 1) == Lines{"W"}), "a line holds one character even when it is too wide");
    CHECK_MESSAGE((wrap("\xC3\xA9\xC3\xA9", text_width("\xC3\xA9") * 1.5f) == Lines{"\xC3\xA9", "\xC3\xA9"}),
                  "a cut never splits a UTF-8 character");
    check_wrap("Avoidance mode reciprocal, caf\xC3\xA9 speed 12.5 km/h", 40);
    check_wrap("/A/VERY/LONG/PATH.JSON WITH WORDS", 25);
    CHECK_THROWS_AS(wrap("TEXT", 0), std::invalid_argument);
}

TEST_CASE("an error longer than its lines ends with the cut mark") {
    using kinetra::text_width;
    using kinetra::hud::error_lines;
    using Lines = std::vector<std::string>;
    const float width = std::max(text_width("ONE TWO"), text_width("THREE..."));
    CHECK((error_lines("ONE TWO THREE FOUR", width, 4) == Lines{"ONE TWO", "THREE", "FOUR"}));
    CHECK((error_lines("ONE TWO THREE FOUR", width, 2) == Lines{"ONE TWO", "THREE..."}));
    const auto cut = error_lines("ABCDEFGHIJKL", text_width("ABC..."), 1);
    REQUIRE(cut.size() == 1);
    CHECK(cut[0].ends_with("..."));
    CHECK(text_width(cut[0]) <= text_width("ABC...") + 0.01f);
    CHECK(error_lines("ONE TWO", width, 0).empty());
    CHECK(error_lines("", width, 3).empty());
    CHECK_MESSAGE((error_lines("ABCDEFGH", text_width(".."), 1) == Lines{".."}),
                  "a line narrower than the mark keeps what fits");
    CHECK((error_lines("ABCDEFGH", text_width("..."), 1) == Lines{"..."}));
}

TEST_CASE("the frame limiter spaces frames one interval apart") {
    kinetra::FrameLimiter limiter(0.010);
    CHECK(limiter.interval() == 0.010);
    CHECK_MESSAGE(limiter.next(5.000) == 5.000, "the first frame starts the series and does not wait");
    CHECK(limiter.next(5.002) == doctest::Approx(5.010));
    CHECK(limiter.next(5.013) == doctest::Approx(5.020));
    CHECK(limiter.next(5.021) == doctest::Approx(5.030));
}

TEST_CASE("a late frame does not wait and the next one makes up for it") {
    kinetra::FrameLimiter limiter(0.010);
    limiter.next(1.000);
    INFO("4 ms late: no wait, and the series keeps its deadlines");
    CHECK(limiter.next(1.014) == 1.014);
    CHECK(limiter.next(1.016) == doctest::Approx(1.020));
}

TEST_CASE("a stall starts a new series instead of a burst of short frames") {
    kinetra::FrameLimiter limiter(0.010);
    limiter.next(1.000);
    CHECK_MESSAGE(limiter.next(1.250) == 1.250, "more than one interval late");
    CHECK_MESSAGE(limiter.next(1.251) == doctest::Approx(1.260), "the next frame waits a whole interval");
}

TEST_CASE("a reset frame limiter starts over") {
    kinetra::FrameLimiter limiter(0.010);
    limiter.next(1.000);
    limiter.reset();
    CHECK(limiter.next(1.001) == 1.001);
    CHECK(limiter.next(1.002) == doctest::Approx(1.011));
}

TEST_CASE("the frame limiter rejects invalid intervals and times") {
    CHECK_THROWS_AS(kinetra::FrameLimiter(0), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::FrameLimiter(-1), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(kinetra::FrameLimiter(std::numeric_limits<double>::infinity())),
                    std::invalid_argument);
    kinetra::FrameLimiter limiter(0.010);
    CHECK_THROWS_AS(limiter.next(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}

TEST_CASE("debug folds keep one section open and a click on it closes it") {
    kinetra::DebugFolds folds("SIMULATION");
    CHECK(folds.section_open("SIMULATION"));
    auto simulation = folds.section("SIMULATION");
    auto motion = folds.section("MOTION");
    CHECK(simulation.kind == kinetra::DebugEntryKind::group);
    CHECK(simulation.depth == 0);
    CHECK(simulation.active());
    CHECK_FALSE(motion.active());
    motion.action();
    CHECK(folds.section_open("MOTION"));
    CHECK_FALSE(folds.section_open("SIMULATION"));
    CHECK_FALSE(simulation.active());
    motion.action();
    CHECK_FALSE(folds.section_open("MOTION"));
    CHECK_MESSAGE(!kinetra::DebugFolds().section_open("SIMULATION"), "no section is open by default");
}

TEST_CASE("a debug list shows its value and closes with its section or after a choice") {
    kinetra::DebugFolds folds("MOTION");
    std::string profile = "IMPROVED";
    auto list = folds.list("PROFILE", [&] { return profile; });
    CHECK(list.kind == kinetra::DebugEntryKind::group);
    CHECK(list.depth == 1);
    CHECK(list.value() == "IMPROVED");
    CHECK_FALSE(folds.list_open("PROFILE"));
    list.action();
    CHECK(folds.list_open("PROFILE"));
    CHECK(list.active());
    folds.close_list();
    CHECK_FALSE(folds.list_open("PROFILE"));

    list.action();
    folds.list("PLANNER", [] { return std::string("A*"); }).action();
    CHECK_MESSAGE(!folds.list_open("PROFILE"), "one list is open at a time");
    CHECK(folds.list_open("PLANNER"));
    folds.section("TRAFFIC").action();
    CHECK_MESSAGE(!folds.list_open("PLANNER"), "a list belongs to the section it was opened in");
}

TEST_CASE("debug choices list every value while open, mark the current one and close after a choice") {
    enum class Planner { heat, plain, off };
    const auto name = [](Planner planner) {
        return std::string(planner == Planner::heat ? "HEAT" : planner == Planner::plain ? "PLAIN" : "OFF");
    };
    kinetra::DebugFolds folds("MOTION");
    Planner planner = Planner::plain;
    int chosen = 0;
    const auto rows = [&] {
        std::vector<kinetra::DebugEntry> entries;
        folds.choices<Planner>(entries, {.label = "PLANNER",
                                         .values = {Planner::heat, Planner::plain, Planner::off},
                                         .name = name,
                                         .current = [&] { return planner; },
                                         .choose =
                                             [&](Planner choice) {
                                                 planner = choice;
                                                 ++chosen;
                                             }});
        return entries;
    };

    auto closed = rows();
    REQUIRE_MESSAGE(closed.size() == 1, "a closed list is its heading alone");
    CHECK(closed[0].label == "PLANNER");
    CHECK(closed[0].kind == kinetra::DebugEntryKind::group);
    CHECK(closed[0].depth == 1);
    CHECK(closed[0].value() == "PLAIN");
    CHECK_FALSE(closed[0].active());
    closed[0].action();
    CHECK(folds.list_open("PLANNER"));

    auto open = rows();
    REQUIRE(open.size() == 4);
    CHECK(open[0].active());
    const char *labels[] = {"HEAT", "PLAIN", "OFF"};
    for (std::size_t i = 0; i < 3; ++i) {
        CAPTURE(i);
        CHECK(open[i + 1].label == labels[i]);
        CHECK(open[i + 1].kind == kinetra::DebugEntryKind::choice);
        CHECK(open[i + 1].depth == 2);
        CHECK_MESSAGE(open[i + 1].active() == (i == 1), "only the value in effect is marked");
    }
    open[3].action();
    CHECK(planner == Planner::off);
    CHECK_MESSAGE(!folds.list_open("PLANNER"), "a choice closes its list");
    CHECK_MESSAGE(rows()[0].value() == "OFF", "the heading shows the new value");

    rows()[0].action();
    rows()[3].action();
    CHECK_MESSAGE(chosen == 2, "the value in effect is passed on as well, for the setting to judge");
    CHECK_FALSE(folds.list_open("PLANNER"));
}

TEST_CASE("debug choices sit one level below their heading and need all three functions") {
    kinetra::DebugFolds folds;
    bool flag = true;
    const auto name = [](bool on) { return std::string(on ? "ON" : "OFF"); };
    std::vector<kinetra::DebugEntry> entries;
    folds.choices<bool>(entries, {.label = "MODE",
                                  .values = {true, false},
                                  .name = name,
                                  .current = [&] { return flag; },
                                  .choose = [&](bool on) { flag = on; },
                                  .depth = 2});
    entries[0].action();
    entries.clear();
    folds.choices<bool>(entries, {.label = "MODE",
                                  .values = {true, false},
                                  .name = name,
                                  .current = [&] { return flag; },
                                  .choose = [&](bool on) { flag = on; },
                                  .depth = 2});
    REQUIRE(entries.size() == 3);
    CHECK(entries[0].depth == 2);
    CHECK(entries[1].depth == 3);
    CHECK(entries[2].depth == 3);

    const auto before = entries.size();
    CHECK_THROWS_AS(folds.choices<bool>(entries, {.label = "MODE", .values = {true}, .name = name}),
                    std::invalid_argument);
    CHECK_THROWS_AS(folds.choices<bool>(entries, {.label = "MODE",
                                                  .values = {true},
                                                  .current = [&] { return flag; },
                                                  .choose = [&](bool on) { flag = on; }}),
                    std::invalid_argument);
    CHECK_MESSAGE(entries.size() == before, "a refused list appends nothing");
}

TEST_CASE("a debug check row flips its borrowed flag") {
    bool flag = false;
    auto row = kinetra::debug_check("VECTORS", flag, 2);
    CHECK(row.kind == kinetra::DebugEntryKind::check);
    CHECK(row.depth == 2);
    CHECK_FALSE(row.active());
    row.action();
    CHECK(flag);
    CHECK(row.active());
}

TEST_CASE("a debug number row steps by an amount or a factor and stops at its limits") {
    float clearance = 0.2f;
    auto added = kinetra::debug_number("CLEARANCE", clearance, {0, 0.5f, 0.1f});
    CHECK_FALSE(added.action);
    added.increase();
    CHECK(clearance == doctest::Approx(0.3f));
    for (int i = 0; i < 10; ++i)
        added.increase();
    CHECK(clearance == 0.5f);
    for (int i = 0; i < 10; ++i)
        added.decrease();
    CHECK(clearance == 0);

    float speed = 4;
    auto scaled = kinetra::debug_number("MAX SPEED", speed, {1, 8, 1.25f, true});
    scaled.increase();
    CHECK(speed == 5);
    scaled.decrease();
    CHECK_MESSAGE(speed == 4, "a step up and a step down return to the same value");
    scaled.decrease();
    CHECK(speed == doctest::Approx(3.2f));
    CHECK(scaled.value() == "3.2");
    for (int i = 0; i < 20; ++i)
        scaled.increase();
    CHECK(speed == 8);
}

TEST_CASE("a debug count row steps by one within its limits") {
    int hits = 2;
    auto row = kinetra::debug_count("HITS", hits, 1, 3);
    CHECK(row.value() == "2");
    row.increase();
    row.increase();
    CHECK(hits == 3);
    for (int i = 0; i < 5; ++i)
        row.decrease();
    CHECK(hits == 1);
}

namespace {
/// Settings that an owner hands out as a copy and validates before it applies them, as a
/// simulation's motion settings: a speed above zero, and a horizon in whole steps.
struct Motion {
    bool recovery{true};
    bool safety_stop{};
    double speed{2};
    int horizon_steps{4};
};
/// The owner of a Motion: it counts what it was given and rejects a speed that is not above
/// zero, keeping the old value and a message, as an application shows one.
struct MotionOwner {
    Motion motion;
    int applied{};
    std::string message;
    kinetra::DebugSetter<Motion> setter() {
        return {.get = [this] { return motion; },
                .set =
                    [this](Motion next) {
                        ++applied;
                        if (next.speed <= 0) {
                            message = "SPEED MUST BE ABOVE ZERO";
                            return;
                        }
                        motion = next;
                        message.clear();
                    }};
    }
};
} // namespace

TEST_CASE("a setter's check row reads its member through get and writes the whole value through set") {
    MotionOwner owner;
    std::vector<kinetra::DebugEntry> rows;
    {
        // The rows outlive the setter they were made from.
        const auto setter = owner.setter();
        rows.push_back(setter.check("RECOVERY", &Motion::recovery));
        rows.push_back(setter.check("SAFETY STOP", &Motion::safety_stop, 2));
    }
    CHECK(rows[0].kind == kinetra::DebugEntryKind::check);
    CHECK(rows[0].depth == 1);
    CHECK(rows[1].depth == 2);
    CHECK(rows[0].active());
    CHECK_FALSE(rows[1].active());
    owner.motion.speed = 3;
    rows[1].action();
    CHECK(owner.applied == 1);
    CHECK(owner.motion.safety_stop);
    CHECK(rows[1].active());
    CHECK_MESSAGE(owner.motion.recovery, "the other members keep their values");
    CHECK_MESSAGE(owner.motion.speed == 3, "the row read the value in effect, not one from when it was made");
    rows[0].action();
    CHECK_FALSE(owner.motion.recovery);
    CHECK_FALSE(rows[0].active());
    CHECK_FALSE(rows[0].value);
    CHECK_FALSE(rows[0].decrease);
}

TEST_CASE("a setter's number row shows its text and applies its own edits through set") {
    MotionOwner owner;
    const auto setter = owner.setter();
    auto speed = setter.number(
        "SPEED", [](const Motion &m) { return std::to_string(m.speed); }, [](Motion &m) { m.speed -= 2; },
        [](Motion &m) { m.speed *= 1.25; }, 2);
    // An edit with a rule of its own: whole steps, at least one.
    auto horizon = setter.number(
        "HORIZON", [](const Motion &m) { return std::to_string(m.horizon_steps); },
        [](Motion &m) { m.horizon_steps = std::max(1, m.horizon_steps - 1); },
        [](Motion &m) { ++m.horizon_steps; });
    CHECK(speed.depth == 2);
    CHECK(horizon.depth == 1);
    CHECK_FALSE(speed.action);
    CHECK(speed.kind == kinetra::DebugEntryKind::button);
    CHECK(speed.value() == "2.000000");
    speed.increase();
    CHECK(owner.motion.speed == 2.5);
    CHECK(speed.value() == "2.500000");
    speed.decrease();
    CHECK(owner.motion.speed == 0.5);
    speed.decrease();
    CHECK_MESSAGE(owner.motion.speed == 0.5, "the owner rejected a speed below zero and kept its value");
    CHECK(owner.message == "SPEED MUST BE ABOVE ZERO");
    CHECK(owner.applied == 3);
    for (int i = 0; i < 6; ++i)
        horizon.decrease();
    CHECK(owner.motion.horizon_steps == 1);
    horizon.increase();
    CHECK(horizon.value() == "2");
    CHECK(owner.message.empty());
}

TEST_CASE("a setter's change applies an edit to a copy and passes it to set once") {
    Motion motion;
    std::vector<Motion> given;
    const kinetra::DebugSetter<Motion> setter{.get = [&] { return motion; },
                                              .set = [&](Motion next) { given.push_back(next); }};
    setter.change([](Motion &m) {
        m.speed = 7;
        m.safety_stop = true;
    });
    REQUIRE(given.size() == 1);
    CHECK(given[0].speed == 7);
    CHECK(given[0].safety_stop);
    CHECK_MESSAGE(motion.speed == 2, "the edit changed a copy; only set decides what holds");
}

TEST_CASE("an exception from a setter reaches the row's caller") {
    Motion motion;
    const kinetra::DebugSetter<Motion> setter{
        .get = [&] { return motion; }, .set = [](const Motion &) { throw std::runtime_error("rejected"); }};
    auto row = setter.check("RECOVERY", &Motion::recovery);
    CHECK_THROWS_AS(row.action(), std::runtime_error);
    CHECK_THROWS_AS(setter.change([](Motion &) {}), std::runtime_error);
    CHECK(motion.recovery);
}

TEST_CASE("a setter without both functions, a member or its edits makes no row") {
    Motion motion;
    int calls = 0;
    const auto get = [&] {
        ++calls;
        return motion;
    };
    const auto set = [&](const Motion &) { ++calls; };
    const auto text = [](const Motion &) { return std::string(); };
    const auto edit = [](Motion &) {};
    const kinetra::DebugSetter<Motion> no_get{.set = set}, no_set{.get = get}, both{.get = get, .set = set};
    for (const auto *setter : {&no_get, &no_set}) {
        CHECK_THROWS_AS(setter->check("RECOVERY", &Motion::recovery), std::invalid_argument);
        CHECK_THROWS_AS(setter->number("SPEED", text, edit, edit), std::invalid_argument);
        CHECK_THROWS_AS(setter->change(edit), std::invalid_argument);
    }
    CHECK_THROWS_AS(both.check("RECOVERY", nullptr), std::invalid_argument);
    CHECK_THROWS_AS(both.number("SPEED", {}, edit, edit), std::invalid_argument);
    CHECK_THROWS_AS(both.number("SPEED", text, {}, edit), std::invalid_argument);
    CHECK_THROWS_AS(both.number("SPEED", text, edit, {}), std::invalid_argument);
    CHECK_THROWS_AS(both.change({}), std::invalid_argument);
    CHECK_MESSAGE(calls == 0, "nothing was read or written");
}

TEST_CASE("debug number text keeps three significant digits") {
    CHECK(kinetra::debug_number_text(2) == "2");
    CHECK(kinetra::debug_number_text(0.6f) == "0.6");
    CHECK(kinetra::debug_number_text(0.0512f) == "0.0512");
    CHECK(kinetra::debug_number_text(1.953125f) == "1.95");
    CHECK(kinetra::debug_number_text(123.456f) == "123");
    CHECK_MESSAGE(kinetra::debug_number_text(12345.6f) == "12346", "no exponent from 1000 on");
}

TEST_CASE("invalid debug number steps are rejected") {
    float value = 1;
    int count = 1;
    CHECK_THROWS_AS(kinetra::debug_number("X", value, {2, 1, 0.1f}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::debug_number("X", value, {0, 1, 0}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::debug_number("X", value, {0, 1, 1, true}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::debug_number("X", value, {0, std::numeric_limits<float>::infinity(), 1}),
                    std::invalid_argument);
    CHECK_THROWS_AS(kinetra::debug_count("X", count, 3, 1), std::invalid_argument);
}

TEST_CASE("an arrow is as long as its vector, with strokes that are shares of its reference") {
    using kinetra::Vec2;
    // A force of 5 units for a reference of 2: longer than twice its head, so at full size.
    const float reference = 2, ppu = 20;
    const Vec2 direction{0.6f, 0.8f};
    const auto force = kinetra::debug_arrow({1, 1}, {3, 4}, reference, ppu, kinetra::force_arrow);
    REQUIRE(force);
    CHECK(force->start == Vec2{1, 1});
    CHECK(force->tip == Vec2{4, 5});
    CHECK(force->length() == doctest::Approx(5.f));
    CHECK(force->width == doctest::Approx(0.06f * reference));
    CHECK(force->filled_head);
    // The filled head: 0.26 of the reference along each side at 0.4 rad, and the shaft stops
    // at its base, so the shaft's end never pokes out of the tip.
    const float side = 0.26f * reference;
    CHECK(kinetra::length(force->shaft_end - (force->tip - direction * (side * std::cos(0.4f)))) < 1e-5f);
    CHECK(kinetra::length(force->left - (force->tip - kinetra::rotated(direction, -0.4f) * side)) < 1e-5f);
    CHECK(kinetra::length(force->right - (force->tip - kinetra::rotated(direction, 0.4f) * side)) < 1e-5f);
    // A velocity: a thinner shaft and a shorter filled head, 0.16 of the reference along each
    // side at 0.4 rad, which the shaft stops at.
    const auto velocity = kinetra::debug_arrow({1, 1}, {3, 4}, reference, ppu, kinetra::velocity_arrow);
    REQUIRE(velocity);
    CHECK(velocity->tip == Vec2{4, 5});
    CHECK(velocity->filled_head);
    CHECK(kinetra::length(velocity->shaft_end -
                          (velocity->tip - direction * (0.16f * reference * std::cos(0.4f)))) < 1e-5f);
    CHECK(velocity->width == doctest::Approx(0.04f * reference));
    CHECK(velocity->width < force->width);
    CHECK(kinetra::length(velocity->tip - velocity->left) < kinetra::length(force->tip - force->left));
    // The result of the forces is a force that stands out: wider, with a larger head.
    const auto result = kinetra::debug_arrow({1, 1}, {3, 4}, reference, ppu, kinetra::result_arrow);
    REQUIRE(result);
    CHECK(result->filled_head);
    CHECK(result->width > force->width);
    CHECK(kinetra::length(result->tip - result->left) > kinetra::length(force->tip - force->left));
    // No shortest length: a small value is a small arrow, and none is no arrow.
    for (const auto &style : {kinetra::velocity_arrow, kinetra::force_arrow, kinetra::result_arrow}) {
        CHECK(kinetra::debug_arrow({}, {0.01f, 0}, reference, ppu, style)->length() ==
              doctest::Approx(0.01f));
        CHECK(kinetra::debug_arrow({}, {0, -7}, reference, ppu, style)->length() == doctest::Approx(7.f));
        CHECK_FALSE(kinetra::debug_arrow({}, {}, reference, ppu, style));
    }
}

TEST_CASE("an arrow scales with the world, so it is the same at every zoom") {
    using kinetra::Vec2;
    // A reference of 10 units keeps every shaft wider than a pixel from 5 pixels per unit on.
    for (const auto &style : {kinetra::velocity_arrow, kinetra::force_arrow, kinetra::result_arrow}) {
        const auto far = kinetra::debug_arrow({-3, 2}, {6, 8}, 10, 5, style);
        const auto near = kinetra::debug_arrow({-3, 2}, {6, 8}, 10, 500, style);
        REQUIRE((far && near));
        CHECK(far->tip == near->tip);
        CHECK(far->shaft_end == near->shaft_end);
        CHECK(far->left == near->left);
        CHECK(far->right == near->right);
        CHECK(far->width == near->width);
        // Zoomed out until the shaft would be thinner than a pixel, it is one pixel wide,
        // which a renderer still draws; the arrow's length and head stay as they are.
        const auto distant = kinetra::debug_arrow({-3, 2}, {6, 8}, 10, 0.5f, style);
        REQUIRE(distant);
        CHECK(distant->width == doctest::Approx(2.f));
        CHECK(distant->tip == near->tip);
        CHECK(distant->left == near->left);
        CHECK(distant->right == near->right);
    }
    // The same arrow in other units and at another place: ten times the vector and the
    // reference is ten times the arrow.
    const auto small = kinetra::debug_arrow({}, {0.3f, 0.4f}, 1.5f, 400, kinetra::force_arrow);
    const auto large = kinetra::debug_arrow({1000, -2000}, {3, 4}, 15, 40, kinetra::force_arrow);
    REQUIRE((small && large));
    const Vec2 moved{1000, -2000};
    CHECK(kinetra::length(large->tip - moved - small->tip * 10.f) < 1e-3f);
    CHECK(kinetra::length(large->shaft_end - moved - small->shaft_end * 10.f) < 1e-3f);
    CHECK(kinetra::length(large->left - moved - small->left * 10.f) < 1e-3f);
    CHECK(kinetra::length(large->right - moved - small->right * 10.f) < 1e-3f);
    CHECK(large->width == doctest::Approx(small->width * 10));
}

TEST_CASE("an arrow shorter than twice its head is the whole arrow scaled down") {
    const float reference = 2, ppu = 2000;
    // The force head is 0.26 * 2 * cos(0.4) = 0.479 long, so an arrow under 0.958 shrinks.
    const float full_head = 0.26f * reference * std::cos(0.4f);
    const auto full = kinetra::debug_arrow({}, {2 * full_head, 0}, reference, ppu, kinetra::force_arrow);
    const auto half = kinetra::debug_arrow({}, {full_head, 0}, reference, ppu, kinetra::force_arrow);
    REQUIRE((full && half));
    // At exactly twice the head it is still at full size.
    CHECK(full->width == doctest::Approx(0.06f * reference));
    CHECK(full->shaft_end.x == doctest::Approx(full_head));
    // Half as long: half the head, half the width, and the head still takes half the arrow.
    CHECK(half->tip.x == doctest::Approx(full_head));
    CHECK(half->shaft_end.x == doctest::Approx(full_head / 2));
    CHECK(half->width == doctest::Approx(0.03f * reference));
    CHECK((half->left.y - half->right.y) == doctest::Approx((full->left.y - full->right.y) / 2));
    // The head of a velocity shrinks the same way and never starts behind the arrow.
    const auto slow = kinetra::debug_arrow({}, {0.05f, 0}, reference, ppu, kinetra::velocity_arrow);
    REQUIRE(slow);
    CHECK(slow->right.x == doctest::Approx(0.025f));
    CHECK(slow->left.x == doctest::Approx(0.025f));
    CHECK(slow->left.y > 0);
    CHECK(slow->right.y < 0);
}

TEST_CASE("arrow_vector draws a value as its share of the limit") {
    using kinetra::Vec2;
    const float reference = 1.5f;
    // At the limit one reference long, at half of it half as long, along the value.
    CHECK(kinetra::length(kinetra::arrow_vector({0, 4}, 4, reference)) == doctest::Approx(reference));
    CHECK(kinetra::length(kinetra::arrow_vector({1.2f, -1.6f}, 4, reference)) ==
          doctest::Approx(reference / 2));
    CHECK(kinetra::arrow_vector({-2, 0}, 4, reference).x == doctest::Approx(-0.75f));
    // A value above the limit is not clipped: the excess shows.
    CHECK(kinetra::length(kinetra::arrow_vector({6, 0}, 4, reference)) == doctest::Approx(1.5f * reference));
    // Without a positive limit there is no share, and nothing to draw.
    CHECK(kinetra::arrow_vector({6, 0}, 0, reference) == Vec2{});
    CHECK(kinetra::arrow_vector({6, 0}, -1, reference) == Vec2{});
    CHECK_FALSE(kinetra::debug_arrow({}, kinetra::arrow_vector({6, 0}, 0, reference), reference, 20,
                                     kinetra::velocity_arrow));
}

TEST_CASE("a scoped camera shift moves the camera and puts it back, also after a throw") {
    kinetra::Camera2D camera;
    camera.position = {3, -2};
    {
        const kinetra::ScopedCameraShift shift(camera, {0.5f, 1});
        CHECK(camera.position == kinetra::Vec2{3.5f, -1});
    }
    CHECK(camera.position == kinetra::Vec2{3, -2});
    try {
        const kinetra::ScopedCameraShift shift(camera, {10, 10});
        throw std::runtime_error("drawing failed");
    } catch (const std::runtime_error &) {
    }
    CHECK_MESSAGE((camera.position == kinetra::Vec2{3, -2}), "a throw between still restores the camera");
}

TEST_CASE("an input without keys keeps the pointer and drops keys and text") {
    kinetra::SyntheticInput device;
    device.press(kinetra::Key::w).tap(kinetra::Key::one).type("1").move_to({3, 4}).click().scroll(1);
    const auto stripped = kinetra::without_keys(device.next_frame());
    CHECK_FALSE(stripped.down(kinetra::Key::w));
    CHECK_FALSE(stripped.hit(kinetra::Key::one));
    CHECK(stripped.text.empty());
    CHECK(stripped.mouse == kinetra::Vec2{3, 4});
    CHECK(stripped.clicked);
    CHECK(stripped.wheel == 1);
}

TEST_CASE("a modal panel pauses and then restores a running application") {
    kinetra::ModalPause pause;
    CHECK_FALSE(pause.update(false, false));
    CHECK(pause.update(true, false));
    CHECK_MESSAGE(pause.update(true, true), "the application stays paused while the panel is open");
    CHECK_FALSE(pause.update(false, true));
}

TEST_CASE("a modal panel keeps an application paused that was paused before") {
    kinetra::ModalPause pause;
    CHECK(pause.update(true, true));
    CHECK(pause.update(false, true));
}

TEST_CASE("without a panel the pause state passes through") {
    kinetra::ModalPause pause;
    CHECK(pause.update(false, true));
    CHECK_FALSE(pause.update(false, false));
}

TEST_CASE("time control pauses, steps one tick at a time and resumes") {
    using kinetra::RunMode;
    kinetra::TimeControl time;
    CHECK(time.mode() == RunMode::running);
    time.toggle_pause();
    CHECK(time.paused());
    CHECK(time.mode() == RunMode::paused);
    CHECK(time.mode() == RunMode::paused);
    time.toggle_pause();
    CHECK(time.mode() == RunMode::running);

    time.request_step();
    time.request_step();
    CHECK_MESSAGE(time.paused(), "a step pauses a running run");
    CHECK(time.step_pending());
    CHECK_MESSAGE(time.mode() == RunMode::single_tick, "two requests before a frame queue one tick");
    CHECK_FALSE(time.step_pending());
    CHECK_MESSAGE(time.mode() == RunMode::paused, "mode() consumed the tick");
    time.request_step();
    CHECK(time.mode() == RunMode::single_tick);
    CHECK(time.mode() == RunMode::paused);

    time.request_step();
    time.set_paused(false);
    CHECK_FALSE(time.step_pending());
    CHECK_MESSAGE(time.mode() == RunMode::running, "resuming drops a queued tick");
}

TEST_CASE("time control shares its pause with a modal panel") {
    using kinetra::RunMode;
    kinetra::TimeControl time;
    kinetra::ModalPause modal;
    time.set_paused(modal.update(true, time.paused()));
    CHECK(time.mode() == RunMode::paused);
    time.request_step();
    time.set_paused(modal.update(true, time.paused()));
    CHECK_MESSAGE(time.mode() == RunMode::single_tick, "a step behind a panel still runs");
    time.set_paused(modal.update(false, time.paused()));
    CHECK_MESSAGE(time.mode() == RunMode::running, "closing the panel restores the running state");
}

TEST_CASE("time control's speed ladder stops at its ends and cycles back") {
    kinetra::TimeControl time;
    CHECK(time.speed() == 1.0);
    CHECK(time.speed_index() == 0);
    CHECK(time.speed_label() == "1x");
    time.faster();
    CHECK_MESSAGE(time.speed() == 1.0, "never above the base rate");
    time.slower();
    CHECK(time.speed() == 0.5);
    CHECK(time.speed_label() == "1/2x");
    time.slower();
    time.slower();
    CHECK(time.speed() == 0.125);
    CHECK(time.speed_label() == "1/8x");
    time.slower();
    CHECK_MESSAGE(time.speed() == 0.125, "the slowest speed stays");
    time.faster();
    CHECK(time.speed() == 0.25);
    CHECK(time.speed_label() == "1/4x");

    kinetra::TimeControl cycle;
    std::vector<double> seen;
    for (int i = 0; i < 5; ++i) {
        seen.push_back(cycle.speed());
        cycle.cycle_speed();
    }
    CHECK(seen == std::vector<double>{1.0, 0.5, 0.25, 0.125, 1.0});
    CHECK_MESSAGE(!cycle.paused(), "a speed change leaves the pause alone");
}

TEST_CASE("time control's rate is the base rate times the speed") {
    kinetra::TimeControl time;
    CHECK(time.rate(60.0) == 60.0);
    time.slower();
    CHECK(time.rate(60.0) == 30.0);
    time.cycle_speed();
    CHECK(time.rate(120.0) == 30.0);
    time.toggle_pause();
    CHECK_MESSAGE(time.rate(120.0) == 30.0, "the rate does not depend on the pause");
}

TEST_CASE("a quarter-speed run shows in four times the frames the ticks of a full-speed run") {
    constexpr double base = 60.0, frame = 1.0 / 60.0;
    constexpr int frames = 90;
    const auto run = [&](int slower_steps, int count) {
        kinetra::TimeControl time;
        for (int i = 0; i < slower_steps; ++i)
            time.slower();
        kinetra::RunClock clock(base);
        std::uint64_t ticks = 0;
        for (int i = 0; i < count; ++i) {
            clock.follow_rate(time.rate(base));
            ticks += clock.advance(frame, 8, time.mode());
        }
        return ticks;
    };
    const auto full = run(0, frames);
    CHECK(full == std::uint64_t(frames));
    CHECK(run(2, 4 * frames) == full);
    CHECK(run(3, 8 * frames) == full);
}

TEST_CASE("the zoom row collects the steps of its buttons and shows the observed zoom") {
    kinetra::ZoomControl zoom;
    auto row = zoom.entry("ZOOM");
    CHECK(row.label == "ZOOM");
    CHECK(row.depth == 0);
    CHECK_FALSE(row.rule_above);
    CHECK_MESSAGE(!row.action, "the row itself is not a command");
    CHECK(zoom.entry("SCALE", 2).depth == 2);
    CHECK(zoom.take_steps() == 0);
    row.increase();
    row.increase();
    row.decrease();
    CHECK(zoom.take_steps() == 1);
    CHECK_MESSAGE(zoom.take_steps() == 0, "steps are handed out once");
    kinetra::Camera2D camera;
    camera.pixels_per_unit = 17;
    zoom.observe(camera);
    CHECK(row.value() == "17");
    camera.pixels_per_unit = 0.25f;
    zoom.observe(camera);
    CHECK(row.value() == "0.25");
}

TEST_CASE("a layer row flips its borrowed flag and shows the layer's color") {
    bool shown = false;
    const kinetra::Color color{0.25f, 0.5f, 0.75f, 1};
    auto row = kinetra::debug_layer("PATHS", shown, color);
    CHECK(row.label == "PATHS");
    CHECK(row.kind == kinetra::DebugEntryKind::check);
    CHECK(row.depth == 1);
    REQUIRE(row.swatch);
    CHECK((row.swatch->r == color.r && row.swatch->g == color.g && row.swatch->b == color.b));
    CHECK_FALSE(row.active());
    row.action();
    CHECK(shown);
    CHECK(row.active());
    CHECK_MESSAGE(kinetra::debug_layer("SEEK", shown, color, 2).depth == 2, "a part sits one level deeper");
}

TEST_CASE("sections list every heading in order and the rows of the open one below it") {
    kinetra::DebugFolds folds("LAYERS");
    const auto labels = [&] {
        std::vector<kinetra::DebugEntry> entries;
        folds.sections(entries,
                       {{"SIMULATION", [](auto &rows) { rows.push_back({.label = "RUNNING", .depth = 1}); }},
                        {"LAYERS",
                         [](auto &rows) {
                             rows.push_back({.label = "PATHS", .depth = 1});
                             rows.push_back({.label = "VECTORS", .depth = 1});
                         }},
                        {"MOTION", [](auto &rows) { rows.push_back({.label = "SPEED", .depth = 1}); }}});
        std::vector<std::string> result;
        for (const auto &entry : entries)
            result.push_back(entry.label);
        return std::pair{result, std::move(entries)};
    };
    auto [open_layers, entries] = labels();
    CHECK(open_layers == std::vector<std::string>{"SIMULATION", "LAYERS", "PATHS", "VECTORS", "MOTION"});
    CHECK(entries[0].kind == kinetra::DebugEntryKind::group);
    CHECK(entries[0].depth == 0);
    CHECK_MESSAGE((entries[1].active() && !entries[0].active()), "only the open section is marked");

    entries[4].action();
    CHECK(labels().first == std::vector<std::string>{"SIMULATION", "LAYERS", "MOTION", "SPEED"});
    folds.section("MOTION").action();
    CHECK_MESSAGE((labels().first == std::vector<std::string>{"SIMULATION", "LAYERS", "MOTION"}),
                  "with every section closed only the headings remain");

    std::vector<kinetra::DebugEntry> untouched;
    CHECK_THROWS_AS(folds.sections(untouched, {{"SIMULATION", [](auto &) {}}, {"BROKEN", {}}}),
                    std::invalid_argument);
    CHECK_MESSAGE(untouched.empty(), "a section without a function is refused before any heading");
}

TEST_CASE("the labels of a menu's rows are its entries' texts and depths in order") {
    const std::vector<kinetra::DebugEntry> entries{
        {.label = "SIMULATION"}, {.label = "RUNNING", .depth = 1}, {.label = "SEEK", .depth = 2}};
    const auto rows = kinetra::debug_row_labels(entries);
    REQUIRE(rows.size() == 3);
    CHECK(rows[0].label == "SIMULATION");
    CHECK(rows[0].depth == 0);
    CHECK(rows[2].label == "SEEK");
    CHECK(rows[2].depth == 2);
    CHECK(kinetra::debug_row_labels({}).empty());
}

TEST_CASE("a hidden debug menu gets no entries, and builds none") {
    kinetra::DebugMenu menu;
    int built = 0;
    const auto build = [&] {
        ++built;
        return std::vector<kinetra::DebugEntry>{{.label = "RUNNING"}, {.label = "ZOOM"}};
    };
    menu.visible = false;
    CHECK(kinetra::entries_while_visible(menu, build).empty());
    CHECK_MESSAGE(built == 0, "a hidden menu takes no click, so its entries are not even built");
    menu.visible = true;
    const auto shown = kinetra::entries_while_visible(menu, build);
    REQUIRE(shown.size() == 2);
    CHECK(shown[1].label == "ZOOM");
    CHECK(built == 1);
}

TEST_CASE("timed ticks run a frame's ticks once and tell the budget what they cost") {
    kinetra::TickBudget budget(8);
    int runs = 0;
    CHECK(budget.ticks(1) == 8);
    const auto ran = kinetra::timed_ticks(budget, [&] {
        ++runs;
        // Long enough for any clock to see, so the recorded cost is not zero.
        const auto until = std::chrono::steady_clock::now() + std::chrono::milliseconds(2);
        while (std::chrono::steady_clock::now() < until) {
        }
        return std::uint64_t{4};
    });
    CHECK(ran == 4);
    CHECK(runs == 1);
    // Four ticks took at least two milliseconds: at least half a millisecond each.
    CHECK(budget.cost() >= 0.0005);
    CHECK_MESSAGE(budget.ticks(0.01) <= 20, "the next frame's ticks follow the measured cost");

    kinetra::TickBudget idle(8);
    CHECK(kinetra::timed_ticks(idle, [] { return std::uint64_t{0}; }) == 0);
    CHECK_MESSAGE(idle.ticks(1) == 8, "a frame without ticks measures nothing");
}

TEST_CASE("a polyline within a circle ends where it first leaves the circle") {
    using kinetra::Vec2;
    const std::vector<Vec2> route{{0.25f, 0}, {0.25f, 3}, {5, 3}};
    const auto points = kinetra::polyline_within({0, 0}, route, 1);
    REQUIRE(points.size() == 3);
    CHECK(points[0] == Vec2{0, 0});
    CHECK(points[1] == Vec2{0.25f, 0});
    // On the circle of radius 1: x stays 0.25, y = sqrt(1 - 0.25^2).
    CHECK(points[2].x == doctest::Approx(0.25f));
    CHECK(points[2].y == doctest::Approx(std::sqrt(1 - 0.0625f)));
}

TEST_CASE("a polyline within a circle is the same away from the origin and at another scale") {
    using kinetra::Vec2;
    // The case above, moved by (4000, -2500) and scaled by 1000: a floor in millimeters.
    const Vec2 start{4000, -2500};
    const std::vector<Vec2> route{start + Vec2{250, 0}, start + Vec2{250, 3000}, start + Vec2{5000, 3000}};
    const auto points = kinetra::polyline_within(start, route, 1000);
    REQUIRE(points.size() == 3);
    CHECK(points[1] == start + Vec2{250, 0});
    CHECK(points[2].x == doctest::Approx(start.x + 250));
    CHECK(points[2].y == doctest::Approx(start.y + 1000 * std::sqrt(1 - 0.0625f)));
}

TEST_CASE("a polyline within a circle keeps points that stay inside") {
    using kinetra::Vec2;
    const std::vector<Vec2> inside{{2.5f, 2}, {2, 2.5f}};
    const auto points = kinetra::polyline_within({2, 2}, inside, 1);
    REQUIRE(points.size() == 3);
    CHECK(points.back() == Vec2{2, 2.5f});
}

TEST_CASE("a polyline within a circle stops at the first exit of a polyline that comes back") {
    using kinetra::Vec2;
    const std::vector<Vec2> out_and_back{{3, 0}, {0, 0.2f}};
    const auto points = kinetra::polyline_within({0, 0}, out_and_back, 1);
    REQUIRE(points.size() == 2);
    CHECK(points[1].x == doctest::Approx(1));
    CHECK(points[1].y == doctest::Approx(0));
}

TEST_CASE("a polyline within a circle ends at a point on the circle without repeating it") {
    using kinetra::Vec2;
    const std::vector<Vec2> route{{0, -1}, {0, -4}};
    const auto points = kinetra::polyline_within({0, 0}, route, 1);
    REQUIRE(points.size() == 2);
    CHECK(points[1] == Vec2{0, -1});
}

TEST_CASE("a polyline within a circle is only its start without points or a radius") {
    using kinetra::Vec2;
    CHECK(kinetra::polyline_within({1, 1}, {}, 1).size() == 1);
    CHECK(kinetra::polyline_within({1, 1}, std::vector<Vec2>{{1.1f, 1}}, 0).size() == 1);
    CHECK(kinetra::polyline_within({1, 1}, std::vector<Vec2>{{1.1f, 1}}, -2).size() == 1);
}

TEST_CASE("the inspector takes the space beside the debug menu and above the application's strip") {
    using kinetra::Vec2;
    const Vec2 viewport{1280, 800};
    kinetra::DebugMenu menu;
    menu.visible = false;
    const auto alone = kinetra::inspector_area(menu, viewport, false, 70);
    CHECK(alone.min == Vec2{kinetra::inspector_margin, kinetra::inspector_margin});
    CHECK(alone.max.x == viewport.x - kinetra::inspector_margin);
    CHECK_MESSAGE(alone.max.y == viewport.y / 2 - kinetra::inspector_margin,
                  "the inspector never reaches below the middle of the window");

    menu.visible = true;
    const auto beside = kinetra::inspector_area(menu, viewport, false, 70);
    CHECK_MESSAGE(beside.min.x >= menu.screen_point(viewport, {kinetra::DebugMenu::panel_width, 0}).x,
                  "the inspector starts right of the menu");
    CHECK(beside.min.x == kinetra::inspector_left(menu, viewport));

    // A low window: the application's strip and the graph decide the bottom, not the middle.
    const Vec2 low{1280, 300};
    menu.visible = false;
    const auto strip = kinetra::inspector_area(menu, low, false, 200);
    CHECK(strip.max.y == 100);
    const auto with_graph = kinetra::inspector_area(menu, low, true, 200);
    CHECK_MESSAGE(with_graph.max.y < strip.max.y, "the graph below the panel takes its height off");
    CHECK(with_graph.max.y ==
          doctest::Approx(100 -
                          kinetra::FrameTimeGraph::total_height * kinetra::inspector_graph_scale(menu, low) -
                          kinetra::inspector_margin));
    CHECK(kinetra::inspector_graph_scale(menu, low) <= 1);
}

TEST_CASE("a length in pixels becomes a world length at the camera's zoom") {
    kinetra::Camera2D camera;
    camera.pixels_per_unit = 20;
    CHECK(camera.world_length(2.5f) == 2.5f / 20);
    CHECK(camera.world_length(0) == 0);
    camera.pixels_per_unit = 0.25f;
    CHECK_MESSAGE(camera.world_length(2) == 8, "zoomed out, the same pixels cover more of the world");
}

TEST_CASE("a pan step covers the same pixels at every zoom and caps a long frame") {
    kinetra::Camera2D camera;
    camera.pixels_per_unit = 20;
    // 400 pixels per second for a 60th of a second, in world units at 20 pixels per unit.
    CHECK(kinetra::pan_step(camera, 1.0 / 60, 400) == static_cast<float>(1.0 / 60) * 400 / 20);
    const float near = kinetra::pan_step(camera, 0.05, 400);
    camera.pixels_per_unit = 40;
    CHECK_MESSAGE(kinetra::pan_step(camera, 0.05, 400) == near / 2,
                  "twice the zoom, half the world distance");
    CHECK_MESSAGE(kinetra::pan_step(camera, 3, 400) == kinetra::pan_step(camera, 0.1, 400),
                  "a frame after a hitch pans no further than a tenth of a second");
    CHECK(kinetra::pan_step(camera, 3, 400, 0.5) == 0.5f * 400 / 40);
    CHECK(kinetra::pan_step(camera, 0, 400) == 0);
}

TEST_CASE("a trail keeps the points of its last seconds and starts again when time goes back") {
    kinetra::Trail trail(1);
    CHECK(trail.seconds() == 1);
    // Eight points a second, at times that are exact in binary.
    for (int step = 0; step <= 24; ++step)
        trail.add(step * 0.125, {float(step), 0});
    // At 3 s the points from 2 s on remain: nine of them, oldest first.
    REQUIRE(trail.points().size() == 9);
    CHECK(trail.points().front() == kinetra::Vec2{16, 0});
    CHECK(trail.points().back() == kinetra::Vec2{24, 0});
    CHECK(trail.times().front() == 2.0);
    // The same time again replaces the newest point: a paused clock keeps one point.
    trail.add(3.0, {31, 1});
    CHECK(trail.points().size() == 9);
    CHECK(trail.points().back() == kinetra::Vec2{31, 1});
    // A time before the newest, as after a restart, starts a new trail.
    trail.add(0.5, {-1, -1});
    REQUIRE(trail.points().size() == 1);
    CHECK(trail.points().front() == kinetra::Vec2{-1, -1});
    // Invalid input changes nothing.
    CHECK_THROWS_AS(trail.add(std::numeric_limits<double>::infinity(), {}), std::invalid_argument);
    CHECK_THROWS_AS(trail.add(1, {std::numeric_limits<float>::quiet_NaN(), 0}), std::invalid_argument);
    CHECK(trail.points().size() == 1);
    trail.clear();
    CHECK(trail.points().empty());
    CHECK(trail.times().empty());
    CHECK_THROWS_AS(kinetra::Trail(0), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(kinetra::Trail(std::numeric_limits<double>::quiet_NaN())),
                    std::invalid_argument);
}

TEST_CASE("the UI kit measures text by its theme's font and the role's size") {
    using kinetra::ui::TextRole;
    constexpr auto theme = kinetra::ui::default_theme();
    constexpr auto pixel = [] {
        auto t = kinetra::ui::default_theme();
        t.font = kinetra::ui::FontStyle::pixel;
        return t;
    }();
    constexpr std::string_view text = "Wave 12";
    static_assert(kinetra::ui::text_width(theme, TextRole::body, text) == kinetra::text_width(text));
    static_assert(kinetra::ui::text_width(theme, TextRole::title, text) == 2 * kinetra::text_width(text));
    static_assert(kinetra::ui::text_width(pixel, TextRole::body, text) == kinetra::bitmap_text_width(text));
    static_assert(kinetra::ui::text_width(pixel, TextRole::title, text) ==
                  2 * kinetra::bitmap_text_width(text));
    // The two fonts differ for this text, so a branch that measured with the wrong one fails.
    static_assert(kinetra::text_width(text) != kinetra::bitmap_text_width(text));
    static_assert(kinetra::ui::text_height(theme, TextRole::body) == kinetra::font::cap_height);
    static_assert(kinetra::ui::text_height(theme, TextRole::title) == 2 * kinetra::font::cap_height);
    CHECK(kinetra::ui::text_width(theme, TextRole::small, "") == 0);
}
