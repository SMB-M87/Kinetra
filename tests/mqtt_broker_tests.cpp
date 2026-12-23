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
#include <thread>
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

#if !defined(_WIN32)

#include <cerrno>
#include <deque>
#include <map>
#include <set>
#include <sys/socket.h>

namespace {

struct SendsTakenWhole {
    std::map<int, std::deque<std::string>> waiting{};
    std::set<int> full{};
    int flags{};
    static inline SendsTakenWhole *active = nullptr;

    SendsTakenWhole() { active = this; }
    ~SendsTakenWhole() { active = nullptr; }
    SendsTakenWhole(const SendsTakenWhole &) = delete;
    SendsTakenWhole &operator=(const SendsTakenWhole &) = delete;

    void move_on() {
        for (auto &[connection, sends] : waiting)
            while (!sends.empty() && !full.contains(connection)) {
                auto &first = sends.front();
                const auto moved = ::sendto(connection, first.data(), first.size(), flags, nullptr, 0);
                if (moved < 0)
                    break;
                first.erase(0, static_cast<std::size_t>(moved));
                if (first.empty())
                    sends.pop_front();
            }
    }

    bool take(int connection, std::string_view bytes) {
        move_on();
        auto &sends = waiting[connection];
        if (sends.size() > 1)
            return false;
        sends.emplace_back(bytes);
        move_on();
        return true;
    }

    std::size_t keep_full() {
        for (const auto &[connection, sends] : waiting)
            if (sends.size() > 1)
                full.insert(connection);
        return full.size();
    }

    void finish_first_sends() {
        for (const int connection : full) {
            auto &sends = waiting[connection];
            sends[1].insert(0, sends[0]);
            sends.pop_front();
        }
    }
};

}

extern "C" ssize_t send(int connection, const void *bytes, size_t count, int flags) {
    if (SendsTakenWhole::active == nullptr)
        return ::sendto(connection, bytes, count, flags, nullptr, 0);
    SendsTakenWhole::active->flags = flags;
    if (SendsTakenWhole::active->take(connection, {static_cast<const char *>(bytes), count}))
        return static_cast<ssize_t>(count);
    errno = EAGAIN;
    return -1;
}

#endif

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
    std::size_t most_per_step = any_size;

    void step() {
        if (!reads || left || !socket.open())
            return;
        std::array<char, 16 * 1024> chunk{};
        auto got = socket.read(chunk);
        std::size_t taken = 0;
        while (got.outcome == tcp::Outcome::moved) {
            incoming.insert(incoming.end(), chunk.begin(),
                            chunk.begin() + static_cast<std::ptrdiff_t>(got.bytes));
            taken += got.bytes;
            if (taken >= most_per_step)
                break;
            got = socket.read(chunk);
        }
        left = got.outcome == tcp::Outcome::closed || got.outcome == tcp::Outcome::failed;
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

    static constexpr auto longer_than_a_tcp_retry = 300ms;

    void rest() {
        const auto deadline = std::chrono::steady_clock::now() + longer_than_a_tcp_retry;
        while (std::chrono::steady_clock::now() < deadline) {
            poll();
            std::this_thread::sleep_for(1ms);
        }
    }

    bool answers(Guest &guest) {
        constexpr int without_pause = 20, with_pause = 50;
        const auto before = guest.all<PingResp>().size();
        push(guest, PingReq{});
        const auto deadline = std::chrono::steady_clock::now() + longer_than_a_tcp_retry;
        for (int polls = 0; polls < without_pause + with_pause || std::chrono::steady_clock::now() < deadline;
             ++polls) {
            poll();
            if (guest.all<PingResp>().size() > before)
                return true;
            if (polls >= without_pause)
                std::this_thread::sleep_for(1ms);
        }
        return false;
    }

    void push(Guest &guest, const Packet &packet) {
        const auto bytes = encode(packet);
        std::size_t sent = 0;
        until("room for a message", [&] {
            sent += guest.offer(std::span(bytes).subspan(sent));
            return sent == bytes.size();
        });
    }

    std::size_t send_until_held(Guest &sender, const Publish &message) {
        std::size_t sent = 0;
        do {
            REQUIRE(sent < 1000);
            push(sender, message);
            ++sent;
        } while (answers(sender));
        return sent;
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

std::string numbered(std::size_t index, std::size_t size) {
    auto payload = std::to_string(index) + ' ';
    payload.resize(std::max(size, payload.size()), 'x');
    return payload;
}

struct Burst {
    Guest &sender;
    Bytes bytes{};
    std::size_t sent{};

    Burst(Guest &from, const std::string &topic, std::size_t count, std::size_t size) : sender(from) {
        for (std::size_t i = 0; i < count; ++i) {
            const auto more = encode(plain(topic, numbered(i, size)));
            bytes.insert(bytes.end(), more.begin(), more.end());
        }
    }
    void go_on() {
        if (sent < bytes.size())
            sent += sender.offer(std::span(bytes).subspan(sent));
    }
};

std::vector<std::string> numbers(const Guest &guest, std::string_view topic) {
    std::vector<std::string> found;
    for (const auto &message : guest.messages())
        if (message.topic == topic)
            found.push_back(message.payload.substr(0, message.payload.find(' ')));
    return found;
}

std::vector<std::string> numbers_below(std::size_t count) {
    std::vector<std::string> all;
    for (std::size_t i = 0; i < count; ++i)
        all.push_back(std::to_string(i));
    return all;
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
        {.reply_timeout = 25h},
        {.catch_up_time = -1ms},
        {.catch_up_time = 25h}};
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

TEST_CASE("a client that comes with a name the broker gave away takes the name and nothing else") {
    Rig rig;
    auto &unnamed = rig.guest(with_will(""));
    rig.guest("client-1");
    CHECK(rig.broker.identifiers() == Names{"client-2", "client-1"});
    rig.guest("client-2");
    CHECK(rig.broker.identifiers() == Names{"client-3", "client-1", "client-2"});
    rig.settle(unnamed);
    CHECK(rig.broker.dropped() == 0);
    rig.guest("client-1");
    CHECK(rig.broker.identifiers() == Names{"client-3", "client-2", "client-1"});
    CHECK(rig.broker.dropped() == 1);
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
        rig.now += 10ms;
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
    rig.rest();
    rig.now += 4999ms;
    rig.settle(sender);
    CHECK(rig.broker.identifiers() == Names{"slow", "sender"});
    rig.now += 1ms;
    rig.poll();
    CHECK(rig.broker.identifiers() == Names{"slow", "sender"});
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

TEST_CASE("what a client sent before it left counts, also when its successor is already waiting") {
    std::string successor = "mover";
    bool goodbye = true;
    SUBCASE("after a goodbye, under the same identifier") {
    }
    SUBCASE("without a goodbye, under the same identifier") {
        goodbye = false;
    }
    SUBCASE("after a goodbye, in the last free place") {
        successor = "other";
    }
    for (const std::size_t size : {std::size_t{5}, std::size_t{50'000}})
        for (int turn = 0; turn < 3; ++turn) {
            CAPTURE(size);
            CAPTURE(turn);
            Rig rig({.max_clients = 2});
            auto &watcher = rig.listener("watcher");
            auto &first = rig.guest(with_will("mover", true));
            auto &second = rig.visitor();
            rig.settle(turn == 1 ? first : watcher);
            if (turn == 2)
                rig.settle(first);
            std::vector expected{plain("last", std::string(size, 'x'))};
            first.send(expected.front());
            if (goodbye)
                first.send(Disconnect{});
            else
                expected.push_back(plain("will/mover", "gone"));
            first.socket.close();
            second.send(Connect{.client_id = successor});
            rig.until("the answer to the successor", [&] { return !second.packets.empty(); });
            rig.settle(watcher);
            CHECK(second.packets == std::vector<Packet>{ConnAck{}});
            const bool as_expected = watcher.messages() == expected;
            CHECK(as_expected);
            CHECK(rig.broker.identifiers() == Names{"watcher", successor});
        }
}

TEST_CASE("of two waiting connects with one identifier the one that came first is heard first") {
    for (const bool second_has_the_turn : {false, true}) {
        CAPTURE(second_has_the_turn);
        Rig rig;
        auto &watcher = rig.listener("watcher");
        auto &first = rig.visitor();
        auto &second = rig.visitor();
        rig.settle(watcher);
        const auto last = plain("last", std::string(50'000, 'x'));
        auto bytes = encode(with_will("mover", true));
        for (const Packet &packet : {Packet{last}, Packet{Disconnect{}}}) {
            const auto more = encode(packet);
            bytes.insert(bytes.end(), more.begin(), more.end());
        }
        const std::size_t early = second_has_the_turn ? 1 : 0;
        if (early > 0)
            first.write(std::span(bytes).first(early));
        rig.poll();
        first.write(std::span(bytes).subspan(early));
        first.socket.close();
        second.send(Connect{.client_id = "mover"});
        rig.until("the answer to the second", [&] { return !second.packets.empty(); });
        rig.settle(watcher);
        rig.settle(second);
        CHECK(watcher.messages() == std::vector{last});
        CHECK(rig.broker.identifiers() == Names{"watcher", "mover"});
        CHECK(rig.broker.dropped() == 0);
    }
}

TEST_CASE("a client that is still there is taken over without a wait") {
    Rig rig;
    auto &first = rig.guest("mover");
    auto &second = rig.visitor();
    rig.settle(first);
    first.send(PingReq{});
    second.send(Connect{.client_id = "mover"});
    rig.until("the answer to the successor", [&] { return !second.packets.empty(); });
    CHECK(rig.broker.identifiers() == Names{"mover"});
}

TEST_CASE("a client that does not read is taken over without a wait") {
    Rig rig;
    auto &watcher = rig.listener("watcher", "probe");
    auto &sender = rig.guest("sender");
    auto &stuck = rig.listener("mover", "bulk");
    stuck.reads = false;
    for (std::size_t probes = 0; watcher.messages().size() == probes; ++probes) {
        sender.send(plain("bulk", std::string(50'000, 'x')));
        rig.settle(sender);
        stuck.send(plain("probe", ""));
        rig.settle(sender);
        rig.settle(watcher);
    }
    REQUIRE(rig.broker.connected() == 3);
    auto &second = rig.visitor();
    second.send(Connect{.client_id = "mover"});
    for (int i = 0; i < 10; ++i)
        rig.settle(watcher);
    CHECK(second.all<ConnAck>().size() == 1);
    CHECK(rig.broker.identifiers() == Names{"watcher", "sender", "mover"});
}

TEST_CASE("a client that asks a lot and reads is heard out before its successor takes over") {
    Rig rig(
        {.max_packet_bytes = 64 * 1024, .max_backlog_bytes = 128 * 1024, .max_retained_bytes = 64 * 1024});
    auto &watcher = rig.listener("watcher", "last");
    watcher.send(plain("kept", std::string(60'000, 'k'), true));
    rig.settle(watcher);
    auto &first = rig.guest(with_will("mover"));
    auto &second = rig.visitor();
    rig.subscribe(watcher, {{"will/#", Qos::at_most_once}});
    watcher.packets.clear();
    const Subscribe question{1, {{"kept", Qos::at_most_once}}};
    first.send({question, question, question, question, plain("last", "words"), Disconnect{}});
    second.send(Connect{.client_id = "mover"});
    rig.until("the answer to the successor", [&] { return !second.packets.empty(); });
    rig.settle(watcher);
    CHECK(watcher.messages() == std::vector{plain("last", "words")});
    CHECK(rig.broker.identifiers() == Names{"watcher", "mover"});
}

TEST_CASE("a client that never stops sending holds its successor up for half the timeout") {
    Rig rig;
    const auto timeout = BrokerOptions{}.reply_timeout;
    auto &flooding = rig.guest("mover");
    const auto packet = encode(plain("a", ""));
    Bytes flood;
    for (int i = 0; i < 10'000; ++i)
        flood.insert(flood.end(), packet.begin(), packet.end());
    std::size_t sent = 0;
    const auto pour = [&] {
        for (std::size_t bytes = 1; bytes > 0 && !flooding.left; sent += bytes)
            bytes = flooding.offer(std::span(flood).subspan(sent % flood.size()));
    };
    auto &successor = rig.visitor();
    rig.settle(flooding);
    rig.now += timeout - 1ms;
    pour();
    successor.send(Connect{.client_id = "mover"});
    const auto held_up = [&] {
        for (int i = 0; i < 5; ++i) {
            pour();
            rig.poll();
        }
        return successor.packets.empty() && !successor.left;
    };
    CHECK(held_up());
    rig.now += timeout / 2 - 1ms;
    CHECK(held_up());
    rig.now += 1ms;
    rig.until("the answer to the successor", [&] {
        pour();
        return !successor.packets.empty();
    });
    CHECK(successor.packets.front() == Packet{ConnAck{}});
    CHECK(rig.broker.problem() == "mover: another client took over its identifier");
    CHECK(rig.broker.identifiers() == Names{"mover"});
}

TEST_CASE("the will of a client that is taken over goes out before anything its successor says") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto connect = with_will("mover", true);
    connect.will->topic = "status";
    rig.guest(connect);
    auto &second = rig.visitor();
    second.send({connect, plain("status", "online", true)});
    rig.until("both messages", [&] { return watcher.messages().size() >= 2; });
    CHECK(watcher.messages() == std::vector{plain("status", "gone"), plain("status", "online")});
    auto &late = rig.guest("late");
    rig.subscribe(late, {{"status", Qos::at_most_once}});
    rig.settle(late);
    CHECK(late.messages() == std::vector{plain("status", "online", true)});
}

TEST_CASE("a client that says everything at once and is gone is heard, and leaves no will") {
    Rig rig;
    auto &watcher = rig.listener("watcher");
    auto &hasty = rig.visitor();
    hasty.send({with_will("hasty"), plain("a", "1"), plain("a", "2", true), Disconnect{}});
    hasty.socket.close();
    rig.until("both messages", [&] { return watcher.messages().size() >= 2; });
    rig.settle(watcher);
    CHECK(watcher.messages() == std::vector{plain("a", "1"), plain("a", "2")});
    CHECK(rig.broker.identifiers() == Names{"watcher"});
    CHECK(rig.broker.retained() == 1);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a client that is refused leaves no will") {
    Rig rig({.max_clients = 1});
    auto &watcher = rig.listener("watcher");
    auto &refused = rig.visitor();
    refused.send({with_will("refused", true), plain("a", "1", true)});
    rig.until_left(refused);
    refused.socket.close();
    rig.settle(watcher);
    rig.settle(watcher);
    CHECK(refused.packets == std::vector<Packet>{ConnAck{false, ConnectCode::server_unavailable}});
    CHECK(watcher.messages().empty());
    CHECK(rig.broker.retained() == 0);
}

TEST_CASE("a topic that begins with a dollar sign is heard only by a filter that names it") {
    Rig rig;
    auto &all = rig.listener("all", "#");
    auto &level = rig.listener("level", "+/state");
    auto &exact = rig.listener("exact", "$plant/+");
    exact.send({plain("$plant/state", "x", true), plain("b/state", "y", true)});
    rig.until("the other message", [&] { return !all.messages().empty() && !level.messages().empty(); });
    rig.settle(exact);
    CHECK(all.messages() == std::vector{plain("b/state", "y")});
    CHECK(level.messages() == std::vector{plain("b/state", "y")});
    CHECK(exact.messages() == std::vector{plain("$plant/state", "x")});
    auto &late = rig.guest("late");
    rig.subscribe(late, {{"#", Qos::at_most_once}, {"+/state", Qos::at_most_once}});
    rig.settle(late);
    CHECK(late.messages() == std::vector{plain("b/state", "y", true)});
}

TEST_CASE("an unsubscribe names a filter, not the topics it matches, and makes room for another") {
    Rig rig({.max_subscriptions = 2});
    auto &guest = rig.guest("guest");
    const auto granted = std::optional(Qos::at_most_once);
    rig.subscribe(guest, {{"job/#", Qos::at_most_once}, {"a", Qos::at_most_once}});
    guest.packets.clear();
    guest.send({Unsubscribe{8, {"job/1", "job/+", "#"}}, plain("job/1", "still"), Unsubscribe{9, {"a"}},
                Subscribe{10, {{"b", Qos::at_most_once}, {"a", Qos::at_most_once}}}, plain("a", "no"),
                plain("b", "yes")});
    rig.settle(guest);
    CHECK(guest.packets == std::vector<Packet>{UnsubAck{8}, plain("job/1", "still"), UnsubAck{9},
                                               SubAck{10, {granted, std::nullopt}}, plain("b", "yes"),
                                               PingResp{}});
}

TEST_CASE("a program that stood still drops nobody who did their part meanwhile") {
    Rig rig({.max_backlog_bytes = any_size});
    auto &slow = rig.listener("slow", "bulk");
    slow.reads = false;
    auto &sender = rig.guest("sender");
    constexpr std::size_t count = 400;
    for (std::size_t i = 0; i < count; ++i) {
        sender.send(plain("bulk", std::string(50'000, 'x')));
        rig.settle(sender);
    }
    auto &fresh = rig.visitor();
    rig.settle(sender);
    fresh.send(Connect{.client_id = "fresh"});
    slow.reads = true;
    slow.step();
    REQUIRE(slow.messages().size() < count);
    rig.now += 1h;
    rig.until("all messages", [&] { return slow.left || slow.messages().size() >= count; });
    CHECK(slow.messages().size() == count);
    CHECK(rig.broker.identifiers() == Names{"slow", "sender", "fresh"});
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("wills that overflow other backlogs go out once each, and so do the wills of those they drop") {
    Rig rig({.max_backlog_bytes = 128 * 1024, .max_retained_bytes = 0});
    auto &watcher = rig.listener("watcher");
    const std::string large(50'000, 'x');
    for (const std::string name : {"slow-1", "slow-2"}) {
        auto connect = with_will(name);
        connect.will->payload = large;
        auto &slow = rig.guest(connect);
        rig.subscribe(slow, {{"will/#", Qos::at_most_once}});
        slow.reads = false;
    }
    std::size_t lost = 0;
    const auto name_of_slow = [](std::string_view name) { return name.starts_with("slow"); };
    rig.until("both slow clients' ends", [&] {
        if (std::ranges::none_of(rig.broker.identifiers(), name_of_slow))
            return true;
        if (watcher.packets.size() >= lost) {
            auto connect = with_will("lost");
            connect.will->payload = large;
            rig.guest(connect).socket.close();
            ++lost;
        }
        return false;
    });
    rig.until("every will", [&] { return watcher.packets.size() >= lost + 2; });
    rig.settle(watcher);
    const auto heard = watcher.messages();
    CHECK(std::ranges::count(heard, plain("will/lost", large)) == static_cast<std::ptrdiff_t>(lost));
    CHECK(std::ranges::count(heard, plain("will/slow-1", large)) == 1);
    CHECK(std::ranges::count(heard, plain("will/slow-2", large)) == 1);
    CHECK(heard.size() == lost + 2);
    CHECK(rig.broker.dropped() == 2);
}

TEST_CASE("a client that catches up slowly is not dropped for answers it asked for itself") {
    constexpr std::size_t half = 64 * 1024;
    constexpr std::size_t asked = 12;
    Rig rig({.max_packet_bytes = half, .max_backlog_bytes = 2 * half, .max_retained_bytes = half});
    auto &sender = rig.guest("sender");
    const auto kept = plain("a", std::string(half - 7, 'k'), true);
    REQUIRE(encode(kept).size() == half);
    sender.send(kept);
    rig.settle(sender);
    REQUIRE(rig.broker.retained() == 1);

    auto &greedy = rig.listener("greedy", "bulk");
    auto &probe = rig.listener("probe", "probe");
    greedy.reads = false;
    const auto bulk = plain("bulk", std::string(50'000, 'x'));
    std::size_t answers = 0;
    std::size_t probes = 0;
    while (probe.messages().size() == probes) {
        sender.send(bulk);
        rig.settle(sender);
        answers += encode(bulk).size();
        greedy.send(plain("probe", ""));
        ++probes;
        rig.settle(sender);
        rig.settle(probe);
    }
    REQUIRE(rig.broker.connected() == 3);

    std::mt19937 random(845);
    Bytes questions;
    const auto ping = encode(PingReq{});
    for (std::size_t i = 0; i < asked; ++i) {
        const std::size_t pings = random() % (half / 2);
        for (std::size_t n = 0; n < pings; ++n)
            questions.insert(questions.end(), ping.begin(), ping.end());
        const std::size_t filters = 8000 + random() % 8000;
        const auto question = encode(Subscribe{1, std::vector<Subscription>(filters, {"a", Qos{}})});
        questions.insert(questions.end(), question.begin(), question.end());
        answers += 2 * pings + half +
                   encode(SubAck{1, std::vector<std::optional<Qos>>(filters, Qos::at_most_once)}).size();
    }
    std::size_t sent = 0;
    std::size_t read = 0;
    bool left = false;
    rig.until("every answer", [&] {
        if (sent < questions.size())
            sent += greedy.offer(std::span(questions).subspan(sent));
        std::array<char, 16 * 1024> chunk{};
        const auto got = greedy.socket.read(chunk);
        read += got.bytes;
        left = got.outcome == tcp::Outcome::closed || got.outcome == tcp::Outcome::failed;
        return left || read >= answers;
    });
    CHECK_FALSE(left);
    CHECK(read == answers);
    CHECK(rig.broker.problem() == "");
    CHECK(rig.broker.identifiers() == Names{"sender", "greedy", "probe"});
}

TEST_CASE("one packet that names the same filter thousands of times does not hold up the program") {
    Rig rig;
    auto &sender = rig.guest("sender");
    std::string deep;
    for (int i = 0; i < 200; ++i)
        deep += "a/";
    for (int i = 0; i < 1000; ++i) {
        sender.send(plain(deep + std::to_string(i), "1", true));
        if (i % 50 == 0)
            rig.settle(sender);
    }
    rig.settle(sender);
    REQUIRE(rig.broker.retained() == 1000);

    auto &rude = rig.guest("rude");
    rude.send(Subscribe{1, std::vector<Subscription>(2500, {"b", Qos{}})});
    auto longest = std::chrono::steady_clock::duration::zero();
    rig.until("the answer", [&] {
        const auto start = std::chrono::steady_clock::now();
        rig.broker.poll(rig.now);
        longest = std::max(longest, std::chrono::steady_clock::now() - start);
        return !rude.packets.empty();
    });
    CHECK(longest < 1s);
    REQUIRE(rude.all<SubAck>().size() == 1);
    CHECK(rude.all<SubAck>().front().granted.size() == 2500);
}

TEST_CASE("a packet that waits for room costs the other clients no time") {
    constexpr std::size_t limit = 64 * 1024;
    Rig rig({.max_packet_bytes = limit, .max_backlog_bytes = 2 * limit, .max_retained_bytes = limit});
    auto &sender = rig.guest("sender");
    sender.send(plain("kept", std::string(60'000, 'k'), true));
    rig.settle(sender);
    const auto question = encode(Subscribe{2, std::vector<Subscription>(16'000, {"b", Qos::at_most_once})});
    constexpr std::size_t waiting = 2;
    std::array<Bytes, waiting> rounds;
    for (std::size_t i = 0; i < waiting; ++i) {
        const auto own = "own/" + std::to_string(i);
        rig.listener("greedy-" + std::to_string(i), own).reads = false;
        rounds.at(i) = encode(plain(own, std::string(40'000, 'x')));
        rounds.at(i).insert(rounds.at(i).end(), question.begin(), question.end());
    }
    std::array<std::size_t, waiting> sent{};
    for (int still = 0; still < 20; ++still)
        for (std::size_t i = 0; i < waiting; ++i) {
            const auto offered = std::span(rounds.at(i)).subspan(sent.at(i) % rounds.at(i).size());
            const auto taken = rig.guests.at(i + 1)->offer(offered);
            sent.at(i) += taken;
            still = taken > 0 ? 0 : still;
            rig.poll();
        }
    REQUIRE(rig.broker.connected() == waiting + 1);
    const auto message = encode(plain("a", std::string(60'000, 'a')));
    Bytes several;
    for (int i = 0; i < 20; ++i)
        several.insert(several.end(), message.begin(), message.end());
    std::size_t spoken = 0;
    std::vector<std::chrono::steady_clock::duration> spent;
    for (int i = 0; i < 7; ++i) {
        spoken += sender.offer(std::span(several).subspan(spoken % several.size()));
        const auto start = std::chrono::steady_clock::now();
        rig.broker.poll(rig.now);
        spent.push_back(std::chrono::steady_clock::now() - start);
    }
    std::ranges::sort(spent);
    const std::chrono::duration<double, std::milli> median = spent[spent.size() / 2];
    CHECK(median < 250ms);
}

TEST_CASE("a client that reads at once gets every large message") {
    constexpr std::size_t size = 400'000, count = 40, backlog = 2 * 1024 * 1024;
    Rig rig({.max_packet_bytes = 1024 * 1024, .max_backlog_bytes = backlog});
    auto &reader = rig.listener("reader", "bulk");
    auto &sender = rig.guest("sender");
    const auto message = encode(plain("bulk", std::string(size, 'x')));
    for (std::size_t i = 0; i < count; ++i) {
        for (std::size_t sent = 0; sent < message.size() && !reader.left;) {
            sent += sender.offer(std::span(message).subspan(sent));
            if (sent < message.size())
                rig.poll();
        }
    }
    rig.until("every message", [&] { return reader.left || reader.messages().size() >= count; });
    CHECK(reader.messages().size() == count);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a client that reads a little on every poll gets every message of a burst") {
    constexpr std::size_t size = 400'000, count = 40;
    Rig rig({.max_packet_bytes = 1024 * 1024, .max_backlog_bytes = 2 * 1024 * 1024});
    auto &reader = rig.listener("reader", "bulk");
    reader.most_per_step = 64 * 1024;
    auto &sender = rig.guest("sender");
    const auto message = encode(plain("bulk", std::string(size, 'x')));
    for (std::size_t i = 0; i < count; ++i)
        for (std::size_t sent = 0; sent < message.size() && !reader.left;) {
            sent += sender.offer(std::span(message).subspan(sent));
            if (sent < message.size())
                rig.poll();
        }
    rig.until("every message", [&] { return reader.left || reader.messages().size() >= count; });
    CHECK(reader.messages().size() == count);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a backlog is written out before a last will drops a client that keeps up") {
    constexpr std::size_t count = 6;
    Rig rig({.max_backlog_bytes = 128 * 1024, .max_retained_bytes = 0});
    auto &reader = rig.listener("reader");
    const std::string large(50'000, 'x');
    std::vector<Guest *> lost;
    for (std::size_t i = 0; i < count; ++i) {
        auto connect = with_will("lost-" + std::to_string(i));
        connect.will->payload = large;
        lost.push_back(&rig.guest(connect));
    }
    for (auto *guest : lost)
        guest->socket.close();
    rig.until("every will", [&] { return reader.left || reader.messages().size() >= count; });
    CHECK(reader.messages().size() == count);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a receiver that hangs holds its publisher up once, for the time to catch up") {
    Rig rig;
    rig.listener("hung", "bulk").reads = false;
    auto &healthy = rig.listener("healthy", "bulk");
    auto &sender = rig.guest("sender");
    const auto message = plain("bulk", std::string(50'000, 'x'));
    auto sent = rig.send_until_held(sender, message);
    CHECK(rig.broker.dropped() == 0);
    CHECK(healthy.messages().size() == sent - 1);
    for (int i = 0; i < 24; ++i) {
        rig.now += 100ms;
        rig.poll();
    }
    CHECK(rig.broker.identifiers() == Names{"hung", "healthy", "sender"});
    rig.now += 100ms;
    rig.poll();
    CHECK(rig.broker.identifiers() == Names{"healthy", "sender"});
    CHECK(rig.broker.problem() == "hung: it reads too slowly and its backlog is full");
    for (int i = 0; i < 40; ++i, ++sent) {
        sender.send(message);
        REQUIRE(rig.answers(sender));
    }
    rig.until("every message", [&] { return healthy.messages().size() >= sent; });
    CHECK(rig.broker.dropped() == 1);
}

#if !defined(_WIN32)

TEST_CASE("a receiver that hangs has not caught up when its connection takes one more send") {
    for (const std::size_t backlog : {std::size_t{128 * 1024}, BrokerOptions{}.max_backlog_bytes}) {
        CAPTURE(backlog);
        SendsTakenWhole sends;
        Rig rig({.max_packet_bytes = 64 * 1024, .max_backlog_bytes = backlog, .max_retained_bytes = 0});
        rig.listener("hung", "bulk").reads = false;
        auto &sender = rig.guest("sender");
        rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
        REQUIRE(sends.keep_full() == 1);
        sends.finish_first_sends();
        CHECK_FALSE(rig.answers(sender));
        for (int i = 0; i < 25; ++i) {
            CHECK(rig.broker.identifiers() == Names{"hung", "sender"});
            rig.now += 100ms;
            rig.poll();
        }
        CHECK(rig.broker.identifiers() == Names{"sender"});
        CHECK(rig.answers(sender));
    }
}

#endif

TEST_CASE("while one receiver hangs, everyone but its publisher goes on") {
    Rig rig({.max_clients = 5});
    rig.listener("hung", "bulk").reads = false;
    auto &healthy = rig.listener("healthy");
    auto &held_up = rig.guest("held up");
    rig.send_until_held(held_up, plain("bulk", std::string(50'000, 'x')));
    const auto before = healthy.messages().size();
    auto &other = rig.guest("other");
    for (int i = 0; i < 100; ++i) {
        other.send(plain("news", std::to_string(i)));
        REQUIRE(rig.answers(other));
    }
    rig.settle(healthy);
    CHECK(healthy.messages().size() == before + 100);
    auto &newcomer = rig.listener("newcomer", "news");
    other.send(plain("news", "last"));
    rig.until("news for a newcomer", [&] { return !newcomer.messages().empty(); });
    CHECK(rig.broker.dropped() == 0);
    CHECK(rig.broker.connected() == 5);
}

TEST_CASE("receivers that hang at the same time cost a publisher the time to catch up only once") {
    constexpr std::size_t mega = 1024 * 1024;
    Rig rig({.max_packet_bytes = 4 * mega, .max_backlog_bytes = 16 * mega});
    rig.listener("hung-1", "one").reads = false;
    rig.listener("hung-2", "two").reads = false;
    auto &first = rig.guest("first");
    auto &second = rig.guest("second");
    const std::string large(mega / 2, 'x');
    rig.send_until_held(first, plain("one", large));
    rig.send_until_held(second, plain("two", large));
    rig.push(first, plain("two", large));
    rig.push(second, plain("one", large));
    REQUIRE_FALSE(rig.answers(first));
    REQUIRE_FALSE(rig.answers(second));
    for (int i = 0; i < 25; ++i) {
        CHECK(rig.broker.connected() == 4);
        rig.now += 100ms;
        rig.poll();
    }
    CHECK(rig.answers(first));
    CHECK(rig.answers(second));
    CHECK(rig.broker.identifiers() == Names{"first", "second"});
}

#if !defined(_WIN32)

TEST_CASE("the time to catch up of a receiver that hangs runs before a publisher waits for it") {
    constexpr std::size_t mega = 1024 * 1024;
    constexpr std::size_t fit_in_a_backlog = 31;
    SendsTakenWhole sends;
    Rig rig({.max_packet_bytes = 8 * mega, .max_backlog_bytes = 16 * mega});
    rig.listener("hung-1", "one").reads = false;
    rig.listener("hung-2", "two").reads = false;
    auto &sender = rig.guest("sender");
    const std::string large(mega / 2, 'x');
    rig.send_until_held(sender, plain("one", large));
    auto &other = rig.guest("other");
    for (std::size_t i = 0; i < fit_in_a_backlog; ++i) {
        rig.push(other, plain("two", large));
        REQUIRE(rig.answers(other));
    }
    rig.push(sender, plain("two", std::string(8 * mega - 100, 'x')));
    REQUIRE_FALSE(rig.answers(sender));
    REQUIRE(sends.keep_full() == 2);
    for (int i = 0; i < 25; ++i) {
        CHECK(rig.broker.connected() == 4);
        rig.now += 100ms;
        rig.poll();
    }
    CHECK(rig.answers(sender));
    CHECK(rig.broker.identifiers() == Names{"sender", "other"});
}

#endif

TEST_CASE("a receiver that comes back in time gets everything, also after the program stood still") {
    Rig rig;
    auto &pausing = rig.listener("pausing", "bulk");
    pausing.reads = false;
    auto &sender = rig.guest("sender");
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    pausing.reads = true;
    rig.now += 1h;
    rig.poll();
    CHECK(rig.broker.connected() == 2);
    rig.until("every message", [&] { return pausing.left || pausing.messages().size() >= sent; });
    CHECK(pausing.messages().size() == sent);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("each time a receiver falls behind it gets the whole time to catch up") {
    Rig rig;
    auto &pausing = rig.listener("pausing", "bulk");
    auto &sender = rig.guest("sender");
    std::size_t sent = 0;
    for (int round = 0; round < 2; ++round) {
        pausing.reads = false;
        sent += rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
        for (int i = 0; i < 20; ++i) {
            rig.now += 100ms;
            rig.poll();
        }
        pausing.reads = true;
        rig.until("every message", [&] { return pausing.left || pausing.messages().size() >= sent; });
        REQUIRE_FALSE(pausing.left);
    }
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a receiver that reads, but less than its publisher sends for too long, is dropped") {
    Rig rig;
    auto &slow = rig.listener("slow", "bulk");
    slow.most_per_step = 16 * 1024;
    auto &sender = rig.guest("sender");
    const auto message = encode(plain("bulk", std::string(50'000, 'x')));
    std::size_t sent = 0;
    rig.until("the end of the slow client", [&] {
        sent += sender.offer(std::span(message).subspan(sent % message.size()));
        rig.now += 100ms;
        return slow.left;
    });
    CHECK(slow.messages().size() > 1);
    CHECK(rig.broker.identifiers() == Names{"sender"});
    CHECK(rig.broker.problem() == "slow: it reads too slowly and its backlog is full");
}

TEST_CASE("a receiver that leaves holds nobody up any longer, also when it is held up itself") {
    Rig rig;
    const std::string large(50'000, 'x');
    rig.listener("hung", "one").reads = false;
    auto &leaving = rig.listener("leaving", "two");
    leaving.reads = false;
    auto &first = rig.guest("first");
    auto &second = rig.guest("second");
    rig.send_until_held(first, plain("one", large));
    rig.send_until_held(second, plain("two", large));
    leaving.send(plain("one", large));
    leaving.socket.close();
    CHECK(rig.answers(second));
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a message that is held up is not lost when its sender is silent meanwhile") {
    Rig rig;
    auto &pausing = rig.listener("pausing", "bulk");
    pausing.reads = false;
    auto &sender = rig.guest(Connect{.client_id = "sender", .keep_alive_seconds = 1});
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    for (int i = 0; i < 20; ++i) {
        rig.now += 100ms;
        rig.poll();
    }
    CHECK(rig.broker.identifiers() == Names{"pausing", "sender"});
    pausing.reads = true;
    rig.until("every message", [&] { return pausing.left || pausing.messages().size() >= sent; });
    CHECK(pausing.messages().size() == sent);
}

TEST_CASE("the time a publisher is held up does not count as silence afterwards either") {
    Rig rig;
    auto &pausing = rig.listener("pausing", "bulk");
    pausing.reads = false;
    auto &sender = rig.guest(Connect{.client_id = "sender", .keep_alive_seconds = 1});
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    for (int i = 0; i < 20; ++i) {
        rig.now += 100ms;
        rig.poll();
    }
    pausing.reads = true;
    sender.reads = false;
    rig.until("every message", [&] { return pausing.left || pausing.messages().size() >= sent; });
    rig.now += 1400ms;
    rig.rest();
    CHECK(rig.broker.identifiers() == Names{"pausing", "sender"});
    rig.now += 200ms;
    rig.rest();
    CHECK(rig.broker.identifiers() == Names{"pausing"});
}

TEST_CASE("a successor that stops waiting loses none of the messages that were held up") {
    Rig rig({.catch_up_time = 1min});
    rig.listener("hung", "bulk").reads = false;
    auto &healthy = rig.listener("healthy");
    auto &sender = rig.guest(with_will("sender"));
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    sender.send(plain("news", "last"));
    auto &successor = rig.visitor();
    successor.send(Connect{.client_id = "sender"});
    rig.rest();
    CHECK(successor.packets.empty());
    rig.now += BrokerOptions{}.reply_timeout / 2;
    rig.until("the answer to the successor", [&] { return !successor.packets.empty(); });
    CHECK(successor.packets.front() == Packet{ConnAck{}});
    rig.settle(healthy);
    const auto heard = healthy.messages();
    REQUIRE(heard.size() == sent + 2);
    CHECK(heard[sent] == plain("news", "last"));
    CHECK(heard[sent + 1] == plain("will/sender", "gone"));
}

TEST_CASE("a goodbye behind a message that was held up counts, also when a successor stops waiting") {
    Rig rig({.catch_up_time = 1min});
    rig.listener("hung", "bulk").reads = false;
    auto &healthy = rig.listener("healthy");
    auto &sender = rig.guest(with_will("sender"));
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    sender.send(Disconnect{});
    auto &successor = rig.visitor();
    successor.send(Connect{.client_id = "sender"});
    rig.rest();
    rig.now += BrokerOptions{}.reply_timeout / 2;
    rig.until("the answer to the successor", [&] { return !successor.packets.empty(); });
    rig.settle(healthy);
    CHECK(healthy.messages().size() == sent);
    CHECK_FALSE(rig.broker.problem().starts_with("sender"));
}

TEST_CASE("a large backlog and few polls do not make a client that reads at once too slow") {
    constexpr std::size_t mega = 1024 * 1024;
    Rig rig({.max_packet_bytes = mega, .max_backlog_bytes = 6 * mega, .catch_up_time = 1s});
    auto &reader = rig.listener("reader", "bulk");
    reader.reads = false;
    auto &sender = rig.guest("sender");
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(100'000, 'x')));
    reader.reads = true;
    rig.until("every message", [&] {
        rig.now += 100ms;
        for (int i = 0; i < 5; ++i) {
            std::this_thread::sleep_for(1ms);
            reader.step();
        }
        return reader.left || reader.messages().size() >= sent;
    });
    CHECK(reader.messages().size() == sent);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("without time to catch up a full backlog drops its receiver at once") {
    Rig rig({.catch_up_time = 0ms});
    rig.listener("hung", "bulk").reads = false;
    auto &sender = rig.guest("sender");
    const auto message = plain("bulk", std::string(50'000, 'x'));
    for (int i = 0; i < 1000 && rig.broker.connected() == 2; ++i) {
        sender.send(message);
        REQUIRE(rig.answers(sender));
    }
    CHECK(rig.broker.identifiers() == Names{"sender"});
    CHECK(rig.broker.problem() == "hung: it reads too slowly and its backlog is full");
}

TEST_CASE("a publisher that is held up leaves nothing unsaid when it goes or is replaced") {
    for (const bool replaced : {false, true}) {
        CAPTURE(replaced);
        Rig rig;
        rig.listener("hung", "bulk").reads = false;
        auto &healthy = rig.listener("healthy");
        auto &sender = rig.guest(with_will("sender", false, 1));
        const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
        sender.send({plain("news", "last"), Disconnect{}});
        if (replaced)
            rig.visitor().send(Connect{.client_id = "sender"});
        sender.socket.finish_writing();
        for (int i = 0; i < 25; ++i) {
            rig.now += 100ms;
            rig.poll();
        }
        rig.settle(healthy);
        const auto heard = healthy.messages();
        CHECK(heard.size() == sent + 1);
        CHECK(heard.back() == plain("news", "last"));
        CHECK(rig.broker.dropped() == 1);
    }
}

TEST_CASE("a burst may take far longer than the time to catch up when its reader keeps reading") {
    constexpr std::size_t count = 40;
    Rig rig({.max_packet_bytes = 1024 * 1024, .max_backlog_bytes = 2 * 1024 * 1024});
    auto &reader = rig.listener("reader", "bulk");
    reader.most_per_step = 16 * 1024;
    Burst burst(rig.guest("sender"), "bulk", count, 400'000);
    const auto start = rig.now;
    rig.until("the whole burst", [&] {
        burst.go_on();
        rig.now += 5ms;
        return reader.left || reader.messages().size() >= count;
    });
    CHECK(rig.now - start > BrokerOptions{}.catch_up_time);
    CHECK(numbers(reader, "bulk") == numbers_below(count));
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("the largest messages reach a slow reader when the backlog has room for only two") {
    constexpr std::size_t count = 200, largest = 64 * 1024;
    Rig rig({.max_packet_bytes = largest, .max_backlog_bytes = 2 * largest, .max_retained_bytes = 0});
    auto &reader = rig.listener("reader", "bulk");
    reader.most_per_step = 16 * 1024;
    Burst burst(rig.guest("sender"), "bulk", count, largest - 10);
    REQUIRE(burst.bytes.size() == count * largest);
    rig.until("the whole burst", [&] {
        burst.go_on();
        rig.now += 5ms;
        return reader.left || reader.messages().size() >= count;
    });
    CHECK(numbers(reader, "bulk") == numbers_below(count));
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("two clients that send each other a burst both get all of it in order") {
    constexpr std::size_t count = 200;
    Rig rig;
    auto &left = rig.listener("left", "to/left");
    auto &right = rig.listener("right", "to/right");
    left.most_per_step = right.most_per_step = 16 * 1024;
    Burst to_right(left, "to/right", count, 50'000);
    Burst to_left(right, "to/left", count, 50'000);
    rig.until("both bursts", [&] {
        to_right.go_on();
        to_left.go_on();
        rig.now += 5ms;
        return left.left || right.left ||
               (left.messages().size() >= count && right.messages().size() >= count);
    });
    CHECK(numbers(left, "to/left") == numbers_below(count));
    CHECK(numbers(right, "to/right") == numbers_below(count));
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("messages that waited are passed on once, in order, and confirmed once") {
    constexpr std::uint16_t count = 10;
    Rig rig;
    auto &pausing = rig.listener("pausing");
    pausing.reads = false;
    auto &healthy = rig.listener("healthy");
    auto &first = rig.guest("first");
    auto &second = rig.guest("second");
    rig.send_until_held(first, plain("filler", std::string(50'000, 'x')));
    std::vector<PubAck> confirmations;
    for (std::uint16_t i = 0; i < count; ++i) {
        const auto id = static_cast<std::uint16_t>(i + 1);
        first.send(Publish{"first", numbered(i, 100), Qos::at_least_once, false, false, id});
        second.send(Publish{"second", numbered(i, 100), Qos::at_least_once, false, false, id});
        confirmations.push_back(PubAck{id});
    }
    for (int i = 0; i < 10; ++i) {
        rig.now += 100ms;
        rig.poll();
    }
    CHECK(first.all<PubAck>().empty());
    CHECK(numbers(healthy, "first").empty());
    pausing.reads = true;
    rig.until("every message", [&] {
        return pausing.left ||
               (numbers(pausing, "first").size() >= count && numbers(pausing, "second").size() >= count);
    });
    for (auto *guest : {&first, &second, &healthy})
        rig.settle(*guest);
    for (const auto *receiver : {&pausing, &healthy})
        for (const auto *topic : {"first", "second"})
            CHECK(numbers(*receiver, topic) == numbers_below(count));
    CHECK(first.all<PubAck>() == confirmations);
    CHECK(second.all<PubAck>() == confirmations);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a publisher that is held up and shows that it is there outlives its keep-alive") {
    Rig rig;
    auto &pausing = rig.listener("pausing", "bulk");
    pausing.reads = false;
    auto &sender = rig.guest(with_will("sender", false, 1));
    const auto sent = rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    const auto answered = sender.all<PingResp>().size();
    for (int i = 0; i < 4; ++i) {
        sender.send(PingReq{});
        for (int step = 0; step < 5; ++step) {
            rig.now += 100ms;
            rig.poll();
        }
    }
    CHECK(rig.broker.identifiers() == Names{"pausing", "sender"});
    CHECK(sender.all<PingResp>().size() == answered);
    pausing.reads = true;
    rig.until("every message", [&] { return pausing.left || pausing.messages().size() >= sent; });
    rig.settle(sender);
    CHECK(sender.all<PingResp>().size() == answered + 6);
    CHECK(rig.broker.dropped() == 0);
}

TEST_CASE("a host chooses how long a receiver may take to catch up") {
    Rig rig({.catch_up_time = 500ms});
    rig.listener("hung", "bulk").reads = false;
    auto &sender = rig.guest("sender");
    rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    for (int i = 0; i < 9; ++i) {
        rig.now += 50ms;
        rig.poll();
    }
    CHECK(rig.broker.identifiers() == Names{"hung", "sender"});
    rig.now += 50ms;
    rig.poll();
    CHECK(rig.broker.identifiers() == Names{"sender"});
    CHECK(rig.answers(sender));
}

TEST_CASE(
    "a receiver that takes nothing in is dropped after the reply timeout, however long it may catch up") {
    constexpr auto reply_timeout = 1s;
    Rig rig({.reply_timeout = reply_timeout, .catch_up_time = 1min});
    rig.listener("hung", "bulk").reads = false;
    auto &sender = rig.guest("sender");
    rig.send_until_held(sender, plain("bulk", std::string(50'000, 'x')));
    const auto start = rig.now;
    while (rig.broker.connected() == 2 && rig.now - start < 1min) {
        rig.now += 100ms;
        rig.poll();
    }
    CHECK(rig.now - start >= reply_timeout);
    CHECK(rig.now - start < 3 * reply_timeout);
    CHECK(rig.broker.identifiers() == Names{"sender"});
    CHECK(rig.broker.problem() == "hung: it stopped reading");
    CHECK(rig.answers(sender));
}

TEST_CASE("the largest question is answered when the store of kept messages is full") {
    constexpr std::size_t limit = 64 * 1024;
    Rig rig({.max_packet_bytes = limit, .max_backlog_bytes = 2 * limit, .max_retained_bytes = limit});
    const auto filled = [&](auto packet, std::string &text) {
        text.append(limit - encode(packet(text)).size(), 'k');
        REQUIRE(encode(packet(text)).size() == limit);
        return packet(text);
    };
    auto &guest = rig.guest("guest");
    std::string payload(limit / 2, 'k'), filter(limit / 2, 'k');
    guest.send(filled([](const std::string &text) { return plain("kept", text, true); }, payload));
    rig.settle(guest);
    REQUIRE(rig.broker.retained() == 1);
    guest.send(filled(
        [](const std::string &text) {
            return Subscribe{1, {{"kept", Qos::at_most_once}, {text, Qos::at_most_once}}};
        },
        filter));
    rig.until("the kept message", [&] { return !guest.messages().empty(); });
    CHECK(guest.all<SubAck>().size() == 1);
    CHECK(guest.messages().front().payload == payload);
}

TEST_CASE("a client that must wait and is refused hears why, and keeps the time to leave") {
    Rig rig({.max_clients = 1});
    const auto timeout = BrokerOptions{}.reply_timeout;
    auto &flooding = rig.guest("first");
    const auto packet = encode(plain("a", ""));
    Bytes flood;
    for (int i = 0; i < 10'000; ++i)
        flood.insert(flood.end(), packet.begin(), packet.end());
    std::size_t sent = 0;
    const auto pour = [&] {
        for (std::size_t bytes = 1; bytes > 0; sent += bytes)
            bytes = flooding.offer(std::span(flood).subspan(sent % flood.size()));
    };
    auto &second = rig.visitor();
    rig.settle(flooding);
    rig.now += timeout - 1ms;
    pour();
    second.send(Connect{.client_id = "second"});
    for (int i = 0; i < 5; ++i) {
        pour();
        rig.poll();
    }
    CHECK(second.packets.empty());
    rig.now += timeout / 2;
    rig.until("the refusal", [&] {
        pour();
        return !second.packets.empty();
    });
    CHECK(second.packets.front() == Packet{ConnAck{false, ConnectCode::server_unavailable}});
    for (int i = 0; i < 5; ++i) {
        rig.poll();
        CHECK(second.offer(packet) == packet.size());
    }
    CHECK(rig.broker.identifiers() == Names{"first"});
}

TEST_CASE("a program that stood still keeps its own client, whichever of the two it polls first") {
    for (const bool broker_first : {true, false}) {
        CAPTURE(broker_first);
        Broker broker(on_a_free_port());
        ClientOptions options;
        options.port = broker.port();
        options.client_id = "own";
        options.keep_alive = 15s;
        Client client(options);
        Time now{};
        const auto turn = [&] {
            if (broker_first)
                broker.poll(now);
            client.poll(now);
            if (!broker_first)
                broker.poll(now);
        };
        const auto deadline = std::chrono::steady_clock::now() + 20s;
        while (!client.connected() && std::chrono::steady_clock::now() < deadline)
            turn();
        REQUIRE(client.connected());
        now += 23s;
        for (int i = 0; i < 50; ++i) {
            now += 10ms;
            turn();
        }
        CHECK(broker.dropped() == 0);
        CHECK(broker.identifiers() == Names{"own"});
        CHECK(client.connections() == 1);
    }
}

TEST_CASE("a newcomer that could not speak while the program stood still is not dropped for it") {
    Rig rig;
    auto &fresh = rig.visitor();
    rig.now += 1h;
    rig.poll();
    fresh.send(Connect{.client_id = "fresh"});
    rig.until("the answer", [&] { return fresh.left || !fresh.packets.empty(); });
    CHECK(rig.broker.identifiers() == Names{"fresh"});
}

TEST_CASE("clients that say nothing are dropped in time while others keep the broker busy") {
    Rig rig;
    for (int i = 0; i < 8; ++i)
        rig.listener("listener-" + std::to_string(i), "a");
    std::array<Guest *, 2> senders{&rig.guest("sender-0"), &rig.guest("sender-1")};
    rig.guest(Connect{.client_id = "silent", .keep_alive_seconds = 2});
    for (std::size_t i = 0; i < Broker::max_greeting; ++i)
        rig.visitor();
    const auto message = encode(plain("a", ""));
    Bytes flood;
    for (int i = 0; i < 10'000; ++i)
        flood.insert(flood.end(), message.begin(), message.end());
    std::array<std::size_t, senders.size()> sent{};
    const auto busy_for = [&](std::chrono::milliseconds time) {
        for (const auto end = rig.now + time; rig.now < end; rig.now += 200ms) {
            for (std::size_t i = 0; i < senders.size(); ++i)
                for (std::size_t bytes = 1; bytes > 0; sent.at(i) += bytes)
                    bytes = senders.at(i)->offer(std::span(flood).subspan(sent.at(i) % flood.size()));
            rig.poll();
        }
    };
    busy_for(2800ms);
    CHECK(rig.broker.connected() == 11);
    CHECK(rig.broker.dropped() == 0);
    busy_for(4s);
    CHECK(rig.broker.connected() == 10);
    CHECK(rig.broker.dropped() == 1 + Broker::max_greeting);
}

TEST_CASE("only this computer's own address reaches the broker") {
    Rig rig;
    const auto other = tcp::Socket::connect(*tcp::ipv4_address("127.0.0.2"), rig.broker.port());
    if (!other.open())
        return;
    auto answer = tcp::Attempt::pending;
    rig.until("an answer", [&] { return (answer = other.attempt()) != tcp::Attempt::pending; });
    CHECK(answer == tcp::Attempt::failed);
}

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
