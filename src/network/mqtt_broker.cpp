#include "kinetra/network/mqtt_broker.h"

#include "kinetra/network/detail/tcp.h"
#include "kinetra/network/mqtt_packet.h"
#include "kinetra/network/mqtt_topic.h"

#include <algorithm>
#include <array>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <variant>

namespace kinetra::mqtt {

#if defined(__EMSCRIPTEN__)

struct Broker::State {};

Broker::Broker(BrokerOptions) {
    throw std::runtime_error("The MQTT broker is not available on the web");
}
Broker::~Broker() = default;
void Broker::poll(Time) {
}
std::uint16_t Broker::port() const {
    return 0;
}
std::size_t Broker::connected() const {
    return 0;
}
std::vector<std::string> Broker::identifiers() const {
    return {};
}
std::size_t Broker::retained() const {
    return 0;
}
std::string_view Broker::problem() const {
    return {};
}
std::size_t Broker::dropped() const {
    return 0;
}

#else

namespace {

using Time = Messenger::Time;
using Duration = Time::duration;
using Bytes = std::vector<std::uint8_t>;

constexpr std::size_t read_chunk_bytes = 16 * 1024;
constexpr std::size_t max_write_bytes = 256 * 1024;
constexpr std::size_t smallest_packet_limit = 16;
constexpr std::size_t packet_work = 64;
constexpr std::size_t match_work = 64;
constexpr std::size_t confirmation_bytes = 4;
constexpr int waiting_connections = 64;
constexpr int fewest_polls_to_catch_up = 10;
constexpr std::chrono::hours longest_time{24};
constexpr std::string_view too_slow = "it reads too slowly and its backlog is full";

void require(bool allowed, const char *problem) {
    if (!allowed)
        throw std::invalid_argument(std::string("MQTT broker: ") + problem);
}

BrokerOptions checked(BrokerOptions options) {
    require(options.max_clients > 0, "max_clients is above 0");
    require(options.max_packet_bytes >= smallest_packet_limit, "max_packet_bytes is at least 16");
    require(options.max_backlog_bytes / 2 >= options.max_packet_bytes,
            "max_backlog_bytes is at least twice max_packet_bytes");
    require(options.max_backlog_bytes / 2 >= options.max_retained_bytes,
            "max_backlog_bytes is at least twice max_retained_bytes");
    require(options.reply_timeout.count() > 0 && options.reply_timeout <= longest_time,
            "reply_timeout is above 0 and at most a day");
    require(options.catch_up_time.count() >= 0 && options.catch_up_time <= longest_time,
            "catch_up_time is at least 0 and at most a day");
    return options;
}

tcp::Socket listener_on(std::uint16_t port) {
    try {
        return tcp::Socket::listen(port, waiting_connections);
    } catch (const std::runtime_error &error) {
        throw std::runtime_error("The MQTT broker cannot listen on port " + std::to_string(port) + ": " +
                                 error.what());
    }
}

Bytes message_packet(const Message &message) {
    return encode(Publish{.topic = message.topic,
                          .payload = message.payload,
                          .qos = Qos::at_most_once,
                          .retain = message.retain,
                          .duplicate = false,
                          .packet_id = 0});
}

}

struct Broker::State {
    enum class Phase : std::uint8_t { greeting, connected, refused, closed };

    struct Held {
        Packet packet;
        std::size_t bytes{};
        Time since{};
        std::size_t passed_on_bytes{};
        bool held_up{};
    };

    struct Session {
        tcp::Socket socket{};
        Phase phase = Phase::greeting;
        std::string identifier{};
        bool named_here{};
        std::optional<Message> will{};
        std::chrono::milliseconds longest_silence{};
        std::vector<std::string> filters{};
        Bytes incoming{}, outgoing{};
        Time since{}, last_received{};
        std::optional<Time> stalled_since{};
        std::optional<Held> held{};
        Duration behind_for{};
        bool crowded{};
        bool waits_for_others{};
        bool waits_for_nobody{};
        bool nothing_waits{};
        bool all_taken{};
        bool answer_waits{};
        bool overdue{};
        bool ended{};
        bool write_broken{};
        bool finished_writing{};
    };

    explicit State(BrokerOptions given) : options(checked(given)), listener(listener_on(options.port)) {}

    void advance(Time given);
    void accept();
    void serve_all();
    bool serve(Session &session);
    void read(Session &session);
    bool take_packets(Session &session);
    bool must_wait(const Session &session, const Connect &connect) const;
    bool must_wait(Session &session);
    bool receivers_must_catch_up(const Publish &publish, Held &held);
    void hear_out(Session &session);
    bool must_catch_up(Session &receiver, std::size_t bytes);
    void handle(Session &session, Packet packet);
    void greet(Session &session, Connect &connect);
    void refuse(Session &session, ConnectCode code, std::string_view reason);
    void receive(Session &session, Publish &publish);
    void subscribe(Session &session, const Subscribe &asked);
    void unsubscribe(Session &session, const Unsubscribe &asked);
    void retain(const Message &message);
    void deliver(const Message &message);
    void deliver_wills();
    void check_time(Session &session);
    std::string_view overdue_reason(const Session &session) const;
    void write(Session &session);
    static void forget_backlog(Session &session);
    void make_room(Session &session, std::size_t bytes);
    void queue(Session &session, std::span<const std::uint8_t> bytes);

    void close(Session &session);
    void lose(Session &session, std::string_view reason);
    void drop(Session &session, std::string_view reason);
    void note(const Session &session, std::string_view reason);

    std::size_t count(Phase phase) const {
        return static_cast<std::size_t>(std::ranges::count(
            sessions, phase, [](const std::unique_ptr<Session> &session) { return session->phase; }));
    }
    Session *find(std::string_view identifier) const;
    std::string new_identifier();
    bool matches(std::string_view filter, std::string_view topic) {
        work += match_work + filter.size() + topic.size();
        return topic_matches(filter, topic);
    }
    bool busy(const Session &session) const {
        return session.outgoing.size() > options.max_backlog_bytes / 2;
    }
    bool fits(const Session &session, std::size_t bytes) const {
        return bytes <= options.max_backlog_bytes - session.outgoing.size();
    }
    bool answer_fits(const Session &session, const Packet &packet, std::size_t bytes) const {
        const auto kept = std::holds_alternative<Subscribe>(packet) ? retained_bytes : 0;
        return session.outgoing.empty() ||
               session.outgoing.size() + kept + bytes + confirmation_bytes <= options.max_backlog_bytes;
    }
    bool heard_out(const Session &session) const {
        const bool not_read = busy(session) || session.answer_waits;
        return not_read ? session.stalled_since.has_value() : session.nothing_waits && session.all_taken;
    }

    BrokerOptions options;
    tcp::Library library{};
    tcp::Socket listener;
    std::vector<std::unique_ptr<Session>> sessions{};
    std::map<std::string, Bytes, std::less<>> retained{};
    std::size_t retained_bytes{};
    std::deque<Message> wills{};
    std::optional<Time> now{};
    std::size_t work{};
    std::size_t turn{};
    std::size_t named{};
    std::string problem{};
    std::size_t dropped{};
};

void Broker::State::advance(Time given) {
    const auto before = now.value_or(given);
    now = std::max(before, given);
    const auto passed = std::min(*now - before, Duration(options.catch_up_time) / fewest_polls_to_catch_up);
    for (auto &session : sessions)
        if (session->crowded || session->stalled_since)
            session->behind_for += passed;
}

void Broker::State::accept() {
    while (count(Phase::greeting) + count(Phase::refused) < max_greeting) {
        auto socket = listener.accept();
        if (!socket.open())
            return;
        socket.send_small_packets_at_once();
        auto session = std::make_unique<Session>();
        session->socket = std::move(socket);
        session->since = session->last_received = *now;
        sessions.push_back(std::move(session));
    }
}

void Broker::State::serve_all() {
    work = 0;
    for (auto &session : sessions) {
        session->nothing_waits = false;
        session->waits_for_others = false;
    }
    if (sessions.empty())
        return;
    turn %= sessions.size();
    for (std::size_t idle = 0; idle < sessions.size() && work < max_work_per_poll;) {
        idle = serve(*sessions[turn]) ? 0 : idle + 1;
        turn = (turn + 1) % sessions.size();
    }
}

bool Broker::State::serve(Session &session) {
    if (session.phase == Phase::closed || busy(session))
        return false;
    const auto before = work;
    const bool waited = !session.nothing_waits;
    read(session);
    session.all_taken = take_packets(session);
    const bool nothing_comes = session.ended || (session.write_broken && session.nothing_waits);
    if (nothing_comes && session.all_taken && session.phase != Phase::closed)
        lose(session, "the connection was lost");
    deliver_wills();
    return work > before || (waited && session.nothing_waits);
}

void Broker::State::read(Session &session) {
    if (session.nothing_waits || session.ended || session.incoming.size() >= options.max_packet_bytes)
        return;
    std::array<char, read_chunk_bytes> chunk{};
    const auto got = session.socket.read(chunk);
    session.nothing_waits = got.outcome != tcp::Outcome::moved;
    if (got.outcome == tcp::Outcome::closed || got.outcome == tcp::Outcome::failed) {
        session.ended = true;
        forget_backlog(session);
    }
    if (got.bytes == 0)
        return;
    work += packet_work + got.bytes;
    session.last_received = *now;
    if (session.phase != Phase::refused)
        session.incoming.insert(session.incoming.end(), chunk.begin(),
                                chunk.begin() + static_cast<std::ptrdiff_t>(got.bytes));
}

bool Broker::State::take_packets(Session &session) {
    const auto talking = [&] {
        return session.phase == Phase::greeting || session.phase == Phase::connected;
    };
    bool all_taken = false;
    std::size_t used = 0;
    while (talking() && !all_taken && !busy(session) && work < max_work_per_poll) {
        if (session.held) {
            if (must_wait(session))
                break;
            auto packet = std::move(session.held->packet);
            session.held.reset();
            handle(session, std::move(packet));
            continue;
        }
        auto result =
            decode(std::span<const std::uint8_t>(session.incoming).subspan(used), options.max_packet_bytes);
        if (result.status == DecodeStatus::incomplete) {
            all_taken = true;
        } else if (result.status == DecodeStatus::complete) {
            used += result.bytes;
            work += packet_work;
            session.held = Held{.packet = std::move(*result.packet), .bytes = result.bytes, .since = *now};
        } else if (result.status == DecodeStatus::unsupported_version && session.phase == Phase::greeting) {
            refuse(session, ConnectCode::unacceptable_protocol_version, "it does not speak MQTT 3.1.1");
        } else {
            drop(session, result.reason);
        }
    }
    if (!talking())
        return true;
    session.incoming.erase(session.incoming.begin(),
                           session.incoming.begin() + static_cast<std::ptrdiff_t>(used));
    return all_taken;
}

bool Broker::State::must_wait(Session &session) {
    const auto *connect = std::get_if<Connect>(&session.held->packet);
    if (connect && session.phase == Phase::greeting)
        return must_wait(session, *connect);
    session.answer_waits = !answer_fits(session, session.held->packet, session.held->bytes);
    if (session.answer_waits || session.waits_for_others)
        return true;
    auto &held = *session.held;
    if (const auto *publish = std::get_if<Publish>(&held.packet);
        publish && session.phase == Phase::connected && !session.waits_for_nobody)
        session.waits_for_others = receivers_must_catch_up(*publish, held);
    if (held.held_up && !session.waits_for_others)
        session.last_received = *now;
    held.held_up = session.waits_for_others;
    return session.waits_for_others;
}

bool Broker::State::receivers_must_catch_up(const Publish &publish, Held &held) {
    bool wait = false;
    for (auto &receiver : sessions) {
        if (receiver->phase != Phase::connected || (!receiver->crowded && fits(*receiver, held.bytes)) ||
            std::ranges::none_of(receiver->filters,
                                 [&](const std::string &filter) { return matches(filter, publish.topic); }))
            continue;
        if (held.passed_on_bytes == 0)
            held.passed_on_bytes = message_packet({publish.topic, publish.payload, false}).size();
        wait = must_catch_up(*receiver, held.passed_on_bytes) || wait;
    }
    return wait;
}

void Broker::State::hear_out(Session &session) {
    const auto before = std::exchange(work, 0);
    session.waits_for_nobody = true;
    session.waits_for_others = false;
    session.nothing_waits = false;
    bool goes_on = true;
    while (goes_on && session.phase == Phase::connected && work < max_work_per_poll) {
        const auto spent = work;
        read(session);
        take_packets(session);
        goes_on = work > spent;
    }
    work += before;
}

bool Broker::State::must_catch_up(Session &receiver, std::size_t bytes) {
    make_room(receiver, bytes);
    receiver.crowded = receiver.crowded || !fits(receiver, bytes);
    return receiver.crowded && receiver.behind_for < options.catch_up_time;
}

bool Broker::State::must_wait(const Session &session, const Connect &connect) const {
    if (*now - session.held->since >= options.reply_timeout / 2)
        return false;
    const auto *earlier = connect.client_id.empty() ? nullptr : find(connect.client_id);
    const bool full = !earlier && count(Phase::connected) >= options.max_clients;
    bool came_before = true;
    for (const auto &other : sessions) {
        if (other.get() == &session)
            came_before = false;
        else if (((other->phase == Phase::connected && (full || other.get() == earlier)) ||
                  (other->phase == Phase::greeting && came_before)) &&
                 !heard_out(*other))
            return true;
    }
    return false;
}

void Broker::State::handle(Session &session, Packet packet) {
    if (auto *connect = std::get_if<Connect>(&packet)) {
        if (session.phase == Phase::greeting)
            return greet(session, *connect);
        return drop(session, "it connected twice");
    }
    if (session.phase == Phase::greeting)
        return drop(session, "its first packet is not a connect");
    if (auto *publish = std::get_if<Publish>(&packet))
        return receive(session, *publish);
    if (const auto *asked = std::get_if<Subscribe>(&packet))
        return subscribe(session, *asked);
    if (const auto *asked = std::get_if<Unsubscribe>(&packet))
        return unsubscribe(session, *asked);
    if (std::holds_alternative<PingReq>(packet))
        return queue(session, encode(PingResp{}));
    if (std::holds_alternative<Disconnect>(packet)) {
        session.will.reset();
        return close(session);
    }
    drop(session, "it sent a packet that only a broker sends, or an answer to nothing");
}

void Broker::State::greet(Session &session, Connect &connect) {
    if (connect.client_id.empty() && !connect.clean_session)
        return refuse(session, ConnectCode::identifier_rejected,
                      "it has no identifier and asks for a session that is kept");
    auto *earlier = connect.client_id.empty() ? nullptr : find(connect.client_id);
    if (!earlier && count(Phase::connected) >= options.max_clients) {
        session.identifier = std::move(connect.client_id);
        return refuse(session, ConnectCode::server_unavailable, "there are too many clients");
    }
    if (earlier) {
        if (earlier->held && earlier->held->held_up)
            hear_out(*earlier);
        if (earlier->phase == Phase::connected)
            drop(*earlier, "another client took over its identifier");
        deliver_wills();
    }
    for (auto &other : sessions)
        if (other->named_here && other->identifier == connect.client_id)
            other->identifier = new_identifier();
    session.named_here = connect.client_id.empty();
    session.identifier = session.named_here ? new_identifier() : std::move(connect.client_id);
    if (connect.will)
        session.will =
            Message{std::move(connect.will->topic), std::move(connect.will->payload), connect.will->retain};
    session.longest_silence = std::chrono::milliseconds(1500) * connect.keep_alive_seconds;
    session.phase = Phase::connected;
    queue(session, encode(ConnAck{}));
}

void Broker::State::refuse(Session &session, ConnectCode code, std::string_view reason) {
    note(session, reason);
    ++dropped;
    session.phase = Phase::refused;
    session.since = *now;
    session.incoming.clear();
    queue(session, encode(ConnAck{.session_present = false, .code = code}));
}

void Broker::State::receive(Session &session, Publish &publish) {
    if (publish.qos == Qos::at_least_once)
        queue(session, encode(PubAck{publish.packet_id}));
    deliver({std::move(publish.topic), std::move(publish.payload), publish.retain});
}

void Broker::State::subscribe(Session &session, const Subscribe &asked) {
    SubAck answer{.packet_id = asked.packet_id, .granted = {}};
    std::vector<std::string_view> granted;
    for (const auto &[filter, qos] : asked.subscriptions) {
        const bool known = std::ranges::find(session.filters, filter) != session.filters.end();
        if (!known && session.filters.size() >= options.max_subscriptions) {
            note(session, "it asked for more subscriptions than the limit");
            answer.granted.emplace_back(std::nullopt);
            continue;
        }
        if (!known)
            session.filters.push_back(filter);
        if (std::ranges::find(granted, filter) == granted.end())
            granted.push_back(filter);
        answer.granted.emplace_back(Qos::at_most_once);
    }
    queue(session, encode(answer));
    for (const auto &[topic, packet] : retained)
        if (std::ranges::any_of(granted, [&](std::string_view filter) { return matches(filter, topic); }))
            queue(session, packet);
}

void Broker::State::unsubscribe(Session &session, const Unsubscribe &asked) {
    for (const auto &filter : asked.filters)
        std::erase(session.filters, filter);
    queue(session, encode(UnsubAck{asked.packet_id}));
}

void Broker::State::retain(const Message &message) {
    if (const auto old = retained.find(message.topic); old != retained.end()) {
        retained_bytes -= old->second.size();
        retained.erase(old);
    }
    if (message.payload.empty())
        return;
    auto packet = message_packet(message);
    if (retained.size() >= options.max_retained ||
        packet.size() > options.max_retained_bytes - retained_bytes) {
        problem = "a message was passed on but not kept, because too many are retained";
        return;
    }
    retained_bytes += packet.size();
    retained.emplace(message.topic, std::move(packet));
}

void Broker::State::deliver(const Message &message) {
    if (message.retain)
        retain(message);
    const auto packet = message_packet({message.topic, message.payload, false});
    for (auto &session : sessions)
        if (session->phase == Phase::connected &&
            std::ranges::any_of(session->filters,
                                [&](const std::string &filter) { return matches(filter, message.topic); }))
            queue(*session, packet);
}

void Broker::State::deliver_wills() {
    while (!wills.empty()) {
        const auto will = std::move(wills.front());
        wills.pop_front();
        deliver(will);
    }
}

std::string_view Broker::State::overdue_reason(const Session &session) const {
    const auto silence = *now - session.last_received;
    const bool waited_long = *now - session.since >= options.reply_timeout;
    if (session.stalled_since && *now - *session.stalled_since >= options.reply_timeout)
        return "it stopped reading";
    if (session.phase == Phase::refused && waited_long)
        return "it was refused and did not leave";
    if (session.phase == Phase::greeting && session.nothing_waits && !session.held && waited_long)
        return "it did not send a connect in time";
    const bool held_up = session.held && session.held->held_up;
    if (session.phase == Phase::connected && session.nothing_waits && !held_up &&
        session.longest_silence.count() > 0 && silence > session.longest_silence)
        return "it was silent for longer than one and a half times its keep-alive";
    return {};
}

void Broker::State::check_time(Session &session) {
    if (session.phase == Phase::closed)
        return;
    if (session.crowded && session.behind_for >= options.catch_up_time)
        return drop(session, too_slow);
    const auto reason = overdue_reason(session);
    if (reason.empty() && !session.nothing_waits)
        return;
    const bool seen_before = std::exchange(session.overdue, !reason.empty());
    if (reason.empty() || !seen_before)
        return;
    if (session.phase == Phase::refused)
        close(session);
    else
        drop(session, reason);
}

void Broker::State::write(Session &session) {
    if (session.phase == Phase::closed || session.ended || session.write_broken)
        return;
    const auto half = options.max_backlog_bytes / 2;
    const auto most =
        session.crowded ? std::max(max_write_bytes, session.outgoing.size() - half) : max_write_bytes;
    const auto piece = session.crowded ? half / fewest_polls_to_catch_up + 1 : max_write_bytes;
    std::size_t sent = 0;
    while (sent < session.outgoing.size() && sent < most) {
        const auto rest = std::span<const std::uint8_t>(session.outgoing).subspan(sent);
        const auto part = session.socket.write(
            {reinterpret_cast<const char *>(rest.data()), std::min({rest.size(), most - sent, piece})});
        if (part.outcome == tcp::Outcome::would_block)
            break;
        if (part.outcome != tcp::Outcome::moved) {
            session.write_broken = true;
            return forget_backlog(session);
        }
        sent += part.bytes;
    }
    session.outgoing.erase(session.outgoing.begin(),
                           session.outgoing.begin() + static_cast<std::ptrdiff_t>(sent));
    if (sent > 0 || session.outgoing.empty())
        session.stalled_since.reset();
    else if (!session.stalled_since)
        session.stalled_since = *now;
    session.crowded = session.crowded && busy(session);
    if (!session.crowded && !session.stalled_since)
        session.behind_for = {};
    if (session.phase == Phase::refused && session.outgoing.empty() && !session.finished_writing) {
        session.socket.finish_writing();
        session.finished_writing = true;
    }
}

void Broker::State::forget_backlog(Session &session) {
    session.outgoing.clear();
    session.stalled_since.reset();
    session.crowded = false;
    session.behind_for = {};
}

void Broker::State::make_room(Session &session, std::size_t bytes) {
    for (auto left = session.outgoing.size() + 1; !fits(session, bytes) && session.outgoing.size() < left;) {
        left = session.outgoing.size();
        write(session);
    }
}

void Broker::State::queue(Session &session, std::span<const std::uint8_t> bytes) {
    if (session.phase == Phase::closed || session.ended || session.write_broken)
        return;
    make_room(session, bytes.size());
    if (session.write_broken)
        return;
    if (!fits(session, bytes.size()))
        return drop(session, too_slow);
    session.outgoing.insert(session.outgoing.end(), bytes.begin(), bytes.end());
    work += bytes.size();
}

void Broker::State::close(Session &session) {
    if (session.phase == Phase::connected && session.will)
        wills.push_back(std::move(*session.will));
    session.phase = Phase::closed;
    session.socket.close();
    session.will.reset();
    session.filters.clear();
    session.incoming.clear();
    session.outgoing.clear();
    session.held.reset();
}

void Broker::State::lose(Session &session, std::string_view reason) {
    if (session.phase == Phase::connected)
        note(session, reason);
    close(session);
}

void Broker::State::drop(Session &session, std::string_view reason) {
    note(session, reason);
    ++dropped;
    close(session);
}

void Broker::State::note(const Session &session, std::string_view reason) {
    problem = session.identifier.empty() ? "a client without a name" : session.identifier;
    problem += ": ";
    problem += reason;
}

Broker::State::Session *Broker::State::find(std::string_view identifier) const {
    const auto found = std::ranges::find_if(sessions, [&](const std::unique_ptr<Session> &session) {
        return session->phase == Phase::connected && !session->named_here &&
               session->identifier == identifier;
    });
    return found == sessions.end() ? nullptr : found->get();
}

std::string Broker::State::new_identifier() {
    std::string identifier;
    do
        identifier = "client-" + std::to_string(++named);
    while (find(identifier));
    return identifier;
}

Broker::Broker(BrokerOptions options) : state_(std::make_unique<State>(options)) {
}

Broker::~Broker() = default;

void Broker::poll(Time now) {
    auto &state = *state_;
    state.advance(now);
    state.accept();
    state.serve_all();
    for (auto &session : state.sessions) {
        state.write(*session);
        state.check_time(*session);
    }
    state.deliver_wills();
    std::erase_if(state.sessions, [](const std::unique_ptr<State::Session> &session) {
        return session->phase == State::Phase::closed;
    });
}

std::uint16_t Broker::port() const {
    return state_->listener.port();
}

std::size_t Broker::connected() const {
    return state_->count(State::Phase::connected);
}

std::vector<std::string> Broker::identifiers() const {
    std::vector<std::string> names;
    for (const auto &session : state_->sessions)
        if (session->phase == State::Phase::connected)
            names.push_back(session->identifier);
    return names;
}

std::size_t Broker::retained() const {
    return state_->retained.size();
}

std::string_view Broker::problem() const {
    return state_->problem;
}

std::size_t Broker::dropped() const {
    return state_->dropped;
}

#endif

}
