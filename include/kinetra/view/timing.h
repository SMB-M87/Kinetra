#pragma once

#include <kinetra/simulation/clock.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace kinetra {

class RateCounter {
  public:
    explicit RateCounter(double window = 0.5) : window_(window) {
        if (!std::isfinite(window) || window <= 0)
            throw std::invalid_argument("Invalid rate window");
    }
    void count(int events = 1) { events_ += events; }
    void advance(double elapsed) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        elapsed_ += elapsed;
        if (elapsed_ >= window_) {
            rate_ = events_ / elapsed_;
            elapsed_ = 0;
            events_ = 0;
        }
    }
    double rate() const { return rate_; }

  private:
    double window_, elapsed_{}, rate_{};
    int events_{};
};

class FrameTimes {
  public:
    static constexpr std::size_t capacity = 240;
    void record(double seconds) {
        if (!std::isfinite(seconds) || seconds < 0)
            throw std::invalid_argument("Frame time must be finite and nonnegative");
        samples_[(first_ + size_) % capacity] = seconds;
        if (size_ < capacity)
            ++size_;
        else
            first_ = (first_ + 1) % capacity;
    }
    std::size_t size() const { return size_; }
    double operator[](std::size_t index) const {
        if (index >= size_)
            throw std::out_of_range("Frame index out of range");
        return samples_[(first_ + index) % capacity];
    }
    double average() const {
        double sum = 0;
        for (std::size_t i = 0; i < size_; ++i)
            sum += (*this)[i];
        return size_ ? sum / double(size_) : 0;
    }
    double worst() const {
        double result = 0;
        for (std::size_t i = 0; i < size_; ++i)
            result = std::max(result, (*this)[i]);
        return result;
    }

  private:
    std::array<double, capacity> samples_{};
    std::size_t first_{}, size_{};
};

class FrameLimiter {
  public:
    explicit FrameLimiter(double interval) : interval_(interval) {
        if (!std::isfinite(interval) || interval <= 0)
            throw std::invalid_argument("Invalid frame interval");
    }
    double interval() const { return interval_; }
    double next(double now) {
        if (!std::isfinite(now))
            throw std::invalid_argument("Frame time must be finite");
        const double deadline = previous_ + interval_;
        if (!started_ || now > deadline + interval_) {
            started_ = true;
            previous_ = now;
            return now;
        }
        previous_ = deadline;
        return std::max(now, deadline);
    }
    void reset() { started_ = false; }

  private:
    double interval_, previous_{};
    bool started_{};
};

template <std::invocable Advance> std::uint64_t timed_ticks(TickBudget &budget, Advance &&advance) {
    const auto started = std::chrono::steady_clock::now();
    const std::uint64_t ran = std::forward<Advance>(advance)();
    budget.record(ran, std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count());
    return ran;
}

}
