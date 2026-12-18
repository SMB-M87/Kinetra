#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/view/gestures.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>

namespace kinetra {

struct Pressing {
    std::uint64_t touch{};
    Vec2 at{};
    float share{};
};

struct LongPressed {
    std::uint64_t touch{};
    Vec2 at{};
};

class LongPress {
  public:
    explicit LongPress(double seconds = 0.4)
        : seconds_(seconds > 0 && std::isfinite(seconds) ? seconds : 0.4) {}

    std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {
        const double step = std::isfinite(elapsed) && elapsed > 0 ? elapsed : 0;
        released_ = fired_ && (!press || press->touch != *fired_);
        if (released_)
            fired_.reset();
        if (!press || (fired_ && press->touch == *fired_)) {
            pressing_.reset();
            return std::nullopt;
        }
        if (!pressing_ || pressing_->touch != press->touch) {
            pressing_ = Pressing{press->touch, press->position, 0};
            held_ = 0;
            return std::nullopt;
        }
        held_ += step;
        pressing_->at = press->position;
        if (held_ >= seconds_) {
            fired_ = press->touch;
            pressing_.reset();
            return LongPressed{press->touch, press->position};
        }
        pressing_->share = std::min(static_cast<float>(held_ / seconds_), std::nextafter(1.0f, 0.0f));
        return std::nullopt;
    }

    const std::optional<Pressing> &pressing() const { return pressing_; }
    const std::optional<std::uint64_t> &pressed() const { return fired_; }
    bool released() const { return released_; }

  private:
    double seconds_;
    std::optional<Pressing> pressing_;
    double held_{};
    std::optional<std::uint64_t> fired_;
    bool released_{};
};

}
