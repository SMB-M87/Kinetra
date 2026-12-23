#pragma once

#include <kinetra/network/mqtt_messenger.h>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::mqtt {

struct BrokerOptions {
    std::uint16_t port = 1883;
    std::size_t max_clients = 64;
    std::size_t max_packet_bytes = 64 * 1024;
    std::size_t max_backlog_bytes = 1024 * 1024;
    std::size_t max_subscriptions = 64;
    std::size_t max_retained = 1024;
    std::size_t max_retained_bytes = 512 * 1024;
    std::chrono::milliseconds reply_timeout{5000};
    std::chrono::milliseconds catch_up_time{2500};
};

class Broker {
  public:
    using Time = Messenger::Time;

    static constexpr std::size_t max_greeting = 16;
    static constexpr std::size_t max_work_per_poll = 1024 * 1024;

    explicit Broker(BrokerOptions options);
    ~Broker();
    Broker(const Broker &) = delete;
    Broker &operator=(const Broker &) = delete;

    void poll(Time now);

    std::uint16_t port() const;
    std::size_t connected() const;
    std::vector<std::string> identifiers() const;
    std::size_t retained() const;

    std::string_view problem() const;
    std::size_t dropped() const;

  private:
    struct State;
    std::unique_ptr<State> state_;
};

}
