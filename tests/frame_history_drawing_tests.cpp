#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/film/gif.h>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/detail/frame_history.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/log.h>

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

    Stage(int width, int height, Log *log = nullptr) : runtime("Kinetra frame history", width, height, log) {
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
    const auto over = [&] {
        ++drawn;
        const Vec2 size = stage.runtime.camera.viewport / stage.runtime.camera.pixels_per_unit;
        stage.runtime.renderer().box(stage.runtime.camera.position, size, 0, {0, 1, 0});
        draw_text(stage.runtime, "Over", {20, 20}, 2, {0, 1, 0});
    };
    for (int step = 0; step < 6; ++step) {
        stage.runtime.draw_over(over);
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
    INFO("a function given to draw_over() is drawn over one frame");
    stage.frame({1, 0, 0, 1});
    CHECK(drawn == 6);
    CHECK((stage.runtime.reader().frame().pixel(100, 50) == std::array<std::uint8_t, 4>{255, 0, 0, 255}));
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a panel in the launch menu's frame is kept, and a note drawn over that frame shows beside it") {
    Stage stage(200, 100);
    Runtime &runtime = stage.runtime;
    runtime.history().keep(every_frame);
    const LaunchMenu menu({{"ONE", "", {}, 0}});
    const auto patch = [&](Vec2 middle, Color color) {
        runtime.renderer().box(runtime.camera.screen_to_world(middle),
                               Vec2{20, 20} / runtime.camera.pixels_per_unit, 0, color);
    };
    const std::array<std::uint8_t, 4> panel{0, 255, 0, 255}, note{0, 0, 255, 255};
    for (int step = 0; step < 6; ++step) {
        runtime.draw_over([&] { patch({150, 50}, {0, 0, 1}); });
        menu.draw(runtime, {}, {}, [&](Runtime &) { patch({50, 50}, {0, 1, 0}); });
        glFinish();
        CHECK((runtime.reader().frame().pixel(50, 50) == panel));
        CHECK((runtime.reader().frame().pixel(150, 50) == note));
    }
    const auto kept = runtime.history().frames();
    REQUIRE(kept.size() >= 3);
    for (const auto &frame : kept) {
        const auto rgba = frame->rgba();
        const auto at = [&](int share) {
            const auto first =
                std::size_t(frame->height() / 2 * frame->width() + frame->width() * share / 4) * 4;
            return std::array<std::uint8_t, 4>{rgba[first], rgba[first + 1], rgba[first + 2], 255};
        };
        CHECK((at(1) == panel));
        CHECK((at(3) != note));
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a function given to draw_over() never outlives its frame, also when the frame is never ended") {
    Stage stage(200, 100);
    const auto held = std::make_shared<int>(0);
    stage.runtime.draw_over([held] { ++*held; });
    CHECK(held.use_count() == 2);
    stage.frame({1, 0, 0, 1});
    CHECK(*held == 1);
    CHECK_MESSAGE(held.use_count() == 1, "the frame's end drops it");
    stage.runtime.draw_over([held] { ++*held; });
    REQUIRE(stage.runtime.poll());
    CHECK_MESSAGE(held.use_count() == 1, "the next frame's poll drops it");
    stage.frame({1, 0, 0, 1});
    CHECK(*held == 1);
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

namespace {
template <class Function> struct Replaced {
    Function &place;
    const Function real;

    Replaced(Function &replaced, Function other) : place(replaced), real(replaced) { place = other; }
    ~Replaced() { place = real; }
    Replaced(const Replaced &) = delete;
    Replaced &operator=(const Replaced &) = delete;
};

struct Card {
    bool busy{};
    int waits{}, maps{}, reads{}, made{};
};
Card card;
PFNGLCLIENTWAITSYNCPROC real_wait = nullptr;
PFNGLMAPBUFFERRANGEPROC real_map = nullptr;
PFNGLREADPIXELSPROC real_read = nullptr;
PFNGLGENTEXTURESPROC real_textures = nullptr;
PFNGLGENBUFFERSPROC real_buffers = nullptr;
PFNGLGENFRAMEBUFFERSPROC real_framebuffers = nullptr;

GLenum APIENTRY watched_wait(GLsync fence, GLbitfield flags, GLuint64 timeout) {
    if (timeout > 0)
        ++card.waits;
    return card.busy ? GL_TIMEOUT_EXPIRED : real_wait(fence, flags, timeout);
}
void *APIENTRY watched_map(GLenum target, GLintptr offset, GLsizeiptr size, GLbitfield access) {
    ++card.maps;
    return real_map(target, offset, size, access);
}
void APIENTRY watched_read(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type,
                           void *pixels) {
    ++card.reads;
    real_read(x, y, width, height, format, type, pixels);
}
void APIENTRY watched_textures(GLsizei count, GLuint *names) {
    card.made += count;
    real_textures(count, names);
}
void APIENTRY watched_buffers(GLsizei count, GLuint *names) {
    card.made += count;
    real_buffers(count, names);
}
void APIENTRY watched_framebuffers(GLsizei count, GLuint *names) {
    card.made += count;
    real_framebuffers(count, names);
}
void APIENTRY refused_copy(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum) {
    glEnable(GL_NONE + 1);
}
void *APIENTRY refused_map(GLenum, GLintptr, GLsizeiptr, GLbitfield) {
    glEnable(GL_NONE + 1);
    return nullptr;
}
GLenum APIENTRY refused_framebuffer(GLenum) {
    return GL_FRAMEBUFFER_UNSUPPORTED;
}

struct WatchedCard {
    Replaced<PFNGLCLIENTWAITSYNCPROC> wait{glad_glClientWaitSync, watched_wait};
    Replaced<PFNGLMAPBUFFERRANGEPROC> map{glad_glMapBufferRange, watched_map};
    Replaced<PFNGLREADPIXELSPROC> read{glad_glReadPixels, watched_read};
    Replaced<PFNGLGENTEXTURESPROC> textures{glad_glGenTextures, watched_textures};
    Replaced<PFNGLGENBUFFERSPROC> buffers{glad_glGenBuffers, watched_buffers};
    Replaced<PFNGLGENFRAMEBUFFERSPROC> framebuffers{glad_glGenFramebuffers, watched_framebuffers};

    WatchedCard() {
        card = {};
        real_wait = wait.real;
        real_map = map.real;
        real_read = read.real;
        real_textures = textures.real;
        real_buffers = buffers.real;
        real_framebuffers = framebuffers.real;
    }
};

constexpr FrameHistorySettings three_seconds{.seconds = 3, .frames_per_second = 10, .longest_side = 100};

Color numbered(int number) {
    return {float(number * 10) / 255, 0, 0, 1};
}

void number_frames(Stage &stage, int first, int last) {
    for (int number = first; number <= last; ++number) {
        stage.frame(numbered(number));
        glFinish();
    }
}

std::vector<int> first_numbers(const KeptFrames &frames, std::size_t count) {
    REQUIRE(frames.size() >= count);
    std::vector<int> result;
    for (std::size_t i = 0; i < count; ++i)
        result.push_back(first_pixel(*frames[i])[0] / 10);
    return result;
}

std::size_t kept_bytes(const KeptFrames &frames) {
    std::size_t bytes = 0;
    for (const auto &frame : frames)
        bytes += frame->bytes();
    return bytes;
}
}

TEST_CASE("a window without a size adds nothing, so the last seconds stay") {
    Stage stage(200, 100);
    Log log{LogLevel::warn};
    kinetra::detail::FrameHistory history(log);
    history.keep(three_seconds);
    const auto frame = [&](int number, int width, int height) {
        const Color color = numbered(number);
        glClearColor(color.r, color.g, color.b, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        history.drawn(width, height);
        history.presented(tick);
        glFinish();
    };
    for (int number = 1; number <= 5; ++number)
        frame(number, 200, 100);
    const auto before = history.frames().size();
    REQUIRE(before >= 3);
    for (int hidden = 0; hidden < 40; ++hidden)
        frame(6, 0, 0);
    CHECK(history.frames().size() == before);
    for (int number = 7; number <= 9; ++number)
        frame(number, 200, 100);
    const auto kept = history.frames();
    CHECK(first_numbers(kept, 5) == std::vector<int>{1, 2, 3, 4, 5});
    CHECK_MESSAGE(kept.size() <= 5 + 10 + 3, "the time without a size takes at most one second");
    CHECK(first_pixel(*kept.back())[0] / 10 >= 7);
}

TEST_CASE("a slow frame lengthens the picture that stood on the screen before it, not itself") {
    Stage stage(200, 100);
    number_frames(stage, 0, 0);
    stage.runtime.history().keep(three_seconds);
    number_frames(stage, 1, 2);
    stage.runtime.pacer().fix_frame_times(0.4);
    number_frames(stage, 3, 3);
    stage.runtime.pacer().fix_frame_times(tick);
    number_frames(stage, 4, 9);
    CHECK(first_numbers(stage.runtime.history().frames(), 8) == std::vector<int>{1, 2, 2, 2, 2, 3, 4, 5});
}

TEST_CASE("a graphics card that falls behind costs pictures and never a wait") {
    Stage stage(200, 100);
    stage.runtime.reader().read_back(false);
    number_frames(stage, 0, 0);
    stage.runtime.history().keep(three_seconds);
    const WatchedCard watched;
    card.busy = true;
    number_frames(stage, 1, 6);
    CHECK(stage.runtime.history().frames().empty());
    CHECK_MESSAGE(card.maps == 0, "mapping a buffer the card still writes would wait for it");
    CHECK(card.reads == 3);
    card.busy = false;
    number_frames(stage, 7, 11);
    CHECK(card.waits == 0);
    const auto numbers = first_numbers(stage.runtime.history().frames(), 8);
    CHECK_MESSAGE((numbers == std::vector<int>{1, 2, 3, 3, 3, 3, 7, 8}),
                  "the picture before a skipped one fills its place");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("pictures under way when the window or the settings change never reach the new history") {
    Stage stage(300, 160);
    auto &history = stage.runtime.history();
    const WatchedCard watched;
    const auto only_blue = [&](int width, int height) {
        card.busy = false;
        for (int step = 0; step < 5; ++step) {
            stage.frame({0, 0, 1, 1});
            glFinish();
        }
        const auto kept = history.frames();
        REQUIRE(kept.size() >= 3);
        for (const auto &frame : kept) {
            CHECK(frame->width() == width);
            CHECK(frame->height() == height);
            CHECK((first_pixel(*frame) == std::array<std::uint8_t, 3>{0, 0, 255}));
        }
    };
    const auto red_under_way = [&] {
        card.busy = true;
        for (int step = 0; step < 4; ++step)
            stage.frame({1, 0, 0, 1});
    };
    history.keep(three_seconds);
    red_under_way();
    SDL_SetWindowSize(SDL_GL_GetCurrentWindow(), 200, 100);
    REQUIRE(stage.runtime.poll());
    only_blue(100, 50);
    red_under_way();
    FrameHistorySettings smaller = three_seconds;
    smaller.longest_side = 50;
    history.keep(smaller);
    CHECK(history.frames().empty());
    only_blue(50, 25);
    red_under_way();
    history.keep(std::nullopt);
    history.keep(smaller);
    only_blue(50, 25);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a driver that refuses the history costs one warning, and the game goes on") {
    Log log{LogLevel::warn};
    const auto &records = log.add_sink<RingLogSink>(8);
    Stage stage(200, 100, &log);
    const auto before = records.records().size();
    {
        const Replaced<PFNGLCHECKFRAMEBUFFERSTATUSPROC> refused{glad_glCheckFramebufferStatus,
                                                                refused_framebuffer};
        stage.runtime.history().keep(every_frame);
        for (int step = 0; step < 6; ++step) {
            stage.frame({0, 1, 0, 1});
            glFinish();
            CHECK((stage.runtime.reader().frame().pixel(100, 50) ==
                   std::array<std::uint8_t, 4>{0, 255, 0, 255}));
        }
    }
    CHECK(stage.runtime.history().frames().empty());
    REQUIRE(records.records().size() == before + 1);
    CHECK(records.records().back().level == LogLevel::warn);
    CHECK(records.records().back().category == "runtime.history");
    CHECK(glGetError() == GL_NO_ERROR);
    stage.runtime.history().keep(std::nullopt);
    stage.runtime.history().keep(every_frame);
    CHECK_MESSAGE(!stage.settled().empty(), "asking again after a stop tries again");
}

TEST_CASE("a driver that refuses the copy or a reading leaves no OpenGL error behind") {
    Log log{LogLevel::warn};
    const auto &records = log.add_sink<RingLogSink>(8);
    Stage stage(200, 100, &log);
    stage.runtime.reader().read_back(false);
    const auto before = records.records().size();
    auto &history = stage.runtime.history();
    {
        const Replaced<PFNGLBLITFRAMEBUFFERPROC> refused{glad_glBlitFramebuffer, refused_copy};
        history.keep(every_frame);
        for (int step = 0; step < 6; ++step) {
            stage.frame({0, 1, 0, 1});
            glFinish();
            CHECK(glGetError() == GL_NO_ERROR);
        }
    }
    CHECK(history.frames().empty());
    REQUIRE(records.records().size() == before + 1);
    CHECK(records.records().back().category == "runtime.history");
    history.keep(std::nullopt);
    history.keep(every_frame);
    {
        const Replaced<PFNGLMAPBUFFERRANGEPROC> refused{glad_glMapBufferRange, refused_map};
        for (int step = 0; step < 6; ++step) {
            stage.frame({0, 1, 0, 1});
            glFinish();
            CHECK(glGetError() == GL_NO_ERROR);
        }
        CHECK(history.frames().empty());
    }
    CHECK_FALSE(stage.settled().empty());
}

TEST_CASE("without a history a frame reads nothing back and makes nothing on the graphics card") {
    Stage stage(200, 100);
    stage.runtime.reader().read_back(false);
    const auto shapes = [&] { stage.runtime.renderer().circle(stage.runtime.camera.position, 1, {1, 1, 1}); };
    stage.frame({1, 0, 0, 1}, shapes);
    const WatchedCard watched;
    for (int step = 0; step < 5; ++step) {
        stage.runtime.draw_over(shapes);
        stage.frame({1, 0, 0, 1}, shapes);
    }
    CHECK(card.reads == 0);
    CHECK(card.made == 0);
    stage.runtime.history().keep(every_frame);
    stage.frame({1, 0, 0, 1}, shapes);
    CHECK(card.reads == 1);
    CHECK(card.made > 0);
    stage.runtime.history().keep(std::nullopt);
    card = {};
    stage.frame({1, 0, 0, 1}, shapes);
    CHECK(card.reads == 0);
    CHECK(card.made == 0);
}

TEST_CASE("a full history stays within its bytes at every window size") {
    FrameHistorySettings tight = every_frame;
    tight.bytes = std::size_t{10} * 200 * KeptFrame::bytes_per_pixel;
    Stage stage(400, 360);
    stage.runtime.history().keep(tight);
    for (const auto &[width, height] : {std::array{400, 300}, std::array{120, 360}, std::array{200, 100}}) {
        CAPTURE(width);
        CAPTURE(height);
        SDL_SetWindowSize(SDL_GL_GetCurrentWindow(), width, height);
        REQUIRE(stage.runtime.poll());
        number_frames(stage, 0, 14);
        const auto kept = stage.runtime.history().frames();
        CHECK(stage.runtime.reader().frame().width == width);
        CHECK(kept.size() == 10);
        CHECK(kept_bytes(kept) <= tight.bytes);
        CHECK(kept_bytes(kept) > tight.bytes / 3);
    }
}
