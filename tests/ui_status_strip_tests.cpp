#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/status_strip.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using kinetra::Vec2;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();

std::vector<ui::StatusRow> phone_rows() {
    return {{{"Time", "119.0 s"}, {"UPS", "201 / 200"}, {"Contacts", "0"}, {"Duration", "0.00 s"}},
            {{"", "Running", theme.colors.on}, {"Speed", "400"}, {"Force", "24000"}}};
}

bool inside(ui::Rect inner, ui::Rect outer) {
    return inner.left() >= outer.left() - 0.01f && inner.right() <= outer.right() + 0.01f &&
           inner.top() >= outer.top() - 0.01f && inner.bottom() <= outer.bottom() + 0.01f;
}

float body_width(std::string_view text) {
    return ui::text_width(theme, ui::TextRole::body, text);
}

int line_count(const ui::StatusStripLayout &layout) {
    std::vector<float> tops;
    for (const auto &row : layout.rows)
        for (const auto &place : row)
            if (tops.empty() || place.item.top() > tops.back() + 0.01f)
                tops.push_back(place.item.top());
    return static_cast<int>(tops.size());
}
}

TEST_CASE("a wide status strip keeps each row on one line inside a panel standing on its corner") {
    const auto rows = phone_rows();
    const auto layout = ui::status_strip_layout(theme, rows, {10, 700}, 2000, 1.5f);
    CHECK(layout.panel.left() == doctest::Approx(10));
    CHECK(layout.panel.bottom() == doctest::Approx(700));
    REQUIRE(layout.rows.size() == rows.size());
    CHECK(line_count(layout) == 2);
    for (std::size_t r = 0; r < rows.size(); ++r) {
        REQUIRE(layout.rows[r].size() == rows[r].size());
        for (const auto &place : layout.rows[r]) {
            CHECK(inside(place.item, layout.panel));
            CHECK(inside(place.value, place.item));
            CHECK(place.value.right() == doctest::Approx(place.item.right()));
        }
    }
    CHECK(layout.rows[0][1].item.left() > layout.rows[0][0].item.right());
    CHECK(layout.rows[1][0].dot.has_value());
    CHECK_FALSE(layout.rows[0][0].dot.has_value());
    CHECK(layout.rows[1][0].value.left() > layout.rows[1][0].dot->right());
}

TEST_CASE(
    "a status strip on a phone in portrait wraps its items and stays narrower than the width it was given") {
    const auto rows = phone_rows();
    const float width = 300;
    const auto layout = ui::status_strip_layout(theme, rows, {10, 834}, width, 1.5f);
    CHECK(line_count(layout) > 2);
    CHECK(layout.panel.size.x <= width + 0.01f);
    for (const auto &row : layout.rows)
        for (const auto &place : row)
            CHECK(inside(place.item, layout.panel));
    CHECK(layout.rows[1][0].item.top() > layout.rows[0].back().item.top());
}

TEST_CASE("a status item's meter is a thin bar under its value, filled to its share and inside the panel") {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    for (const float scale : {0.5f, 1.f, 1.5f, 2.f})
        for (const float width : {200.f, 390.f, 2000.f})
            for (const auto &[share, filled] :
                 {std::pair{0.0, 0.f}, std::pair{0.25, 0.25f}, std::pair{1.0, 1.f}, std::pair{7.0, 1.f},
                  std::pair{-1.0, 0.f}, std::pair{double(nan), 0.f}}) {
                CAPTURE(scale);
                CAPTURE(width);
                CAPTURE(share);
                std::vector<ui::StatusRow> rows{{{"FPS", "60"}, {"UPS", "30 / 120"}, {"Agents", "8 / 8"}},
                                                {{"", "Running", theme.colors.on}}};
                const auto plain = ui::status_strip_layout(theme, rows, {10, 700}, width, scale);
                rows[0][1].meter = share;
                const auto layout = ui::status_strip_layout(theme, rows, {10, 700}, width, scale);
                CHECK(layout.panel.size.x == plain.panel.size.x);
                CHECK(layout.panel.size.y == plain.panel.size.y);
                CHECK_FALSE(layout.rows[0][0].meter.has_value());
                const auto &place = layout.rows[0][1];
                REQUIRE(place.meter.has_value());
                CHECK(place.meter->track.left() == doctest::Approx(place.value.left()));
                CHECK(place.meter->track.size.x == doctest::Approx(place.value.size.x));
                CHECK(place.meter->track.top() == doctest::Approx(place.value.bottom() + 2 * scale));
                CHECK(place.meter->track.size.y == doctest::Approx(std::max(2.f, 2 * scale)));
                CHECK(inside(place.meter->track, layout.panel));
                CHECK(place.meter->filled == doctest::Approx(place.value.size.x * filled));
            }
}

TEST_CASE("every metered status item shows its own share, clear of the lines under it when the strip wraps") {
    std::vector<ui::StatusRow> rows{{{"FPS", "60"}, {"UPS", "30 / 120"}, {"", "Running", theme.colors.on}},
                                    {{"Agents", "8 / 8"}, {"Load", "75 %"}, {"Food", "3 / 5"}}};
    const std::vector<std::vector<double>> shares{{0.5, 0.25, 0.125},
                                                  {std::numeric_limits<double>::infinity(), 0.75, 0.6}};
    for (std::size_t r = 0; r < rows.size(); ++r)
        for (std::size_t i = 0; i < rows[r].size(); ++i)
            rows[r][i].meter = shares[r][i];
    for (const float scale : {1.f, 1.5f, 3.f})
        for (const float width : {160.f, 390.f, 2000.f}) {
            CAPTURE(scale);
            CAPTURE(width);
            const auto layout = ui::status_strip_layout(theme, rows, {10, 700}, width * scale, scale);
            std::vector<ui::StatusPlace> places;
            for (std::size_t r = 0; r < rows.size(); ++r)
                for (std::size_t i = 0; i < rows[r].size(); ++i) {
                    const auto &place = layout.rows[r][i];
                    REQUIRE(place.meter.has_value());
                    REQUIRE(place.meter->track.size.x > 0);
                    CHECK(place.meter->filled / place.meter->track.size.x ==
                          doctest::Approx(std::min(shares[r][i], 1.0)));
                    CHECK(inside(place.meter->track, layout.panel));
                    places.push_back(place);
                }
            for (const auto &metered : places)
                for (const auto &other : places)
                    if (other.item.top() > metered.item.top() + 0.01f)
                        CHECK(metered.meter->track.bottom() <= other.item.top());
        }
}

TEST_CASE("a metered value that still shows beside a shortened name keeps its meter under it") {
    const ui::StatusItem item{"Contacts", "30 / 120", {}, 0.5};
    const float scale = 1.5f;
    const float full = (body_width("Contacts") + body_width(" ") + body_width("30 / 120")) * scale;
    for (const float share : {0.9f, 0.7f, 0.5f}) {
        CAPTURE(share);
        const float width = full * share + 2 * theme.metrics.padding * scale;
        const auto layout = ui::status_strip_layout(theme, {{item}}, {0, 800}, width, scale);
        const auto &place = layout.rows[0][0];
        const auto texts = ui::status_item_texts(item, place, scale, body_width);
        REQUIRE_FALSE(texts.value.empty());
        REQUIRE(texts.name != item.name);
        REQUIRE(place.meter.has_value());
        const auto &meter = *place.meter;
        CHECK(meter.track.left() <= texts.value_origin.x + 0.02f);
        CHECK(meter.track.right() >= texts.value_origin.x + body_width(texts.value) * scale - 0.02f);
        CHECK(meter.filled == doctest::Approx(meter.track.size.x / 2));
        CHECK(meter.filled > 0);
    }
}

TEST_CASE("a status strip without items has no panel") {
    const auto layout = ui::status_strip_layout(theme, {{}, {}}, {10, 700}, 400, 1);
    CHECK(layout.panel.size.x == 0);
    CHECK(layout.panel.size.y == 0);
    CHECK(layout.rows.size() == 2);
}

TEST_CASE("a message card sits at the top centre on a desktop and full width on a phone") {
    const ui::StatusMessage message{"Goal not set", "That cell is blocked"};
    const ui::Rect desktop{{0, 0}, {1920, 1080}};
    const auto wide = ui::message_card_layout(theme, message, desktop, 1.5f);
    CHECK(wide.card.center().x == doctest::Approx(960).epsilon(0.001));
    CHECK(wide.card.top() > 0);
    CHECK(wide.card.top() < 40);
    CHECK(wide.card.size.x <= 420 * 1.5f + 0.01f);
    REQUIRE(wide.lines.size() == 2);
    CHECK(wide.lines[0].title);
    CHECK_FALSE(wide.lines[1].title);
    CHECK(inside(wide.mark, wide.card));
    CHECK(wide.lines[0].origin.x > wide.mark.right());

    const ui::Rect phone{{0, 0}, {390, 844}};
    const auto narrow = ui::message_card_layout(theme, message, phone, 1.5f);
    CHECK(inside(narrow.card, phone));
    CHECK(narrow.card.size.x > 300);

    const ui::StatusMessage long_detail{"Blueprint broken",
                                        "the blueprint names a machine that the floor does not "
                                        "have and a belt that leads nowhere at all"};
    const auto wrapped = ui::message_card_layout(theme, long_detail, phone, 1.5f);
    CHECK(wrapped.lines.size() > 2);
    CHECK(wrapped.lines.back().origin.y < wrapped.card.bottom());
}

TEST_CASE("a message card without text or room has no card") {
    CHECK(ui::message_card_layout(theme, {}, {{0, 0}, {390, 844}}, 1).card.size.x == 0);
    CHECK(ui::message_card_layout(theme, {"Goal not set", ""}, {{0, 0}, {10, 844}}, 1).card.size.x == 0);
}

TEST_CASE("a message holds for a few seconds, then fades out, at once in calm mode") {
    CHECK(ui::message_opacity(0) == doctest::Approx(1));
    CHECK(ui::message_opacity(2.9) == doctest::Approx(1));
    CHECK(ui::message_opacity(3.5) == doctest::Approx(0.5));
    CHECK(ui::message_opacity(4.5) == doctest::Approx(0));
    CHECK(ui::message_opacity(-1) == doctest::Approx(1));
    CHECK(ui::message_opacity(3.5, ui::calm_motion) == doctest::Approx(0));
    CHECK(ui::message_opacity(2, ui::calm_motion) == doctest::Approx(1));
}

namespace {
std::vector<ui::StatusRow> busy_rows() {
    return {{{"Time", "119.0 s"},
             {"UPS", "201 / 200"},
             {"Contacts", "12"},
             {"Duration", "0.00 s"},
             {"Seed", "42"}},
            {{"", "Running", theme.colors.on}, {"Speed", "400"}, {"Force", "24000"}, {"Mass", "3.5 kg"}},
            {{"Note", "a value"}}};
}

void check_strip_fits(const ui::StatusStripLayout &layout, const std::vector<ui::StatusRow> &rows,
                      Vec2 corner, float max_width) {
    CHECK(layout.panel.left() == doctest::Approx(corner.x));
    CHECK(layout.panel.bottom() == doctest::Approx(corner.y));
    CHECK(layout.panel.size.x <= max_width + 0.01f);
    REQUIRE(layout.rows.size() == rows.size());
    const ui::StatusPlace *previous = nullptr;
    for (std::size_t r = 0; r < rows.size(); ++r) {
        REQUIRE(layout.rows[r].size() == rows[r].size());
        for (std::size_t i = 0; i < rows[r].size(); ++i) {
            const auto &place = layout.rows[r][i];
            CHECK(inside(place.item, layout.panel));
            CHECK(inside(place.value, place.item));
            CHECK(place.value.right() == doctest::Approx(place.item.right()));
            CHECK(place.dot.has_value() == rows[r][i].dot.has_value());
            if (place.dot)
                CHECK(inside(*place.dot, place.item));
            if (previous) {
                const bool same_line = std::abs(place.item.top() - previous->item.top()) < 0.01f;
                if (same_line)
                    CHECK(place.item.left() >= previous->item.right());
                else
                    CHECK(place.item.top() >= previous->item.bottom());
                if (i == 0)
                    CHECK_FALSE(same_line);
            }
            previous = &place;
        }
    }
}
}

TEST_CASE("a status strip keeps every item inside a panel no wider than the width it is given") {
    const auto rows = busy_rows();
    for (const float width : {2000.f, 900.f, 600.f, 390.f, 300.f})
        for (const float scale : {1.f, 1.5f, 2.f}) {
            CAPTURE(width);
            CAPTURE(scale);
            const Vec2 corner{12, 800};
            check_strip_fits(ui::status_strip_layout(theme, rows, corner, width, scale), rows, corner, width);
        }
}

TEST_CASE("a status strip item wider than the width it is given still keeps the panel within that width") {
    const std::vector<ui::StatusRow> rows{{{"Time", "119.0 s"}},
                                          {{"Note", "a longer value that takes room"}}};
    const float width = 300;
    const auto layout = ui::status_strip_layout(theme, rows, {0, 800}, width, 2);
    CHECK(layout.panel.size.x <= width + 0.01f);
    for (const auto &row : layout.rows)
        for (const auto &place : row)
            CHECK(place.item.right() <= layout.panel.right() + 0.01f);
}

TEST_CASE("a status strip's layout grows with its scale and keeps its shape") {
    const auto rows = busy_rows();
    const auto one = ui::status_strip_layout(theme, rows, {0, 0}, 4000, 1);
    const auto two = ui::status_strip_layout(theme, rows, {0, 0}, 8000, 2);
    CHECK(two.panel.size.x == doctest::Approx(2 * one.panel.size.x));
    CHECK(two.panel.size.y == doctest::Approx(2 * one.panel.size.y));
    for (std::size_t r = 0; r < rows.size(); ++r)
        for (std::size_t i = 0; i < rows[r].size(); ++i) {
            CHECK(two.rows[r][i].value.left() == doctest::Approx(2 * one.rows[r][i].value.left()));
            CHECK(two.rows[r][i].value.top() == doctest::Approx(2 * one.rows[r][i].value.top()));
        }
}

TEST_CASE("a status strip's later rows stand above its first row's bottom-left corner") {
    const auto rows = busy_rows();
    const auto layout = ui::status_strip_layout(theme, rows, {20, 500}, 4000, 1);
    REQUIRE(layout.rows.size() == 3);
    CHECK(layout.rows[0][0].item.top() < layout.rows[1][0].item.top());
    CHECK(layout.rows[1][0].item.top() < layout.rows[2][0].item.top());
    CHECK(layout.rows[2][0].item.bottom() <= layout.panel.bottom());
    CHECK(layout.rows[0][0].item.left() == doctest::Approx(layout.rows[1][0].item.left()));
}

namespace {
void check_card_fits(const ui::Theme &look, const ui::StatusMessage &message, ui::Rect area, float scale) {
    const auto layout = ui::message_card_layout(look, message, area, scale);
    REQUIRE(layout.card.size.x > 0);
    CHECK(layout.card.left() >= area.left());
    CHECK(layout.card.right() <= area.right());
    CHECK(layout.card.top() >= area.top());
    CHECK(layout.card.size.x <= 420 * scale + 0.01f);
    CHECK(layout.card.center().x == doctest::Approx(area.center().x).epsilon(0.002));
    CHECK(inside(layout.mark, layout.card));
    const float height = ui::text_height(look, ui::TextRole::body) * scale;
    bool titles = true;
    float top = layout.card.top();
    for (const auto &line : layout.lines) {
        CAPTURE(line.text);
        if (!line.title)
            titles = false;
        else
            CHECK(titles);
        CHECK(line.origin.x >= layout.mark.right());
        CHECK(line.origin.y >= top);
        const ui::Rect drawn{line.origin,
                             {ui::text_width(look, ui::TextRole::body, line.text) * scale, height}};
        CHECK(inside(drawn, layout.card));
        top = drawn.bottom();
    }
}

ui::Theme pixel_theme() {
    auto look = ui::default_theme();
    look.font = ui::FontStyle::pixel;
    return look;
}
}

TEST_CASE("a message card keeps its wrapped lines inside the card, on any area and font") {
    const ui::StatusMessage message{"The scenario could not be loaded from the disk",
                                    "Check that the file exists, that it is a valid scenario and that the "
                                    "application may read it; then try again from the menu."};
    for (const auto &look : {ui::default_theme(), pixel_theme()})
        for (const ui::Rect area : {ui::Rect{{0, 0}, {1920, 1080}}, ui::Rect{{300, 120}, {800, 400}},
                                    ui::Rect{{0, 0}, {390, 844}}, ui::Rect{{40, 60}, {260, 500}}})
            for (const float scale : {1.f, 2.f}) {
                CAPTURE(area.corner.x);
                CAPTURE(area.size.x);
                CAPTURE(scale);
                CAPTURE(static_cast<int>(look.font));
                check_card_fits(look, message, area, scale);
            }
}

TEST_CASE("a message card with only a title or only a detail still shows it") {
    const ui::Rect area{{0, 0}, {1280, 720}};
    const auto title = ui::message_card_layout(theme, {"Saved", ""}, area, 1);
    REQUIRE(title.lines.size() == 1);
    CHECK(title.lines[0].title);
    CHECK(title.lines[0].text == "Saved");
    const auto detail = ui::message_card_layout(theme, {"", "Nothing to undo"}, area, 1);
    REQUIRE(detail.lines.size() == 1);
    CHECK_FALSE(detail.lines[0].title);
    CHECK(detail.lines[0].text == "Nothing to undo");
}

TEST_CASE("a message never fades back in and is gone once the fade has run") {
    const ui::MessageFade fade{2, 0.5};
    CHECK(ui::message_opacity(-1, {}, fade) == doctest::Approx(1));
    CHECK(ui::message_opacity(1.99, {}, fade) == doctest::Approx(1));
    CHECK(ui::message_opacity(2.25, {}, fade) == doctest::Approx(0.5));
    CHECK(ui::message_opacity(2.5, {}, fade) == doctest::Approx(0));
    CHECK(ui::message_opacity(1e9, {}, fade) == doctest::Approx(0));
    float last = 1;
    for (int step = 0; step <= 600; ++step) {
        const float now = ui::message_opacity(step * 0.01, {}, fade);
        CHECK(now <= last);
        CHECK(now >= 0);
        last = now;
    }
}

TEST_CASE("a slower motion setting stretches a message's fade") {
    ui::Motion slow{};
    slow.transition_scale = 2;
    CHECK(ui::message_opacity(4, slow) == doctest::Approx(0.5));
    CHECK(ui::message_opacity(5, slow) == doctest::Approx(0));
    CHECK(ui::message_opacity(2.99, ui::calm_motion) == doctest::Approx(1));
    CHECK(ui::message_opacity(3.01, ui::calm_motion) == doctest::Approx(0));
}

TEST_CASE("a value cut to its room ends in an ellipsis and never shows a shorter number") {
    const float three_digits = body_width("240");
    const std::string force = ui::elided("24000", three_digits, body_width);
    CHECK(force != "240");
    CHECK(force.ends_with("..."));
    CHECK(body_width(force) <= three_digits);
    const std::string ups = ui::elided("201 / 200", body_width("201 /"), body_width);
    CHECK(ups.ends_with("..."));
    CHECK_FALSE(ups.ends_with(" ..."));
    CHECK(body_width(ups) <= body_width("201 /"));
    CHECK(ui::elided("24000", body_width("24000"), body_width) == "24000");
    CHECK(ui::elided("24000", body_width("..."), body_width) == "...");
    CHECK(ui::elided("24000", body_width("...") - 1, body_width).empty());
}

TEST_CASE("a status name wider than its room is elided so it stays in the panel and the value still shows") {
    const std::vector<ui::StatusRow> rows{{{"Contacts", "0"}, {"", "Running", theme.colors.on}},
                                          {{"Note", "a longer value that takes room"}}};
    for (const float width : {40.f, 60.f, 90.f, 150.f, 250.f})
        for (const float scale : {1.f, 1.5f, 2.f}) {
            CAPTURE(width);
            CAPTURE(scale);
            const auto layout = ui::status_strip_layout(theme, rows, {0, 800}, width, scale);
            const auto at = [scale](std::string_view text) { return body_width(text) * scale; };
            for (std::size_t r = 0; r < rows.size(); ++r)
                for (std::size_t i = 0; i < rows[r].size(); ++i) {
                    const auto &place = layout.rows[r][i];
                    const auto texts = ui::status_item_texts(rows[r][i], place, scale, body_width);
                    CHECK(texts.name_origin.x + at(texts.name) <= layout.panel.right() + 0.02f);
                    CHECK(texts.value_origin.x + at(texts.value) <= layout.panel.right() + 0.02f);
                    if (!texts.name.empty())
                        CHECK(texts.value_origin.x >= texts.name_origin.x + at(texts.name));
                    if (place.item.size.x >= at("Co... 0"))
                        CHECK_FALSE(texts.value.empty());
                    CHECK((texts.value == rows[r][i].value || texts.value.ends_with("...") ||
                           texts.value.empty()));
                }
        }
    const auto narrow = ui::status_strip_layout(theme, {{{"Contacts", "0"}}}, {0, 800}, 60, 1.5f);
    const auto texts = ui::status_item_texts({"Contacts", "0"}, narrow.rows[0][0], 1.5f, body_width);
    CHECK(texts.value == "0");
    CHECK(texts.name != "Contacts");
}

TEST_CASE("a status value and the message mark are placed by the width the glyphs are drawn at") {
    const auto wide = [](std::string_view text) { return 1.3f * body_width(text); };
    const auto rows = phone_rows();
    const float scale = 1.5f;
    const auto layout = ui::status_strip_layout(theme, rows, {0, 800}, 2000, scale);
    for (std::size_t r = 0; r < rows.size(); ++r)
        for (std::size_t i = 0; i < rows[r].size(); ++i) {
            const auto &place = layout.rows[r][i];
            const auto texts = ui::status_item_texts(rows[r][i], place, scale, wide);
            CHECK(texts.value_origin.x + wide(texts.value) * scale <= place.item.right() + 0.02f);
            if (!texts.value.empty() && texts.value == rows[r][i].value)
                CHECK(texts.value_origin.x + wide(texts.value) * scale ==
                      doctest::Approx(place.item.right()));
        }
    const ui::Rect mark{{100, 40}, {30, 30}};
    const float sign = 0.5f * mark.size.y / ui::text_height(theme, ui::TextRole::body);
    for (const auto &measure : {ui::TextMeasure{body_width}, ui::TextMeasure{wide}}) {
        const Vec2 origin = ui::message_mark_origin(theme, mark, measure);
        CHECK(origin.x + measure("!") * sign / 2 == doctest::Approx(mark.center().x));
    }
}
