#pragma once

#include <kinetra/view/debug_menu.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace kinetra {

enum class FrameRateMode {
    vsync,
    limit,
    uncapped,
};

class FrameRateSetting {
  public:
    static constexpr std::uint64_t slowest = 1, fastest = 1000;
    static constexpr double uncapped_rate = 60;

    FrameRateSetting() = default;
    FrameRateSetting(const FrameRateSetting &) = delete;
    FrameRateSetting &operator=(const FrameRateSetting &) = delete;

    DebugEntry entry(int depth = 1) {
        auto row = debug_rate(
            "FPS", [this] { return limit_; },
            [this](std::uint64_t value) {
                limit_ = value;
                mode_ = FrameRateMode::limit;
            },
            slowest, fastest, depth);
        row.value = [this] {
            switch (mode_) {
            case FrameRateMode::vsync:
                return std::string("VSYNC");
            case FrameRateMode::uncapped:
                return std::string("UNCAPPED");
            default:
                return std::to_string(limit_);
            }
        };
        row.action = [this] {
            mode_ = mode_ == FrameRateMode::vsync   ? FrameRateMode::limit
                    : mode_ == FrameRateMode::limit ? FrameRateMode::uncapped
                                                    : FrameRateMode::vsync;
        };
        return row;
    }
    FrameRateMode mode() const { return mode_; }
    std::uint64_t limit() const { return limit_; }

    template <class Pacer> void apply(Pacer &pacer) {
        using Pacing = decltype(pacer.pacing());
        if (!synchronized_) {
            synchronized_ = true;
            const auto pacing = pacer.pacing();
            mode_ = pacing == Pacing::vsync     ? FrameRateMode::vsync
                    : pacing == Pacing::limited ? FrameRateMode::limit
                                                : FrameRateMode::uncapped;
            limit_ = std::clamp<std::uint64_t>(
                static_cast<std::uint64_t>(std::lround(1 / pacer.frame_interval())), slowest, fastest);
        } else if (mode_ != applied_mode_ || limit_ != applied_limit_) {
            pacer.frame_limit(static_cast<double>(limit_));
            pacer.limit_frames(mode_ != FrameRateMode::uncapped);
            if (pacer.vsync(mode_ == FrameRateMode::vsync) != (mode_ == FrameRateMode::vsync))
                mode_ = pacer.pacing() == Pacing::vsync ? FrameRateMode::vsync : FrameRateMode::limit;
        }
        applied_mode_ = mode_;
        applied_limit_ = limit_;
        interval_ = mode_ == FrameRateMode::uncapped ? 1 / uncapped_rate : pacer.frame_interval();
    }
    double interval() const { return interval_; }

  private:
    FrameRateMode mode_{FrameRateMode::vsync}, applied_mode_{FrameRateMode::vsync};
    std::uint64_t limit_{60}, applied_limit_{60};
    double interval_{1 / uncapped_rate};
    bool synchronized_{};
};

}
