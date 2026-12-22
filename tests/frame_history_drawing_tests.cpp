#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/film/gif.h>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <optional>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
constexpr double tick = 0.1;
constexpr FrameHistorySettings every_frame{.seconds = 1, .frames_per_second = 10, .longest_side = 100};

struct Stage {
    Runtime runtime;

    Stage(int width, int height) : runtime("Kinetra frame history", width, height) {
        runtime.pacer().fix_frame_times(tick);
        runtime.pacer().limit_frames(false);
        runtime.reader().read_back(true);
        REQUIRE(runtime.poll());
    }

    void frame(Color background, const std::function<void()> &draw = {}) {
        runtime.begin(background);
        if (draw)
            draw();
        runtime.end();
    }
    KeptFrames settled() {
        glFinish();
        const auto before = runtime.history().frames().size();
        for (int waited = 0; waited < 10 && runtime.history().frames().size() == before; ++waited) {
            frame({0, 0, 0, 1});
            glFinish();
        }
        return runtime.history().frames();
    }
    void scenery(int step) {
        const Vec2 at = runtime.camera.position;
        const float moved = float(step) * 0.3f;
        runtime.renderer().box(at + Vec2{moved, 1}, {1, 2}, 0.3f, {1, 0.4f, 0.1f});
        {
            const auto scene = runtime.scene(angled_view);
            runtime.solids().box(at + Vec2{-2, -1}, {1, 1}, 0, {0, 1}, {0.2f, 0.7f, 1});
        }
        runtime.renderer().circle(at - Vec2{moved, 1}, 1.3f, {0.3f, 1, 0.5f, 0.5f});
        draw_text(runtime, "Kept", {20, 20}, 2, {1, 1, 1});
    }
};

int farthest_apart(const std::vector<std::uint8_t> &a, const std::vector<std::uint8_t> &b) {
    REQUIRE(a.size() == b.size());
    int farthest = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        farthest = std::max(farthest, std::abs(int(a[i]) - int(b[i])));
    return farthest;
}

std::array<std::uint8_t, 3> first_pixel(const KeptFrame &frame) {
    const auto rgba = frame.rgba();
    return {rgba[0], rgba[1], rgba[2]};
}
}

TEST_CASE("a kept frame is the drawn frame, shrunk, with its top row first") {
    for (const auto &[width, height, factor] :
         {std::array{320, 240, 4}, std::array{333, 201, 4}, std::array{90, 70, 1}, std::array{130, 199, 2}}) {
        CAPTURE(width);
        CAPTURE(height);
        Stage stage(width, height);
        stage.runtime.history().keep(every_frame);
        stage.frame({0.1f, 0.2f, 0.3f, 1}, [&] { stage.scenery(1); });
        const auto drawn = stage.runtime.reader().frame();
        const auto kept = stage.settled();
        REQUIRE_FALSE(kept.empty());
        const KeptFrame &first = *kept.front();
        CHECK(first.width() == drawn.width / factor);
        CHECK(first.height() == drawn.height / factor);
        CHECK(farthest_apart(first.rgba(), shrunk(drawn.rgba, drawn.width, drawn.height, factor)) <= 1);
        CHECK(glGetError() == GL_NO_ERROR);
    }
}

TEST_CASE("the kept frames are the drawn ones in order, the oldest first") {
    Stage stage(200, 100);
    stage.runtime.history().keep(every_frame);
    for (int step = 0; step < 25; ++step) {
        stage.frame({float(step * 10) / 255, 0, 0, 1});
        glFinish();
    }
    const auto kept = stage.runtime.history().frames();
    REQUIRE(kept.size() == 10);
    const int newest = first_pixel(*kept.back())[0] / 10;
    CHECK(newest >= 21);
    for (std::size_t i = 0; i < kept.size(); ++i)
        CHECK(first_pixel(*kept[i])[0] == (newest - 9 + int(i)) * 10);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the drawn frames are the same with the history on and off") {
    const auto drawn = [](bool keeping) {
        Stage stage(320, 240);
        if (keeping)
            stage.runtime.history().keep(every_frame);
        std::vector<std::vector<std::uint8_t>> frames;
        for (int step = 0; step < 6; ++step) {
            stage.frame({0.1f, 0.1f, 0.1f, 1}, [&] { stage.scenery(step); });
            frames.push_back(stage.runtime.reader().frame().rgba);
        }
        CHECK(stage.runtime.history().keeping() == keeping);
        CHECK(glGetError() == GL_NO_ERROR);
        return frames;
    };
    CHECK(drawn(true) == drawn(false));
}

TEST_CASE("what is drawn over a frame is on the screen and not in the history") {
    Stage stage(200, 100);
    stage.runtime.history().keep(every_frame);
    int drawn = 0;
    stage.runtime.draw_over([&] {
        ++drawn;
        const Vec2 size = stage.runtime.camera.viewport / stage.runtime.camera.pixels_per_unit;
        stage.runtime.renderer().box(stage.runtime.camera.position, size, 0, {0, 1, 0});
        draw_text(stage.runtime, "Over", {20, 20}, 2, {0, 1, 0});
    });
    for (int step = 0; step < 6; ++step) {
        stage.frame({1, 0, 0, 1});
        glFinish();
        CHECK((stage.runtime.reader().frame().pixel(100, 50) == std::array<std::uint8_t, 4>{0, 255, 0, 255}));
    }
    CHECK(drawn == 6);
    const auto kept = stage.runtime.history().frames();
    REQUIRE(kept.size() >= 3);
    for (const auto &frame : kept) {
        const auto rgba = frame->rgba();
        for (std::size_t i = 0; i < rgba.size(); i += 4)
            REQUIRE((rgba[i] == 255 && rgba[i + 1] == 0));
    }
    stage.runtime.draw_over({});
    stage.frame({1, 0, 0, 1});
    CHECK(drawn == 6);
    CHECK((stage.runtime.reader().frame().pixel(100, 50) == std::array<std::uint8_t, 4>{255, 0, 0, 255}));
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("drawing over a frame may use an inset, and not a frame of its own") {
    Stage stage(200, 100);
    Runtime &runtime = stage.runtime;
    Camera2D inset;
    runtime.draw_over([&] {
        runtime.draw_into({{50, 25}, {100, 50}}, inset, [&] {
            runtime.begin({0, 0, 1, 1});
            runtime.end();
        });
    });
    stage.frame({1, 0, 0, 1});
    CHECK((runtime.reader().frame().pixel(100, 50) == std::array<std::uint8_t, 4>{0, 0, 255, 255}));
    CHECK((runtime.reader().frame().pixel(10, 10) == std::array<std::uint8_t, 4>{255, 0, 0, 255}));
    for (const std::function<void()> &wrong :
         {std::function<void()>{[&] { runtime.begin(); }}, std::function<void()>{[&] { runtime.end(); }},
          std::function<void()>{[&] { runtime.draw_over({}); }}}) {
        runtime.draw_over(wrong);
        runtime.begin();
        CHECK_THROWS_AS(runtime.end(), std::logic_error);
    }
    runtime.draw_over({});
    CHECK_NOTHROW(stage.frame({0, 1, 0, 1}));
}

TEST_CASE("a window of another size starts the history again at that size") {
    Stage stage(300, 160);
    stage.runtime.history().keep(every_frame);
    for (int step = 0; step < 5; ++step) {
        stage.frame({1, 0, 0, 1});
        glFinish();
    }
    REQUIRE(stage.runtime.history().frames().size() >= 3);
    SDL_SetWindowSize(SDL_GL_GetCurrentWindow(), 200, 100);
    REQUIRE(stage.runtime.poll());
    for (int step = 0; step < 5; ++step) {
        stage.frame({0, 0, 1, 1});
        glFinish();
    }
    const auto &drawn = stage.runtime.reader().frame();
    REQUIRE(drawn.width == 200);
    const auto kept = stage.runtime.history().frames();
    REQUIRE(kept.size() >= 3);
    for (const auto &frame : kept) {
        CHECK(frame->width() == 100);
        CHECK(frame->height() == 50);
        CHECK((first_pixel(*frame) == std::array<std::uint8_t, 3>{0, 0, 255}));
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the history keeps nothing until it is asked to, and nothing after it is stopped") {
    Stage stage(200, 100);
    auto &history = stage.runtime.history();
    stage.frame({1, 0, 0, 1});
    CHECK_FALSE(history.keeping());
    CHECK(history.frames().empty());
    history.keep(every_frame);
    CHECK_FALSE(stage.settled().empty());
    const auto kept = history.frames().size();
    history.keep(every_frame);
    CHECK_MESSAGE(history.frames().size() == kept, "asking again for the same keeps what there is");
    CHECK_THROWS_AS(history.keep(FrameHistorySettings{.seconds = 0}), std::invalid_argument);
    CHECK_MESSAGE(history.frames().size() == kept, "a refused setting changes nothing");
    history.keep(std::nullopt);
    CHECK_FALSE(history.keeping());
    CHECK(history.frames().empty());
    stage.frame({1, 0, 0, 1});
    CHECK(history.frames().empty());
    history.keep(every_frame);
    CHECK_FALSE(stage.settled().empty());
    CHECK(glGetError() == GL_NO_ERROR);
}
