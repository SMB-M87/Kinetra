#pragma once
// Where debug labels go on screen so that they do not cover each other, without a window.
// DebugLabels (kinetra/runtime/debug_shapes.h) draws them.

#include <kinetra/simulation/math.h>

#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace kinetra {

/// How a LabelStack places its labels, in logical screen pixels with y down. The defaults
/// are the sizes Kinetra-Lab's i4sim draws its name labels with.
struct LabelStackStyle {
    /// From a label's anchor to the middle of its text's top edge: with the default the text
    /// stands centered 16 pixels above the anchor.
    Vec2 offset{0, -16};
    /// How far a label moves up each time it overlaps a label placed before it; above 0.
    float step = 14;
    /// Space around a label's text that the text of no other label may enter: two labels are
    /// apart when their text boxes, each grown by `margin` on every side, do not overlap.
    /// Touching counts as overlap. Not negative.
    float margin = 3;
};

/// Places labels above their anchors in screen space, each moved up until it is clear of the
/// labels placed before it, so the names of a dense row of bodies stay readable. The first
/// label stays where the style puts it; a later one moves up by `step` while it overlaps an
/// earlier one, at most once more than there are earlier labels, and then stays where it is
/// even if it still overlaps, so a frame never loops on a pathological scene. Placement
/// depends on the order of the calls and is exact: the same calls give the same bits.
///
/// Holds the boxes of the labels it placed; start a new stack, or clear() this one, for every
/// frame. Not thread-safe.
class LabelStack {
  public:
    /// A stack that places labels by `style`. Throws std::invalid_argument for a nonfinite
    /// offset, a step that is not finite and above zero, or a margin that is not finite and
    /// at least zero.
    explicit LabelStack(LabelStackStyle style = {}) : style_(style) {
        if (!finite(style.offset) || !std::isfinite(style.step) || style.step <= 0 ||
            !std::isfinite(style.margin) || style.margin < 0)
            throw std::invalid_argument("Invalid label stack style");
    }

    /// Places a label whose text is `size` pixels wide and high for the screen point
    /// `anchor`, and returns the top-left corner of its text. The label is centered on the
    /// anchor's x at `style().offset` and moved up while it overlaps an earlier label (see
    /// the class). Throws std::invalid_argument for a nonfinite anchor or a size that is not
    /// finite and at least zero, placing nothing.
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

    /// The text box of every label placed so far, grown by the margin, in the order placed.
    std::span<const Aabb> placed() const { return placed_; }
    /// Forgets every label placed, keeping the style.
    void clear() { placed_.clear(); }
    const LabelStackStyle &style() const { return style_; }

  private:
    /// The text box of a label at `label` with `size`, grown by the margin. Written as
    /// `label + (size + margin)` so that the bits match the sums i4sim computed by hand.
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

} // namespace kinetra
