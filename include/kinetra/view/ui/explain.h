#pragma once
// What the UI kit shows, for explain mode (SMB-M87/Kinetra-Lab#701): every widget call
// registers its rectangle and the id of the card that explains it. Headless, so a test reads
// what a frame drew without a window. This step registers only; explain mode, which looks up
// the card under the pointer, and the check that every element has a card come later.

#include <kinetra/view/ui/layout.h>

#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

/// One thing on screen and the card that explains it. `card` is an id such as
/// `demo.layer.velocity` (`<lab>.<kind>.<name>`); empty means the caller gave none, which the
/// check for unexplained elements reports.
struct ExplainEntry {
    Rect rect{};
    std::string card;

    bool operator==(const ExplainEntry &) const = default;
};

/// What one frame drew, in drawing order: a later entry lies on top of an earlier one.
class ExplainRegistry {
  public:
    /// Records that `rect` shows what card `card` explains; an empty `card` records an element
    /// without one.
    void add(Rect rect, std::string_view card) { entries_.push_back({rect, std::string(card)}); }
    /// Every entry, bottom-most first.
    const std::vector<ExplainEntry> &entries() const { return entries_; }
    /// Forgets every entry, for the next frame.
    void clear() { entries_.clear(); }

  private:
    std::vector<ExplainEntry> entries_;
};

} // namespace kinetra::ui
