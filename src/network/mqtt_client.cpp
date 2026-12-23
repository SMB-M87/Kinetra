#include "kinetra/network/mqtt_client.h"

#include "kinetra/network/detail/tcp.h"
#include "kinetra/network/mqtt_topic.h"

#include <algorithm>
#include <array>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <variant>

namespace kinetra::mqtt {

#if defined(__EMSCRIPTEN__)

struct Client::State {};

Client::Client(ClientOptions) {
    throw std::runtime_error("The MQTT client is not available on the web");
}
Client::~Client() = default;
std::vector<Message> Client::poll(Time) {
    return {};
}
bool Client::connected() const {
    return false;
}
std::size_t Client::connections() const {
    return 0;
}
bool Client::publish(const Message &) {
    return false;
}
void Client::subscribe(std::string_view) {
}
void Client::unsubscribe(std::string_view) {
}
void Client::disconnect() {
}

bool Client::left_cleanly() const {
    return false;
}
ClientState Client::state() const {
    return ClientState::closed;
}
std::string_view Client::problem() const {
    return {};
}
std::size_t Client::backlog_bytes() const {
    return 0;
}
std::size_t Client::dropped() const {
    return 0;
}
std::size_t Client::oversized() const {
    return 0;
}

#else

namespace {

using Time = Messenger::Time;
using Bytes = std::vector<std::uint8_t>;

constexpr std::size_t read_chunk_bytes = 16 * 1024;
constexpr std::size_t smallest_packet_limit = 16;
constexpr std::size_t longest_header_bytes = 5;
constexpr std::size_t any_packet_bytes = max_remaining_length + longest_header_bytes;
constexpr std::size_t packet_id_bytes = 2;
constexpr std::uint8_t publish_type = 3;
constexpr std::uint8_t suback_type = 9;
constexpr std::chrono::hours longest_time{24};

void require(bool allowed, const char *problem) {
    if (!allowed)
        throw std::invalid_argument(std::string("MQTT client: ") + problem);
}

std::uint32_t checked_address(const ClientOptions &options) {
    const auto address = tcp::ipv4_address(options.host);
    require(address.has_value(), "the host is an IPv4 address such as 192.168.0.10, or localhost");
    require(options.port != 0, "the port is 1 to 65535");
    return *address;
}

void check_limits(const ClientOptions &options) {
    require(options.max_packet_bytes >= smallest_packet_limit, "max_packet_bytes is at least 16");
    require(options.max_backlog_bytes > 0, "max_backlog_bytes is above 0");
    require(options.keep_alive.count() >= 1 && options.keep_alive.count() <= 65'535,
            "keep_alive is 1 to 65535 seconds");
    require(options.reply_timeout.count() > 0 && options.reply_timeout <= longest_time,
            "reply_timeout is above 0 and at most a day");
    require(options.first_pause.count() > 0 && options.first_pause <= options.longest_pause &&
                options.longest_pause <= longest_time,
            "first_pause is above 0 and at most longest_pause, which is at most a day");
}

Bytes connect_packet(const ClientOptions &options) {
    return encode(Connect{.client_id = options.client_id,
                          .clean_session = true,
                          .keep_alive_seconds = static_cast<std::uint16_t>(options.keep_alive.count()),
                          .will = options.will,
                          .user_name = {},
                          .password = {}});
}

std::uint8_t type_of(std::span<const std::uint8_t> packet) {
    return static_cast<std::uint8_t>(packet.front() >> 4U);
}

std::span<const char> as_chars(std::span<const std::uint8_t> bytes) {
    return {reinterpret_cast<const char *>(bytes.data()), bytes.size()};
}

std::string_view refusal_of(ConnectCode code) {
    switch (code) {
    case ConnectCode::unacceptable_protocol_version:
        return "the broker does not speak MQTT 3.1.1";
    case ConnectCode::identifier_rejected:
        return "the broker refused the client identifier";
    case ConnectCode::server_unavailable:
        return "the broker is not available";
    case ConnectCode::bad_user_name_or_password:
        return "the broker asks for another user name or password";
    case ConnectCode::not_authorized:
        return "the broker does not allow this client";
    case ConnectCode::accepted:
        break;
    }
    return "the broker refused the connection";
}

}

struct Client::State {
    enum class Phase : std::uint8_t { waiting, connecting, greeting, connected, leaving, closed };

    struct Filter {
        std::string text{};
        bool wanted{};
        bool announced{};
    };

    explicit State(ClientOptions given)
        : options(std::move(given)), address(checked_address(options)), greeting(connect_packet(options)),
          pause(options.first_pause) {}

    void advance(Time given);
    void open();
    void finish_connecting();
    void read(std::vector<Message> &arrived);
    void take_packets(std::vector<Message> &arrived);
    std::size_t packet_limit(std::span<const std::uint8_t> stream) const;
    bool skip_message(std::span<const std::uint8_t> stream);
    void handle(Packet packet, std::vector<Message> &arrived);
    void greeted(const ConnAck &answer);
    void granted(const SubAck &answer);
    void keep_alive();
    void announce();
    void write();
    void leave();
    void end(bool goodbye_taken, std::string_view reason);
    void lose(std::string_view reason);

    void queue(const Packet &packet);
    bool talking() const { return phase == Phase::greeting || phase == Phase::connected; }
    std::uint16_t next_packet_id() {
        packet_id = packet_id == 65'535 ? std::uint16_t{1} : static_cast<std::uint16_t>(packet_id + 1);
        return packet_id;
    }

    ClientOptions options;
    std::uint32_t address;
    Bytes greeting;
    tcp::Library library{};
    tcp::Socket socket{};

    Phase phase = Phase::waiting;
    std::optional<Time> now{};
    std::optional<Time> retry_at{};
    std::chrono::milliseconds pause;
    Time phase_since{}, last_sent{}, last_received{};
    std::optional<Time> pinged_at{}, stalled_since{}, goodbye_at{};
    bool write_broken{}, left_cleanly{};

    Bytes incoming{}, outgoing{};
    std::size_t bytes_to_skip{}, bytes_to_ping{};
    std::vector<Filter> filters{};
    std::map<std::uint16_t, std::vector<std::string>> unanswered{};
    std::uint16_t packet_id{};

    std::string problem{};
    std::size_t connections{}, dropped{}, oversized{};
};

void Client::State::advance(Time given) {
    now = now ? std::max(*now, given) : given;
}

void Client::State::open() {
    if (retry_at && *now < *retry_at)
        return;
    phase = Phase::connecting;
    phase_since = *now;
    socket = tcp::Socket::connect(address, options.port);
    if (!socket.open())
        lose("no connection to the broker");
}

void Client::State::finish_connecting() {
    const auto attempt = socket.attempt();
    if (attempt == tcp::Attempt::failed)
        return lose("no connection to the broker");
    if (attempt == tcp::Attempt::pending) {
        if (*now - phase_since >= options.reply_timeout)
            lose("the broker's computer does not answer");
        return;
    }
    phase = Phase::greeting;
    phase_since = last_sent = last_received = *now;
    outgoing = greeting;
}

void Client::State::read(std::vector<Message> &arrived) {
    std::array<char, read_chunk_bytes> chunk{};
    std::size_t taken = 0;
    auto outcome = tcp::Outcome::moved;
    while (outcome == tcp::Outcome::moved && taken < max_bytes_per_poll) {
        const auto got = socket.read(chunk);
        outcome = got.outcome;
        const auto skipped = std::min(bytes_to_skip, got.bytes);
        bytes_to_skip -= skipped;
        incoming.insert(incoming.end(), chunk.begin() + static_cast<std::ptrdiff_t>(skipped),
                        chunk.begin() + static_cast<std::ptrdiff_t>(got.bytes));
        taken += got.bytes;
    }
    if (taken > 0) {
        last_received = *now;
        pinged_at.reset();
        take_packets(arrived);
    }
    if (!talking())
        return;
    if (outcome == tcp::Outcome::closed)
        lose("the broker closed the connection");
    else if (outcome == tcp::Outcome::failed || (write_broken && outcome == tcp::Outcome::would_block))
        lose("the connection to the broker broke");
}

void Client::State::take_packets(std::vector<Message> &arrived) {
    std::size_t used = 0;
    while (talking() && used < incoming.size()) {
        const auto rest = std::span<const std::uint8_t>(incoming).subspan(used);
        auto result = decode(rest, packet_limit(rest));
        if (result.status == DecodeStatus::incomplete)
            break;
        if (result.status == DecodeStatus::complete) {
            used += result.bytes;
            handle(std::move(*result.packet), arrived);
        } else if (phase == Phase::connected && result.status == DecodeStatus::too_large &&
                   skip_message(rest)) {
            const auto skipped = std::min(bytes_to_skip, rest.size());
            bytes_to_skip -= skipped;
            used += skipped;
        } else {
            lose(result.reason);
        }
    }
    if (talking())
        incoming.erase(incoming.begin(), incoming.begin() + static_cast<std::ptrdiff_t>(used));
}

std::size_t Client::State::packet_limit(std::span<const std::uint8_t> stream) const {
    std::size_t awaited = 0;
    if (type_of(stream) == suback_type)
        for (const auto &[id, asked] : unanswered)
            awaited = std::max(awaited, longest_header_bytes + packet_id_bytes + asked.size());
    return std::max(options.max_packet_bytes, awaited);
}

bool Client::State::skip_message(std::span<const std::uint8_t> stream) {
    if (type_of(stream) != publish_type)
        return false;
    const auto header = decode(stream.first(std::min(stream.size(), longest_header_bytes)), any_packet_bytes);
    if (header.status != DecodeStatus::incomplete)
        return false;
    bytes_to_skip = header.bytes;
    ++oversized;
    return true;
}

void Client::State::handle(Packet packet, std::vector<Message> &arrived) {
    if (const auto *answer = std::get_if<ConnAck>(&packet); answer && phase == Phase::greeting)
        return greeted(*answer);
    if (phase != Phase::connected)
        return lose("the broker did not answer the connect first");
    if (auto *message = std::get_if<Publish>(&packet)) {
        if (message->qos != Qos::at_most_once)
            return lose("the broker sent a message with QoS 1, which nobody asked for");
        arrived.push_back({std::move(message->topic), std::move(message->payload), message->retain});
        return;
    }
    if (const auto *answer = std::get_if<SubAck>(&packet))
        return granted(*answer);
    if (!std::holds_alternative<UnsubAck>(packet) && !std::holds_alternative<PingResp>(packet))
        lose("the broker sent a packet that only a client sends, or one that nobody asked for");
}

void Client::State::greeted(const ConnAck &answer) {
    if (answer.code != ConnectCode::accepted)
        return lose(refusal_of(answer.code));
    phase = Phase::connected;
    phase_since = *now;
    problem.clear();
    ++connections;
}

void Client::State::granted(const SubAck &answer) {
    const auto asked = unanswered.find(answer.packet_id);
    if (asked == unanswered.end() || asked->second.size() != answer.granted.size())
        return lose("the broker answered a subscription that nobody made");
    std::string refused;
    for (std::size_t i = 0; i < answer.granted.size(); ++i)
        if (!answer.granted[i])
            refused += (refused.empty() ? "" : ", ") + asked->second[i];
    if (!refused.empty())
        problem = "the broker refused the subscription to " + refused;
    unanswered.erase(asked);
}

void Client::State::keep_alive() {
    if (write_broken)
        return;
    if (phase == Phase::greeting) {
        if (*now - phase_since >= options.reply_timeout)
            lose("the broker does not answer the connect");
        return;
    }
    if (bytes_to_ping > 0)
        return;
    if (pinged_at) {
        if (*now - *pinged_at >= options.reply_timeout)
            lose("the broker stopped answering");
        return;
    }
    if (*now - last_sent >= options.keep_alive || *now - last_received >= options.keep_alive) {
        queue(PingReq{});
        bytes_to_ping = outgoing.size();
    }
}

void Client::State::announce() {
    if (phase != Phase::connected || outgoing.size() >= options.max_backlog_bytes)
        return;
    Subscribe added;
    Unsubscribe removed;
    for (auto &filter : filters) {
        if (filter.wanted && !filter.announced)
            added.subscriptions.push_back({filter.text, Qos::at_most_once});
        if (!filter.wanted && filter.announced)
            removed.filters.push_back(filter.text);
        filter.announced = filter.wanted;
    }
    std::erase_if(filters, [](const Filter &filter) { return !filter.wanted; });
    if (!removed.filters.empty()) {
        removed.packet_id = next_packet_id();
        queue(removed);
    }
    if (!added.subscriptions.empty()) {
        added.packet_id = next_packet_id();
        auto &asked = unanswered[added.packet_id];
        asked.clear();
        for (const auto &subscription : added.subscriptions)
            asked.push_back(subscription.filter);
        queue(added);
    }
}

void Client::State::write() {
    if (write_broken)
        return;
    std::size_t sent = 0;
    while (sent < outgoing.size() && sent < max_bytes_per_poll) {
        const auto rest = std::span<const std::uint8_t>(outgoing).subspan(sent);
        const auto part =
            socket.write(as_chars(rest.first(std::min(rest.size(), max_bytes_per_poll - sent))));
        if (part.outcome == tcp::Outcome::would_block)
            break;
        if (part.outcome != tcp::Outcome::moved) {
            write_broken = true;
            return;
        }
        sent += part.bytes;
    }
    outgoing.erase(outgoing.begin(), outgoing.begin() + static_cast<std::ptrdiff_t>(sent));
    if (sent > 0)
        last_sent = *now;
    if (bytes_to_ping > 0 && sent >= bytes_to_ping)
        pinged_at = *now;
    bytes_to_ping -= std::min(bytes_to_ping, sent);
    if (sent > 0 || outgoing.empty())
        stalled_since.reset();
    else if (!stalled_since)
        stalled_since = *now;
    else if (*now - *stalled_since >= options.reply_timeout)
        lose("the broker stopped reading");
}

void Client::State::leave() {
    std::array<char, read_chunk_bytes> unread{};
    std::size_t taken = 0;
    auto outcome = tcp::Outcome::moved;
    while (outcome == tcp::Outcome::moved && taken < max_bytes_per_poll) {
        const auto got = socket.read(unread);
        outcome = got.outcome;
        taken += got.bytes;
    }
    if (outcome == tcp::Outcome::closed)
        return end(goodbye_at && socket.unbroken(), "the broker closed the connection before the goodbye");
    if (outcome == tcp::Outcome::failed || write_broken)
        return end(false, "the connection to the broker broke");
    if (goodbye_at) {
        if (*now - *goodbye_at >= options.reply_timeout)
            end(false, "the broker did not close the connection after the goodbye");
        return;
    }
    write();
    if (phase == Phase::leaving && !write_broken && outgoing.empty()) {
        if (!socket.finish_writing())
            return end(false, "the broker closed the connection before the goodbye");
        goodbye_at = *now;
    }
}

void Client::State::end(bool goodbye_taken, std::string_view reason) {
    left_cleanly = goodbye_taken;
    if (!goodbye_taken)
        problem = reason;
    phase = Phase::closed;
    socket.close();
    incoming.clear();
    outgoing.clear();
}

void Client::State::lose(std::string_view reason) {
    if (phase == Phase::leaving)
        return end(false, reason);
    if (phase == Phase::connected && *now - phase_since >= options.longest_pause)
        pause = options.first_pause;
    problem = reason;
    phase = Phase::waiting;
    retry_at = *now + pause;
    pause = pause > options.longest_pause / 2 ? options.longest_pause : pause * 2;
    socket.close();
    incoming.clear();
    outgoing.clear();
    bytes_to_skip = bytes_to_ping = 0;
    unanswered.clear();
    pinged_at.reset();
    stalled_since.reset();
    write_broken = false;
    std::erase_if(filters, [](const Filter &filter) { return !filter.wanted; });
    for (auto &filter : filters)
        filter.announced = false;
}

void Client::State::queue(const Packet &packet) {
    const auto bytes = encode(packet);
    outgoing.insert(outgoing.end(), bytes.begin(), bytes.end());
}

Client::Client(ClientOptions options) {
    check_limits(options);
    state_ = std::make_unique<State>(std::move(options));
}

Client::~Client() = default;

std::vector<Message> Client::poll(Time now) {
    using Phase = State::Phase;
    std::vector<Message> arrived;
    auto &state = *state_;
    if (state.phase == Phase::closed)
        return arrived;
    state.advance(now);
    if (state.phase == Phase::leaving) {
        state.leave();
        return arrived;
    }
    if (state.phase == Phase::waiting)
        state.open();
    if (state.phase == Phase::connecting)
        state.finish_connecting();
    if (state.talking())
        state.read(arrived);
    if (state.talking())
        state.keep_alive();
    state.announce();
    if (state.talking())
        state.write();
    return arrived;
}

bool Client::connected() const {
    return state_->phase == State::Phase::connected;
}

std::size_t Client::connections() const {
    return state_->connections;
}

bool Client::publish(const Message &message) {
    require(topic_name_valid(message.topic), "a message needs a topic name that MQTT allows, without + or #");
    auto &state = *state_;
    if (!connected())
        return false;
    state.announce();
    const auto limit = state.options.max_backlog_bytes;
    const auto fits = [&](std::size_t bytes) {
        return state.outgoing.size() <= limit && bytes <= limit - state.outgoing.size();
    };
    if (fits(message.topic.size()) && fits(message.payload.size())) {
        const auto bytes = encode(Publish{.topic = message.topic,
                                          .payload = message.payload,
                                          .qos = Qos::at_most_once,
                                          .retain = message.retain,
                                          .duplicate = false,
                                          .packet_id = 0});
        if (fits(bytes.size())) {
            state.outgoing.insert(state.outgoing.end(), bytes.begin(), bytes.end());
            return true;
        }
    }
    ++state.dropped;
    return false;
}

void Client::subscribe(std::string_view filter) {
    require(topic_filter_valid(filter), "a subscription needs a topic filter that MQTT allows");
    auto &filters = state_->filters;
    const auto known = std::ranges::find(filters, filter, &State::Filter::text);
    if (known != filters.end())
        known->wanted = true;
    else
        filters.push_back({.text = std::string(filter), .wanted = true, .announced = false});
    state_->announce();
}

void Client::unsubscribe(std::string_view filter) {
    const auto known = std::ranges::find(state_->filters, filter, &State::Filter::text);
    if (known == state_->filters.end())
        return;
    known->wanted = false;
    state_->announce();
}

void Client::disconnect() {
    auto &state = *state_;
    if (state.phase == State::Phase::leaving || state.phase == State::Phase::closed)
        return;
    if (!connected())
        return state.end(false, state.problem.empty() ? "there was no connection to say goodbye on"
                                                      : std::string(state.problem));
    state.problem.clear();
    state.phase = State::Phase::leaving;
    state.queue(Disconnect{});
}

bool Client::left_cleanly() const {
    return state_->left_cleanly;
}

ClientState Client::state() const {
    switch (state_->phase) {
    case State::Phase::waiting:
        return ClientState::waiting;
    case State::Phase::connecting:
    case State::Phase::greeting:
        return ClientState::connecting;
    case State::Phase::connected:
        return ClientState::connected;
    case State::Phase::leaving:
        return ClientState::leaving;
    case State::Phase::closed:
        break;
    }
    return ClientState::closed;
}

std::string_view Client::problem() const {
    return state_->problem;
}

std::size_t Client::backlog_bytes() const {
    return state_->outgoing.size();
}

std::size_t Client::dropped() const {
    return state_->dropped;
}

std::size_t Client::oversized() const {
    return state_->oversized;
}

#endif

}
