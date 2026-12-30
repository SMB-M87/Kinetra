#include "kinetra/film/gif.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
struct Decoded {
    int width{}, height{};
    std::vector<int> delays;
    bool loops{};
    std::size_t spare_bytes{};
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
            if (code == end) {
                gif.spare_bytes += data.size() - read;
                break;
            }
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

TEST_CASE("an end code is no wider than a decoder reads it") {
    constexpr int colors = 251, codes_per_dictionary = 3839;
    const auto check_end = [](int full_dictionaries, int last_codes) {
        CAPTURE(full_dictionaries);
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
        CHECK(decoded.spare_bytes == 0);
        REQUIRE(decoded.frames.size() == 1);
        check_shows(decoded.frames[0], no_pair_twice);
    };
    SUBCASE("one code before each wider code") {
        for (const int codes : {512, 1024, 2048})
            check_end(0, codes - 258);
    }
    SUBCASE("in a full dictionary, where codes grow no wider") {
        check_end(4, codes_per_dictionary);
    }
    SUBCASE("one code after the dictionary starts again") {
        check_end(1, 1);
    }
}

TEST_CASE("a group of close shades shows the shade most of its pixels have, the lowest on a tie") {
    const auto shown = [](const std::vector<std::uint32_t> &shades) {
        const auto rgba = image(static_cast<int>(shades.size()), 1,
                                [&](int x, int) { return shades[static_cast<std::size_t>(x)]; });
        std::ostringstream out;
        kinetra::GifWriter gif(out, static_cast<int>(shades.size()), 1, 5);
        gif.frame(rgba);
        gif.finish();
        return decode(out.str()).frames.at(0);
    };
    const auto row = [](std::size_t pixels, std::uint32_t color) {
        std::vector<std::uint8_t> rgb;
        for (std::size_t pixel = 0; pixel < pixels; ++pixel)
            for (const int shift : {16, 8, 0})
                rgb.push_back(static_cast<std::uint8_t>(color >> shift));
        return rgb;
    };
    constexpr std::uint32_t low = 0x101820, middle = 0x131b23, high = 0x171f27;
    CHECK(shown({low, high, middle, high, middle, high}) == row(6, high));
    CHECK(shown({high, low, middle, low, middle, middle}) == row(6, middle));
    CHECK(shown({high, middle, middle, high}) == row(4, middle));
    CHECK(shown({high, middle, low}) == row(3, low));
}

TEST_CASE("an area that leaves the frame and comes back keeps the shade it had") {
    constexpr std::uint32_t ground = 0x101820, close = 0x171f27, wall = 0xf07030;
    const auto area = [](std::uint32_t color) { return image(16, 9, [color](int, int) { return color; }); };
    std::ostringstream out;
    kinetra::GifWriter gif(out, 16, 9, 5);
    gif.frame(area(ground));
    gif.frame(area(wall));
    gif.frame(image(16, 9, [](int x, int y) { return x == 15 && y == 8 ? ground : close; }));
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 3);
    check_shows(decoded.frames[1], area(wall));
    check_shows(decoded.frames[2], area(ground));
}

TEST_CASE("over a whole film a group changes shade only when its shade is gone, and never leaves its group") {
    constexpr int width = 32, height = 8, steps = 40;
    std::uint32_t state = 2026;
    const auto draw = [&state](std::uint32_t below) {
        state = state * 1664525u + 1013904223u;
        return (state >> 16) % below;
    };
    constexpr std::array<std::uint32_t, 6> groups{0x000000, 0x000008, 0x000800, 0x080000, 0xf8f8f8, 0x101820};
    constexpr std::array<std::uint32_t, 4> offsets{0x000000, 0x000007, 0x070000, 0x030405};
    std::ostringstream out;
    kinetra::GifWriter gif(out, width, height, 5);
    std::vector<std::vector<std::uint32_t>> drawn;
    for (int step = 0; step < steps; ++step) {
        const auto held = 1 + draw(6), shades = 1 + draw(4), start = draw(4);
        std::vector<std::uint32_t> colors;
        for (int pixel = 0; pixel < width * height; ++pixel)
            colors.push_back(groups[draw(held)] | offsets[(start + draw(shades)) % 4]);
        gif.frame(image(width, height,
                        [&](int x, int y) { return colors[static_cast<std::size_t>(y * width + x)]; }));
        drawn.push_back(colors);
    }
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == drawn.size());
    std::map<std::uint32_t, std::uint32_t> shade_of;
    int kept = 0, replaced = 0;
    std::size_t different = 0;
    for (std::size_t frame = 0; frame < drawn.size(); ++frame) {
        std::map<std::uint32_t, std::map<std::uint32_t, int>> pixels_of;
        for (const auto color : drawn[frame])
            ++pixels_of[color & 0xf8f8f8][color];
        for (const auto &[group, shades] : pixels_of) {
            const auto last = shade_of.find(group);
            if (last != shade_of.end() && shades.contains(last->second)) {
                ++kept;
                continue;
            }
            replaced += last != shade_of.end();
            shade_of[group] =
                std::max_element(shades.begin(), shades.end(), [](const auto &a, const auto &b) {
                    return a.second < b.second;
                })->first;
        }
        for (std::size_t pixel = 0; pixel < drawn[frame].size(); ++pixel) {
            const auto wanted = shade_of.at(drawn[frame][pixel] & 0xf8f8f8);
            const auto *shown = &decoded.frames[frame][pixel * 3];
            different += (std::uint32_t{shown[0]} << 16 | std::uint32_t{shown[1]} << 8 | shown[2]) != wanted;
        }
    }
    CHECK(different == 0);
    CHECK(kept > 20);
    CHECK(replaced > 20);
}

TEST_CASE("an area keeps its shade while more colors than a table holds pass by") {
    constexpr std::uint32_t ground = 0x101820, close = 0x171f27;
    constexpr int width = 40, height = 40, crowd_rows = 10;
    const auto scene = [](bool crowded, std::uint32_t area) {
        return image(width, height, [=](int x, int y) -> std::uint32_t {
            if (y < height - crowd_rows)
                return x == 0 && y == 0 ? ground : area;
            const auto color = static_cast<std::uint32_t>((y - height + crowd_rows) * width + x);
            return crowded ? 0x800000 | (color & 31) << 11 | (color >> 5) << 3 : area;
        });
    };
    std::ostringstream out;
    kinetra::GifWriter gif(out, width, height, 5);
    gif.frame(scene(false, ground));
    gif.frame(scene(true, close));
    gif.frame(scene(false, close));
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 3);
    const auto still = scene(false, ground);
    const std::ptrdiff_t area = std::ptrdiff_t{width} * (height - crowd_rows);
    check_shows({decoded.frames[1].begin(), decoded.frames[1].begin() + area * 3},
                {still.begin(), still.begin() + area * 4});
    check_shows(decoded.frames[2], still);
}

TEST_CASE("in a crowd a pixel of an unchanged color changes only when its group follows to a new shade") {
    constexpr int size = 40, still_rows = 10, steps = 12;
    constexpr std::uint32_t passing = 0x020202;
    const auto scene = [](int step) {
        return image(size, size, [step](int x, int y) -> std::uint32_t {
            const auto color = static_cast<std::uint32_t>(
                y < still_rows ? y * size + x : (x / 4 + (y - still_rows) / 3 * 10 + step * 37) % 400);
            return (color % 20) << 19 | (color / 20) << 11 | 0x40 | (y < still_rows ? 0 : passing);
        });
    };
    std::vector<std::vector<std::uint8_t>> drawn;
    std::ostringstream out;
    kinetra::GifWriter gif(out, size, size, 5);
    for (int step = 0; step < steps; ++step) {
        drawn.push_back(scene(step));
        gif.frame(drawn.back());
    }
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == drawn.size());
    std::size_t still = 0, changed = 0, followed = 0, replaced = 0;
    std::set<std::uint32_t> present;
    int farthest = 0;
    for (std::size_t frame = 0; frame < drawn.size(); ++frame) {
        const auto color = [&](std::size_t pixel) {
            const auto *source = &drawn[frame][pixel * 4];
            return std::uint32_t{source[0]} << 16 | std::uint32_t{source[1]} << 8 | source[2];
        };
        const auto before = std::exchange(present, {});
        for (std::size_t pixel = 0; pixel < std::size_t{size} * size; ++pixel)
            present.insert(color(pixel));
        CHECK(present.size() > 255);
        for (std::size_t pixel = 0; pixel < std::size_t{size} * size; ++pixel) {
            const auto *source = &drawn[frame][pixel * 4];
            const auto *shown = &decoded.frames[frame][pixel * 3];
            for (std::size_t channel = 0; channel < 3; ++channel)
                farthest = std::max(farthest, std::abs(shown[channel] - source[channel]));
            replaced += !std::equal(shown, shown + 3, source);
            if (frame == 0 || !std::equal(source, source + 3, &drawn[frame - 1][pixel * 4]))
                continue;
            ++still;
            const auto shade = color(pixel) | passing;
            const bool gone = before.contains(shade) && !present.contains(shade);
            (gone ? followed : changed) +=
                !std::equal(shown, shown + 3, &decoded.frames[frame - 1][pixel * 3]);
        }
    }
    CHECK(changed == 0);
    CHECK(followed == 100);
    CHECK(still >= std::size_t{size} * still_rows * (steps - 1));
    CHECK(replaced > 100);
    CHECK(farthest <= 16);
}

TEST_CASE("an area drawn in its exact colors keeps them when a crowd of other colors comes and goes") {
    constexpr int size = 40, still_rows = 5;
    const auto scene = [](int crowd, int step) {
        return image(size, size, [=](int x, int y) -> std::uint32_t {
            if (y < still_rows)
                return 0x400000u | static_cast<std::uint32_t>(x % 32) << 11 |
                       static_cast<std::uint32_t>(y * 2 + x / 32) << 3;
            const auto color = static_cast<std::uint32_t>(((y - still_rows) * size + x + step) / 2 % crowd);
            return 0x480000u | (color % 32) << 11 | (color / 32) << 3;
        });
    };
    std::ostringstream out;
    kinetra::GifWriter gif(out, size, size, 5);
    for (const int crowd : {55, 56, 600, 300, 1})
        gif.frame(scene(crowd, crowd));
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == 5);
    const auto area = scene(1, 0);
    for (const auto &frame : decoded.frames)
        check_shows({frame.begin(), frame.begin() + size * still_rows * 3},
                    {area.begin(), area.begin() + size * still_rows * 4});
    check_shows(decoded.frames[4], area);
}

TEST_CASE(
    "only a pixel of a new color changes, to its own color in a frame with room and else to one of it") {
    constexpr int width = 32, height = 24, steps = 40;
    std::uint32_t state = 993;
    const auto draw = [&state](std::uint32_t below) {
        state = state * 1664525u + 1013904223u;
        return (state >> 16) % below;
    };
    std::vector<std::uint32_t> colors(std::size_t{width} * height);
    std::vector<std::vector<std::uint32_t>> drawn;
    std::ostringstream out;
    kinetra::GifWriter gif(out, width, height, 5);
    for (int step = 0; step < steps; ++step) {
        const bool roomy = step % 4 == 3;
        for (auto &color : colors)
            if (roomy ? color >= 200 : step == 0 || draw(3) == 0)
                color = draw(roomy ? 200 : 700);
        drawn.emplace_back();
        for (const auto color : colors)
            drawn.back().push_back((color % 32) << 19 | (color / 32) << 11);
        gif.frame(image(width, height,
                        [&](int x, int y) { return drawn.back()[static_cast<std::size_t>(y * width + x)]; }));
    }
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == drawn.size());
    std::vector<std::uint32_t> shown(colors.size());
    int moved = 0, foreign = 0, inexact = 0, kept = 0, exact = 0, crowded = 0;
    for (std::size_t frame = 0; frame < drawn.size(); ++frame) {
        const std::set<std::uint32_t> present(drawn[frame].begin(), drawn[frame].end());
        crowded += present.size() > 255;
        for (std::size_t pixel = 0; pixel < shown.size(); ++pixel) {
            const auto *bytes = &decoded.frames[frame][pixel * 3];
            const auto now = std::uint32_t{bytes[0]} << 16 | std::uint32_t{bytes[1]} << 8 | bytes[2];
            const auto before = std::exchange(shown[pixel], now);
            if (frame > 0 && drawn[frame][pixel] == drawn[frame - 1][pixel]) {
                ++kept;
                moved += now != before;
            } else if (present.size() <= 255) {
                ++exact;
                inexact += now != drawn[frame][pixel];
            } else {
                foreign += !present.contains(now);
            }
        }
    }
    CHECK(moved == 0);
    CHECK(inexact == 0);
    CHECK(foreign == 0);
    CHECK(kept > 1000);
    CHECK(exact > 1000);
    CHECK(crowded == steps * 3 / 4);
}

TEST_CASE("in a crowd a group holds while its shade is there, and all of it follows when the shade is gone") {
    constexpr int size = 40, area_rows = 10, crowded_steps = 6;
    const auto scene = [](int step) {
        return image(size, size, [step](int x, int y) -> std::uint32_t {
            const bool crowded = step < crowded_steps;
            if (y >= area_rows) {
                const auto color = static_cast<std::uint32_t>(((y - area_rows) * size + x) / 5 + step * 37);
                return crowded ? 0x480000u | (color % 32) << 11 | (color / 32 % 13) << 3 : 0xf8f8f8u;
            }
            const auto group = static_cast<std::uint32_t>(y * 10 + x / 4);
            const auto base = 0x400000u | (group % 32) << 11 | (group / 32) << 3;
            if (step == 0 || x % 4 == 0)
                return crowded ? base : base | 0x050505u;
            return base | (step >= crowded_steps - 1 || (x + step) % 2 == 0 ? 0x050505u : 0x020202u);
        });
    };
    std::ostringstream out;
    kinetra::GifWriter gif(out, size, size, 5);
    for (int step = 0; step <= crowded_steps; ++step)
        gif.frame(scene(step));
    gif.finish();
    const auto decoded = decode(out.str());
    REQUIRE(decoded.frames.size() == crowded_steps + 1);
    constexpr std::ptrdiff_t area = std::ptrdiff_t{size} * area_rows * 3;
    const std::vector<std::uint8_t> first(decoded.frames[0].begin(), decoded.frames[0].begin() + area);
    for (std::size_t frame = 1; frame < crowded_steps; ++frame)
        CHECK(std::equal(first.begin(), first.end(), decoded.frames[frame].begin()));
    check_shows(decoded.frames[crowded_steps], scene(crowded_steps));
}

TEST_CASE("two films written side by side do not share their shades") {
    const auto area = [](std::uint32_t color, std::uint32_t last) {
        return image(16, 9, [=](int x, int y) { return x == 15 && y == 8 ? last : color; });
    };
    const auto dark = area(0x101820, 0x101820), light = area(0x171f27, 0x171f27),
               mixed = area(0x131b23, 0x171f27), other = area(0x131b23, 0x101820);
    const auto alone = [&](const std::vector<std::uint8_t> &first, const std::vector<std::uint8_t> &second) {
        std::ostringstream out;
        kinetra::GifWriter gif(out, 16, 9, 5);
        gif.frame(first);
        gif.frame(second);
        gif.finish();
        return out.str();
    };
    std::ostringstream one_out, two_out;
    kinetra::GifWriter one(one_out, 16, 9, 5), two(two_out, 16, 9, 5);
    one.frame(dark);
    two.frame(light);
    one.frame(other);
    two.frame(mixed);
    one.finish();
    two.finish();
    CHECK(one_out.str() == alone(dark, other));
    CHECK(two_out.str() == alone(light, mixed));
    check_shows(decode(one_out.str()).frames.at(1), dark);
    check_shows(decode(two_out.str()).frames.at(1), light);
}

TEST_CASE("transparency does not count in a frame's colors") {
    const auto opaque = image(16, 9, [](int x, int y) -> std::uint32_t {
        return (x + y) % 3 == 0 ? 0x171f27 : (x + y) % 3 == 1 ? 0x101820 : 0xf07030;
    });
    auto clear = opaque;
    for (std::size_t pixel = 0; pixel < clear.size() / 4; ++pixel)
        clear[pixel * 4 + 3] = clear[pixel * 4] == 0xf0 ? 0 : static_cast<std::uint8_t>(pixel);
    const auto write = [](const std::vector<std::uint8_t> &rgba) {
        std::ostringstream out;
        kinetra::GifWriter gif(out, 16, 9, 5);
        gif.frame(rgba);
        gif.finish();
        return out.str();
    };
    CHECK(write(clear) == write(opaque));
}
