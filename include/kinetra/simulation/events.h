#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {

template <std::movable Event> class EventLog {
  public:
    EventLog() = default;

    bool recording() const { return recording_; }
    void start() { recording_ = true; }
    void stop() { recording_ = false; }

    void add(Event event) {
        if (recording_)
            events_.push_back(std::move(event));
    }
    template <class Make>
        requires std::invocable<Make &> && std::convertible_to<std::invoke_result_t<Make &>, Event>
    void add_from(Make &&make) {
        if (recording_)
            events_.push_back(std::invoke(make));
    }

    std::span<const Event> events() const { return events_; }
    std::size_t size() const { return events_.size(); }
    bool empty() const { return events_.empty(); }
    void clear() { events_.clear(); }

  private:
    std::vector<Event> events_;
    bool recording_ = true;
};

}
