#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
struct TrafficAdmission {
    std::optional<std::uint64_t> agent;
    std::size_t waiting{};
    bool occupied_conflict{};
};

class TrafficGate {
  public:
    TrafficAdmission update(std::span<const std::uint64_t> requests,
                            std::span<const std::uint64_t> occupants);
    TrafficAdmission update(std::span<const std::uint64_t> requests, std::span<const std::uint64_t> occupants,
                            std::span<const std::uint64_t> ineligible);
    void clear();

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    std::vector<std::uint64_t> queue_;
    std::optional<std::uint64_t> admitted_;
};
}
