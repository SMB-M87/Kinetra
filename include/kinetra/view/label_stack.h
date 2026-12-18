#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace kinetra {

struct LabelStackStyle {
    Vec2 offset{0, -16};
    float step = 14;
    float margin = 3;
};

class LabelStack {
  public:
    explicit LabelStack(LabelStackStyle style = {}) : style_(style) {
        if (!finite(style.offset) || !std::isfinite(style.step) || style.step <= 0 ||
            !std::isfinite(style.margin) || style.margin < 0)
            throw std::invalid_argument("Invalid label stack style");
    }

    Vec2 place(Vec2 anchor, Vec2 size) {
        if (!finite(anchor) || !finite(size) || size.x < 0 || size.y < 0)
            throw std::invalid_argument("A label requires a finite anchor and a finite, non-negative size");
        Vec2 label = anchor + Vec2{style_.offset.x - size.x / 2, style_.offset.y};
        Aabb box = bounds(label, size);
        for (std::size_t attempt = 0; attempt <= placed_.size() && overlaps_placed(box); ++attempt) {
            label.y -= style_.step;
            box = bounds(label, size);
        }
        placed_.push_back(box);
        return label;
    }

    std::span<const Aabb> placed() const { return placed_; }
    void clear() { placed_.clear(); }
    const LabelStackStyle &style() const { return style_; }

  private:
    Aabb bounds(Vec2 label, Vec2 size) const {
        const Vec2 margin{style_.margin, style_.margin};
        return {label - margin, label + (size + margin)};
    }
    bool overlaps_placed(const Aabb &box) const {
        for (const auto &other : placed_)
            if (box.overlaps(other))
                return true;
        return false;
    }

    LabelStackStyle style_;
    std::vector<Aabb> placed_;
};

}
