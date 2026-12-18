// Contract tests for kinetra::LabelStack (include/kinetra/view/label_stack.h). Every scene runs
// in two frames: the screen as it is, and one at four times the size moved by (-2048.5,
// 1024.25), with the style scaled alike. The values are dyadic, so both frames are exact.
#include <kinetra/view/label_stack.h>

#include <doctest/doctest.h>

#include <array>
#include <limits>
#include <stdexcept>

using kinetra::Aabb;
using kinetra::LabelStack;
using kinetra::LabelStackStyle;
using kinetra::Vec2;

namespace {
/// A screen at `scale` times the size, moved by `shift`.
struct Frame {
    float scale;
    Vec2 shift;
    Vec2 point(Vec2 p) const { return p * scale + shift; }
    Vec2 size(Vec2 s) const { return s * scale; }
    LabelStackStyle style(LabelStackStyle s = {}) const {
        return {s.offset * scale, s.step * scale, s.margin * scale};
    }
    Aabb box(Aabb b) const { return {point(b.min), point(b.max)}; }
};
constexpr std::array frames{Frame{1, {0, 0}}, Frame{4, {-2048.5f, 1024.25f}}};

/// The size of a two-character label in i4sim: six pixels per character, seven high.
constexpr Vec2 text{12, 7};

bool same(Vec2 a, Vec2 b) {
    return a.x == b.x && a.y == b.y;
}
bool same(const Aabb &a, const Aabb &b) {
    return same(a.min, b.min) && same(a.max, b.max);
}
} // namespace

TEST_CASE("a first label stands centered above its anchor at the style's offset") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        LabelStack stack(frame.style());
        CHECK(same(stack.place(frame.point({100, 200}), frame.size({30, 7})), frame.point({85, 184})));
        REQUIRE(stack.placed().size() == 1);
        CHECK_MESSAGE(same(stack.placed()[0], frame.box({{82, 181}, {118, 194}})),
                      "the text box grown by the margin on every side");
        LabelStack shifted(frame.style({.offset = {5, -20}}));
        CHECK(same(shifted.place(frame.point({100, 200}), frame.size({30, 7})), frame.point({90, 180})));
    }
}

TEST_CASE("a label over an earlier one moves up by whole steps until it is clear") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        LabelStack stack(frame.style());
        const Vec2 anchor = frame.point({100, 200});
        CHECK(same(stack.place(anchor, frame.size(text)), frame.point({94, 184})));
        CHECK_MESSAGE(same(stack.place(anchor, frame.size(text)), frame.point({94, 170})), "one step up");
        CHECK_MESSAGE(same(stack.place(anchor, frame.size(text)), frame.point({94, 156})), "past both");
        CHECK(stack.placed().size() == 3);
    }
}

TEST_CASE("a label moves past every earlier label in its way, not only the first") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        LabelStack stack(frame.style());
        // The second label lands just above the first; the third collides with the first and,
        // one step up, with the second.
        stack.place(frame.point({100, 200}), frame.size(text));
        CHECK(same(stack.place(frame.point({100, 186}), frame.size(text)), frame.point({94, 170})));
        CHECK(same(stack.place(frame.point({100, 200}), frame.size(text)), frame.point({94, 156})));
    }
}

TEST_CASE("labels apart stay where the style puts them, and touching counts as overlap") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        LabelStack stack(frame.style());
        stack.place(frame.point({100, 200}), frame.size(text)); // box from x 91 to 109
        // A second box from x 109 touches the first and moves; one from 109.25 stays.
        CHECK(same(stack.place(frame.point({118, 200}), frame.size(text)), frame.point({112, 170})));
        CHECK(same(stack.place(frame.point({118.25f, 214}), frame.size(text)), frame.point({112.25f, 198})));
        LabelStack apart(frame.style());
        apart.place(frame.point({100, 200}), frame.size(text));
        CHECK(same(apart.place(frame.point({300, 200}), frame.size(text)), frame.point({294, 184})));
    }
}

TEST_CASE("the margin decides how close two labels may stand") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Text boxes from x 94 to 106 and from 108 to 120: two pixels apart.
        LabelStack wide(frame.style());
        wide.place(frame.point({100, 200}), frame.size(text));
        CHECK_MESSAGE(same(wide.place(frame.point({114, 200}), frame.size(text)), frame.point({108, 170})),
                      "three pixels of margin on each side keep them apart");
        LabelStack narrow(frame.style({.margin = 0.75f}));
        narrow.place(frame.point({100, 200}), frame.size(text));
        CHECK(same(narrow.place(frame.point({114, 200}), frame.size(text)), frame.point({108, 184})));
        LabelStack none(frame.style({.margin = 0}));
        none.place(frame.point({100, 200}), frame.size(text));
        CHECK_MESSAGE(same(none.place(frame.point({112, 200}), frame.size(text)), frame.point({106, 170})),
                      "without a margin, text boxes that touch still count as overlap");
    }
}

TEST_CASE("a label moves up at most once more than there are earlier labels") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        LabelStack stack(frame.style());
        // A tall earlier label covers everything two steps can reach.
        stack.place(frame.point({100, 100}), frame.size({30, 200}));
        const Vec2 label = stack.place(frame.point({100, 200}), frame.size(text));
        CHECK_MESSAGE(same(label, frame.point({94, 156})), "two steps with one earlier label, then it stays");
        CHECK_MESSAGE(stack.placed()[1].overlaps(stack.placed()[0]), "and it still overlaps");
        // With a short earlier label, the same first step clears it.
        LabelStack short_label(frame.style());
        short_label.place(frame.point({100, 100}), frame.size({30, 1}));
        CHECK(same(short_label.place(frame.point({100, 100}), frame.size(text)), frame.point({94, 70})));
    }
}

TEST_CASE("a label of no size is placed as a point with its margin") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        LabelStack stack(frame.style());
        CHECK(same(stack.place(frame.point({100, 200}), {0, 0}), frame.point({100, 184})));
        CHECK(same(stack.placed()[0], frame.box({{97, 181}, {103, 187}})));
        CHECK(same(stack.place(frame.point({100, 200}), {0, 0}), frame.point({100, 170})));
    }
}

TEST_CASE("clear forgets the labels and keeps the style") {
    LabelStack stack({.offset = {0, -8}, .step = 4, .margin = 1});
    stack.place({10, 10}, text);
    stack.place({10, 10}, text);
    stack.clear();
    CHECK(stack.placed().empty());
    CHECK(same(stack.place({10, 10}, text), {4, 2}));
    CHECK(stack.style().step == 4);
}

TEST_CASE("the same calls give the same placement") {
    const auto run = [] {
        LabelStack stack;
        std::array<Vec2, 12> labels{};
        for (std::size_t i = 0; i < labels.size(); ++i)
            labels[i] =
                stack.place({100 + float(i % 3) * 7.5f, 200 - float(i % 4) * 3.25f}, {float(i % 5) * 6, 7});
        return labels;
    };
    const auto first = run(), second = run();
    for (std::size_t i = 0; i < first.size(); ++i)
        CHECK(same(first[i], second[i]));
}

TEST_CASE("an invalid style or label is rejected and places nothing") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinity = std::numeric_limits<float>::infinity();
    CHECK_THROWS_AS(LabelStack({.offset = {nan, 0}}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.offset = {0, infinity}}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.step = 0}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.step = -1}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.step = nan}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.step = infinity}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.margin = -0.5f}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.margin = nan}), std::invalid_argument);
    CHECK_THROWS_AS(LabelStack({.margin = infinity}), std::invalid_argument);
    CHECK_NOTHROW(LabelStack({.offset = {-3, 5}, .step = 0.25f, .margin = 0}));

    LabelStack stack;
    stack.place({100, 200}, text);
    CHECK_THROWS_AS(stack.place({nan, 200}, text), std::invalid_argument);
    CHECK_THROWS_AS(stack.place({100, -infinity}, text), std::invalid_argument);
    CHECK_THROWS_AS(stack.place({100, 200}, {-1, 7}), std::invalid_argument);
    CHECK_THROWS_AS(stack.place({100, 200}, {12, -0.5f}), std::invalid_argument);
    CHECK_THROWS_AS(stack.place({100, 200}, {infinity, 7}), std::invalid_argument);
    CHECK_THROWS_AS(stack.place({100, 200}, {12, nan}), std::invalid_argument);
    CHECK(stack.placed().size() == 1);
    CHECK_MESSAGE(same(stack.place({100, 200}, text), {94, 170}), "the rejected labels left no box behind");
}
