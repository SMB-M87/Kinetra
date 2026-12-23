#include <kinetra/network/mqtt_packet.h>
#include <kinetra/network/mqtt_topic.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace {

using namespace std::string_literals;
using namespace kinetra::mqtt;
using Bytes = std::vector<std::uint8_t>;

constexpr std::size_t no_limit = max_remaining_length + 5;

unsigned hex_digit(char c) {
    return static_cast<unsigned>(std::string_view("0123456789abcdef").find(c));
}

Bytes bytes_of(std::string_view hex) {
    Bytes bytes;
    for (std::size_t i = 0; i < hex.size(); i += 3)
        bytes.push_back(static_cast<std::uint8_t>(hex_digit(hex[i]) << 4 | hex_digit(hex[i + 1])));
    return bytes;
}

std::string hex_of(const Bytes &bytes) {
    std::string hex;
    for (const auto byte : bytes) {
        if (!hex.empty())
            hex += ' ';
        hex += "0123456789abcdef"[byte >> 4];
        hex += "0123456789abcdef"[byte & 0x0f];
    }
    return hex;
}

struct Example {
    std::string_view name;
    std::string_view hex;
    Packet packet;
};

std::vector<Example> examples() {
    return {
        {"connect, smallest", "10 0d 00 04 4d 51 54 54 04 02 00 00 00 01 61", Connect{.client_id = "a"}},
        {"connect, every field",
         "10 1e 00 04 4d 51 54 54 04 ec 00 3c 00 02 69 34 00 03 73 2f 74 00 02 78 00 00 01 75 00 02 ff 00",
         Connect{.client_id = "i4",
                 .clean_session = false,
                 .keep_alive_seconds = 60,
                 .will = Will{.topic = "s/t", .payload = "x\0"s, .qos = Qos::at_least_once, .retain = true},
                 .user_name = "u",
                 .password = "\xff\0"s}},
        {"connect, no client identifier", "10 0c 00 04 4d 51 54 54 04 02 01 00 00 00",
         Connect{.keep_alive_seconds = 256}},
        {"connack, session present", "20 02 01 00", ConnAck{.session_present = true}},
        {"connack, not authorized", "20 02 00 05", ConnAck{.code = ConnectCode::not_authorized}},
        {"publish, retained", "31 07 00 03 61 2f 62 68 69",
         Publish{.topic = "a/b", .payload = "hi", .retain = true}},
        {"publish, empty payload", "30 03 00 01 61", Publish{.topic = "a"}},
        {"publish, sent again", "3a 08 00 03 61 2f 62 01 0a 21",
         Publish{
             .topic = "a/b", .payload = "!", .qos = Qos::at_least_once, .duplicate = true, .packet_id = 266}},
        {"puback", "40 02 12 34", PubAck{0x1234}},
        {"subscribe", "82 0c 00 0a 00 03 61 2f 2b 01 00 01 23 00",
         Subscribe{.packet_id = 10,
                   .subscriptions = {{.filter = "a/+", .qos = Qos::at_least_once}, {.filter = "#"}}}},
        {"suback", "90 05 00 0a 01 00 80",
         SubAck{.packet_id = 10, .granted = {Qos::at_least_once, Qos::at_most_once, std::nullopt}}},
        {"unsubscribe", "a2 0a 00 0b 00 03 61 2f 2b 00 01 62",
         Unsubscribe{.packet_id = 11, .filters = {"a/+", "b"}}},
        {"unsuback", "b0 02 00 0b", UnsubAck{11}},
        {"pingreq", "c0 00", PingReq{}},
        {"pingresp", "d0 00", PingResp{}},
        {"disconnect", "e0 00", Disconnect{}},
    };
}

DecodeStatus status_of(std::string_view hex) {
    const auto result = decode(bytes_of(hex), no_limit);
    CHECK(result.packet.has_value() == (result.status == DecodeStatus::complete));
    CHECK(result.reason.empty() ==
          (result.status == DecodeStatus::complete || result.status == DecodeStatus::incomplete));
    return result.status;
}

void check_random_result(const Bytes &stream, std::size_t limit) {
    const auto result = decode(stream, limit);
    if (result.status == DecodeStatus::incomplete) {
        REQUIRE(result.bytes > stream.size());
        REQUIRE(!result.packet);
        return;
    }
    if (result.status != DecodeStatus::complete) {
        REQUIRE(result.bytes == 0);
        REQUIRE(!result.packet);
        REQUIRE(!result.reason.empty());
        return;
    }
    REQUIRE(result.packet.has_value());
    REQUIRE(result.bytes <= std::min(stream.size(), limit));
    if (const auto *connect = std::get_if<Connect>(&*result.packet);
        connect && connect->client_id.empty() && !connect->clean_session)
        return;
    const auto again = decode(encode(*result.packet), no_limit);
    REQUIRE(again.status == DecodeStatus::complete);
    REQUIRE((*again.packet == *result.packet));
}

std::string length_prefixed(std::string_view text) {
    std::string field{static_cast<char>(text.size() >> 8), static_cast<char>(text.size() & 0xff)};
    return field.append(text);
}

Bytes small_packet(std::uint8_t first, std::string_view body) {
    Bytes packet{first, static_cast<std::uint8_t>(body.size())};
    packet.insert(packet.end(), body.begin(), body.end());
    return packet;
}

std::string utf8_in(std::uint32_t code, std::size_t width) {
    if (width == 1)
        return {static_cast<char>(code)};
    std::string text(width, '\0');
    for (std::size_t at = width - 1; at > 0; --at, code >>= 6)
        text[at] = static_cast<char>(0x80 | (code & 0x3f));
    text[0] = static_cast<char>((0xf00u >> width & 0xf0u) | code);
    return text;
}

std::vector<std::string> split_levels(std::string_view text) {
    std::vector<std::string> levels(1);
    for (const char c : text)
        if (c == '/')
            levels.emplace_back();
        else
            levels.back() += c;
    return levels;
}

std::vector<std::string> texts_up_to(std::size_t longest, std::string_view alphabet) {
    std::vector<std::string> texts{""};
    for (std::size_t first = 0, length = 0; length < longest; ++length)
        for (const auto end = texts.size(); first < end; ++first)
            for (const char c : alphabet)
                texts.push_back(texts[first] + c);
    return texts;
}

bool filter_follows_the_rules(const std::vector<std::string> &levels) {
    for (std::size_t i = 0; i < levels.size(); ++i) {
        const bool wildcard = levels[i].find_first_of("+#") != std::string::npos;
        if (wildcard && levels[i] != "+" && !(levels[i] == "#" && i + 1 == levels.size()))
            return false;
    }
    return levels != std::vector<std::string>{""};
}

bool levels_match(const std::vector<std::string> &filter, const std::vector<std::string> &name) {
    const bool rest = filter.back() == "#";
    const auto fixed = filter.size() - (rest ? 1 : 0);
    if (rest ? name.size() < fixed : name.size() != fixed)
        return false;
    for (std::size_t i = 0; i < fixed; ++i)
        if (filter[i] != "+" && filter[i] != name[i])
            return false;
    return !(name[0].starts_with('$') && (filter[0] == "+" || filter[0] == "#"));
}

void check_same_answer_however_cut(const Bytes &stream) {
    std::size_t promised = 1;
    std::size_t size = 1;
    auto answer = decode(std::span(stream).first(size), no_limit);
    while (answer.status == DecodeStatus::incomplete && size < stream.size()) {
        REQUIRE(answer.bytes > size);
        REQUIRE(answer.bytes >= promised);
        promised = answer.bytes;
        answer = decode(std::span(stream).first(++size), no_limit);
        if (size < promised)
            REQUIRE(answer.status == DecodeStatus::incomplete);
    }
    for (; size <= stream.size(); ++size) {
        const auto later = decode(std::span(stream).first(size), no_limit);
        REQUIRE(later.status == answer.status);
        REQUIRE(later.bytes == answer.bytes);
        REQUIRE((later.packet == answer.packet));
    }
}

}

TEST_CASE("each packet matches its bytes both ways") {
    for (const auto &example : examples()) {
        CAPTURE(example.name);
        CHECK(hex_of(encode(example.packet)) == example.hex);
        const auto bytes = bytes_of(example.hex);
        const auto result = decode(bytes, no_limit);
        CHECK(result.status == DecodeStatus::complete);
        CHECK(result.bytes == bytes.size());
        REQUIRE(result.packet.has_value());
        CHECK((*result.packet == example.packet));
    }
}

TEST_CASE("the remaining length takes one to four bytes") {
    struct Boundary {
        std::size_t length;
        std::string_view hex;
    };
    for (const auto &[length, hex] : {Boundary{127, "7f"}, Boundary{128, "80 01"}, Boundary{16'383, "ff 7f"},
                                      Boundary{16'384, "80 80 01"}, Boundary{2'097'151, "ff ff 7f"},
                                      Boundary{2'097'152, "80 80 80 01"}}) {
        CAPTURE(length);
        auto expected = bytes_of(hex);
        expected.insert(expected.begin(), 0x30);
        const auto header = expected.size();
        const auto topic = bytes_of("00 01 61");
        expected.insert(expected.end(), topic.begin(), topic.end());
        expected.resize(header + length, 'x');

        const Packet packet = Publish{.topic = "a", .payload = std::string(length - 3, 'x')};
        CHECK((encode(packet) == expected));
        const auto result = decode(expected, no_limit);
        CHECK(result.bytes == expected.size());
        REQUIRE(result.packet.has_value());
        CHECK((*result.packet == packet));
    }
    CHECK(status_of("30 ff ff ff 7f") == DecodeStatus::incomplete);
    CHECK(decode(bytes_of("30 ff ff ff 7f"), no_limit).bytes == 268'435'460);
    CHECK(status_of("30 ff ff ff 80") == DecodeStatus::malformed);
    CHECK(status_of("30 ff ff ff ff 01") == DecodeStatus::malformed);
    CHECK(status_of("c0 80 00") == DecodeStatus::complete);
}

TEST_CASE("every cut-off packet is incomplete and names the bytes to wait for") {
    CHECK(decode({}, no_limit).status == DecodeStatus::incomplete);
    CHECK(decode({}, no_limit).bytes == 1);
    for (const auto &example : examples()) {
        CAPTURE(example.name);
        const auto whole = bytes_of(example.hex);
        for (std::size_t size = 1; size < whole.size(); ++size) {
            CAPTURE(size);
            const Bytes part(whole.begin(), whole.begin() + static_cast<std::ptrdiff_t>(size));
            const auto result = decode(part, no_limit);
            CHECK(result.status == DecodeStatus::incomplete);
            CHECK(!result.packet);
            CHECK(result.reason.empty());
            CHECK(result.bytes == (size == 1 ? 2 : whole.size()));
        }
    }
    CHECK(decode(bytes_of("30 80"), no_limit).bytes == 3);
}

TEST_CASE("packets come out of one stream in order") {
    Bytes stream;
    for (const auto &example : examples()) {
        const auto bytes = bytes_of(example.hex);
        stream.insert(stream.end(), bytes.begin(), bytes.end());
    }
    for (const auto &example : examples()) {
        CAPTURE(example.name);
        const auto result = decode(stream, no_limit);
        REQUIRE(result.packet.has_value());
        CHECK((*result.packet == example.packet));
        stream.erase(stream.begin(), stream.begin() + static_cast<std::ptrdiff_t>(result.bytes));
    }
    CHECK(stream.empty());
}

TEST_CASE("a packet above the limit is refused from its header") {
    CHECK(decode(bytes_of("30 64"), 101).status == DecodeStatus::too_large);
    CHECK(decode(bytes_of("30 64"), 102).status == DecodeStatus::incomplete);
    CHECK(decode(bytes_of("30 64"), 102).bytes == 102);
    CHECK(decode(bytes_of("30 ff ff ff 7f"), 65'536).status == DecodeStatus::too_large);
    CHECK(decode(bytes_of("c0 00"), 1).status == DecodeStatus::too_large);
    CHECK(decode(bytes_of("c0 00"), 2).status == DecodeStatus::complete);
}

TEST_CASE("a wrong first byte or fixed length is refused before the body arrives") {
    for (const std::string_view hex :
         {"00", "0f", "f0", "11", "21", "36",    "38",    "41",    "60",    "80",    "83",   "91",
          "a0", "b1", "c1", "d1", "e1", "20 03", "40 00", "b0 04", "c0 01", "d0 01", "e0 01"}) {
        CAPTURE(hex);
        CHECK(status_of(hex) == DecodeStatus::malformed);
    }
}

TEST_CASE("QoS 2 is refused as unsupported and QoS 3 as malformed") {
    for (const std::string_view hex : {"34", "3c", "50", "62", "70", "90 03 00 01 02",
                                       "10 13 00 04 4d 51 54 54 04 16 00 00 00 01 61 00 01 74 00 01 70"}) {
        CAPTURE(hex);
        CHECK(status_of(hex) == DecodeStatus::unsupported);
    }
    for (const std::string_view hex : {"36", "82 06 00 01 00 01 61 03", "90 03 00 01 03",
                                       "10 13 00 04 4d 51 54 54 04 1e 00 00 00 01 61 00 01 74 00 01 70"}) {
        CAPTURE(hex);
        CHECK(status_of(hex) == DecodeStatus::malformed);
    }
    CHECK(status_of("82 0a 00 01 00 01 61 02 00 01 62 04") == DecodeStatus::malformed);
}

TEST_CASE("a wrong QoS byte is refused with the cause that byte has") {
    struct Wrong {
        std::string_view hex;
        std::string_view reason;
    };
    constexpr std::string_view no_code = "a SUBACK code is not a QoS and not 0x80, the code for a refusal";
    constexpr std::string_view reserved = "reserved bits are set beside the QoS that a subscribe asks for";
    constexpr std::string_view no_qos = "QoS 3 does not exist";
    for (const auto &wrong :
         {Wrong{"90 03 00 01 81", no_code}, Wrong{"90 03 00 01 04", no_code}, Wrong{"90 03 00 01 03", no_qos},
          Wrong{"82 06 00 01 00 01 61 04", reserved}, Wrong{"82 06 00 01 00 01 61 81", reserved},
          Wrong{"82 06 00 01 00 01 61 03", no_qos}}) {
        CAPTURE(wrong.hex);
        const auto result = decode(bytes_of(wrong.hex), 100);
        CHECK(result.status == DecodeStatus::malformed);
        CHECK(result.reason == wrong.reason);
    }
}

TEST_CASE("a subscribe that asks for QoS 2 is read as asking for QoS 1") {
    const auto decoded = decode(bytes_of("82 0a 00 01 00 01 61 02 00 01 62 00"), 100);
    REQUIRE(decoded.status == DecodeStatus::complete);
    REQUIRE(decoded.packet);
    CHECK(std::get<Subscribe>(*decoded.packet) ==
          Subscribe{.packet_id = 1,
                    .subscriptions = {{.filter = "a", .qos = Qos::at_least_once},
                                      {.filter = "b", .qos = Qos::at_most_once}}});
}

TEST_CASE("another protocol version is told apart from a damaged connect") {
    CHECK(status_of("10 0d 00 04 4d 51 54 54 05 02 00 00 00 00 00") == DecodeStatus::unsupported_version);
    CHECK(status_of("10 0f 00 06 4d 51 49 73 64 70 03 02 00 00 00 01 61") ==
          DecodeStatus::unsupported_version);
    CHECK(status_of("10 0d 00 04 4d 51 54 58 04 02 00 00 00 01 61") == DecodeStatus::malformed);
    CHECK(status_of("10 06 00 04 4d 51 54 54") == DecodeStatus::malformed);
}

TEST_CASE("a damaged body is malformed") {
    struct Damage {
        std::string_view what;
        std::string_view hex;
    };
    for (const auto &[what, hex] : {
             Damage{"connect: reserved flag", "10 0d 00 04 4d 51 54 54 04 03 00 00 00 01 61"},
             Damage{"connect: will QoS without will", "10 0d 00 04 4d 51 54 54 04 0a 00 00 00 01 61"},
             Damage{"connect: will retain without will", "10 0d 00 04 4d 51 54 54 04 22 00 00 00 01 61"},
             Damage{"connect: password without user name",
                    "10 10 00 04 4d 51 54 54 04 42 00 00 00 01 61 00 01 70"},
             Damage{"connect: will topic with a wildcard",
                    "10 13 00 04 4d 51 54 54 04 06 00 00 00 01 61 00 01 23 00 01 70"},
             Damage{"connect: bytes left", "10 0e 00 04 4d 51 54 54 04 02 00 00 00 01 61 00"},
             Damage{"connect: identifier longer than the packet",
                    "10 0d 00 04 4d 51 54 54 04 02 00 00 00 02 61"},
             Damage{"connack: reserved flag", "20 02 02 00"},
             Damage{"connack: unknown code", "20 02 00 06"},
             Damage{"connack: refused with a session", "20 02 01 01"},
             Damage{"publish: no topic", "30 00"},
             Damage{"publish: empty topic", "30 02 00 00"},
             Damage{"publish: wildcard", "30 03 00 01 2b"},
             Damage{"publish: topic longer than the packet", "30 03 00 02 61"},
             Damage{"publish: null character", "30 03 00 01 00"},
             Damage{"publish: no packet identifier", "32 03 00 01 61"},
             Damage{"publish: packet identifier zero", "32 05 00 01 61 00 00"},
             Damage{"puback: packet identifier zero", "40 02 00 00"},
             Damage{"subscribe: no filter", "82 02 00 01"},
             Damage{"subscribe: packet identifier zero", "82 06 00 00 00 01 61 00"},
             Damage{"subscribe: no QoS", "82 05 00 01 00 01 61"},
             Damage{"subscribe: reserved QoS bits", "82 06 00 01 00 01 61 04"},
             Damage{"subscribe: wrong filter", "82 07 00 01 00 02 61 23 00"},
             Damage{"suback: no code", "90 02 00 01"},
             Damage{"suback: unknown code", "90 03 00 01 81"},
             Damage{"unsubscribe: no filter", "a2 02 00 01"},
             Damage{"unsubscribe: empty filter", "a2 04 00 01 00 00"},
             Damage{"unsuback: packet identifier zero", "b0 02 00 00"},
         }) {
        CAPTURE(what);
        CHECK(status_of(hex) == DecodeStatus::malformed);
    }
}

TEST_CASE("a body cut short under a matching length is never read past its end") {
    for (const auto &example : examples()) {
        const auto whole = bytes_of(example.hex);
        for (std::size_t length = 0; length + 2 < whole.size(); ++length) {
            CAPTURE(example.name);
            CAPTURE(length);
            Bytes part(whole.begin(), whole.begin() + static_cast<std::ptrdiff_t>(length + 2));
            part[1] = static_cast<std::uint8_t>(length);
            const auto result = decode(part, no_limit);
            CHECK(result.status != DecodeStatus::incomplete);
            if (std::holds_alternative<Connect>(example.packet))
                CHECK(result.status == DecodeStatus::malformed);
            check_random_result(part, no_limit);
        }
    }
}

TEST_CASE("random and damaged bytes give a packet that packs again or a refusal") {
    std::mt19937 random(222);
    const auto byte = [&random] { return static_cast<std::uint8_t>(random() >> 24); };
    const auto below = [&random](std::size_t count) { return static_cast<std::size_t>(random()) % count; };

    for (int round = 0; round < 20'000; ++round) {
        Bytes stream(below(40));
        for (auto &value : stream)
            value = byte();
        check_random_result(stream, 1 + below(64));
    }

    const auto known = examples();
    std::size_t complete = 0;
    for (int round = 0; round < 40'000; ++round) {
        auto stream = bytes_of(known[below(known.size())].hex);
        const auto changes = 1 + below(3);
        for (std::size_t change = 0; change < changes; ++change) {
            const auto at = below(stream.size());
            stream[at] = byte();
        }
        if (stream.size() > 2 && below(2) == 0) {
            const auto size = 2 + below(stream.size() - 2);
            stream.resize(size);
            stream.shrink_to_fit();
            stream[1] = static_cast<std::uint8_t>(size - 2);
        }
        check_random_result(stream, no_limit);
        complete += decode(stream, no_limit).status == DecodeStatus::complete;
    }
    CHECK(complete > 1'000);
}

TEST_CASE("a packet that breaks the protocol is not packed") {
    const std::string long_text(65'536, 'a');
    const std::vector<Packet> wrong{
        Connect{.client_id = "a", .password = "p"},
        Connect{.client_id = "", .clean_session = false},
        Connect{.client_id = long_text},
        Connect{.client_id = "a", .will = Will{.topic = "a/#"}},
        Connect{.client_id = "a", .will = Will{.topic = "a", .payload = long_text}},
        Connect{.client_id = "a", .user_name = "\xff"},
        ConnAck{.session_present = true, .code = ConnectCode::not_authorized},
        ConnAck{.code = static_cast<ConnectCode>(6)},
        Publish{},
        Publish{.topic = "a/+"},
        Publish{.topic = long_text},
        Publish{.topic = "a", .duplicate = true},
        Publish{.topic = "a", .packet_id = 1},
        Publish{.topic = "a", .qos = Qos::at_least_once},
        Publish{.topic = "a", .qos = static_cast<Qos>(2), .packet_id = 1},
        PubAck{},
        Subscribe{.packet_id = 1},
        Subscribe{.subscriptions = {{.filter = "a"}}},
        Subscribe{.packet_id = 1, .subscriptions = {{.filter = "a#"}}},
        SubAck{.packet_id = 1},
        Unsubscribe{.packet_id = 1},
        Unsubscribe{.packet_id = 1, .filters = {""}},
        UnsubAck{},
    };
    for (std::size_t i = 0; i < wrong.size(); ++i) {
        CAPTURE(i);
        CHECK_THROWS_AS(encode(wrong[i]), std::invalid_argument);
    }
}

TEST_CASE("text is well-formed UTF-8 without a null character") {
    for (const auto &text : {""s, "plain"s, "\x01\x7f"s, "\xc2\x80"s, "\xdf\xbf"s, "\xe0\xa0\x80"s,
                             "\xed\x9f\xbf"s, "\xee\x80\x80"s, "\xef\xbb\xbf"s, "\xef\xbf\xbf"s,
                             "\xf0\x90\x80\x80"s, "\xf4\x8f\xbf\xbf"s, std::string(65'535, 'a')}) {
        CAPTURE(text.size());
        CHECK(text_valid(text));
    }
    for (const auto &text :
         {"\0"s, "a\0b"s, "\x80"s, "\xc0\x80"s, "\xc1\xbf"s, "\xc2"s, "\xc2\x41"s, "\xe0\x9f\xbf"s,
          "\xe2\x82"s, "\xed\xa0\x80"s, "\xed\xbf\xbf"s, "\xf0\x8f\xbf\xbf"s, "\xf4\x90\x80\x80"s,
          "\xf8\x88\x80\x80\x80"s, "\xff"s, std::string(65'536, 'a')}) {
        CAPTURE(hex_of(Bytes(text.begin(), text.begin() + static_cast<std::ptrdiff_t>(
                                                              std::min<std::size_t>(text.size(), 5)))));
        CHECK_FALSE(text_valid(text));
    }
}

TEST_CASE("a topic name has no wildcard and a filter has them only as whole levels") {
    for (const std::string_view name : {"a", "/", "a//b", "a b", "$SYS/x"})
        CHECK(topic_name_valid(name));
    for (const std::string_view name : {"", "+", "a/#", "a+", "\xff"})
        CHECK_FALSE(topic_name_valid(name));
    for (const std::string_view filter :
         {"a", "/", "+", "#", "a/#", "+/b/#", "a/+/b", "+/+", "/+", "$SYS/#"}) {
        CAPTURE(filter);
        CHECK(topic_filter_valid(filter));
    }
    for (const std::string_view filter :
         {"", "a#", "a/b#", "#/a", "a/#/b", "a+", "+a/b", "a/b+/c", "##", "++", "+#", "\xff"}) {
        CAPTURE(filter);
        CHECK_FALSE(topic_filter_valid(filter));
    }
}

TEST_CASE("a filter matches the topics it names") {
    struct Case {
        std::string_view filter;
        std::string_view name;
        bool matches;
    };
    for (const auto &[filter, name, matches] : {
             Case{"a/b", "a/b", true},
             Case{"a/b", "a/B", false},
             Case{"a/b", "a", false},
             Case{"a", "a/b", false},
             Case{"a/b", "a/b/", false},
             Case{"a", "/a", false},
             Case{"a/+", "a/b", true},
             Case{"a/+", "a/b/c", false},
             Case{"a/+", "a", false},
             Case{"a/+", "a/", true},
             Case{"+", "a", true},
             Case{"+", "/a", false},
             Case{"+/+", "/a", true},
             Case{"/+", "/a", true},
             Case{"a/+/c", "a/b/c", true},
             Case{"a/+/c", "a//c", true},
             Case{"a/#", "a", true},
             Case{"a/#", "a/", true},
             Case{"a/#", "a/b/c", true},
             Case{"a/#", "ab", false},
             Case{"#", "a/b/c", true},
             Case{"#", "/", true},
             Case{"+/b/#", "a/b", true},
             Case{"+/#", "a", true},
             Case{"#", "$SYS/x", false},
             Case{"+/x", "$SYS/x", false},
             Case{"$SYS/#", "$SYS/x", true},
             Case{"$SYS/+", "$SYS/x", true},
             Case{"a/+", "a/$x", true},
             Case{"job/+/bid/+", "job/7/bid/m3", true},
             Case{"job/+/bid/+", "job/7/open", false},
             Case{"job/+/bid/+", "job/7/bid/m3/x", false},
             Case{"a#", "a#", false},
             Case{"a/+", "a/+", false},
             Case{"", "", false},
         }) {
        CAPTURE(filter);
        CAPTURE(name);
        CHECK(topic_matches(filter, name) == matches);
    }
}

TEST_CASE("each connect option has its own flag") {
    const auto will = [](Qos qos, bool retain) { return Will{.topic = "t", .qos = qos, .retain = retain}; };
    struct Case {
        unsigned flags;
        Connect connect;
    };
    for (const auto &[flags, connect] : {
             Case{0x00, {.client_id = "a", .clean_session = false}},
             Case{0x02, {.client_id = "a"}},
             Case{0x06, {.client_id = "a", .will = will(Qos::at_most_once, false)}},
             Case{0x0e, {.client_id = "a", .will = will(Qos::at_least_once, false)}},
             Case{0x26, {.client_id = "a", .will = will(Qos::at_most_once, true)}},
             Case{0x82, {.client_id = "a", .user_name = "u"}},
             Case{0xc2, {.client_id = "a", .user_name = "u", .password = "p"}},
         }) {
        CAPTURE(flags);
        const auto bytes = encode(connect);
        REQUIRE(bytes.size() > 9);
        CHECK(bytes[9] == flags);
        const auto result = decode(bytes, no_limit);
        REQUIRE(result.packet.has_value());
        CHECK((*result.packet == Packet{connect}));
    }
}

TEST_CASE("a field that is present but empty is not an absent one") {
    const std::vector<Example> cases{
        {"user name", "10 0f 00 04 4d 51 54 54 04 82 00 00 00 01 61 00 00",
         Connect{.client_id = "a", .user_name = ""}},
        {"password", "10 11 00 04 4d 51 54 54 04 c2 00 00 00 01 61 00 00 00 00",
         Connect{.client_id = "a", .user_name = "", .password = ""}},
        {"will payload", "10 12 00 04 4d 51 54 54 04 06 00 00 00 01 61 00 01 74 00 00",
         Connect{.client_id = "a", .will = Will{.topic = "t"}}},
        {"publish payload after an identifier", "32 05 00 01 61 00 07",
         Publish{.topic = "a", .qos = Qos::at_least_once, .packet_id = 7}},
    };
    for (const auto &[name, hex, packet] : cases) {
        CAPTURE(name);
        CHECK(hex_of(encode(packet)) == hex);
        const auto result = decode(bytes_of(hex), no_limit);
        REQUIRE(result.packet.has_value());
        CHECK((*result.packet == packet));
    }
}

TEST_CASE("every packet identifier but zero crosses in network byte order") {
    for (const unsigned id : {1u, 255u, 256u, 65'535u}) {
        CAPTURE(id);
        const auto packet_id = static_cast<std::uint16_t>(id);
        const std::vector<std::pair<std::size_t, Packet>> cases{
            {5, Publish{.topic = "a", .qos = Qos::at_least_once, .packet_id = packet_id}},
            {2, PubAck{packet_id}},
            {2, Subscribe{.packet_id = packet_id, .subscriptions = {{.filter = "a"}}}},
            {2, SubAck{.packet_id = packet_id, .granted = {Qos::at_most_once}}},
            {2, Unsubscribe{.packet_id = packet_id, .filters = {"a"}}},
            {2, UnsubAck{packet_id}},
        };
        for (const auto &[at, packet] : cases) {
            CAPTURE(packet.index());
            const auto bytes = encode(packet);
            REQUIRE(bytes.size() > at + 1);
            CHECK(bytes[at] == id / 256);
            CHECK(bytes[at + 1] == id % 256);
            const auto result = decode(bytes, no_limit);
            REQUIRE(result.packet.has_value());
            CHECK((*result.packet == packet));
        }
    }
}

TEST_CASE("a received text field is checked and a binary field is not") {
    const auto connect = [](int flags, std::string_view fields) {
        const std::string head{4, static_cast<char>(flags), 0, 0};
        return small_packet(0x10, length_prefixed("MQTT") + head + std::string(fields));
    };
    const auto a = length_prefixed("a");
    for (const auto &wrong : {"\xff"s, "a\0"s, "\xc0\x80"s, "\xed\xa0\x80"s}) {
        const auto field = length_prefixed(wrong);
        CAPTURE(hex_of(Bytes(wrong.begin(), wrong.end())));
        const std::vector<std::pair<std::string_view, Bytes>> texts{
            {"client identifier", connect(0x02, field)},
            {"will topic", connect(0x06, a + field + a)},
            {"user name", connect(0x82, a + field)},
            {"publish topic", small_packet(0x30, field)},
            {"subscribe filter", small_packet(0x82, "\0\1"s + a + "\0"s + field + "\0"s)},
            {"unsubscribe filter", small_packet(0xa2, "\0\1"s + a + field)},
        };
        for (const auto &[name, bytes] : texts) {
            CAPTURE(name);
            CHECK(decode(bytes, no_limit).status == DecodeStatus::malformed);
        }

        const auto binary = decode(connect(0xc6, a + a + field + a + field), no_limit);
        REQUIRE(binary.status == DecodeStatus::complete);
        const auto &read = std::get<Connect>(*binary.packet);
        REQUIRE(read.will.has_value());
        CHECK((read.will->payload == wrong));
        CHECK((read.password == wrong));
        const auto publish = decode(small_packet(0x30, a + wrong), no_limit);
        REQUIRE(publish.status == DecodeStatus::complete);
        CHECK((std::get<Publish>(*publish.packet).payload == wrong));
    }
}

TEST_CASE("a byte order mark stays part of a topic") {
    const auto result = decode(bytes_of("30 07 00 04 ef bb bf 61 21"), no_limit);
    REQUIRE(result.status == DecodeStatus::complete);
    CHECK((*result.packet == Packet{Publish{.topic = "\xef\xbb\xbf\x61", .payload = "!"}}));
    CHECK_FALSE(topic_matches("a", "\xef\xbb\xbf\x61"));
}

TEST_CASE("a field holds up to 65535 bytes") {
    const auto packets = [](const std::string &text) {
        return std::vector<Packet>{
            Connect{.client_id = text},
            Connect{.client_id = "a", .will = Will{.topic = text}},
            Connect{.client_id = "a", .will = Will{.topic = "a", .payload = text}},
            Connect{.client_id = "a", .user_name = text},
            Connect{.client_id = "a", .user_name = "u", .password = text},
            Publish{.topic = text},
            Subscribe{.packet_id = 1, .subscriptions = {{.filter = text}}},
            Unsubscribe{.packet_id = 1, .filters = {text}},
        };
    };
    for (const auto &packet : packets(std::string(65'535, 'x'))) {
        const auto result = decode(encode(packet), no_limit);
        REQUIRE(result.packet.has_value());
        CHECK((*result.packet == packet));
    }
    const auto too_long = packets(std::string(65'536, 'x'));
    for (std::size_t i = 0; i < too_long.size(); ++i) {
        CAPTURE(i);
        CHECK_THROWS_AS(encode(too_long[i]), std::invalid_argument);
    }
}

TEST_CASE("the limit counts the whole packet with its header") {
    for (const auto &example : examples()) {
        CAPTURE(example.name);
        const auto bytes = bytes_of(example.hex);
        CHECK(decode(bytes, bytes.size()).status == DecodeStatus::complete);
        CHECK(decode(bytes, bytes.size() - 1).status == DecodeStatus::too_large);
    }
    const auto long_form = bytes_of("c0 80 80 00 d0 00");
    CHECK(decode(long_form, 3).status == DecodeStatus::too_large);
    const auto ping = decode(long_form, 4);
    REQUIRE(ping.status == DecodeStatus::complete);
    CHECK(ping.bytes == 4);
    CHECK((*ping.packet == Packet{PingReq{}}));
}

TEST_CASE("the answer does not depend on where a stream is cut") {
    std::mt19937 random(838);
    const auto byte = [&random] { return static_cast<std::uint8_t>(random() >> 24); };
    const auto below = [&random](std::size_t count) { return static_cast<std::size_t>(random()) % count; };
    const auto known = examples();
    for (int round = 0; round < 4'000; ++round) {
        auto stream = bytes_of(known[below(known.size())].hex);
        if (below(4) != 0) {
            const auto at = below(std::min<std::size_t>(stream.size(), 6));
            stream[at] = byte();
        }
        for (auto extra = below(6); extra > 0; --extra)
            stream.push_back(byte());
        CAPTURE(hex_of(stream));
        check_same_answer_however_cut(stream);
    }
}

TEST_CASE("every other protocol level is another version whatever follows it") {
    for (unsigned level = 0; level < 256; ++level) {
        CAPTURE(level);
        auto connect = bytes_of("10 0f 00 04 4d 51 54 54 05 16 00 3c 05 11 00 00 00");
        connect[8] = static_cast<std::uint8_t>(level);
        const auto status = decode(connect, no_limit).status;
        CHECK((status == DecodeStatus::unsupported_version) == (level != 4));
    }
}

TEST_CASE("damage wins over QoS 2 in a will and in a subscribe acknowledgement") {
    for (const std::string_view hex : {"10 14 00 04 4d 51 54 54 04 16 00 00 00 01 61 00 01 74 00 01 70 00",
                                       "10 13 00 04 4d 51 54 54 04 17 00 00 00 01 61 00 01 74 00 01 70",
                                       "10 13 00 04 4d 51 54 54 04 16 00 00 00 01 61 00 01 2b 00 01 70",
                                       "90 04 00 01 02 03", "90 04 00 01 81 02", "90 03 00 00 02"}) {
        CAPTURE(hex);
        CHECK(status_of(hex) == DecodeStatus::malformed);
    }
}

TEST_CASE("a QoS 2 publish and its acknowledgements are refused by their first byte, whatever follows") {
    for (const std::string_view hex : {"34 05 00 01 2b 00 01", "34 05 00 01 61 00 00", "34 03 00 01 61",
                                       "50 03 00 01 00", "50 02 00 00", "62 00", "70 01 01"}) {
        CAPTURE(hex);
        CHECK(status_of(hex) == DecodeStatus::unsupported);
        CHECK(status_of(hex.substr(0, 2)) == DecodeStatus::unsupported);
    }
}

TEST_CASE("each code point has one valid form") {
    constexpr std::uint32_t past_width[]{0x80, 0x800, 0x10000, 0x200000};
    for (std::size_t width = 1; width <= 4; ++width) {
        const std::uint32_t shortest = width == 1 ? 1 : past_width[width - 2];
        for (std::uint32_t code = 0; code < past_width[width - 1]; ++code) {
            const bool surrogate = code >= 0xd800 && code < 0xe000;
            const bool valid = code >= shortest && code < 0x110000 && !surrogate;
            if (text_valid(utf8_in(code, width)) != valid) {
                CAPTURE(width);
                CAPTURE(code);
                FAIL_CHECK("a code point is judged wrong");
            }
        }
    }
    const auto whole = utf8_in(0x20ac, 3);
    CHECK((whole == "\xe2\x82\xac"));
    for (std::size_t at = 1; at < whole.size(); ++at)
        for (unsigned byte = 0; byte < 256; ++byte) {
            CAPTURE(at);
            CAPTURE(byte);
            auto text = whole;
            text[at] = static_cast<char>(byte);
            CHECK(text_valid(text) == (byte >= 0x80 && byte < 0xc0));
        }
}

TEST_CASE("short filters and names match as their levels say") {
    const auto names = texts_up_to(4, "a$/+");
    std::size_t matches = 0;
    for (const auto &filter : texts_up_to(4, "a$/+#")) {
        const auto wanted = split_levels(filter);
        const bool filter_valid = filter_follows_the_rules(wanted);
        CAPTURE(filter);
        CHECK(topic_filter_valid(filter) == filter_valid);
        for (const auto &name : names) {
            const bool name_valid = !name.empty() && name.find('+') == std::string::npos;
            const bool match = filter_valid && name_valid && levels_match(wanted, split_levels(name));
            matches += match;
            if (topic_matches(filter, name) != match) {
                CAPTURE(name);
                FAIL_CHECK("a filter and a name are judged wrong");
            }
        }
    }
    CHECK(matches > 0);
}
