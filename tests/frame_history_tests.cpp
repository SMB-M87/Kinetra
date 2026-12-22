#include <kinetra/runtime/detail/frame_ring.h>
#include <kinetra/runtime/frame_history.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;
using detail::FrameRing;
using detail::kept_frame_count;
using detail::Shrink;
using detail::shrink_for;

namespace {
std::shared_ptr<const KeptFrame> numbered(int number) {
    const std::array<std::uint8_t, 4> pixel{static_cast<std::uint8_t>(number & 0xff),
                                            static_cast<std::uint8_t>(number >> 8), 0, 255};
    return std::make_shared<const KeptFrame>(1, 1, pixel);
}

std::vector<int> numbers(const KeptFrames &frames) {
    std::vector<int> result;
    for (const auto &frame : frames) {
        const auto pixel = frame->rgba();
        result.push_back(pixel[0] | pixel[1] << 8);
    }
    return result;
}

std::vector<int> counted(int first, int last) {
    std::vector<int> result;
    for (int number = first; number <= last; ++number)
        result.push_back(number);
    return result;
}

void show(FrameRing &ring, int number, double seconds) {
    if (const auto slot = ring.take_due())
        ring.add(*slot, numbered(number));
    ring.advance(seconds);
}
}

TEST_CASE("a kept frame gives back the colors it was made of, opaque") {
    const std::vector<std::uint8_t> pixels{1, 2, 3, 0, 250, 251, 252, 128};
    const KeptFrame frame(2, 1, pixels);
    CHECK(frame.width() == 2);
    CHECK(frame.height() == 1);
    CHECK(frame.bytes() == 6);
    CHECK(frame.rgba() == std::vector<std::uint8_t>{1, 2, 3, 255, 250, 251, 252, 255});
    CHECK_THROWS_AS((KeptFrame{0, 1, {}}), std::invalid_argument);
    CHECK_THROWS_AS((KeptFrame{1, 1, pixels}), std::invalid_argument);
}

TEST_CASE("the ring keeps the last seconds in order, also before they are full") {
    FrameRing ring({.seconds = 2, .frames_per_second = 10});
    CHECK(ring.frames().empty());
    for (int number = 0; number < 12; ++number)
        show(ring, number, 0.1);
    CHECK(numbers(ring.frames()) == counted(0, 11));
    for (int number = 12; number < 57; ++number)
        show(ring, number, 0.1);
    CHECK(numbers(ring.frames()) == counted(37, 56));
}

TEST_CASE("a display faster than the ring gives it one frame per slot") {
    FrameRing ring({.seconds = 10, .frames_per_second = 12.5});
    int taken = 0;
    for (int frame = 0; frame < 60 * 30; ++frame) {
        if (const auto slot = ring.take_due()) {
            CHECK(*slot == static_cast<FrameRing::Slot>(taken));
            ring.add(*slot, numbered(taken++));
        }
        CHECK_FALSE(ring.take_due());
        ring.advance(1.0 / 60);
    }
    CHECK(taken == 375);
    CHECK(numbers(ring.frames()) == counted(250, 374));
}

TEST_CASE("a slow stretch repeats the picture that stood on the screen, so the film keeps its pace") {
    FrameRing ring({.seconds = 10, .frames_per_second = 10});
    show(ring, 1, 0.1);
    show(ring, 2, 0.4);
    show(ring, 3, 0.1);
    CHECK(numbers(ring.frames()) == std::vector<int>{1, 2, 2, 2, 2, 3});
}

TEST_CASE("a long absence takes at most one second of the film") {
    FrameRing ring({.seconds = 5, .frames_per_second = 10});
    show(ring, 1, 0.1);
    show(ring, 2, 3600);
    show(ring, 3, 0.1);
    std::vector<int> expected{1, 2};
    expected.insert(expected.end(), 10, 2);
    expected.push_back(3);
    CHECK(numbers(ring.frames()) == expected);

    FrameRing between({.seconds = 5, .frames_per_second = 12.5});
    show(between, 1, 3600);
    show(between, 2, 0.1);
    CHECK_MESSAGE(between.frames().size() == 1 + 12 + 1, "12 repeats are 0.96 seconds, 13 are too long");
}

TEST_CASE("a frame that arrives late, or never, keeps the others at their time") {
    FrameRing ring({.seconds = 5, .frames_per_second = 10});
    std::vector<FrameRing::Slot> slots;
    for (int frame = 0; frame < 5; ++frame) {
        const auto slot = ring.take_due();
        REQUIRE(slot);
        slots.push_back(*slot);
        ring.advance(0.1);
    }
    ring.add(slots[0], numbered(0));
    ring.add(slots[1], numbered(1));
    ring.add(slots[3], numbered(3));
    ring.add(slots[4], numbered(4));
    CHECK(numbers(ring.frames()) == std::vector<int>{0, 1, 1, 3, 4});
    CHECK_THROWS_AS(ring.add(slots[2], numbered(2)), std::invalid_argument);
    CHECK_THROWS_AS(ring.add(slots[4] + 1, nullptr), std::invalid_argument);
}

TEST_CASE("a ring that forgets starts again without repeats") {
    FrameRing ring({.seconds = 5, .frames_per_second = 10});
    show(ring, 1, 0.1);
    ring.forget();
    CHECK(ring.frames().empty());
    ring.advance(0.5);
    show(ring, 2, 0.1);
    show(ring, 3, 0.1);
    CHECK(numbers(ring.frames()) == std::vector<int>{2, 3});
}

TEST_CASE("frames taken from the ring stay as they were while it goes on") {
    FrameRing ring({.seconds = 1, .frames_per_second = 10});
    for (int number = 0; number < 10; ++number)
        show(ring, number, 0.1);
    const auto taken = ring.frames();
    for (int number = 10; number < 40; ++number)
        show(ring, number, 0.1);
    CHECK(numbers(taken) == counted(0, 9));
    CHECK(numbers(ring.frames()) == counted(30, 39));
}

TEST_CASE("every window shrinks to the longest side and the byte budget, no more than needed") {
    for (const FrameHistorySettings &settings :
         {FrameHistorySettings{}, FrameHistorySettings{.longest_side = 512, .bytes = std::size_t{48} << 20U},
          FrameHistorySettings{.seconds = 3, .frames_per_second = 5, .longest_side = 100, .bytes = 45}})
        for (const auto &[width, height] : {std::pair{1280, 800},
                                            {1920, 1080},
                                            {3840, 2160},
                                            {1170, 2532},
                                            {640, 640},
                                            {641, 640},
                                            {320, 240},
                                            {5000, 1},
                                            {1, 5000},
                                            {1, 1},
                                            {16384, 16384}}) {
            CAPTURE(width);
            CAPTURE(height);
            CAPTURE(settings.bytes);
            const Shrink shrink = shrink_for(settings, width, height);
            const auto bytes = [&](const Shrink &size) {
                return static_cast<std::size_t>(size.width) * static_cast<std::size_t>(size.height) *
                       KeptFrame::bytes_per_pixel * kept_frame_count(settings);
            };
            CHECK(shrink.width >= 1);
            CHECK(shrink.height >= 1);
            CHECK(shrink.width * shrink.columns <= width);
            CHECK(shrink.height * shrink.rows <= height);
            CHECK(std::max(shrink.width, shrink.height) <= settings.longest_side);
            CHECK(bytes(shrink) <= settings.bytes);
            const int factor = std::max(shrink.columns, shrink.rows);
            if (factor == 1)
                continue;
            Shrink larger{std::min(factor - 1, width), std::min(factor - 1, height)};
            larger.width = width / larger.columns;
            larger.height = height / larger.rows;
            CHECK((std::max(larger.width, larger.height) > settings.longest_side ||
                   bytes(larger) > settings.bytes));
        }
    CHECK(shrink_for({}, 1280, 800) == Shrink{2, 2, 640, 400});
    CHECK_THROWS_AS(shrink_for({}, 0, 800), std::invalid_argument);
}

TEST_CASE("a history without a length, a rate, a size or room is refused") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    for (const double wrong : {0.0, -1.0, nan, infinity}) {
        CAPTURE(wrong);
        CHECK_THROWS_AS(FrameRing{{.seconds = wrong}}, std::invalid_argument);
        CHECK_THROWS_AS(FrameRing{{.frames_per_second = wrong}}, std::invalid_argument);
    }
    CHECK_THROWS_AS(FrameRing{{.longest_side = 0}}, std::invalid_argument);
    CHECK_THROWS_AS(FrameRing{{.bytes = 374}}, std::invalid_argument);
    CHECK_NOTHROW(FrameRing{{.bytes = 375}});
    FrameRing ring{FrameHistorySettings{}};
    CHECK_THROWS_AS(ring.advance(-0.1), std::invalid_argument);
    CHECK_THROWS_AS(ring.advance(nan), std::invalid_argument);
}
