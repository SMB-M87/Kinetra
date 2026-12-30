#include "kinetra/film/gif.h"

#include <doctest/doctest.h>

#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
struct Decoded {
    int width{}, height{};
    std::vector<int> delays;
    bool loops{};
    std::vector<std::vector<std::uint8_t>> frames;
};

Decoded decode(const std::string &file) {
    std::size_t at = 0;
    const auto byte = [&] { return static_cast<std::uint8_t>(file.at(at++)); };
    const auto word = [&] {
        const int low = byte();
        return low | byte() << 8;
    };
    Decoded gif;
    REQUIRE(file.substr(0, 6) == "GIF89a");
    at = 6;
    gif.width = word();
    gif.height = word();
    REQUIRE((byte() & 0x80) == 0);
    at += 2;
    std::vector<std::uint8_t> canvas(static_cast<std::size_t>(gif.width * gif.height) * 3);
    int transparent = -1;
    for (;;) {
        const auto introducer = byte();
        if (introducer == 0x3b)
            break;
        if (introducer == 0x21) {
            const auto label = byte();
            if (label == 0xf9) {
                REQUIRE(byte() == 4);
                const auto flags = byte();
                gif.delays.push_back(word());
                const auto index = byte();
                transparent = (flags & 1) ? index : -1;
                REQUIRE(byte() == 0);
            } else {
                gif.loops |= label == 0xff;
                for (auto size = byte(); size != 0; size = byte())
                    at += size;
            }
            continue;
        }
        REQUIRE(introducer == 0x2c);
        REQUIRE(word() == 0);
        REQUIRE(word() == 0);
        REQUIRE(word() == gif.width);
        REQUIRE(word() == gif.height);
        REQUIRE(byte() == 0x87);
        const auto table = at;
        at += 768;
        const int symbol_bits = byte();
        std::vector<std::uint8_t> data;
        for (auto size = byte(); size != 0; size = byte())
            for (int i = 0; i < size; ++i)
                data.push_back(byte());
        const int clear = 1 << symbol_bits, end = clear + 1;
        std::vector<std::vector<std::uint8_t>> strings;
        const auto reset = [&] {
            strings.assign(static_cast<std::size_t>(end) + 1, {});
            for (int symbol = 0; symbol < clear; ++symbol)
                strings[static_cast<std::size_t>(symbol)] = {static_cast<std::uint8_t>(symbol)};
        };
        reset();
        int width = symbol_bits + 1, previous = -1;
        std::uint32_t bits = 0;
        int count = 0;
        std::size_t read = 0;
        std::vector<std::uint8_t> indices;
        for (;;) {
            while (count < width) {
                bits |= static_cast<std::uint32_t>(data.at(read++)) << count;
                count += 8;
            }
            const int code = static_cast<int>(bits & ((1u << width) - 1));
            bits >>= width;
            count -= width;
            if (code == end)
                break;
            if (code == clear) {
                reset();
                width = symbol_bits + 1;
                previous = -1;
                continue;
            }
            std::vector<std::uint8_t> entry;
            if (static_cast<std::size_t>(code) < strings.size()) {
                entry = strings[static_cast<std::size_t>(code)];
            } else {
                REQUIRE(previous >= 0);
                REQUIRE(static_cast<std::size_t>(code) == strings.size());
                entry = strings[static_cast<std::size_t>(previous)];
                entry.push_back(entry.front());
            }
            indices.insert(indices.end(), entry.begin(), entry.end());
            if (previous >= 0 && strings.size() < 4096) {
                auto added = strings[static_cast<std::size_t>(previous)];
                added.push_back(entry.front());
                strings.push_back(added);
                if (strings.size() == (1u << width) && width < 12)
                    ++width;
            }
            previous = code;
        }
        REQUIRE(indices.size() == static_cast<std::size_t>(gif.width * gif.height));
        for (std::size_t pixel = 0; pixel < indices.size(); ++pixel) {
            if (indices[pixel] == transparent)
                continue;
            for (std::size_t channel = 0; channel < 3; ++channel)
                canvas[pixel * 3 + channel] =
                    static_cast<std::uint8_t>(file.at(table + std::size_t{indices[pixel]} * 3 + channel));
        }
        gif.frames.push_back(canvas);
    }
    return gif;
}

template <class Color> std::vector<std::uint8_t> image(int width, int height, Color color) {
    std::vector<std::uint8_t> rgba(static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4);
    std::size_t next = 0;
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            const std::uint32_t packed = color(x, y);
            rgba[next++] = static_cast<std::uint8_t>(packed >> 16);
            rgba[next++] = static_cast<std::uint8_t>(packed >> 8);
            rgba[next++] = static_cast<std::uint8_t>(packed);
            rgba[next++] = 255;
        }
    return rgba;
}

void check_shows(const std::vector<std::uint8_t> &canvas, const std::vector<std::uint8_t> &rgba) {
    REQUIRE(canvas.size() * 4 == rgba.size() * 3);
    std::size_t different = 0;
    for (std::size_t pixel = 0; pixel < canvas.size() / 3; ++pixel)
        for (std::size_t channel = 0; channel < 3; ++channel)
            different += canvas[pixel * 3 + channel] != rgba[pixel * 4 + channel];
    CHECK(different == 0);
}

template <class Bytes> std::uint64_t fnv1a(const Bytes &bytes) {
    std::uint64_t hash = 0xcbf29ce484222325;
    for (const auto byte : bytes)
        hash = (hash ^ static_cast<std::uint8_t>(byte)) * 0x100000001b3;
    return hash;
}
}

TEST_CASE("a GIF of frames with few colors reads back exactly, frame after frame") {
    std::ostringstream out;
    kinetra::GifWriter gif(out, 40, 25, 5);
    const auto scene = [](int step) {
        return image(40, 25, [step](int x, int y) -> std::uint32_t {
            if (x >= step && x < step + 6 && y >= 8 && y < 14)
                return 0xf07030;
            if (step >= 2 && x > 30 && y > 20)
                return 0x3070f0;
            return 0x101820;
        });
    };
    std::vector<std::vector<std::uint8_t>> frames;
    for (int step = 0; step < 4; ++step) {
        frames.push_back(scene(step * 5));
        gif.frame(frames.back());
    }
    CHECK(gif.frames() == 4);
    gif.finish();
    gif.finish();
    const auto decoded = decode(out.str());
    CHECK(decoded.width == 40);
    CHECK(decoded.height == 25);
    CHECK(decoded.loops);
    REQUIRE(decoded.frames.size() == 4);
    CHECK(decoded.delays == std::vector<int>{5, 5, 5, 5});
    for (std::size_t frame = 0; frame < 4; ++frame)
        check_shows(decoded.frames[frame], frames[frame]);
    CHECK_THROWS_AS(gif.frame(frames[0]), std::logic_error);
}

TEST_CASE("a still frame costs little, and the writer gives the same file twice") {
    const auto noise = image(64, 64, [](int x, int y) -> std::uint32_t {
        return static_cast<std::uint32_t>((x * 37 + y * 101) % 200) << 16 |
               static_cast<std::uint32_t>((x * 13) % 256) << 8 | static_cast<std::uint32_t>((y * 7) % 256);
    });
    const auto write = [&](int frames) {
        std::ostringstream out;
        kinetra::GifWriter gif(out, 64, 64, 4);
        for (int frame = 0; frame < frames; ++frame)
            gif.frame(noise);
        gif.finish();
        return out.str();
    };
    const auto one = write(1), three = write(3);
    CHECK(three == write(3));
    CHECK(three.size() < one.size() + 2200);
    const auto decoded = decode(three);
    REQUIRE(decoded.frames.size() == 3);
    CHECK(decoded.frames[2] == decoded.frames[0]);
}

TEST_CASE("a frame with more colors than a table holds shows each pixel in a color close to its own") {
    const auto many = image(64, 64, [](int x, int y) -> std::uint32_t {
        return static_cast<std::uint32_t>(x * 4) << 16 | static_cast<std::uint32_t>(y * 4) << 8 | 0x80;
    });
    std::ostringstream out;
    kinetra::GifWriter gif(out, 64, 64, 10);
    gif.frame(many);
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 1);
    for (std::size_t pixel = 0; pixel < 4096; ++pixel)
        for (std::size_t channel = 0; channel < 3; ++channel) {
            const int shown = decoded.frames[0][pixel * 3 + channel], wanted = many[pixel * 4 + channel];
            CHECK(std::abs(shown - wanted) <= 40);
        }
}

TEST_CASE("a long run of codes fills the dictionary and starts it again") {
    std::uint32_t state = 12345;
    const auto noise = image(200, 120, [&state](int, int) -> std::uint32_t {
        state = state * 1664525u + 1013904223u;
        return ((state >> 24) & 7) * 0x202020u;
    });
    std::ostringstream out;
    kinetra::GifWriter gif(out, 200, 120, 10);
    gif.frame(noise);
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 1);
    check_shows(decoded.frames[0], noise);
}

TEST_CASE("invalid sizes, delays and frames are refused") {
    std::ostringstream out;
    CHECK_THROWS_AS(kinetra::GifWriter(out, 0, 10, 5), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::GifWriter(out, 10, 70000, 5), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::GifWriter(out, 10, 10, 0), std::invalid_argument);
    kinetra::GifWriter gif(out, 10, 10, 5);
    const std::vector<std::uint8_t> small(360);
    CHECK_THROWS_AS(gif.frame(small), std::invalid_argument);
}

TEST_CASE("shrinking an image averages its blocks") {
    std::vector<std::uint8_t> rgba(100, 9);
    const auto set = [&](std::size_t x, std::size_t y, std::uint8_t value) {
        for (std::size_t channel = 0; channel < 4; ++channel)
            rgba[(y * 5 + x) * 4 + channel] = value;
    };
    set(0, 0, 0);
    set(1, 0, 40);
    set(0, 1, 80);
    set(1, 1, 120);
    const auto half = kinetra::shrunk(rgba, 5, 5, 2);
    REQUIRE(half.size() == 2 * 2 * 4);
    CHECK(half[0] == 60);
    CHECK(half[3] == 60);
    CHECK(half[4] == 9);
    CHECK(kinetra::shrunk(rgba, 5, 5, 1) == rgba);
    CHECK_THROWS_AS(kinetra::shrunk(rgba, 5, 5, 0), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::shrunk(rgba, 5, 5, 6), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::shrunk(rgba, 4, 5, 2), std::invalid_argument);
}

TEST_CASE("the same frames give the same bytes on every run") {
    const auto film = [](int width, int height, const std::vector<std::vector<std::uint8_t>> &frames) {
        std::ostringstream out;
        kinetra::GifWriter gif(out, width, height, 5);
        for (const auto &frame : frames)
            gif.frame(frame);
        gif.finish();
        return out.str();
    };
    std::vector<std::vector<std::uint8_t>> moving;
    for (int step = 0; step < 4; ++step)
        moving.push_back(image(40, 25, [step](int x, int y) -> std::uint32_t {
            return x >= step * 5 && x < step * 5 + 6 && y >= 8 && y < 14 ? 0xf07030 : 0x101820;
        }));
    const auto few_colors = film(40, 25, moving);
    CHECK(few_colors.size() == 3511);
    CHECK(fnv1a(few_colors) == 0x88678f217647090a);

    const auto gradient = [](int shift) {
        return image(96, 96, [shift](int x, int y) -> std::uint32_t {
            return static_cast<std::uint32_t>((x * 2 + shift) % 256) << 16 |
                   static_cast<std::uint32_t>(y * 2) << 8 | static_cast<std::uint32_t>((x * y) % 256);
        });
    };
    const auto many_colors = film(96, 96, {gradient(0), gradient(9), gradient(9)});
    CHECK(many_colors.size() == 13784);
    CHECK(fnv1a(many_colors) == 0x53e14ecfd3871ed7);

    std::uint32_t state = 12345;
    const auto noise = image(200, 120, [&state](int, int) -> std::uint32_t {
        state = state * 1664525u + 1013904223u;
        return ((state >> 24) & 7) * 0x202020u;
    });
    const auto full_dictionary = film(200, 120, {noise});
    CHECK(full_dictionary.size() == 11760);
    CHECK(fnv1a(full_dictionary) == 0x0d5a6758b9345a09);

    const auto small = kinetra::shrunk(gradient(0), 96, 96, 5);
    CHECK(small.size() == 1444);
    CHECK(fnv1a(small) == 0x2cab3589a3c84065);
}

TEST_CASE("the largest size and delay read back from the file") {
    const auto stripes = [](int x, int y) -> std::uint32_t {
        return (x + y) % 300 < 150 ? 0xf07030 : 0x101820;
    };
    const auto check_size = [&](int width, int height, int delay) {
        CAPTURE(width);
        CAPTURE(height);
        const auto rgba = image(width, height, stripes);
        std::ostringstream out;
        kinetra::GifWriter gif(out, width, height, delay);
        gif.frame(rgba);
        gif.finish();
        const auto decoded = decode(out.str());
        CHECK(decoded.width == width);
        CHECK(decoded.height == height);
        CHECK(decoded.delays == std::vector<int>{delay});
        REQUIRE(decoded.frames.size() == 1);
        check_shows(decoded.frames[0], rgba);
    };
    check_size(65535, 1, 65535);
    check_size(1, 65535, 258);
    check_size(1, 1, 1);
    std::ostringstream out;
    CHECK_THROWS_AS(kinetra::GifWriter(out, 65536, 1, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::GifWriter(out, 1, 65536, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::GifWriter(out, 1, 1, 65536), std::invalid_argument);
    CHECK(out.str().empty());
}

TEST_CASE("a refused frame leaves no trace in the file") {
    const auto first = image(12, 7, [](int x, int) -> std::uint32_t { return x < 6 ? 0xf07030 : 0x101820; });
    const auto second = image(12, 7, [](int, int y) -> std::uint32_t { return y < 3 ? 0xf07030 : 0x101820; });
    const auto write = [&](bool refused) {
        std::ostringstream out;
        kinetra::GifWriter gif(out, 12, 7, 5);
        const auto refuse = [&] {
            if (!refused)
                return;
            const auto before = gif.frames();
            CHECK_THROWS_AS(gif.frame({}), std::invalid_argument);
            CHECK_THROWS_AS(gif.frame(std::vector<std::uint8_t>(first.size() - 1)), std::invalid_argument);
            CHECK_THROWS_AS(gif.frame(std::vector<std::uint8_t>(first.size() + 4)), std::invalid_argument);
            CHECK(gif.frames() == before);
        };
        refuse();
        gif.frame(first);
        refuse();
        gif.frame(second);
        gif.finish();
        return out.str();
    };
    CHECK(write(true) == write(false));
}

TEST_CASE("a file ends once, however often it is finished") {
    for (const int frames : {0, 1}) {
        CAPTURE(frames);
        std::ostringstream out;
        kinetra::GifWriter gif(out, 3, 2, 5);
        for (int frame = 0; frame < frames; ++frame)
            gif.frame(image(3, 2, [](int, int) -> std::uint32_t { return 0xf07030; }));
        gif.finish();
        const auto file = out.str();
        CHECK(decode(file).frames.size() == static_cast<std::size_t>(frames));
        gif.finish();
        CHECK(out.str() == file);
    }
}

TEST_CASE("as many distinct colors as a table holds read back exactly in every frame") {
    const auto colors = [](int offset) {
        return image(51, 5, [offset](int x, int y) -> std::uint32_t {
            const auto color = static_cast<std::uint32_t>((y * 51 + x + offset) % 255);
            return (color & 31) << 19 | (color >> 5) << 11;
        });
    };
    std::ostringstream out;
    kinetra::GifWriter gif(out, 51, 5, 5);
    const std::vector<std::vector<std::uint8_t>> frames{colors(0), colors(1), colors(128)};
    for (const auto &frame : frames)
        gif.frame(frame);
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 3);
    for (std::size_t frame = 0; frame < 3; ++frame)
        check_shows(decoded.frames[frame], frames[frame]);
}

TEST_CASE("shrinking a wide or a tall image keeps rows, columns and channels apart and drops the rest") {
    const auto numbered = [](int width, int height) {
        std::vector<std::uint8_t> rgba;
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                for (const int value : {x * 10, y * 10, x + y, 255})
                    rgba.push_back(static_cast<std::uint8_t>(value));
        return rgba;
    };
    CHECK(kinetra::shrunk(numbered(7, 3), 7, 3, 2) ==
          std::vector<std::uint8_t>{5, 5, 1, 255, 25, 5, 3, 255, 45, 5, 5, 255});
    CHECK(kinetra::shrunk(numbered(3, 7), 3, 7, 2) ==
          std::vector<std::uint8_t>{5, 5, 1, 255, 5, 25, 3, 255, 5, 45, 5, 255});
    CHECK_THROWS_AS(kinetra::shrunk(numbered(7, 3), 7, 3, 4), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::shrunk(numbered(3, 7), 3, 7, 4), std::invalid_argument);
}

TEST_CASE("a frame that ends where the codes grow wider still ends with a readable end code") {
    constexpr int colors = 251, codes_per_dictionary = 3839;
    const auto check_end = [](int full_dictionaries, int last_codes) {
        CAPTURE(last_codes);
        const int width = full_dictionaries * codes_per_dictionary + last_codes;
        int color = 0;
        const auto no_pair_twice = image(width, 1, [&color](int x, int) -> std::uint32_t {
            color = (color + x / colors + 1) % colors;
            return static_cast<std::uint32_t>(color & 31) << 19 | static_cast<std::uint32_t>(color >> 5)
                                                                      << 11;
        });
        std::ostringstream out;
        kinetra::GifWriter gif(out, width, 1, 5);
        gif.frame(no_pair_twice);
        gif.finish();
        Decoded decoded;
        REQUIRE_NOTHROW(decoded = decode(out.str()));
        REQUIRE(decoded.frames.size() == 1);
        check_shows(decoded.frames[0], no_pair_twice);
    };
    SUBCASE("at 512 codes") {
        check_end(5, 512 - 257);
    }
    SUBCASE("at 1024 codes") {
        check_end(2, 1024 - 257);
    }
    SUBCASE("at 2048 codes") {
        check_end(7, 2048 - 257);
    }
}

TEST_CASE("an area keeps its shade while close shades move over it, and follows a shade that replaces it") {
    constexpr std::uint32_t ground = 0x101820, close = 0x171f27, later = 0x121a22;
    const auto spot_at = [](int spot) {
        return image(16, 9, [spot](int x, int y) { return y * 16 + x == spot ? close : ground; });
    };
    const auto area = [](std::uint32_t color) { return image(16, 9, [color](int, int) { return color; }); };
    std::ostringstream out;
    kinetra::GifWriter gif(out, 16, 9, 5);
    gif.frame(spot_at(0));
    gif.frame(spot_at(143));
    gif.frame(spot_at(0));
    gif.frame(image(16, 9, [](int x, int y) { return x == 15 && y == 8 ? ground : later; }));
    gif.frame(area(later));
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 5);
    for (std::size_t frame = 0; frame < 4; ++frame) {
        CAPTURE(frame);
        check_shows(decoded.frames[frame], area(ground));
    }
    check_shows(decoded.frames[4], area(later));
}
