#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {

/// A log of the events of a simulation, of the application's own event type, in the order
/// they were added.
///
/// The systems of a tick add events; counters, an event dump and inspectors read them. The
/// log only observes: no decision of the simulation reads it, so a run with recording off
/// gives the same result as one with it on. A log records from the start; stop() pauses it
/// and start() resumes it, and the events recorded so far stay either way. Building an event
/// can cost more than the tick needs; add_from() builds one only while the log records.
///
/// The log holds its events by value. Its memory grows with every event until clear(); an
/// application that records a long run clears the log after it read the events, or records
/// only when asked to.
template <std::movable Event> class EventLog {
  public:
    /// An empty log that records.
    EventLog() = default;

    /// Whether add() and add_from() append events.
    bool recording() const { return recording_; }
    /// Appends the events of later add() and add_from() calls again.
    void start() { recording_ = true; }
    /// Ignores later add() and add_from() calls until start(); the events so far stay.
    void stop() { recording_ = false; }

    /// Appends `event` while recording; does nothing otherwise.
    void add(Event event) {
        if (recording_)
            events_.push_back(std::move(event));
    }
    /// Appends the event that `make()` returns while recording; does not call `make`
    /// otherwise. An exception from `make` propagates and appends nothing.
    template <class Make>
        requires std::invocable<Make &> && std::convertible_to<std::invoke_result_t<Make &>, Event>
    void add_from(Make &&make) {
        if (recording_)
            events_.push_back(std::invoke(make));
    }

    /// The events, oldest first. Valid until the next add(), add_from() or clear().
    std::span<const Event> events() const { return events_; }
    /// The number of events.
    std::size_t size() const { return events_.size(); }
    /// Whether the log holds no events.
    bool empty() const { return events_.empty(); }
    /// Removes every event; recording stays as it is.
    void clear() { events_.clear(); }

  private:
    std::vector<Event> events_;
    bool recording_ = true;
};

} // namespace kinetra
