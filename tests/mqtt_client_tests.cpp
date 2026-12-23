#include <kinetra/network/detail/tcp.h>
#include <kinetra/network/mqtt_client.h>
#include <kinetra/network/mqtt_packet.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

using namespace std::chrono_literals;
using namespace kinetra::mqtt;

#if defined(__EMSCRIPTEN__)

TEST_CASE("the client says on the web that it is not available") {
    CHECK_THROWS_AS(Client{ClientOptions{}}, std::runtime_error);
}

#else

namespace {

namespace tcp = kinetra::tcp;
using Bytes = std::vector<std::uint8_t>;
using Time = Messenger::Time;

constexpr std::size_t any_size = 64 * 1024 * 1024;

struct Peer {
    tcp::Library library{};
    tcp::Socket listener = tcp::Socket::listen(0, 4);
    std::uint16_t port = listener.port();
    tcp::Socket client{};
    Bytes incoming{};
    std::vector<Packet> packets{};
    int accepted = 0;
    bool client_left = false;
    bool reads = true;

    void step() {
        if (!client.open() && listener.open()) {
            client = listener.accept();
            if (!client.open())
                return;
            ++accepted;
            client_left = false;
            incoming.clear();
        }
        if (reads && client.open())
            read();
    }

    void read() {
        std::array<char, 4096> chunk{};
        auto got = client.read(chunk);
        for (; got.outcome == tcp::Outcome::moved; got = client.read(chunk))
            incoming.insert(incoming.end(), chunk.begin(),
                            chunk.begin() + static_cast<std::ptrdiff_t>(got.bytes));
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
        if (got.outcome != tcp::Outcome::would_block)
            leave();
    }

    void leave() {
        client.close();
        client_left = true;
    }

    std::size_t write(std::span<const std::uint8_t> bytes) const {
        const auto sent = client.write({reinterpret_cast<const char *>(bytes.data()), bytes.size()});
        REQUIRE((sent.outcome == tcp::Outcome::moved || sent.outcome == tcp::Outcome::would_block));
        return sent.bytes;
    }

    void send(const Packet &packet) const {
        const auto bytes = encode(packet);
        REQUIRE(write(bytes) == bytes.size());
    }

    template <typename Kind> std::vector<Kind> all() const {
        std::vector<Kind> found;
        for (const auto &packet : packets)
            if (const auto *held = std::get_if<Kind>(&packet))
                found.push_back(*held);
        return found;
    }
};

struct Rig {
    Peer peer{};
    ClientOptions options{};
    std::unique_ptr<Client> client{};
    std::vector<Message> arrived{};
    Time now{};

    explicit Rig(const std::function<void(ClientOptions &)> &change = {}) {
        options.port = peer.port;
        options.client_id = "tester";
        if (change)
            change(options);
        client = std::make_unique<Client>(options);
    }

    void poll() {
        for (auto &message : client->poll(now))
            arrived.push_back(std::move(message));
    }

    void until(std::string_view what, const std::function<bool()> &done) {
        const auto deadline = std::chrono::steady_clock::now() + 20s;
        while (!done()) {
            REQUIRE_MESSAGE(std::chrono::steady_clock::now() < deadline, "waited in vain for: ", what);
            poll();
            peer.step();
        }
    }

    void greet() {
        const auto before = client->connections();
        const auto greetings = peer.all<Connect>().size();
        until("a connect", [&] { return peer.all<Connect>().size() > greetings; });
        peer.send(ConnAck{});
        until("a connection", [&] { return client->connections() > before; });
    }

    void until_lost() {
        until("a lost connection", [&] { return client->state() == ClientState::waiting; });
    }

    void until_closed() {
        until("the end of the client", [&] { return client->state() == ClientState::closed; });
    }
};

#if defined(__linux__)
std::size_t unread_bytes_of_client(std::uint16_t broker_port) {
    std::ifstream table("/proc/net/tcp");
    std::string line;
    while (std::getline(table, line)) {
        std::istringstream fields(line);
        std::string row, local, remote, state, queues;
        fields >> row >> local >> remote >> state >> queues;
        const auto colon = remote.find(':');
        const auto split = queues.find(':');
        if (colon != std::string::npos && split != std::string::npos && state == "01" &&
            std::stoul(remote.substr(colon + 1), nullptr, 16) == broker_port)
            return std::stoul(queues.substr(split + 1), nullptr, 16);
    }
    return 0;
}
#endif

}

TEST_CASE("the client opens with the connect packet its options describe") {
    const Will will{"plant/status", "gone", Qos::at_most_once, true};
    for (const auto *host : {"localhost", "127.0.0.1"}) {
        CAPTURE(host);
        Rig rig([&](ClientOptions &options) {
            options.host = host;
            options.will = will;
            options.keep_alive = 40s;
        });
        CHECK(rig.client->state() == ClientState::waiting);
        rig.until("a connect", [&] { return !rig.peer.packets.empty(); });
        const Connect expected{"tester", true, 40, will, {}, {}};
        CHECK(rig.peer.all<Connect>() == std::vector{expected});
        CHECK(rig.client->state() == ClientState::connecting);
        CHECK_FALSE(rig.client->connected());
        rig.peer.send(ConnAck{});
        rig.until("a connection", [&] { return rig.client->connected(); });
        CHECK(rig.client->state() == ClientState::connected);
        CHECK(rig.client->connections() == 1);
        CHECK(rig.client->problem().empty());
    }
}

TEST_CASE("published messages arrive whole, in order and with QoS 0") {
    Rig rig;
    rig.greet();
    std::vector<Publish> expected;
    for (int i = 0; i < 200; ++i) {
        const Message message{"plant/" + std::to_string(i), std::string(static_cast<std::size_t>(i), 'x'),
                              i % 2 == 0};
        CHECK(rig.client->publish(message));
        expected.push_back({message.topic, message.payload, Qos::at_most_once, message.retain, false, 0});
    }
    rig.until("all messages", [&] { return rig.peer.all<Publish>().size() >= expected.size(); });
    CHECK(rig.peer.all<Publish>() == expected);
    CHECK(rig.client->backlog_bytes() == 0);
}

TEST_CASE("a packet that comes byte by byte is one message once its last byte is there") {
    Rig rig;
    rig.greet();
    const auto bytes = encode(Publish{.topic = "a/b", .payload = "half and half", .retain = true});
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        CHECK(rig.arrived.empty());
        CHECK(rig.peer.write(std::span(bytes).subspan(i, 1)) == 1);
        rig.poll();
    }
    rig.until("the message", [&] { return !rig.arrived.empty(); });
    CHECK(rig.arrived == std::vector<Message>{{"a/b", "half and half", true}});
    CHECK(rig.client->connected());
}

TEST_CASE("a subscription goes out before a message that is published after it") {
    Rig rig;
    rig.greet();
    rig.client->subscribe("job/+/bid/+");
    rig.client->publish({"job/1/bid/2", "", false});
    rig.until("the message", [&] { return !rig.peer.all<Publish>().empty(); });
    REQUIRE(rig.peer.packets.size() == 3);
    const auto *asked = std::get_if<Subscribe>(&rig.peer.packets[1]);
    REQUIRE(asked);
    CHECK(asked->packet_id != 0);
    CHECK(asked->subscriptions == std::vector<Subscription>{{"job/+/bid/+", Qos::at_most_once}});
}

TEST_CASE("the client subscribes again after a reconnect to what is still wanted") {
    Rig rig;
    rig.client->subscribe("before");
    rig.client->subscribe("gone");
    rig.greet();
    rig.client->subscribe("later");
    rig.client->subscribe("later");
    rig.client->unsubscribe("gone");
    rig.client->unsubscribe("never asked");
    rig.until("the unsubscribe", [&] { return !rig.peer.all<Unsubscribe>().empty(); });
    CHECK(rig.peer.all<Unsubscribe>().front().filters == std::vector<std::string>{"gone"});
    rig.until("two subscribes", [&] { return rig.peer.all<Subscribe>().size() >= 2; });
    CHECK(rig.peer.all<Subscribe>().size() == 2);

    rig.peer.leave();
    rig.until_lost();
    CHECK(rig.client->problem() == "the broker closed the connection");
    rig.client->unsubscribe("before");
    rig.client->subscribe("offline");
    rig.peer.packets.clear();
    rig.now += rig.options.first_pause;
    rig.greet();
    CHECK(rig.client->connections() == 2);
    CHECK(rig.client->problem().empty());
    rig.until("the subscribe", [&] { return !rig.peer.all<Subscribe>().empty(); });
    CHECK(rig.peer.all<Subscribe>().front().subscriptions ==
          std::vector<Subscription>{{"later", Qos::at_most_once}, {"offline", Qos::at_most_once}});
}

TEST_CASE("a refused subscription is named and the connection stays") {
    Rig rig;
    rig.greet();
    rig.client->subscribe("open");
    rig.until("the first", [&] { return rig.peer.all<Subscribe>().size() == 1; });
    rig.client->subscribe("secret");
    rig.until("the second", [&] { return rig.peer.all<Subscribe>().size() == 2; });
    const auto asked = rig.peer.all<Subscribe>();
    rig.peer.send(SubAck{asked[1].packet_id, {std::nullopt}});
    rig.peer.send(SubAck{asked[0].packet_id, {Qos::at_most_once}});
    rig.peer.send(Publish{.topic = "open", .payload = "x"});
    rig.until("the message", [&] { return !rig.arrived.empty(); });
    CHECK(rig.client->problem() == "the broker refused the subscription to secret");
    CHECK(rig.client->connected());
}

TEST_CASE("a quiet connection is kept alive with a ping, and lost when no answer comes") {
    Rig rig;
    rig.greet();
    rig.now += rig.options.keep_alive - 1ms;
    rig.poll();
    CHECK(rig.client->backlog_bytes() == 0);
    rig.peer.step();
    CHECK(rig.peer.all<PingReq>().empty());

    rig.now += 1ms;
    rig.until("a ping", [&] { return rig.peer.all<PingReq>().size() == 1; });
    rig.peer.send(PingResp{});
    rig.peer.send(Publish{.topic = "after", .payload = "ping"});
    rig.until("the answer", [&] { return !rig.arrived.empty(); });
    rig.now += rig.options.reply_timeout;
    rig.poll();
    CHECK(rig.client->connected());

    rig.now += rig.options.keep_alive;
    rig.until("a second ping", [&] { return rig.peer.all<PingReq>().size() == 2; });
    rig.now += rig.options.reply_timeout - 1ms;
    rig.poll();
    CHECK(rig.client->connected());
    rig.now += 1ms;
    rig.poll();
    CHECK(rig.client->state() == ClientState::waiting);
    CHECK(rig.client->problem() == "the broker stopped answering");
}

TEST_CASE("a client that keeps publishing still finds out that the broker is silent") {
    Rig rig;
    rig.greet();
    const auto start = rig.now;
    while (rig.client->connected() && rig.now < start + 60s) {
        rig.client->publish({"tick", "x", false});
        rig.now += 1s;
        rig.poll();
        rig.peer.step();
    }
    CHECK(rig.now - start == rig.options.keep_alive + rig.options.reply_timeout);
}

TEST_CASE("a ping is not repeated while its answer may still come, and a late answer counts") {
    Rig rig([](ClientOptions &options) {
        options.keep_alive = 60s;
        options.reply_timeout = 1h;
    });
    rig.greet();
    rig.now += rig.options.keep_alive;
    rig.until("a ping", [&] { return rig.peer.all<PingReq>().size() == 1; });
    for (int i = 0; i < 3; ++i) {
        rig.now += rig.options.keep_alive;
        rig.poll();
    }
    REQUIRE(rig.client->publish({"still", "here", false}));
    rig.until("a message after the silence", [&] { return !rig.peer.all<Publish>().empty(); });
    CHECK(rig.peer.all<PingReq>().size() == 1);

    rig.peer.send(PingResp{});
    rig.peer.send(Publish{.topic = "after", .payload = "ping"});
    rig.until("the answer", [&] { return !rig.arrived.empty(); });
    rig.now += rig.options.keep_alive;
    rig.until("a second ping", [&] { return rig.peer.all<PingReq>().size() == 2; });
    CHECK(rig.client->connections() == 1);
}

#if defined(__linux__)
TEST_CASE("an answer that waited while the program stood still counts") {
    Rig rig;
    rig.greet();
    rig.now += rig.options.keep_alive;
    rig.until("a ping", [&] { return rig.peer.all<PingReq>().size() == 1; });
    rig.peer.send(PingResp{});
    rig.now += 1h;
    rig.poll();
    CHECK(rig.client->connected());
    rig.until("a second ping", [&] { return rig.peer.all<PingReq>().size() == 2; });
}
#endif

TEST_CASE("the pauses between attempts double up to the longest and start again after a good connection") {
    Rig rig([](ClientOptions &options) {
        options.first_pause = 500ms;
        options.longest_pause = 3s;
    });
    for (const auto pause : {500ms, 1000ms, 2000ms, 3000ms, 3000ms}) {
        CAPTURE(pause.count());
        const auto before = rig.peer.accepted;
        rig.until("an attempt", [&] { return rig.peer.accepted > before; });
        rig.peer.leave();
        rig.until_lost();
        rig.now += pause - 1ms;
        rig.poll();
        CHECK(rig.client->state() == ClientState::waiting);
        rig.now += 1ms;
        rig.poll();
        CHECK(rig.client->state() == ClientState::connecting);
    }
    rig.greet();
    rig.peer.leave();
    rig.until_lost();
    rig.now += 3s;
    rig.greet();
    rig.now += 3s;
    rig.poll();
    REQUIRE(rig.client->connected());
    rig.peer.leave();
    rig.until_lost();
    rig.now += 500ms;
    rig.poll();
    CHECK(rig.client->state() == ClientState::connecting);
}

TEST_CASE("a port where nobody listens is tried again until somebody does") {
    Rig rig;
    rig.peer.listener.close();
    for (int attempt = 0; attempt < 3; ++attempt) {
        rig.now += 1min;
        rig.poll();
        rig.until_lost();
        CHECK(rig.client->problem() == "no connection to the broker");
    }
    rig.peer.listener = tcp::Socket::listen(rig.options.port, 4);
    rig.now += 1min;
    rig.greet();
    CHECK(rig.client->connected());
}

TEST_CASE("a broker that does not answer the connect is given up after the timeout") {
    Rig rig;
    rig.until("a connect", [&] { return !rig.peer.packets.empty(); });
    rig.now += rig.options.reply_timeout - 1ms;
    rig.poll();
    CHECK(rig.client->state() == ClientState::connecting);
    rig.now += 1ms;
    rig.poll();
    CHECK(rig.client->state() == ClientState::waiting);
    CHECK(rig.client->problem() == "the broker does not answer the connect");
}

#if defined(__linux__)
TEST_CASE("a connection that hangs before it is made is given up after the timeout") {
    const tcp::Library library;
    const auto full = tcp::Socket::listen(0, 0);
    std::vector<tcp::Socket> waiting;
    for (int i = 0; i < 4; ++i)
        waiting.push_back(tcp::Socket::connect(*tcp::ipv4_address("localhost"), full.port()));
    ClientOptions options;
    options.port = full.port();
    Client client(options);
    Time now{};
    for (int frame = 0; frame < 100; ++frame)
        client.poll(now);
    CHECK(client.state() == ClientState::connecting);
    client.poll(now + options.reply_timeout);
    CHECK(client.state() == ClientState::waiting);
    CHECK(client.problem() == "the broker's computer does not answer");
}
#endif

TEST_CASE("a refused connect says why and is tried again") {
    Rig rig;
    rig.until("a connect", [&] { return !rig.peer.packets.empty(); });
    rig.peer.send(ConnAck{false, ConnectCode::not_authorized});
    rig.until_lost();
    CHECK(rig.client->problem() == "the broker does not allow this client");
    CHECK(rig.client->connections() == 0);
    rig.until("the old connection to end", [&] { return rig.peer.client_left; });
    rig.now += rig.options.first_pause;
    rig.greet();
    CHECK(rig.client->connections() == 1);
}

TEST_CASE("a full backlog refuses the newest message and never cuts one") {
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 100'000; });
    rig.greet();
    rig.peer.reads = false;
    std::vector<std::string> kept;
    bool full = false;
    for (int i = 0; i < 100'000 && !full; ++i) {
        const auto payload = std::to_string(i) + std::string(10'000, '.');
        full = !rig.client->publish({"bulk", payload, false});
        if (!full)
            kept.push_back(payload);
        rig.poll();
        CHECK(rig.client->backlog_bytes() <= 100'000);
    }
    REQUIRE(full);
    CHECK(rig.client->dropped() == 1);
    CHECK_FALSE(rig.client->publish({"bulk", std::string(100'000, '.'), false}));
    CHECK(rig.client->dropped() == 2);
    CHECK(rig.client->connected());

    rig.peer.reads = true;
    rig.until("an empty backlog", [&] { return rig.client->backlog_bytes() == 0; });
    CHECK(rig.client->publish({"last", "", false}));
    rig.until("the last message", [&] {
        const auto *last = std::get_if<Publish>(&rig.peer.packets.back());
        return last && last->topic == "last";
    });
    const auto messages = rig.peer.all<Publish>();
    REQUIRE(messages.size() == kept.size() + 1);
    for (std::size_t i = 0; i < kept.size(); ++i)
        CHECK_MESSAGE(messages[i].payload == kept[i], "message ", i);
}

TEST_CASE("a broker that stops reading is dropped after the timeout") {
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 100'000; });
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"bulk", std::string(10'000, '.'), false}))
        rig.poll();
    rig.poll();
    rig.poll();
    REQUIRE(rig.client->connected());
    rig.now += rig.options.reply_timeout;
    rig.poll();
    CHECK(rig.client->state() == ClientState::waiting);
    CHECK(rig.client->problem() == "the broker stopped reading");
    CHECK(rig.client->backlog_bytes() == 0);
}

TEST_CASE("a message above the packet limit is skipped and the next one arrives") {
    for (const std::size_t payload : {std::size_t{1000}, std::size_t{3'000'000}}) {
        CAPTURE(payload);
        Rig rig([](ClientOptions &options) { options.max_packet_bytes = 1000; });
        rig.greet();
        auto stream = encode(Publish{.topic = "big", .payload = std::string(payload, '0')});
        for (const auto &packet : {Publish{.topic = "small", .payload = "1"},
                                   Publish{.topic = "fits", .payload = std::string(991, '2')}}) {
            const auto bytes = encode(packet);
            stream.insert(stream.end(), bytes.begin(), bytes.end());
        }
        std::size_t sent = 0;
        rig.until("the small messages", [&] {
            if (sent < stream.size())
                sent += rig.peer.write(std::span(stream).subspan(sent));
            return rig.arrived.size() >= 2;
        });
        CHECK(rig.arrived ==
              std::vector<Message>{{"small", "1", false}, {"fits", std::string(991, '2'), false}});
        CHECK(rig.client->oversized() == 1);
        CHECK(rig.client->connected());
        CHECK(rig.client->connections() == 1);
    }
}

TEST_CASE("one poll takes in no more than its share of a flood") {
    Rig rig;
    rig.greet();
    const auto packet = encode(Publish{.topic = "flood", .payload = std::string(1000, '.')});
    Bytes stream;
    for (int i = 0; i < 2000; ++i)
        stream.insert(stream.end(), packet.begin(), packet.end());
    std::size_t sent = 0;
    rig.until("the whole flood", [&] {
        if (sent < stream.size())
            sent += rig.peer.write(std::span(stream).subspan(sent));
        const auto before = rig.arrived.size();
        rig.poll();
        CHECK((rig.arrived.size() - before) * packet.size() <=
              Client::max_bytes_per_poll + 16 * 1024 + packet.size());
        return rig.arrived.size() == 2000;
    });
    CHECK(rig.client->connected());
}

TEST_CASE("a broker that breaks the protocol loses the connection, after the messages before it") {
    struct Breach {
        Bytes bytes;
        std::string_view name;
    };
    const std::vector<Breach> breaches{
        {{0x00, 0x00}, "a reserved type"},
        {{0x30, 0xff, 0xff, 0xff, 0xff, 0x01}, "a length of five bytes"},
        {encode(Publish{.topic = "x", .payload = "y", .qos = Qos::at_least_once, .packet_id = 1}), "QoS 1"},
        {encode(PingReq{}), "a client's packet"},
        {encode(ConnAck{}), "a second answer to the connect"},
        {encode(SubAck{9, {Qos::at_most_once}}), "an answer to no subscription"}};
    for (const auto &breach : breaches) {
        CAPTURE(breach.name);
        Rig rig;
        rig.greet();
        auto stream = encode(Publish{.topic = "good", .payload = ""});
        stream.insert(stream.end(), breach.bytes.begin(), breach.bytes.end());
        rig.peer.write(stream);
        rig.until_lost();
        CHECK(rig.arrived == std::vector<Message>{{"good", "", false}});
        CHECK_FALSE(rig.client->problem().empty());
    }
    Rig rig;
    rig.until("a connect", [&] { return !rig.peer.packets.empty(); });
    rig.peer.send(Publish{.topic = "early", .payload = ""});
    rig.until_lost();
    CHECK(rig.arrived.empty());
    CHECK(rig.client->problem() == "the broker did not answer the connect first");
}

TEST_CASE("messages that came just before the broker left are kept") {
    Rig rig;
    rig.greet();
    rig.peer.send(Publish{.topic = "last", .payload = "words"});
    rig.peer.leave();
    rig.until_lost();
    CHECK(rig.arrived == std::vector<Message>{{"last", "words", false}});
}

#if defined(__linux__)
TEST_CASE("a client that keeps publishing still gets all that arrived before the broker left") {
    const auto packet = encode(Publish{.topic = "words", .payload = std::string(1000, '.')});
    constexpr std::size_t more_than_one_poll = Client::max_bytes_per_poll + 32 * 1024;
    bool tried = false;
    for (int attempt = 0; attempt < 100 && !tried; ++attempt) {
        Rig rig;
        rig.greet();
        std::size_t sent = 0;
        const auto fill = [&] {
            for (std::size_t bytes = 1; bytes > 0; sent += bytes)
                bytes = rig.peer.write(std::span(packet).subspan(sent % packet.size()));
        };
        for (int round = 0; round < 4; ++round) {
            fill();
            rig.until("what fits", [&] { return rig.arrived.size() == sent / packet.size(); });
        }
        rig.peer.reads = false;
        rig.client->publish({"mine", "", false});
        rig.poll();
        const auto before = sent;
        const auto known = rig.arrived.size();
        fill();
        const auto unread = unread_bytes_of_client(rig.peer.port);
        if (unread < more_than_one_poll)
            continue;
        tried = true;
        rig.peer.leave();
        while (rig.client->connected()) {
            rig.client->publish({"mine", "", false});
            rig.poll();
        }
        CHECK(rig.arrived.size() - known >= (before % packet.size() + unread) / packet.size());

        rig.peer.reads = true;
        rig.now += rig.options.first_pause;
        rig.greet();
        CHECK(rig.client->connected());
    }
    CHECK(tried);
}
#endif

TEST_CASE("without a connection a message is refused and not kept") {
    Rig rig;
    CHECK_FALSE(rig.client->publish({"early", "", false}));
    rig.greet();
    CHECK(rig.client->publish({"now", "", false}));
    rig.until("a message", [&] { return !rig.peer.all<Publish>().empty(); });
    CHECK(rig.peer.all<Publish>().front().topic == "now");
    CHECK(rig.client->dropped() == 0);
}

TEST_CASE("a disconnect sends the backlog and a goodbye, and ends the client") {
    Rig rig;
    rig.greet();
    rig.client->publish({"plant/status", "gone", true});
    rig.client->disconnect();
    CHECK(rig.client->state() == ClientState::leaving);
    CHECK_FALSE(rig.client->connected());
    CHECK_FALSE(rig.client->left_cleanly());
    CHECK_FALSE(rig.client->publish({"late", "", false}));
    rig.until_closed();
    CHECK(rig.client->left_cleanly());
    CHECK(rig.client->problem().empty());
    REQUIRE(rig.peer.packets.size() == 3);
    CHECK(std::holds_alternative<Publish>(rig.peer.packets[1]));
    CHECK(std::holds_alternative<Disconnect>(rig.peer.packets[2]));
    rig.now += 1h;
    rig.poll();
    CHECK(rig.client->state() == ClientState::closed);
    rig.client->disconnect();
    CHECK(rig.client->left_cleanly());
    CHECK_FALSE(rig.client->publish({"late", "", false}));
}

TEST_CASE("the last state and the goodbye arrive although the broker keeps sending") {
    Rig rig;
    rig.greet();
    rig.peer.reads = false;
    const auto flood = encode(Publish{.topic = "flood", .payload = std::string(1000, '.')});
    std::size_t part = 0;
    const auto pour = [&] {
        for (int i = 0; i < 1000 && rig.peer.client.open(); ++i) {
            const auto sent = rig.peer.write(std::span(flood).subspan(part));
            part = (part + sent) % flood.size();
            if (sent == 0)
                break;
        }
    };
    pour();
    while (rig.client->backlog_bytes() < 500'000)
        REQUIRE(rig.client->publish({"bulk", std::string(50'000, '.'), false}));
    REQUIRE(rig.client->publish({"plant/status", "gone", true}));
    rig.client->disconnect();
    for (int i = 0; i < 20; ++i) {
        pour();
        rig.poll();
    }
    rig.peer.reads = true;
    rig.until("the end of the client", [&] {
        pour();
        return rig.client->state() == ClientState::closed;
    });
    CHECK(rig.client->left_cleanly());
    REQUIRE(rig.peer.all<Publish>().size() == 11);
    CHECK(rig.peer.all<Publish>().back().topic == "plant/status");
    CHECK(rig.peer.all<Disconnect>().size() == 1);
}

TEST_CASE("a broker that keeps the connection open after the goodbye does not hold the client") {
    Rig rig;
    rig.greet();
    rig.peer.reads = false;
    rig.client->disconnect();
    rig.now += 10 * rig.options.reply_timeout;
    rig.poll();
    CHECK(rig.client->state() == ClientState::leaving);
    CHECK(rig.client->backlog_bytes() == 0);
    rig.now += rig.options.reply_timeout - 1ms;
    rig.poll();
    CHECK(rig.client->state() == ClientState::leaving);
    rig.now += 1ms;
    rig.poll();
    CHECK(rig.client->state() == ClientState::closed);
    CHECK_FALSE(rig.client->left_cleanly());
    CHECK(rig.client->problem() == "the broker did not close the connection after the goodbye");
}

TEST_CASE("a broker that was gone before the goodbye is not a clean end, however much it had sent") {
    for (const std::size_t count : {0U, 100U, 300U, 600U}) {
        CAPTURE(count);
        Rig rig;
        rig.greet();
        const auto packet = encode(Publish{.topic = "words", .payload = std::string(1000, '.')});
        for (std::size_t sent = 0; sent < count * packet.size();) {
            const auto bytes = rig.peer.write(std::span(packet).subspan(sent % packet.size()));
            if (bytes == 0)
                break;
            sent += bytes;
        }
        rig.peer.leave();
        rig.peer.listener.close();
        rig.client->disconnect();
        rig.until_closed();
        CHECK_FALSE(rig.client->left_cleanly());
        CHECK_FALSE(rig.client->problem().empty());
    }
}

TEST_CASE("a broker that leaves before the goodbye got through is not a clean end") {
    Rig rig;
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"bulk", std::string(60'000, '.'), false}))
        rig.poll();
    rig.client->disconnect();
    rig.poll();
    REQUIRE(rig.client->state() == ClientState::leaving);
    rig.peer.client.finish_writing();
    rig.until_closed();
    CHECK_FALSE(rig.client->left_cleanly());
    CHECK(rig.client->problem() == "the broker closed the connection before the goodbye");
}

TEST_CASE("a disconnect without a connection ends the client at once") {
    Rig rig;
    rig.client->disconnect();
    CHECK(rig.client->state() == ClientState::closed);
    CHECK_FALSE(rig.client->left_cleanly());
    CHECK(rig.client->problem() == "there was no connection to say goodbye on");
}

TEST_CASE("a disconnect after a refused connect keeps the cause") {
    Rig rig;
    rig.until("a connect", [&] { return !rig.peer.all<Connect>().empty(); });
    rig.peer.send(ConnAck{.session_present = false, .code = ConnectCode::identifier_rejected});
    rig.until_lost();
    rig.client->disconnect();
    CHECK(rig.client->state() == ClientState::closed);
    CHECK(rig.client->problem() == "the broker refused the client identifier");
}

TEST_CASE("a client that is only destroyed says no goodbye, so that its last will is sent") {
    Rig rig;
    rig.greet();
    rig.client.reset();
    while (!rig.peer.client_left)
        rig.peer.step();
    CHECK(rig.peer.packets.size() == 1);
}

TEST_CASE("time that runs back changes nothing") {
    Rig rig;
    rig.now += 1h;
    rig.greet();
    rig.now -= 1h;
    rig.poll();
    CHECK(rig.client->connected());
    CHECK(rig.client->backlog_bytes() == 0);
}

TEST_CASE("options and topics that cannot work are refused at once") {
    const auto refuses = [](const std::function<void(ClientOptions &)> &change) {
        ClientOptions options;
        change(options);
        CHECK_THROWS_AS(Client{options}, std::invalid_argument);
    };
    for (const auto *host : {"", "broker.example", "127.0.0", "::1", "127.0.0.1 "}) {
        CAPTURE(host);
        refuses([&](ClientOptions &options) { options.host = host; });
    }
    refuses([](ClientOptions &options) { options.port = 0; });
    refuses([](ClientOptions &options) { options.max_packet_bytes = 0; });
    refuses([](ClientOptions &options) { options.max_backlog_bytes = 0; });
    refuses([](ClientOptions &options) { options.keep_alive = 0s; });
    refuses([](ClientOptions &options) { options.keep_alive = 65'536s; });
    refuses([](ClientOptions &options) { options.reply_timeout = 0ms; });
    refuses([](ClientOptions &options) { options.first_pause = 0ms; });
    refuses([](ClientOptions &options) { options.longest_pause = 1ms; });
    refuses([](ClientOptions &options) { options.longest_pause = std::chrono::milliseconds::max(); });
    refuses([](ClientOptions &options) { options.will = Will{"a/#", "", {}, false}; });

    Client client{ClientOptions{}};
    CHECK_THROWS_AS(client.publish({"a/+", "", false}), std::invalid_argument);
    CHECK_THROWS_AS(client.subscribe("a#"), std::invalid_argument);
}

TEST_CASE("messages that come together with the answer to the connect are not lost") {
    Rig rig;
    rig.client->subscribe("live/#");
    rig.until("a connect", [&] { return !rig.peer.packets.empty(); });
    auto stream = encode(ConnAck{});
    for (const auto *payload : {"1", "2"}) {
        const auto bytes = encode(Publish{.topic = "live/a", .payload = payload, .retain = true});
        stream.insert(stream.end(), bytes.begin(), bytes.end());
    }
    REQUIRE(rig.peer.write(stream) == stream.size());
    rig.until("both messages", [&] { return rig.arrived.size() >= 2; });
    CHECK(rig.arrived == std::vector<Message>{{"live/a", "1", true}, {"live/a", "2", true}});
    CHECK(rig.client->connections() == 1);
}

TEST_CASE("a payload of any bytes passes unchanged both ways") {
    std::string payload;
    for (int round = 0; round < 2; ++round)
        for (int byte = 0; byte < 256; ++byte)
            payload.push_back(static_cast<char>(byte));
    Rig rig;
    rig.greet();
    CHECK(rig.client->publish({"raw", payload, false}));
    rig.until("the message out", [&] { return !rig.peer.all<Publish>().empty(); });
    CHECK(rig.peer.all<Publish>().front().payload == payload);
    rig.peer.send(Publish{.topic = "raw", .payload = payload});
    rig.until("the message in", [&] { return !rig.arrived.empty(); });
    CHECK(rig.arrived == std::vector<Message>{{"raw", payload, false}});
}

TEST_CASE("a message above the packet limit is skipped too when it comes byte by byte") {
    Rig rig([](ClientOptions &options) { options.max_packet_bytes = 200; });
    rig.greet();
    auto stream = encode(Publish{.topic = "big", .payload = std::string(300, '0')});
    const auto small = encode(Publish{.topic = "small", .payload = "1"});
    stream.insert(stream.end(), small.begin(), small.end());
    for (std::size_t i = 0; i < stream.size(); ++i) {
        REQUIRE(rig.peer.write(std::span(stream).subspan(i, 1)) == 1);
        rig.poll();
    }
    rig.until("the small message", [&] { return !rig.arrived.empty(); });
    CHECK(rig.arrived == std::vector<Message>{{"small", "1", false}});
    CHECK(rig.client->oversized() == 1);
    CHECK(rig.client->connected());
}

TEST_CASE("what a lost connection left half done does not reach the next one") {
    for (const std::size_t payload : {std::size_t{50}, std::size_t{5000}}) {
        CAPTURE(payload);
        Rig rig([](ClientOptions &options) { options.max_packet_bytes = 1000; });
        rig.greet();
        const auto cut = encode(Publish{.topic = "cut", .payload = std::string(payload, '.')});
        const auto half = cut.size() / 2;
        REQUIRE(rig.peer.write(std::span(cut).first(half)) == half);
        rig.peer.leave();
        rig.until_lost();
        CHECK(rig.arrived.empty());

        rig.now += rig.options.first_pause;
        rig.greet();
        rig.peer.send(Publish{.topic = "whole", .payload = "1"});
        rig.until("the whole message", [&] { return !rig.arrived.empty(); });
        CHECK(rig.arrived == std::vector<Message>{{"whole", "1", false}});
        CHECK(rig.client->connections() == 2);
    }
}

TEST_CASE("a backlog that was not sent is gone after a reconnect") {
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 100'000; });
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"old", std::string(10'000, '.'), false}))
        rig.poll();
    REQUIRE(rig.client->backlog_bytes() > 0);
    rig.peer.leave();
    rig.until_lost();
    CHECK(rig.client->backlog_bytes() == 0);

    rig.peer.reads = true;
    rig.peer.packets.clear();
    rig.now += rig.options.first_pause;
    rig.greet();
    CHECK(rig.client->publish({"new", "", false}));
    rig.until("the new message", [&] { return !rig.peer.all<Publish>().empty(); });
    CHECK(rig.peer.all<Publish>() == std::vector<Publish>{{.topic = "new", .payload = ""}});
}

TEST_CASE("a message that fills the backlog to its last byte is taken and one byte more is refused") {
    constexpr std::size_t header_and_topic = 5;
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 100; });
    rig.greet();
    rig.until("an empty backlog", [&] { return rig.client->backlog_bytes() == 0; });
    CHECK_FALSE(rig.client->publish({"t", std::string(100 - header_and_topic + 1, '.'), false}));
    CHECK(rig.client->dropped() == 1);
    CHECK(rig.client->publish({"t", std::string(100 - header_and_topic, '.'), false}));
    CHECK(rig.client->backlog_bytes() == 100);
    CHECK_FALSE(rig.client->publish({"t", "", false}));
    CHECK(rig.client->dropped() == 2);
}

TEST_CASE("one poll sends no more than its share of a large backlog") {
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 2 * 1024 * 1024; });
    rig.greet();
    while (rig.client->publish({"bulk", std::string(100'000, '.'), false})) {
    }
    rig.until("an empty backlog", [&] {
        const auto before = rig.client->backlog_bytes();
        rig.poll();
        CHECK(before - rig.client->backlog_bytes() <= Client::max_bytes_per_poll);
        return rig.client->backlog_bytes() == 0;
    });
    CHECK(rig.client->connected());
}

TEST_CASE("a subscription made while the backlog is full goes out once, before what is published later") {
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 100; });
    rig.greet();
    CHECK(rig.client->publish({"t", std::string(95, '.'), false}));
    REQUIRE(rig.client->backlog_bytes() == 100);
    rig.client->subscribe("answers");
    rig.until("room in the backlog", [&] { return rig.client->publish({"question", "", false}); });
    rig.until("both messages", [&] { return rig.peer.all<Publish>().size() == 2; });
    REQUIRE(rig.peer.packets.size() == 4);
    CHECK(std::holds_alternative<Publish>(rig.peer.packets[1]));
    REQUIRE(std::holds_alternative<Subscribe>(rig.peer.packets[2]));
    CHECK(std::get<Subscribe>(rig.peer.packets[2]).subscriptions ==
          std::vector<Subscription>{{"answers", Qos::at_most_once}});
    CHECK(std::holds_alternative<Publish>(rig.peer.packets[3]));
}

TEST_CASE("a filter that is dropped and wanted again on one connection ends up subscribed") {
    Rig rig;
    rig.greet();
    rig.client->subscribe("a");
    rig.client->unsubscribe("a");
    rig.client->subscribe("a");
    rig.client->publish({"end", "", false});
    rig.until("the end", [&] { return !rig.peer.all<Publish>().empty(); });
    REQUIRE(rig.peer.packets.size() == 5);
    const auto *first = std::get_if<Subscribe>(&rig.peer.packets[1]);
    const auto *removed = std::get_if<Unsubscribe>(&rig.peer.packets[2]);
    const auto *second = std::get_if<Subscribe>(&rig.peer.packets[3]);
    REQUIRE((first && removed && second));
    CHECK(first->packet_id != 0);
    CHECK(removed->packet_id != first->packet_id);
    CHECK(second->packet_id != removed->packet_id);
    CHECK(second->packet_id != first->packet_id);
}

TEST_CASE("of several subscriptions in one packet the refused one is named") {
    Rig rig;
    for (const auto *filter : {"first", "second", "third"})
        rig.client->subscribe(filter);
    rig.greet();
    rig.until("the subscribe", [&] { return !rig.peer.all<Subscribe>().empty(); });
    const auto asked = rig.peer.all<Subscribe>().front();
    REQUIRE(asked.subscriptions.size() == 3);
    rig.peer.send(SubAck{asked.packet_id, {Qos::at_most_once, std::nullopt, Qos::at_most_once}});
    rig.until("a problem", [&] { return !rig.client->problem().empty(); });
    CHECK(rig.client->problem() == "the broker refused the subscription to second");
    CHECK(rig.client->connected());
}

TEST_CASE("a refused subscription is named when the answer is larger than the limit for messages") {
    Rig rig([](ClientOptions &options) { options.max_packet_bytes = 16; });
    for (int i = 0; i < 20; ++i)
        rig.client->subscribe("filter/" + std::to_string(i));
    rig.greet();
    rig.until("the subscribe", [&] { return !rig.peer.all<Subscribe>().empty(); });
    std::vector<std::optional<Qos>> granted(20, Qos::at_most_once);
    granted[7] = std::nullopt;
    rig.peer.send(SubAck{rig.peer.all<Subscribe>().front().packet_id, granted});
    rig.peer.send(Publish{.topic = "end", .payload = ""});
    rig.until("the message after it", [&] { return !rig.arrived.empty(); });
    CHECK(rig.client->problem() == "the broker refused the subscription to filter/7");
    CHECK(rig.client->oversized() == 0);
}

TEST_CASE("an answer above the packet limit that no subscription asked for closes the connection") {
    Rig rig([](ClientOptions &options) { options.max_packet_bytes = 16; });
    rig.greet();
    rig.peer.send(SubAck{1, std::vector<std::optional<Qos>>(20, Qos::at_most_once)});
    rig.until("the client to leave", [&] { return rig.peer.client_left; });
    CHECK_FALSE(rig.client->problem().empty());
    CHECK(rig.client->oversized() == 0);
}

TEST_CASE("a broker that reads slowly but steadily is not taken for one that stopped answering") {
    Rig rig([](ClientOptions &options) {
        options.max_backlog_bytes = 4 * 1024 * 1024;
        options.keep_alive = 1s;
        options.reply_timeout = 1s;
    });
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"bulk", std::string(60'000, '.'), false}))
        rig.poll();
    const auto start = rig.now;
    while (rig.client->backlog_bytes() > 0) {
        rig.now += 250ms;
        const auto before = rig.client->backlog_bytes();
        rig.until("progress", [&] {
            std::array<char, 4096> chunk{};
            const auto got = rig.peer.client.read(chunk);
            rig.peer.incoming.insert(rig.peer.incoming.end(), chunk.begin(),
                                     chunk.begin() + static_cast<std::ptrdiff_t>(got.bytes));
            return rig.client->backlog_bytes() < before;
        });
        CAPTURE(rig.client->problem());
        REQUIRE(rig.client->connected());
    }
    REQUIRE(rig.now - start > rig.options.keep_alive + rig.options.reply_timeout);

    rig.peer.reads = true;
    rig.until("a ping", [&] { return !rig.peer.all<PingReq>().empty(); });
    rig.peer.send(PingResp{});
    rig.peer.send(Publish{.topic = "after", .payload = "ping"});
    rig.until("the answer", [&] { return !rig.arrived.empty(); });
    CHECK(rig.client->connections() == 1);
}

TEST_CASE("a ping cut off by a lost connection does not silence the next one") {
    Rig rig([](ClientOptions &options) {
        options.max_backlog_bytes = 4 * 1024 * 1024;
        options.keep_alive = 1s;
    });
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"bulk", std::string(60'000, '.'), false}))
        rig.poll();
    rig.now += 1s;
    rig.poll();
    REQUIRE(rig.client->connected());
    rig.peer.leave();
    rig.until_lost();
    rig.peer.reads = true;
    rig.peer.packets.clear();
    rig.now += rig.options.first_pause;
    rig.greet();
    rig.now += 1s;
    rig.until("a ping", [&] { return !rig.peer.all<PingReq>().empty(); });
}

TEST_CASE("one ping waits in a backlog, not one per poll") {
    Rig rig([](ClientOptions &options) {
        options.max_backlog_bytes = 4 * 1024 * 1024;
        options.keep_alive = 1s;
    });
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"bulk", std::string(60'000, '.'), false}))
        rig.poll();
    for (int i = 0; i < 100; ++i)
        rig.poll();
    const auto before = rig.client->backlog_bytes();
    rig.now += 1s;
    for (int i = 0; i < 10; ++i)
        rig.poll();
    CHECK(rig.client->backlog_bytes() == before + 2);
}

TEST_CASE("only the header of a huge answer closes the connection") {
    Rig rig;
    rig.client->subscribe("a");
    rig.greet();
    rig.until("the subscribe", [&] { return !rig.peer.all<Subscribe>().empty(); });
    const Bytes header{0x90, 0xff, 0xff, 0xff, 0x7f};
    REQUIRE(rig.peer.write(header) == header.size());
    rig.until_lost();
}

TEST_CASE("all refused subscriptions of one answer are named") {
    Rig rig;
    for (const auto *filter : {"a", "b", "c"})
        rig.client->subscribe(filter);
    rig.greet();
    rig.until("the subscribe", [&] { return !rig.peer.all<Subscribe>().empty(); });
    rig.peer.send(
        SubAck{rig.peer.all<Subscribe>().front().packet_id, {std::nullopt, Qos::at_most_once, std::nullopt}});
    rig.until("the refusal", [&] { return !rig.client->problem().empty(); });
    CHECK(rig.client->problem() == "the broker refused the subscription to a, c");
}

TEST_CASE("a disconnect that cannot hand over the backlog says so and sends no goodbye") {
    Rig rig([](ClientOptions &options) { options.max_backlog_bytes = 100'000; });
    rig.greet();
    rig.peer.reads = false;
    while (rig.client->publish({"bulk", std::string(10'000, '.'), false}))
        rig.poll();
    rig.client->disconnect();
    rig.poll();
    CHECK(rig.client->state() == ClientState::leaving);
    rig.now += rig.options.reply_timeout;
    rig.poll();
    CHECK(rig.client->state() == ClientState::closed);
    CHECK_FALSE(rig.client->left_cleanly());
    CHECK(rig.client->problem() == "the broker stopped reading");
    CHECK(rig.client->backlog_bytes() == 0);
    rig.peer.reads = true;
    rig.until("the client to leave", [&] { return rig.peer.client_left; });
    CHECK(rig.peer.all<Disconnect>().empty());
}

#endif
