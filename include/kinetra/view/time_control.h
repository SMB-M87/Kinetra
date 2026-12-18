#pragma once

#include <kinetra/simulation/clock.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace kinetra {

class TimeControl {
  public:
    static constexpr std::array<double, 4> speeds{1.0, 0.5, 0.25, 0.125};

    bool paused() const { return paused_; }
    void set_paused(bool paused) {
        paused_ = paused;
        if (!paused_) {
            queued_ = 0;
            to_tick_ = false;
        }
    }
    void toggle_pause() { set_paused(!paused_); }
    void request_step() { request_steps(1); }
    void request_steps(std::uint64_t count) {
        paused_ = true;
        queued_ = count;
        to_tick_ = false;
    }
    void run_to(std::uint64_t current, std::uint64_t target) {
        paused_ = true;
        queued_ = target > current ? target - current : 0;
        to_tick_ = queued_ > 0;
    }
    bool step_pending() const { return queued_ > 0; }
    std::uint64_t steps_pending() const { return queued_; }
    bool running_to() const { return to_tick_; }

    RunMode mode() {
        if (queued_ > 0 && !to_tick_) {
            --queued_;
            return RunMode::single_tick;
        }
        if (queued_ > 0)
            return RunMode::running;
        return paused_ ? RunMode::paused : RunMode::running;
    }
    std::uint64_t limit(std::uint64_t budget) const { return to_tick_ ? std::min(budget, queued_) : budget; }
    void ran(std::uint64_t ticks) {
        if (!to_tick_)
            return;
        queued_ -= std::min(ticks, queued_);
        to_tick_ = queued_ > 0;
    }
    double rate(double base_rate) const { return base_rate * speed(); }

    double speed() const { return speeds[index_]; }
    std::size_t speed_index() const { return index_; }
    std::string_view speed_label() const { return labels_[index_]; }
    void slower() {
        if (index_ + 1 < speeds.size())
            ++index_;
    }
    void faster() {
        if (index_ > 0)
            --index_;
    }
    void cycle_speed() { index_ = (index_ + 1) % speeds.size(); }

  private:
    static constexpr std::array<std::string_view, 4> labels_{"1x", "1/2x", "1/4x", "1/8x"};
    std::size_t index_{};
    std::uint64_t queued_{};
    bool paused_{}, to_tick_{};
};

}
