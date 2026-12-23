#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace kinetra::mqtt {

inline constexpr std::size_t max_remaining_length = 268'435'455;

enum class Qos : std::uint8_t { at_most_once = 0, at_least_once = 1 };

enum class ConnectCode : std::uint8_t {
    accepted = 0,
    unacceptable_protocol_version = 1,
    identifier_rejected = 2,
    server_unavailable = 3,
    bad_user_name_or_password = 4,
    not_authorized = 5
};

struct Will {
    std::string topic{};
    std::string payload{};
    Qos qos{};
    bool retain{};
    friend bool operator==(const Will &, const Will &) = default;
};

struct Connect {
    std::string client_id{};
    bool clean_session = true;
    std::uint16_t keep_alive_seconds{};
    std::optional<Will> will{};
    std::optional<std::string> user_name{};
    std::optional<std::string> password{};
    friend bool operator==(const Connect &, const Connect &) = default;
};

struct ConnAck {
    bool session_present{};
    ConnectCode code{};
    friend bool operator==(const ConnAck &, const ConnAck &) = default;
};

struct Publish {
    std::string topic{};
    std::string payload{};
    Qos qos{};
    bool retain{};
    bool duplicate{};
    std::uint16_t packet_id{};
    friend bool operator==(const Publish &, const Publish &) = default;
};

struct PubAck {
    std::uint16_t packet_id{};
    friend bool operator==(const PubAck &, const PubAck &) = default;
};

struct Subscription {
    std::string filter{};
    Qos qos{};
    friend bool operator==(const Subscription &, const Subscription &) = default;
};

struct Subscribe {
    std::uint16_t packet_id{};
    std::vector<Subscription> subscriptions{};
    friend bool operator==(const Subscribe &, const Subscribe &) = default;
};

struct SubAck {
    std::uint16_t packet_id{};
    std::vector<std::optional<Qos>> granted{};
    friend bool operator==(const SubAck &, const SubAck &) = default;
};

struct Unsubscribe {
    std::uint16_t packet_id{};
    std::vector<std::string> filters{};
    friend bool operator==(const Unsubscribe &, const Unsubscribe &) = default;
};

struct UnsubAck {
    std::uint16_t packet_id{};
    friend bool operator==(const UnsubAck &, const UnsubAck &) = default;
};

struct PingReq {
    friend bool operator==(const PingReq &, const PingReq &) = default;
};

struct PingResp {
    friend bool operator==(const PingResp &, const PingResp &) = default;
};

struct Disconnect {
    friend bool operator==(const Disconnect &, const Disconnect &) = default;
};

using Packet = std::variant<Connect, ConnAck, Publish, PubAck, Subscribe, SubAck, Unsubscribe, UnsubAck,
                            PingReq, PingResp, Disconnect>;

std::vector<std::uint8_t> encode(const Packet &packet);

enum class DecodeStatus : std::uint8_t {
    complete,
    incomplete,
    malformed,
    unsupported,
    unsupported_version,
    too_large
};

struct DecodeResult {
    DecodeStatus status = DecodeStatus::incomplete;
    std::optional<Packet> packet{};
    std::size_t bytes{};
    std::string_view reason{};
};

DecodeResult decode(std::span<const std::uint8_t> stream, std::size_t max_packet_bytes);

}
