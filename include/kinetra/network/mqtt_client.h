#pragma once

#include <kinetra/network/mqtt_messenger.h>
#include <kinetra/network/mqtt_packet.h>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::mqtt {

struct ClientOptions {
    std::string host = "localhost";
    std::uint16_t port = 1883;
    std::string client_id{};
    std::optional<Will> will{};
    std::size_t max_packet_bytes = 64 * 1024;
    std::size_t max_backlog_bytes = 1024 * 1024;
    std::chrono::seconds keep_alive{15};
    std::chrono::milliseconds reply_timeout{5000};
    std::chrono::milliseconds first_pause{500};
    std::chrono::milliseconds longest_pause{30000};
};

enum class ClientState : std::uint8_t { waiting, connecting, connected, leaving, closed };

class Client final : public Messenger {
  public:
    static constexpr std::size_t max_bytes_per_poll = 256 * 1024;

    explicit Client(ClientOptions options);
    ~Client() override;

    std::vector<Message> poll(Time now) override;
    bool connected() const override;
    std::size_t connections() const override;
    bool publish(const Message &message) override;
    void subscribe(std::string_view filter) override;
    void unsubscribe(std::string_view filter) override;

    void disconnect();
    bool left_cleanly() const;

    ClientState state() const;
    std::string_view problem() const;
    std::size_t backlog_bytes() const;
    std::size_t dropped() const;
    std::size_t oversized() const;

  private:
    struct State;
    std::unique_ptr<State> state_;
};

}
