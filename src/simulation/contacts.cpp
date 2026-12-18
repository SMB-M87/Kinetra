#include "kinetra/simulation/contacts.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {
ContactPair ordered(ContactPair pair) {
    if (pair.second < pair.first)
        std::swap(pair.first, pair.second);
    return pair;
}
}

void ContactTracker::update(std::span<const ContactPair> touching) {
    for (const ContactPair &pair : touching)
        if (pair.first == pair.second)
            throw std::invalid_argument("kinetra::ContactTracker::update: a pair names one id twice");
    std::swap(previous_, touching_);
    touching_.clear();
    std::transform(touching.begin(), touching.end(), std::back_inserter(touching_), ordered);
    if (!std::is_sorted(touching_.begin(), touching_.end()))
        std::sort(touching_.begin(), touching_.end());
    touching_.erase(std::unique(touching_.begin(), touching_.end()), touching_.end());
    started_.clear();
    ended_.clear();
    std::set_difference(touching_.begin(), touching_.end(), previous_.begin(), previous_.end(),
                        std::back_inserter(started_));
    std::set_difference(previous_.begin(), previous_.end(), touching_.begin(), touching_.end(),
                        std::back_inserter(ended_));
}

bool ContactTracker::touching(std::size_t a, std::size_t b) const {
    return std::binary_search(touching_.begin(), touching_.end(), ordered({a, b}));
}

void ContactTracker::clear() {
    touching_.clear();
    started_.clear();
    ended_.clear();
}
}
