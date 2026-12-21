#include <kinetra/runtime/ui/status_strip.h>

#include <doctest/doctest.h>

#include <cstddef>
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
