#pragma once

#include <kinetra/network/mqtt_messenger.h>

#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::mqtt {

class MemoryMessenger;

class MemoryBus {
  public:
    MemoryBus() = default;
    MemoryBus(const MemoryBus &) = delete;
    MemoryBus &operator=(const MemoryBus &) = delete;

    std::optional<std::string> retained(std::string_view topic) const;

  private:
    friend class MemoryMessenger;

    void deliver(const Message &message);

    std::map<std::string, std::string, std::less<>> retained_{};
    std::vector<MemoryMessenger *> members_{};
};

class MemoryMessenger final : public Messenger {
  public:
    explicit MemoryMessenger(MemoryBus &bus, std::optional<Message> will = {});
    ~MemoryMessenger() override;

    std::vector<Message> poll(Time now) override;
    bool connected() const override { return connected_; }
    std::size_t connections() const override { return connections_; }
    bool publish(const Message &message) override;
    void subscribe(std::string_view filter) override;
    void unsubscribe(std::string_view filter) override;

    void drop();
    void restore();

  private:
    friend class MemoryBus;

    void take_retained(std::string_view filter);

    MemoryBus &bus_;
    std::optional<Message> will_{};
    std::vector<std::string> filters_{};
    std::vector<Message> inbox_{};
    std::size_t connections_{};
    bool connected_{};
};

}
