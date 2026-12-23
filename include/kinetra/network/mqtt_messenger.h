#pragma once

#include <chrono>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::mqtt {

struct Message {
    std::string topic{};
    std::string payload{};
    bool retain{};
    friend bool operator==(const Message &, const Message &) = default;
};

class Messenger {
  public:
    using Time = std::chrono::steady_clock::time_point;

    virtual ~Messenger() = default;
    Messenger(const Messenger &) = delete;
    Messenger &operator=(const Messenger &) = delete;

    virtual std::vector<Message> poll(Time now) = 0;

    virtual bool connected() const = 0;
    virtual std::size_t connections() const = 0;

    virtual bool publish(const Message &message) = 0;
    virtual void subscribe(std::string_view filter) = 0;
    virtual void unsubscribe(std::string_view filter) = 0;

  protected:
    Messenger() = default;
};

}
