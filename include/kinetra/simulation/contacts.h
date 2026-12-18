#pragma once

#include <compare>
#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;

struct ContactPair {
    std::size_t first{};
    std::size_t second{};
    friend auto operator<=>(const ContactPair &, const ContactPair &) = default;
};

class ContactTracker {
  public:
    void update(std::span<const ContactPair> touching);

    std::span<const ContactPair> touching() const { return touching_; }
    std::span<const ContactPair> started() const { return started_; }
    std::span<const ContactPair> ended() const { return ended_; }
    bool touching(std::size_t a, std::size_t b) const;

    void clear();

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    std::vector<ContactPair> touching_;
    std::vector<ContactPair> previous_;
    std::vector<ContactPair> started_;
    std::vector<ContactPair> ended_;
};

}
