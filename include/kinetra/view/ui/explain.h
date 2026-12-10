#pragma once
// What the UI kit shows, for explain mode (SMB-M87/Kinetra-Lab#701): every widget call
// registers its rectangle and the id of the card that explains it, and the cards themselves
// come from card blocks in the docs (tools/make_cards.py). Headless, so a test reads what a
// frame drew without a window. Explain mode, which looks up the card under the pointer, and
// the check that every element has a card come later.

#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>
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

/// What a card says about one concept, written as a card block in the docs and compiled in by
/// `tools/make_cards.py` (format: docs/documentation.md, "Card blocks"). `source` is the page
/// and heading the block stands under, such as `labs/demo/README.md#layers`, so a card links
/// back to its docs.
struct ExplainCard {
    std::string id;
    std::string title;
    std::string what;
    std::string why;
    std::string try_this;
    std::string source;

    bool operator==(const ExplainCard &) const = default;
};

/// Every card of an application, looked up by id. `make_cards.py` has already refused a
/// duplicate id; should one reach the catalog anyway, the first card with that id wins.
class CardCatalog {
  public:
    CardCatalog() = default;
    explicit CardCatalog(std::vector<ExplainCard> cards) : cards_(std::move(cards)) {}

    /// The card with id `id`, or null when there is none.
    const ExplainCard *find(std::string_view id) const {
        const auto found = std::find_if(cards_.begin(), cards_.end(),
                                        [id](const ExplainCard &card) { return card.id == id; });
        return found == cards_.end() ? nullptr : &*found;
    }
    /// Whether a card with id `id` exists.
    bool contains(std::string_view id) const { return find(id) != nullptr; }
    /// Every card, in the order the generated source lists them (sorted by id).
    const std::vector<ExplainCard> &cards() const { return cards_; }

  private:
    std::vector<ExplainCard> cards_;
};

} // namespace kinetra::ui
