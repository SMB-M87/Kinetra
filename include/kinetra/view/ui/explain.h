#pragma once
// What the UI kit shows, for explain mode (SMB-M87/Kinetra-Lab#701): every widget call
// registers its rectangle and the id of the card that explains it, and the cards themselves
// come from card blocks in the docs (tools/make_cards.py). Headless, so a test reads what a
// frame drew without a window. Explain mode, which looks up the card under the pointer, and
// the check that every element has a card are in runtime/ui/explain_mode.h. The tour's steps
// and the hints' lines are content too; runtime/ui/tour.h and runtime/ui/hints.h show them.

#include <kinetra/view/actions.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cstddef>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra::ui {

/// One thing on screen and the card that explains it. `card` is an id such as
/// `demo.layer.velocity` (`<lab>.<kind>.<name>`); empty means the caller gave none, which the
/// check for unexplained elements reports.
///
/// A widget is a rectangle `rect` in logical screen pixels. A world object (`world` true) is a
/// convex shape in world units instead: the registry's world_points() from `first`, `count` of
/// them, in either winding, grown by `radius`; its `rect` is empty. It is looked up through the
/// camera the frame was drawn with, so it is hit wherever the camera moved it.
struct ExplainEntry {
    Rect rect{};
    std::string card;
    bool world{};
    std::size_t first{};
    std::size_t count{};
    float radius{};
    bool operator==(const ExplainEntry &) const = default;
};

/// What one frame drew, in drawing order: a later entry lies on top of an earlier one.
class ExplainRegistry {
  public:
    /// Records that `rect` shows what card `card` explains; an empty `card` records an element
    /// without one.
    void add(Rect rect, std::string_view card) {
        entries_.push_back({rect, std::string(card), false, 0, 0, 0});
    }
    /// Records a world object: the convex polygon `core` in world units, in either winding
    /// (convex_shape() of simulation/geometry.h gives it counterclockwise), grown by `radius`
    /// (a circle is its center with its radius). An empty `core` records nothing.
    void add_world(std::span<const Vec2> core, float radius, std::string_view card) {
        if (core.empty())
            return;
        entries_.push_back({Rect{}, std::string(card), true, world_points_.size(), core.size(), radius});
        world_points_.insert(world_points_.end(), core.begin(), core.end());
    }
    /// Every entry, bottom-most first.
    const std::vector<ExplainEntry> &entries() const { return entries_; }
    /// The core points of every world entry, which ExplainEntry::first and count index.
    const std::vector<Vec2> &world_points() const { return world_points_; }
    /// The core points of world entry `entry`; empty for a widget.
    std::span<const Vec2> core(const ExplainEntry &entry) const {
        if (!entry.world)
            return {};
        return std::span<const Vec2>(world_points_).subspan(entry.first, entry.count);
    }
    /// Forgets every entry, for the next frame.
    void clear() {
        entries_.clear();
        world_points_.clear();
    }

  private:
    std::vector<ExplainEntry> entries_;
    std::vector<Vec2> world_points_;
};

/// What a card says about one concept, written as a card block in the docs and compiled in by
/// `tools/make_cards.py` (format: docs/documentation.md, "Card blocks"). `source` is the page
/// and heading the block stands under, such as `labs/demo/docs/cards.md#layers`, so a card links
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

/// One step of a lab's tour (runtime/ui/tour.h). The step outlines the element registered
/// with `card` this frame, if any, and shows that card: its title, and `text` below it, or the
/// card's own body when `text` is empty. `on_enter` is called once each time the tour enters
/// the step; it may change view state only (layers, selection, camera), never the simulation.
struct TourStep {
    std::string card;
    std::string text;
    std::function<void()> on_enter;
};

/// The device the player uses, which decides the words of a hint: hint_device() of the last
/// device (Actions::device).
enum class InputDevice {
    keys_and_mouse,
    touch,
};

/// The hint words for `device`: touch for a finger, keys and mouse otherwise (also before the
/// first event).
inline InputDevice hint_device(Device device) {
    return device == Device::touch ? InputDevice::touch : InputDevice::keys_and_mouse;
}

/// One line in the hint strip (runtime/ui/hints.h), such as "Drag to pan the view". It goes
/// once `done()` reports that the player did it, and stays gone for the run. `touch` holds the
/// words for touch input, shown when the player last used a finger. A hint without `done` goes
/// only when dismissed.
struct Hint {
    std::string id;
    std::string keys_and_mouse;
    std::string touch;
    std::function<bool()> done;
};

/// The words of `hint` for `device`.
inline const std::string &hint_text(const Hint &hint, InputDevice device) {
    return device == InputDevice::touch ? hint.touch : hint.keys_and_mouse;
}

} // namespace kinetra::ui
