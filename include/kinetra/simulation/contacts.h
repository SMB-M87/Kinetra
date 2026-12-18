#pragma once

#include <compare>
#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;

/// Two things that touch, by the ids the application gives them (an index into its bodies,
/// or a border numbered after them). Unordered: a ContactTracker reports every pair with
/// `first < second`.
struct ContactPair {
    std::size_t first{};
    std::size_t second{};
    friend auto operator<=>(const ContactPair &, const ContactPair &) = default;
};

/// Which contacts start and which end from one tick to the next.
///
/// Each tick the application passes every pair that touches to update(); the tracker compares
/// them with the pairs of the previous update() and reports the pairs that started touching
/// and those that stopped. It holds no geometry: what touching means, and which ids name what,
/// is the application's. Ids are compared as given, so an id must name the same thing from
/// one tick to the next for a contact to continue.
///
/// Every list is in ascending pair order, (first, second) compared in turn, whatever the order
/// of the input: equal input gives equal output on every platform. The tracker keeps its
/// buffers from one tick to the next, so a steady number of contacts allocates nothing.
class ContactTracker {
  public:
    /// Takes the pairs that touch in this tick. A pair and its reverse are one contact, and a
    /// pair listed twice counts once. Throws std::invalid_argument, before changing anything,
    /// for a pair of an id with itself.
    void update(std::span<const ContactPair> touching);

    /// The pairs that touch since the last update(), ascending.
    std::span<const ContactPair> touching() const { return touching_; }
    /// The pairs of the last update() that did not touch in the one before, ascending.
    std::span<const ContactPair> started() const { return started_; }
    /// The pairs of the update() before the last that do not touch in the last, ascending.
    std::span<const ContactPair> ended() const { return ended_; }
    /// Whether `a` and `b` touch since the last update(), in either order.
    bool touching(std::size_t a, std::size_t b) const;

    /// Forgets every contact without reporting it as ended: the next update() reports each of
    /// its pairs as started. For a new run, or when the ids change meaning.
    void clear();

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    std::vector<ContactPair> touching_;
    std::vector<ContactPair> previous_;
    std::vector<ContactPair> started_;
    std::vector<ContactPair> ended_;
};

} // namespace kinetra
