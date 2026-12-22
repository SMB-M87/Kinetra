#pragma once

#include <kinetra/runtime/frame_history.h>

#include <cstddef>
#include <cstdint>
#include <deque>
#include <memory>
#include <optional>

namespace kinetra::detail {
struct Shrink {
    int columns{1}, rows{1};
    int width{}, height{};
    friend bool operator==(const Shrink &, const Shrink &) = default;
};

std::size_t kept_frame_count(const FrameHistorySettings &settings);
Shrink shrink_for(const FrameHistorySettings &settings, int width, int height);

class FrameRing {
  public:
    using Slot = std::uint64_t;
    static constexpr double longest_repeat = 1;

    explicit FrameRing(const FrameHistorySettings &settings);

    const FrameHistorySettings &settings() const { return settings_; }
    void advance(double seconds);
    std::optional<Slot> take_due();
    void add(Slot slot, std::shared_ptr<const KeptFrame> frame);
    void forget();
    KeptFrames frames() const { return {frames_.begin(), frames_.end()}; }

  private:
    void push(std::shared_ptr<const KeptFrame> frame);

    FrameHistorySettings settings_;
    std::size_t capacity_;
    double time_{};
    std::optional<Slot> taken_, added_;
    std::deque<std::shared_ptr<const KeptFrame>> frames_;
};
}
