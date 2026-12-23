#include "kinetra/network/mqtt_packet.h"

#include "kinetra/network/mqtt_topic.h"

#include <stdexcept>
#include <utility>

namespace kinetra::mqtt {

namespace {

enum class Kind : std::uint8_t {
    connect = 1,
    connack = 2,
    publish = 3,
    puback = 4,
    pubrec = 5,
    pubrel = 6,
    pubcomp = 7,
    subscribe = 8,
    suback = 9,
    unsubscribe = 10,
    unsuback = 11,
    pingreq = 12,
    pingresp = 13,
    disconnect = 14
};

constexpr std::string_view protocol_name = "MQTT";
constexpr std::string_view older_protocol_name = "MQIsdp";
constexpr std::uint8_t protocol_level = 4;

constexpr std::uint8_t request_flags = 0x02;
constexpr std::uint8_t suback_failure = 0x80;

constexpr std::size_t max_length_bytes = 4;
constexpr std::uint8_t length_continues = 0x80;
constexpr std::uint8_t length_bits = 0x7f;

namespace publish_flag {
constexpr std::uint8_t retain = 0x01;
constexpr std::uint8_t duplicate = 0x08;
constexpr unsigned qos_shift = 1;
}

namespace connect_flag {
constexpr std::uint8_t reserved = 0x01;
constexpr std::uint8_t clean_session = 0x02;
constexpr std::uint8_t will = 0x04;
constexpr unsigned will_qos_shift = 3;
constexpr std::uint8_t will_qos = 0x18;
constexpr std::uint8_t will_retain = 0x20;
constexpr std::uint8_t password = 0x40;
constexpr std::uint8_t user_name = 0x80;
}

constexpr std::string_view qos_two = "QoS 2 is not supported";
constexpr std::string_view qos_three = "QoS 3 does not exist";
constexpr std::string_view zero_packet_id = "the packet identifier is zero";
constexpr std::string_view bad_topic_name = "the topic name is not valid";
constexpr std::string_view bad_topic_filter = "the topic filter is not valid";

struct Refusal {
    DecodeStatus status = DecodeStatus::complete;
    std::string_view reason{};
};

DecodeResult refused(const Refusal &refusal) {
    return {.status = refusal.status, .packet = {}, .bytes = 0, .reason = refusal.reason};
}

class Reader {
  public:
    explicit Reader(std::span<const std::uint8_t> body) : rest_(body) {}

    bool finished() const { return rest_.empty(); }
    bool malformed() const { return refusal_.status == DecodeStatus::malformed; }
    bool refused() const { return refusal_.status != DecodeStatus::complete; }
    const Refusal &refusal() const { return refusal_; }

    void malformed(std::string_view reason) {
        if (!malformed())
            refusal_ = {DecodeStatus::malformed, reason};
        rest_ = {};
    }
    void unsupported(std::string_view reason) {
        if (!refused())
            refusal_ = {DecodeStatus::unsupported, reason};
    }
    void unsupported_version() {
        if (!refused())
            refusal_ = {DecodeStatus::unsupported_version, "the protocol is not MQTT 3.1.1"};
        rest_ = {};
    }
    void require(bool valid, std::string_view reason) {
        if (!valid)
            malformed(reason);
    }

    std::uint8_t byte() {
        const auto bytes = take(1);
        return bytes.empty() ? std::uint8_t{} : bytes[0];
    }
    std::uint16_t number() {
        const auto bytes = take(2);
        return bytes.empty() ? std::uint16_t{} : static_cast<std::uint16_t>(bytes[0] << 8 | bytes[1]);
    }
    std::uint16_t packet_id() {
        const auto id = number();
        require(id != 0, zero_packet_id);
        return id;
    }
    std::string binary() { return string_of(take(number())); }
    std::string text() {
        auto text = binary();
        require(text_valid(text), "a string is not valid UTF-8 or holds a null character");
        return text;
    }
    std::string rest() { return string_of(take(rest_.size())); }
    Qos qos(unsigned level) {
        if (level == 1)
            return Qos::at_least_once;
        if (level == 2)
            unsupported(qos_two);
        else
            require(level == 0, qos_three);
        return Qos::at_most_once;
    }
    Qos granted_qos(unsigned code) {
        require(code <= 3, "a SUBACK code is not a QoS and not 0x80, the code for a refusal");
        return qos(code);
    }
    Qos highest_supported_qos(unsigned requested) {
        const auto level = requested & 3u;
        require(requested == level, "reserved bits are set beside the QoS that a subscribe asks for");
        require(level <= 2, qos_three);
        return level == 0 ? Qos::at_most_once : Qos::at_least_once;
    }

  private:
    static std::string string_of(std::span<const std::uint8_t> bytes) { return {bytes.begin(), bytes.end()}; }

    std::span<const std::uint8_t> take(std::size_t count) {
        if (count > rest_.size()) {
            malformed("a field is longer than its packet");
            return {};
        }
        const auto taken = rest_.first(count);
        rest_ = rest_.subspan(count);
        return taken;
    }

    std::span<const std::uint8_t> rest_;
    Refusal refusal_{};
};

Will read_will(Reader &reader, std::uint8_t flags) {
    Will will;
    will.qos = reader.qos((flags & connect_flag::will_qos) >> connect_flag::will_qos_shift);
    will.retain = (flags & connect_flag::will_retain) != 0;
    will.topic = reader.text();
    reader.require(topic_name_valid(will.topic), bad_topic_name);
    will.payload = reader.binary();
    return will;
}

Connect read_connect(Reader &reader) {
    Connect connect;
    const auto name = reader.binary();
    const auto level = reader.byte();
    if (name == older_protocol_name || (name == protocol_name && level != protocol_level)) {
        reader.unsupported_version();
        return connect;
    }
    reader.require(name == protocol_name, "the protocol name is not MQTT");
    const auto flags = reader.byte();
    const auto has = [flags](std::uint8_t flag) { return (flags & flag) != 0; };
    reader.require(!has(connect_flag::reserved), "a reserved connect flag is set");
    reader.require(has(connect_flag::will) || !has(connect_flag::will_qos | connect_flag::will_retain),
                   "a will's settings are given without a will");
    reader.require(has(connect_flag::user_name) || !has(connect_flag::password),
                   "a password is given without a user name");
    connect.clean_session = has(connect_flag::clean_session);
    connect.keep_alive_seconds = reader.number();
    connect.client_id = reader.text();
    if (has(connect_flag::will))
        connect.will = read_will(reader, flags);
    if (has(connect_flag::user_name))
        connect.user_name = reader.text();
    if (has(connect_flag::password))
        connect.password = reader.binary();
    return connect;
}

ConnAck read_connack(Reader &reader) {
    const auto flags = reader.byte();
    const auto code = reader.byte();
    reader.require(flags <= 1, "a reserved acknowledge flag is set");
    reader.require(code <= static_cast<std::uint8_t>(ConnectCode::not_authorized),
                   "the connect return code does not exist");
    reader.require(flags == 0 || code == 0, "a refused connection has a session");
    return {.session_present = flags == 1, .code = static_cast<ConnectCode>(code)};
}

Publish read_publish(Reader &reader, std::uint8_t flags) {
    Publish publish;
    publish.retain = (flags & publish_flag::retain) != 0;
    publish.duplicate = (flags & publish_flag::duplicate) != 0;
    publish.qos = reader.qos((flags >> publish_flag::qos_shift) & 3u);
    publish.topic = reader.text();
    reader.require(topic_name_valid(publish.topic), bad_topic_name);
    if (publish.qos != Qos::at_most_once)
        publish.packet_id = reader.packet_id();
    publish.payload = reader.rest();
    return publish;
}

Subscribe read_subscribe(Reader &reader) {
    Subscribe subscribe;
    subscribe.packet_id = reader.packet_id();
    reader.require(!reader.finished(), "a subscribe has no topic filter");
    while (!reader.finished()) {
        Subscription subscription;
        subscription.filter = reader.text();
        reader.require(topic_filter_valid(subscription.filter), bad_topic_filter);
        subscription.qos = reader.highest_supported_qos(reader.byte());
        subscribe.subscriptions.push_back(std::move(subscription));
    }
    return subscribe;
}

SubAck read_suback(Reader &reader) {
    SubAck suback;
    suback.packet_id = reader.packet_id();
    reader.require(!reader.finished(), "a subscribe acknowledgement has no return code");
    while (!reader.finished()) {
        const auto code = reader.byte();
        if (code == suback_failure)
            suback.granted.push_back(std::nullopt);
        else
            suback.granted.push_back(reader.granted_qos(code));
    }
    return suback;
}

Unsubscribe read_unsubscribe(Reader &reader) {
    Unsubscribe unsubscribe;
    unsubscribe.packet_id = reader.packet_id();
    reader.require(!reader.finished(), "an unsubscribe has no topic filter");
    while (!reader.finished()) {
        auto filter = reader.text();
        reader.require(topic_filter_valid(filter), bad_topic_filter);
        unsubscribe.filters.push_back(std::move(filter));
    }
    return unsubscribe;
}

Packet read_body(Reader &reader, Kind kind, std::uint8_t flags) {
    switch (kind) {
    case Kind::connect:
        return read_connect(reader);
    case Kind::connack:
        return read_connack(reader);
    case Kind::publish:
        return read_publish(reader, flags);
    case Kind::puback:
        return PubAck{reader.packet_id()};
    case Kind::subscribe:
        return read_subscribe(reader);
    case Kind::suback:
        return read_suback(reader);
    case Kind::unsubscribe:
        return read_unsubscribe(reader);
    case Kind::unsuback:
        return UnsubAck{reader.packet_id()};
    case Kind::pingreq:
        return PingReq{};
    case Kind::pingresp:
        return PingResp{};
    case Kind::disconnect:
        return Disconnect{};
    case Kind::pubrec:
    case Kind::pubrel:
    case Kind::pubcomp:
        break;
    }
    reader.unsupported(qos_two);
    return Disconnect{};
}

Refusal check_publish_flags(std::uint8_t flags) {
    const auto qos = (flags >> publish_flag::qos_shift) & 3u;
    if (qos == 3)
        return {DecodeStatus::malformed, qos_three};
    if (qos == 2)
        return {DecodeStatus::unsupported, qos_two};
    if (qos == 0 && (flags & publish_flag::duplicate) != 0)
        return {DecodeStatus::malformed, "a QoS 0 publish is marked as sent again"};
    return {};
}

Refusal check_first_byte(Kind kind, std::uint8_t flags) {
    if (kind < Kind::connect || kind > Kind::disconnect)
        return {DecodeStatus::malformed, "the packet type is reserved"};
    if (kind == Kind::publish)
        return check_publish_flags(flags);
    const bool request = kind == Kind::pubrel || kind == Kind::subscribe || kind == Kind::unsubscribe;
    if (flags != (request ? request_flags : 0))
        return {DecodeStatus::malformed, "the flags of the packet type are wrong"};
    if (kind == Kind::pubrec || kind == Kind::pubrel || kind == Kind::pubcomp)
        return {DecodeStatus::unsupported, qos_two};
    return {};
}

std::optional<std::size_t> fixed_length(Kind kind) {
    switch (kind) {
    case Kind::connack:
    case Kind::puback:
    case Kind::unsuback:
        return 2;
    case Kind::pingreq:
    case Kind::pingresp:
    case Kind::disconnect:
        return 0;
    default:
        return std::nullopt;
    }
}

struct Length {
    std::size_t value{};
    std::size_t bytes{};
    bool ended{};
};

Length read_length(std::span<const std::uint8_t> bytes) {
    Length length;
    while (!length.ended && length.bytes < bytes.size() && length.bytes < max_length_bytes) {
        const auto byte = bytes[length.bytes];
        length.value |= static_cast<std::size_t>(byte & length_bits) << (7 * length.bytes);
        length.ended = (byte & length_continues) == 0;
        ++length.bytes;
    }
    return length;
}

void require(bool valid, std::string_view reason) {
    if (!valid)
        throw std::invalid_argument("MQTT packet: " + std::string(reason));
}

class Writer {
  public:
    void byte(std::uint8_t value) { bytes_.push_back(value); }
    void number(std::uint16_t value) {
        byte(static_cast<std::uint8_t>(value >> 8));
        byte(static_cast<std::uint8_t>(value & 0xff));
    }
    void packet_id(std::uint16_t id) {
        require(id != 0, zero_packet_id);
        number(id);
    }
    void raw(std::string_view text) { bytes_.insert(bytes_.end(), text.begin(), text.end()); }
    void binary(std::string_view text) {
        require(text.size() <= max_string_bytes, "a field is longer than 65535 bytes");
        number(static_cast<std::uint16_t>(text.size()));
        raw(text);
    }
    void text(std::string_view text) {
        require(text_valid(text), "a string is not valid UTF-8, holds a null character or is too long");
        binary(text);
    }
    void topic_name(std::string_view name) {
        require(topic_name_valid(name), bad_topic_name);
        binary(name);
    }
    void topic_filter(std::string_view filter) {
        require(topic_filter_valid(filter), bad_topic_filter);
        binary(filter);
    }

    std::vector<std::uint8_t> packet(Kind kind, std::uint8_t flags = 0) const {
        require(bytes_.size() <= max_remaining_length, "the packet is longer than MQTT allows");
        std::vector<std::uint8_t> packet;
        packet.reserve(1 + max_length_bytes + bytes_.size());
        packet.push_back(static_cast<std::uint8_t>(static_cast<unsigned>(kind) << 4 | flags));
        auto length = bytes_.size();
        for (; length > length_bits; length >>= 7)
            packet.push_back(static_cast<std::uint8_t>((length & length_bits) | length_continues));
        packet.push_back(static_cast<std::uint8_t>(length));
        packet.insert(packet.end(), bytes_.begin(), bytes_.end());
        return packet;
    }

  private:
    std::vector<std::uint8_t> bytes_;
};

std::uint8_t qos_bits(Qos qos) {
    require(qos == Qos::at_most_once || qos == Qos::at_least_once, "the QoS is not 0 or 1");
    return static_cast<std::uint8_t>(qos);
}

std::uint8_t connect_flags(const Connect &connect) {
    unsigned flags = 0;
    if (connect.clean_session)
        flags |= connect_flag::clean_session;
    if (connect.will) {
        flags |= connect_flag::will;
        flags |= static_cast<unsigned>(qos_bits(connect.will->qos)) << connect_flag::will_qos_shift;
        if (connect.will->retain)
            flags |= connect_flag::will_retain;
    }
    if (connect.user_name)
        flags |= connect_flag::user_name;
    if (connect.password)
        flags |= connect_flag::password;
    return static_cast<std::uint8_t>(flags);
}

std::vector<std::uint8_t> write(const Connect &connect) {
    require(connect.user_name || !connect.password, "a password is given without a user name");
    require(!connect.client_id.empty() || connect.clean_session,
            "an empty client identifier needs a clean session");
    Writer out;
    out.binary(protocol_name);
    out.byte(protocol_level);
    out.byte(connect_flags(connect));
    out.number(connect.keep_alive_seconds);
    out.text(connect.client_id);
    if (connect.will) {
        out.topic_name(connect.will->topic);
        out.binary(connect.will->payload);
    }
    if (connect.user_name)
        out.text(*connect.user_name);
    if (connect.password)
        out.binary(*connect.password);
    return out.packet(Kind::connect);
}

std::vector<std::uint8_t> write(const ConnAck &connack) {
    require(connack.code <= ConnectCode::not_authorized, "the connect return code does not exist");
    require(!connack.session_present || connack.code == ConnectCode::accepted,
            "a refused connection has a session");
    Writer out;
    out.byte(connack.session_present ? 1 : 0);
    out.byte(static_cast<std::uint8_t>(connack.code));
    return out.packet(Kind::connack);
}

std::vector<std::uint8_t> write(const Publish &publish) {
    const bool acknowledged = publish.qos != Qos::at_most_once;
    require(acknowledged || !publish.duplicate, "a QoS 0 publish is marked as sent again");
    require(acknowledged || publish.packet_id == 0, "a QoS 0 publish has a packet identifier");
    Writer out;
    out.topic_name(publish.topic);
    if (acknowledged)
        out.packet_id(publish.packet_id);
    out.raw(publish.payload);
    unsigned flags = static_cast<unsigned>(qos_bits(publish.qos)) << publish_flag::qos_shift;
    if (publish.retain)
        flags |= publish_flag::retain;
    if (publish.duplicate)
        flags |= publish_flag::duplicate;
    return out.packet(Kind::publish, static_cast<std::uint8_t>(flags));
}

std::vector<std::uint8_t> write(const Subscribe &subscribe) {
    require(!subscribe.subscriptions.empty(), "a subscribe has no topic filter");
    Writer out;
    out.packet_id(subscribe.packet_id);
    for (const auto &subscription : subscribe.subscriptions) {
        out.topic_filter(subscription.filter);
        out.byte(qos_bits(subscription.qos));
    }
    return out.packet(Kind::subscribe, request_flags);
}

std::vector<std::uint8_t> write(const SubAck &suback) {
    require(!suback.granted.empty(), "a subscribe acknowledgement has no return code");
    Writer out;
    out.packet_id(suback.packet_id);
    for (const auto &granted : suback.granted)
        out.byte(granted ? qos_bits(*granted) : suback_failure);
    return out.packet(Kind::suback);
}

std::vector<std::uint8_t> write(const Unsubscribe &unsubscribe) {
    require(!unsubscribe.filters.empty(), "an unsubscribe has no topic filter");
    Writer out;
    out.packet_id(unsubscribe.packet_id);
    for (const auto &filter : unsubscribe.filters)
        out.topic_filter(filter);
    return out.packet(Kind::unsubscribe, request_flags);
}

std::vector<std::uint8_t> write_acknowledgement(Kind kind, std::uint16_t packet_id) {
    Writer out;
    out.packet_id(packet_id);
    return out.packet(kind);
}

std::vector<std::uint8_t> write(const PubAck &puback) {
    return write_acknowledgement(Kind::puback, puback.packet_id);
}

std::vector<std::uint8_t> write(const UnsubAck &unsuback) {
    return write_acknowledgement(Kind::unsuback, unsuback.packet_id);
}

std::vector<std::uint8_t> write(const PingReq &) {
    return Writer{}.packet(Kind::pingreq);
}

std::vector<std::uint8_t> write(const PingResp &) {
    return Writer{}.packet(Kind::pingresp);
}

std::vector<std::uint8_t> write(const Disconnect &) {
    return Writer{}.packet(Kind::disconnect);
}

DecodeResult incomplete(std::size_t bytes) {
    return {.status = DecodeStatus::incomplete, .packet = {}, .bytes = bytes, .reason = {}};
}

}

std::vector<std::uint8_t> encode(const Packet &packet) {
    return std::visit([](const auto &held) { return write(held); }, packet);
}

DecodeResult decode(std::span<const std::uint8_t> stream, std::size_t max_packet_bytes) {
    if (stream.empty())
        return incomplete(1);
    const auto kind = static_cast<Kind>(stream[0] >> 4);
    const auto flags = static_cast<std::uint8_t>(stream[0] & 0x0f);
    if (const auto refusal = check_first_byte(kind, flags); refusal.status != DecodeStatus::complete)
        return refused(refusal);

    const auto length = read_length(stream.subspan(1));
    if (!length.ended) {
        if (length.bytes == max_length_bytes)
            return refused({DecodeStatus::malformed, "the remaining length is longer than four bytes"});
        return incomplete(stream.size() + 1);
    }
    if (const auto fixed = fixed_length(kind); fixed && length.value != *fixed)
        return refused({DecodeStatus::malformed, "the remaining length does not fit the packet type"});
    const auto header_bytes = 1 + length.bytes;
    const auto packet_bytes = header_bytes + length.value;
    if (packet_bytes > max_packet_bytes)
        return refused({DecodeStatus::too_large, "the packet is larger than the limit"});
    if (stream.size() < packet_bytes)
        return incomplete(packet_bytes);

    Reader reader(stream.subspan(header_bytes, length.value));
    auto packet = read_body(reader, kind, flags);
    reader.require(reader.finished(), "bytes are left after the last field");
    if (reader.refused())
        return refused(reader.refusal());
    return {
        .status = DecodeStatus::complete, .packet = std::move(packet), .bytes = packet_bytes, .reason = {}};
}

}
