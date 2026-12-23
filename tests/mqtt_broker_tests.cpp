#include <kinetra/network/detail/tcp.h>
#include <kinetra/network/mqtt_broker.h>
#include <kinetra/network/mqtt_client.h>
#include <kinetra/network/mqtt_packet.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

using namespace std::chrono_literals;
using namespace kinetra::mqtt;

#if defined(__EMSCRIPTEN__)

TEST_CASE("the broker says on the web that it is not available") {
    CHECK_THROWS_AS(Broker{BrokerOptions{}}, std::runtime_error);
}

#else

namespace {

namespace tcp = kinetra::tcp;
using Bytes = std::vector<std::uint8_t>;
using Time = Broker::Time;
using Names = std::vector<std::string>;

constexpr std::size_t any_size = 64 * 1024 * 1024;

Publish plain(std::string topic, std::string payload, bool retain = false) {
    return {std::move(topic), std::move(payload), Qos::at_most_once, retain, false, 0};
}

struct Guest {
    tcp::Socket socket{};
    Bytes incoming{};
    std::vector<Packet> packets{};
    bool left = false;
    bool reads = true;

    void step() {
        if (!reads || left || !socket.open())
            return;
        std::array<char, 16 * 1024> chunk{};
        auto got = socket.read(chunk);
        for (; got.outcome == tcp::Outcome::moved; got = socket.read(chunk))
            incoming.insert(incoming.end(), chunk.begin(),
                            chunk.begin() + static_cast<std::ptrdiff_t>(got.bytes));
        left = got.outcome != tcp::Outcome::would_block;
        std::size_t used = 0;
        for (;;) {
            auto result = decode(std::span<const std::uint8_t>(incoming).subspan(used), any_size);
            if (result.status == DecodeStatus::incomplete)
                break;
            REQUIRE(result.status == DecodeStatus::complete);
            packets.push_back(std::move(*result.packet));
            used += result.bytes;
        }
        incoming.erase(incoming.begin(), incoming.begin() + static_cast<std::ptrdiff_t>(used));
    }

    std::size_t offer(std::span<const std::uint8_t> bytes) const {
        return socket.write({reinterpret_cast<const char *>(bytes.data()), bytes.size()}).bytes;
    }
    void write(std::span<const std::uint8_t> bytes) const { REQUIRE(offer(bytes) == bytes.size()); }
    void send(const Packet &packet) const { write(encode(packet)); }
    void send(std::initializer_list<Packet> several) const {
        Bytes bytes;
        for (const auto &packet : several) {
            const auto more = encode(packet);
            bytes.insert(bytes.end(), more.begin(), more.end());
        }
        write(bytes);
    }

    template <typename Kind> std::vector<Kind> all() const {
        std::vector<Kind> found;
        for (const auto &packet : packets)
            if (const auto *held = std::get_if<Kind>(&packet))
                found.push_back(*held);
        return found;
    }
    std::vector<Publish> messages() const { return all<Publish>(); }
};

BrokerOptions on_a_free_port(BrokerOptions options = {}) {
    options.port = 0;
    return options;
}

struct Rig {
    tcp::Library library{};
    Broker broker;
    std::vector<std::unique_ptr<Guest>> guests{};
    Time now{};

    explicit Rig(const BrokerOptions &options = {}) : broker(on_a_free_port(options)) {}

    void poll() {
        broker.poll(now);
        for (auto &guest : guests)
            guest->step();
    }

    void until(std::string_view what, const std::function<bool()> &done) {
        const auto deadline = std::chrono::steady_clock::now() + 20s;
        while (!done()) {
            if (std::chrono::steady_clock::now() >= deadline)
                FAIL("waited in vain for: ", what);
            poll();
        }
    }

    Guest &visitor() {
        auto &guest = *guests.emplace_back(std::make_unique<Guest>());
        guest.socket = tcp::Socket::connect(*tcp::ipv4_address("127.0.0.1"), broker.port());
        REQUIRE(guest.socket.open());
        until("a connection", [&] { return guest.socket.attempt() != tcp::Attempt::pending; });
        REQUIRE(guest.socket.attempt() == tcp::Attempt::done);
        guest.socket.send_small_packets_at_once();
        return guest;
    }

    Guest &guest(const Connect &connect) {
        auto &guest = visitor();
        guest.send(connect);
        until("the answer to a connect", [&] { return !guest.packets.empty(); });
        REQUIRE(guest.packets.front() == Packet{ConnAck{}});
        guest.packets.clear();
        return guest;
    }
    Guest &guest(std::string identifier) { return guest(Connect{.client_id = std::move(identifier)}); }

    Guest &listener(std::string identifier, std::string filter = "#") {
        auto &listener = guest(std::move(identifier));
        subscribe(listener, {{std::move(filter), Qos::at_most_once}});
        listener.packets.clear();
        return listener;
    }

    void subscribe(Guest &guest, const std::vector<Subscription> &wanted) {
        const auto before = guest.all<SubAck>().size();
        guest.send(Subscribe{7, wanted});
        until("the answer to a subscribe", [&] { return guest.all<SubAck>().size() > before; });
    }

    void settle(Guest &guest) {
        const auto before = guest.all<PingResp>().size();
        guest.send(PingReq{});
        until("the answer to a ping", [&] { return guest.all<PingResp>().size() > before; });
        poll();
    }

    void until_left(const Guest &guest) {
        until("a closed connection", [&] { return guest.left; });
    }
};

Connect with_will(std::string identifier, bool retain = false, std::uint16_t keep_alive = 0) {
    return {.client_id = identifier,
            .clean_session = true,
            .keep_alive_seconds = keep_alive,
            .will = Will{"will/" + identifier, "gone", Qos::at_least_once, retain},
            .user_name = {},
            .password = {}};
}

std::string message_of(const std::function<void()> &attempt) {
    try {
        attempt();
    } catch (const std::exception &error) {
        return error.what();
    }
    return {};
}

}

TEST_CASE("the broker takes a free port, and a port that is taken is an error a caller can show") {
    Broker first(on_a_free_port());
    Broker second(on_a_free_port());
    CHECK(first.port() != 0);
    CHECK(second.port() != 0);
    CHECK(first.port() != second.port());
    CHECK_THROWS_AS(Broker{BrokerOptions{.port = first.port()}}, std::runtime_error);
    CHECK(message_of([&] { Broker{BrokerOptions{.port = first.port()}}; }) ==
          "The MQTT broker cannot listen on port " + std::to_string(first.port()) +
              ": the port is in use or not allowed");
}

TEST_CASE("limits that cannot work are refused at once") {
    const std::vector<BrokerOptions> wrong{
        {.max_clients = 0},
        {.max_packet_bytes = 15},
        {.max_packet_bytes = 1024, .max_backlog_bytes = 2047, .max_retained_bytes = 0},
        {.max_packet_bytes = 16, .max_backlog_bytes = 1000, .max_retained_bytes = 501},
        {.reply_timeout = 0ms},
        {.reply_timeout = 25h}};
    for (const auto &options : wrong)
        CHECK_THROWS_AS(Broker{on_a_free_port(options)}, std::invalid_argument);
}

TEST_CASE("the broker names its clients in the order in which they came") {
    Rig rig;
    CHECK(rig.broker.connected() == 0);
    rig.visitor();
    rig.guest("bidder");
    rig.guest("");
    auto &viewer = rig.guest("viewer");
    rig.guest("");
    CHECK(rig.broker.connected() == 4);
    CHECK(rig.broker.identifiers() == Names{"bidder", "client-1", "viewer", "client-2"});
    viewer.send(Disconnect{});
    rig.until_left(viewer);
    CHECK(rig.broker.connected() == 3);
    CHECK(rig.broker.identifiers() == Names{"bidder", "client-1", "client-2"});
    CHECK(rig.broker.dropped() == 0);
    CHECK(rig.broker.problem().empty());
}

TEST_CASE("a name the broker gives is never one that is in use") {
    Rig rig;
    rig.guest("client-1");
    rig.guest("");
    CHECK(rig.broker.identifiers() == Names{"client-1", "client-2"});
}

TEST_CASE("a client without an identifier that asks for a kept session is refused") {
    Rig rig;
    auto &guest = rig.visitor();
    guest.write(Bytes{0x10, 12, 0, 4, 'M', 'Q', 'T', 'T', 4, 0, 0, 0, 0, 0});
    rig.until_left(guest);
    CHECK(guest.packets == std::vector<Packet>{ConnAck{false, ConnectCode::identifier_rejected}});
    CHECK(rig.broker.connected() == 0);
}

TEST_CASE("a client that asks for a kept session hears that there is none") {
    Rig rig;
    rig.guest(Connect{.client_id = "keeper", .clean_session = false});
    CHECK(rig.broker.identifiers() == Names{"keeper"});
}

TEST_CASE("a client of another MQTT version hears so before the connection closes") {
    const std::vector<Bytes> others{{0x10, 13, 0, 4, 'M', 'Q', 'T', 'T', 5, 2, 0, 0, 0, 0, 0},
                                    {0x10, 15, 0, 6, 'M', 'Q', 'I', 's', 'd', 'p', 3, 2, 0, 0, 0, 1, 'a'}};
    for (const auto &connect : others) {
        Rig rig;
        auto &guest = rig.visitor();
        guest.write(connect);
        rig.until_left(guest);
        CHECK(guest.packets ==
              std::vector<Packet>{ConnAck{false, ConnectCode::unacceptable_protocol_version}});
        CHECK(rig.broker.problem() == "a client without a name: it does not speak MQTT 3.1.1");
        CHECK(rig.broker.dropped() == 1);
    }
}

TEST_CASE("a second client with the same identifier takes over the first") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &first = rig.guest(with_will("mover"));
    rig.subscribe(first, {{"#", Qos::at_most_once}});
    first.packets.clear();
    auto &second = rig.guest("mover");
    rig.until_left(first);
    rig.settle(watcher);
    CHECK(rig.broker.identifiers() == Names{"watcher", "mover"});
    CHECK(rig.broker.problem() == "mover: another client took over its identifier");
    CHECK(watcher.messages() == std::vector{plain("will/mover", "gone")});
    watcher.send(plain("a", "1"));
    rig.settle(watcher);
    rig.settle(second);
    CHECK(second.messages().empty());
}

TEST_CASE("a message goes once to each client with a filter that matches, its sender included") {
    Rig rig;
    auto &sender = rig.listener("sender", "job/#");
    auto &both = rig.guest("both");
    rig.subscribe(both, {{"job/+/bid", Qos::at_most_once}, {"job/1/#", Qos::at_most_once}});
    both.packets.clear();
    auto &other = rig.listener("other", "station/+");
    std::vector<Publish> expected;
    for (int i = 0; i < 100; ++i) {
        expected.push_back(plain("job/1/bid", std::to_string(i)));
        sender.send(expected.back());
    }
    rig.until("all messages", [&] { return both.messages().size() >= expected.size(); });
    rig.settle(sender);
    rig.settle(other);
    CHECK(both.messages() == expected);
    CHECK(sender.messages() == expected);
    CHECK(other.messages().empty());
}

TEST_CASE("an unsubscribe is answered and ends only that subscription") {
    Rig rig;
    auto &guest = rig.guest("guest");
    rig.subscribe(guest, {{"a", Qos::at_most_once}, {"b", Qos::at_most_once}});
    guest.packets.clear();
    guest.send({Unsubscribe{9, {"a", "never"}}, plain("a", "1"), plain("b", "2")});
    rig.until("the message", [&] { return !guest.messages().empty(); });
    CHECK(guest.packets == std::vector<Packet>{UnsubAck{9}, plain("b", "2")});
}

TEST_CASE("a subscription that asks for QoS 1 or 2 is granted 0") {
    Rig rig;
    auto &guest = rig.guest("guest");
    guest.write(Bytes{0x82, 14, 0, 3, 0, 1, 'a', 1, 0, 1, 'b', 2, 0, 1, 'c', 0});
    rig.until("the answer", [&] { return !guest.packets.empty(); });
    const auto granted = std::optional(Qos::at_most_once);
    CHECK(guest.packets == std::vector<Packet>{SubAck{3, {granted, granted, granted}}});
}

TEST_CASE("a message with QoS 1 is confirmed and passed on with QoS 0") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &sender = rig.guest("sender");
    sender.send({Publish{"a", "first", Qos::at_least_once, false, false, 21},
                 Publish{"a", "again", Qos::at_least_once, false, true, 65'535}});
    rig.until("both answers", [&] { return sender.packets.size() >= 2; });
    rig.until("both messages", [&] { return watcher.messages().size() >= 2; });
    CHECK(sender.packets == std::vector<Packet>{PubAck{21}, PubAck{65'535}});
    CHECK(watcher.messages() == std::vector{plain("a", "first"), plain("a", "again")});
}

TEST_CASE("a retained message waits for new subscriptions, and the newest one counts") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &sender = rig.guest("sender");
    sender.send({plain("plant/a", "old", true), plain("plant/a", "new", true), plain("plant/b", "b", true),
                 plain("plant/c", "not kept"), plain("other", "o", true)});
    rig.until("the messages", [&] { return watcher.messages().size() >= 5; });
    CHECK(std::ranges::none_of(watcher.messages(), &Publish::retain));
    CHECK(rig.broker.retained() == 3);

    auto &late = rig.guest("late");
    const std::vector expected{plain("plant/a", "new", true), plain("plant/b", "b", true)};
    rig.subscribe(late, {{"plant/#", Qos::at_most_once}, {"+/a", Qos::at_most_once}});
    rig.settle(late);
    CHECK(late.messages() == expected);
    late.packets.clear();
    rig.subscribe(late, {{"plant/#", Qos::at_most_once}});
    rig.settle(late);
    CHECK(late.messages() == expected);
}

TEST_CASE("an empty retained message is passed on and clears the kept one") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    watcher.send({plain("a", "kept", true), plain("a", "", true)});
    rig.until("both messages", [&] { return watcher.messages().size() >= 2; });
    CHECK(watcher.messages() == std::vector{plain("a", "kept"), plain("a", "")});
    CHECK(rig.broker.retained() == 0);
    auto &late = rig.listener("late");
    rig.settle(late);
    CHECK(late.messages().empty());
}

TEST_CASE("a last will goes out when the connection is lost, and is kept when it asks for that") {
    for (const bool retain : {false, true}) {
        CAPTURE(retain);
        Rig rig;
        auto &watcher = rig.listener("watcher");
        auto &mover = rig.guest(with_will("mover", retain));
        mover.send(plain("last", "words"));
        mover.socket.close();
        rig.until("the will", [&] { return watcher.messages().size() >= 2; });
        CHECK(watcher.messages() == std::vector{plain("last", "words"), plain("will/mover", "gone")});
        CHECK(rig.broker.retained() == (retain ? 1 : 0));
        CHECK(rig.broker.identifiers() == Names{"watcher"});
        CHECK(rig.broker.problem() == "mover: the connection was lost");
        CHECK(rig.broker.dropped() == 0);
    }
}

TEST_CASE("a client that says goodbye leaves no will, and nothing after the goodbye counts") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &mover = rig.guest(with_will("mover", true));
    mover.send({plain("a", "before"), Disconnect{}, plain("a", "after")});
    rig.until_left(mover);
    rig.settle(watcher);
    CHECK(watcher.messages() == std::vector{plain("a", "before")});
    CHECK(rig.broker.retained() == 0);
}

TEST_CASE("a client that breaks the protocol is dropped with its will, and the others notice nothing else") {
    const auto bytes_of = [](const Packet &packet) { return encode(packet); };
    const std::vector<std::pair<Bytes, std::string>> rude{
        {bytes_of(Connect{.client_id = "rude"}), "rude: it connected twice"},
        {bytes_of(ConnAck{}), "rude: it sent a packet that only a broker sends, or an answer to nothing"},
        {bytes_of(PubAck{1}), "rude: it sent a packet that only a broker sends, or an answer to nothing"},
        {bytes_of(SubAck{1, {Qos::at_most_once}}),
         "rude: it sent a packet that only a broker sends, or an answer to nothing"},
        {{0x34, 6, 0, 1, 'a', 0, 1, 'x'}, "rude: QoS 2 is not supported"},
        {{0x30, 3, 0, 1, '#'}, {}},
        {{'G', 'E', 'T', ' '}, {}}};
    for (const auto &[bytes, problem] : rude) {
        CAPTURE(problem);
        Rig rig;
        auto &watcher = rig.listener("watcher");
        auto &guest = rig.guest(with_will("rude"));
        guest.write(bytes);
        rig.until_left(guest);
        rig.settle(watcher);
        CHECK(watcher.messages() == std::vector{plain("will/rude", "gone")});
        CHECK(rig.broker.identifiers() == Names{"watcher"});
        CHECK(rig.broker.dropped() == 1);
        CHECK(rig.broker.problem().starts_with("rude: "));
        if (!problem.empty())
            CHECK(rig.broker.problem() == problem);
    }
}

TEST_CASE("a connection that does not begin with a connect is closed without an answer") {
    for (const auto &bytes : {encode(PingReq{}), encode(plain("a", "1")), Bytes{'G', 'E', 'T', ' '}}) {
        Rig rig;
        auto &guest = rig.visitor();
        guest.write(bytes);
        rig.until_left(guest);
        CHECK(guest.packets.empty());
        CHECK(rig.broker.dropped() == 1);
    }
}

TEST_CASE("a packet that comes byte by byte counts once its last byte is there") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &guest = rig.guest("guest");
    const auto bytes = encode(plain("a/b", "half and half"));
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        CHECK(watcher.messages().empty());
        guest.write(std::span(bytes).subspan(i, 1));
        rig.poll();
    }
    rig.until("the message", [&] { return !watcher.messages().empty(); });
    CHECK(watcher.messages() == std::vector{plain("a/b", "half and half")});
}

TEST_CASE("a client may be silent for one and a half times its keep-alive and no longer") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &mover = rig.guest(with_will("mover", false, 10));
    rig.now += 15s;
    rig.settle(watcher);
    CHECK_FALSE(mover.left);
    rig.settle(mover);
    rig.now += 15s;
    rig.settle(watcher);
    CHECK_FALSE(mover.left);
    rig.now += 1ms;
    rig.until_left(mover);
    rig.settle(watcher);
    CHECK(watcher.messages() == std::vector{plain("will/mover", "gone")});
    CHECK(rig.broker.problem() == "mover: it was silent for longer than one and a half times its keep-alive");
}

TEST_CASE("a client without a keep-alive may be silent for as long as it likes") {
    Rig rig;
    auto &quiet = rig.guest("quiet");
    rig.now += 1000h;
    rig.settle(quiet);
    CHECK(rig.broker.connected() == 1);
}

TEST_CASE("bytes that waited while the program stood still count as a sign of life") {
    Rig rig;
    auto &mover = rig.guest(with_will("mover", false, 10));
    mover.send(PingReq{});
    rig.now += 1h;
    rig.until("the answer to the ping", [&] { return !mover.packets.empty(); });
    CHECK(rig.broker.connected() == 1);
}

TEST_CASE("time that runs back changes nothing") {
    Rig rig;
    rig.now += 1h;
    auto &mover = rig.guest(with_will("mover", false, 10));
    rig.now -= 1h;
    rig.settle(mover);
    rig.now += 1h + 15s;
    rig.poll();
    CHECK(rig.broker.connected() == 1);
}

TEST_CASE("a client too many is told so, while a known identifier can still take over") {
    Rig rig({.max_clients = 2});
    rig.guest("one");
    auto &two = rig.guest("two");
    auto &three = rig.visitor();
    three.send(Connect{.client_id = "three"});
    rig.until_left(three);
    CHECK(three.packets == std::vector<Packet>{ConnAck{false, ConnectCode::server_unavailable}});
    CHECK(rig.broker.problem() == "three: there are too many clients");
    CHECK(rig.broker.identifiers() == Names{"one", "two"});
    rig.guest("one");
    CHECK(rig.broker.identifiers() == Names{"two", "one"});
    two.send(Disconnect{});
    rig.until_left(two);
    rig.guest("three");
    CHECK(rig.broker.identifiers() == Names{"one", "three"});
}

TEST_CASE("connections that say nothing hold up newcomers only until the timeout") {
    Rig rig;
    auto &known = rig.guest("known");
    for (std::size_t i = 0; i < Broker::max_greeting; ++i)
        rig.visitor();
    rig.settle(known);
    auto &late = rig.visitor();
    late.send(Connect{.client_id = "late"});
    rig.settle(known);
    rig.settle(known);
    CHECK(late.packets.empty());
    rig.now += 4999ms;
    rig.settle(known);
    CHECK(rig.broker.dropped() == 0);
    rig.now += 1ms;
    rig.until("the late client", [&] { return !late.packets.empty(); });
    CHECK(rig.broker.dropped() == Broker::max_greeting);
    CHECK(rig.broker.identifiers() == Names{"known", "late"});
    CHECK(rig.broker.problem() == "a client without a name: it did not send a connect in time");
}

TEST_CASE("a refused client that keeps its end open is closed after the timeout") {
    Rig rig;
    auto &guest = rig.visitor();
    guest.reads = false;
    guest.write(Bytes{0x10, 12, 0, 4, 'M', 'Q', 'T', 'T', 5, 2, 0, 0, 0, 0});
    rig.until("the refusal", [&] { return rig.broker.dropped() == 1; });
    rig.poll();
    CHECK(guest.offer(encode(PingReq{})) == 2);
    rig.now += 5s;
    rig.poll();
    rig.until("a closed end", [&] { return guest.offer(encode(PingReq{})) == 0; });
}

TEST_CASE("a message up to the limit passes and one byte more drops its sender") {
    Rig rig({.max_packet_bytes = 1000});
    auto &watcher = rig.listener("watcher");
    auto &sender = rig.guest("sender");
    const auto largest = plain("big", std::string(992, 'x'));
    REQUIRE(encode(largest).size() == 1000);
    sender.send(largest);
    rig.until("the message", [&] { return !watcher.messages().empty(); });
    CHECK(watcher.messages() == std::vector{largest});
    sender.send(plain("big", std::string(993, 'x')));
    rig.until_left(sender);
    CHECK(rig.broker.problem() == "sender: the packet is larger than the limit");
    CHECK(rig.broker.identifiers() == Names{"watcher"});
}

TEST_CASE("a subscription too many is refused by itself, and one that is known is not counted twice") {
    Rig rig({.max_subscriptions = 2});
    auto &guest = rig.guest("guest");
    const auto granted = std::optional(Qos::at_most_once);
    rig.subscribe(guest, {{"a", Qos::at_most_once},
                          {"a", Qos::at_most_once},
                          {"b", Qos::at_most_once},
                          {"c", Qos::at_most_once}});
    CHECK(guest.packets == std::vector<Packet>{SubAck{7, {granted, granted, granted, std::nullopt}}});
    CHECK(rig.broker.problem() == "guest: it asked for more subscriptions than the limit");
    guest.packets.clear();
    guest.send({plain("c", "no"), plain("b", "yes")});
    rig.until("the message", [&] { return !guest.messages().empty(); });
    CHECK(guest.messages() == std::vector{plain("b", "yes")});
}

TEST_CASE("a retained message above the limit is passed on but not kept, and leaves no older one behind") {
    SUBCASE("too many messages") {
        Rig rig({.max_retained = 2});
        auto &guest = rig.listener("guest");
        guest.send(
            {plain("a", "1", true), plain("b", "1", true), plain("c", "1", true), plain("b", "2", true)});
        rig.until("the messages", [&] { return guest.messages().size() >= 4; });
        CHECK(rig.broker.problem() == "a message was passed on but not kept, because too many are retained");
        auto &late = rig.listener("late", "none");
        rig.subscribe(late, {{"#", Qos::at_most_once}});
        rig.settle(late);
        CHECK(late.messages() == std::vector{plain("a", "1", true), plain("b", "2", true)});
    }
    SUBCASE("too many bytes") {
        Rig rig({.max_packet_bytes = 100, .max_backlog_bytes = 200, .max_retained_bytes = 100});
        auto &guest = rig.listener("guest");
        guest.send({plain("a", std::string(45, 'a'), true), plain("b", std::string(45, 'b'), true)});
        rig.until("the messages", [&] { return guest.messages().size() >= 2; });
        CHECK(rig.broker.retained() == 2);
        guest.send(plain("b", std::string(46, 'b'), true));
        rig.until("the message", [&] { return guest.messages().size() >= 3; });
        CHECK(rig.broker.retained() == 1);
        guest.send(plain("b", std::string(45, 'b'), true));
        rig.until("the message", [&] { return guest.messages().size() >= 4; });
        CHECK(rig.broker.retained() == 2);
    }
}

TEST_CASE("a client that reads too slowly is dropped at its backlog's limit, and the others get everything") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &slow = rig.guest(with_will("slow"));
    rig.subscribe(slow, {{"bulk", Qos::at_most_once}});
    slow.reads = false;
    auto &sender = rig.guest("sender");
    std::size_t sent = 0;
    const auto message = plain("bulk", std::string(50'000, 'x'));
    rig.until("the slow client's will", [&] {
        if (watcher.messages().size() == sent) {
            sender.send(message);
            ++sent;
        }
        return rig.broker.connected() == 2;
    });
    rig.settle(watcher);
    CHECK(rig.broker.problem() == "slow: it reads too slowly and its backlog is full");
    CHECK(rig.broker.identifiers() == Names{"watcher", "sender"});
    const auto messages = watcher.messages();
    CHECK(std::ranges::count(messages, message) == static_cast<std::ptrdiff_t>(sent));
    CHECK(std::ranges::count(messages, plain("will/slow", "gone")) == 1);
    CHECK(messages.size() == sent + 1);
}

TEST_CASE("a client that stops reading is dropped after the timeout, also below its backlog's limit") {
    Rig rig({.max_backlog_bytes = any_size});
    auto &slow = rig.listener("slow");
    slow.reads = false;
    auto &sender = rig.guest("sender");
    const auto message = plain("bulk", std::string(50'000, 'x'));
    for (int i = 0; i < 400; ++i) {
        sender.send(message);
        rig.settle(sender);
    }
    rig.poll();
    rig.now += 4999ms;
    rig.settle(sender);
    CHECK(rig.broker.identifiers() == Names{"slow", "sender"});
    rig.now += 1ms;
    rig.poll();
    CHECK(rig.broker.identifiers() == Names{"sender"});
    CHECK(rig.broker.problem() == "slow: it stopped reading");
}

TEST_CASE("a client that asks a lot without reading the answers waits, and is served once it reads") {
    Rig rig({.max_packet_bytes = 60'000, .max_backlog_bytes = 200'000, .max_retained_bytes = 100'000});
    auto &sender = rig.guest("sender");
    sender.send(plain("kept", std::string(50'000, 'k'), true));
    rig.settle(sender);
    auto &greedy = rig.guest("greedy");
    greedy.reads = false;
    constexpr std::size_t asked = 400;
    for (std::size_t i = 0; i < asked; ++i)
        greedy.send(Subscribe{1, {{"kept", Qos::at_most_once}}});
    for (int i = 0; i < 50; ++i)
        rig.poll();
    CHECK(rig.broker.connected() == 2);
    greedy.reads = true;
    rig.until("every answer", [&] { return greedy.messages().size() >= asked; });
    CHECK(rig.broker.connected() == 2);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a flood is taken in parts, and a quiet client is served in between") {
    Rig rig;
    auto &quiet = rig.guest("quiet");
    auto &flood = rig.guest("flood");
    rig.subscribe(flood, {{"done", Qos::at_most_once}});
    Bytes stream;
    const auto small = encode(plain("a", ""));
    while (stream.size() < 400'000)
        stream.insert(stream.end(), small.begin(), small.end());
    const auto last = encode(plain("done", ""));
    stream.insert(stream.end(), last.begin(), last.end());
    std::size_t sent = 0;
    while (const auto more = flood.offer(std::span(stream).subspan(sent)))
        sent += more;
    REQUIRE(sent > 100'000);
    quiet.send(PingReq{});
    int polls = 0;
    int quiet_after = 0;
    rig.until("the end of the flood", [&] {
        ++polls;
        if (quiet_after == 0 && !quiet.packets.empty())
            quiet_after = polls;
        if (sent < stream.size())
            sent += flood.offer(std::span(stream).subspan(sent));
        return !flood.messages().empty();
    });
    CHECK(polls > 4);
    CHECK(quiet_after > 0);
    CHECK(quiet_after <= 4);
}

TEST_CASE("everything a client sent before it left arrives, also when that takes several polls") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &sender = rig.guest(with_will("sender"));
    Bytes stream;
    std::size_t count = 0;
    for (; stream.size() < 100'000; ++count) {
        const auto bytes = encode(plain("n", std::to_string(count % 10)));
        stream.insert(stream.end(), bytes.begin(), bytes.end());
    }
    std::size_t sent = 0;
    rig.until("a sent stream", [&] {
        sent += sender.offer(std::span(stream).subspan(sent));
        return sent == stream.size();
    });
    sender.socket.close();
    rig.until("the will", [&] {
        const auto *last = watcher.packets.empty() ? nullptr : std::get_if<Publish>(&watcher.packets.back());
        return last && last->topic == "will/sender";
    });
    CHECK(watcher.messages().size() == count + 1);
}

#if defined(__linux__)
TEST_CASE("a goodbye that was sent still counts when the broker can no longer write to that client") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &leaver = rig.guest(with_will("leaver"));
    rig.subscribe(leaver, {{"noise", Qos::at_most_once}});
    leaver.reads = false;
    auto &speaker = rig.guest("speaker");
    speaker.send(plain("noise", "."));
    rig.settle(speaker);
    watcher.packets.clear();

    constexpr std::size_t count = 10'000;
    Bytes bytes;
    for (std::size_t i = 0; i < count; ++i) {
        const auto packet = encode(plain("a", ""));
        bytes.insert(bytes.end(), packet.begin(), packet.end());
    }
    const auto goodbye = encode(Disconnect{});
    bytes.insert(bytes.end(), goodbye.begin(), goodbye.end());
    leaver.write(bytes);
    leaver.socket.close();
    int polls = 0;
    for (; rig.broker.connected() == 3; ++polls) {
        speaker.send(plain("noise", "."));
        rig.poll();
    }
    CHECK(polls > 2);
    rig.settle(watcher);
    const auto heard = watcher.messages();
    CHECK(std::ranges::count(heard, std::string("a"), &Publish::topic) == count);
    CHECK(std::ranges::count(heard, std::string("will/leaver"), &Publish::topic) == 0);
}
#endif

TEST_CASE("damaged and random bytes drop at most their sender") {
    std::mt19937 random(222);
    Rig rig;
    auto &watcher = rig.listener("watcher", "untouched");
    const std::vector<Bytes> good{encode(plain("a/b", "payload", true)),
                                  encode(Subscribe{3, {{"a/+", Qos::at_least_once}}}),
                                  encode(Unsubscribe{4, {"a/+"}}), encode(PingReq{}),
                                  encode(Publish{"a/b", "x", Qos::at_least_once, false, false, 5})};
    for (int round = 0; round < 300; ++round) {
        CAPTURE(round);
        auto &guest = rig.visitor();
        guest.reads = false;
        Bytes bytes;
        if (round % 3 != 0)
            bytes = encode(with_will("random"));
        for (int i = 0; i < 8; ++i) {
            auto next = good[random() % good.size()];
            next[random() % next.size()] = static_cast<std::uint8_t>(random() & 0xff);
            bytes.insert(bytes.end(), next.begin(), next.end());
        }
        if (round % 3 == 2)
            bytes[random() % bytes.size()] = static_cast<std::uint8_t>(random() & 0xff);
        guest.write(bytes);
        rig.poll();
        rig.poll();
        guest.socket.close();
        rig.guests.pop_back();
    }
    rig.settle(watcher);
    CHECK_FALSE(watcher.left);
    CHECK(rig.broker.connected() == 1);
}

TEST_CASE("our own clients talk through the broker, and find it again after it was gone") {
    auto broker = std::make_unique<Broker>(on_a_free_port());
    const auto port = broker->port();
    const auto options = [port](std::string identifier) {
        ClientOptions client;
        client.port = port;
        client.client_id = std::move(identifier);
        client.will = Will{client.client_id + "/status", "gone", Qos::at_most_once, true};
        return client;
    };
    auto plant = std::make_unique<Client>(options("plant"));
    Client bidder(options("bidder"));
    bidder.subscribe("plant/#");
    std::vector<Message> heard;
    Time now{};
    const auto until = [&](std::string_view what, const std::function<bool()> &done) {
        const auto deadline = std::chrono::steady_clock::now() + 20s;
        while (!done()) {
            if (std::chrono::steady_clock::now() >= deadline)
                FAIL("waited in vain for: ", what);
            now += 10ms;
            if (broker)
                broker->poll(now);
            if (plant)
                plant->poll(now);
            for (auto &message : bidder.poll(now))
                heard.push_back(std::move(message));
        }
    };
    until("both clients", [&] { return broker->connected() == 2; });
    until("the plant's answer", [&] { return plant->connected(); });
    CHECK(plant->publish({"plant/status", "online", true}));
    until("the status", [&] { return !heard.empty(); });
    CHECK(heard.back().payload == "online");

    broker.reset();
    until("a lost broker", [&] { return !plant->connected() && !bidder.connected(); });
    broker = std::make_unique<Broker>(BrokerOptions{.port = port});
    until("both clients again", [&] { return plant->connections() == 2 && bidder.connections() == 2; });
    heard.clear();
    until("a subscription that works again", [&] {
        plant->publish({"plant/status", "back", false});
        return !heard.empty();
    });
    plant.reset();
    until("the will", [&] { return heard.back().payload == "gone"; });
    CHECK(heard.back() == Message{"plant/status", "gone", false});
    CHECK(broker->identifiers() == Names{"bidder"});
}

#endif
