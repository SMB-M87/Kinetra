#pragma once
#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {
struct DirectedEdge {
    std::size_t from;
    std::size_t to;
};

struct StronglyConnectedComponents {
    std::vector<std::size_t> component_of;
    std::vector<std::size_t> vertices;
    std::vector<std::size_t> offsets{0};

    std::size_t count() const { return offsets.size() - 1; }
    std::span<const std::size_t> members(std::size_t component) const;
};

StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,
                                                          std::span<const DirectedEdge> edges);

class WaitForGraph {
  public:
    explicit WaitForGraph(std::size_t agents = 0) : agents_(agents) {}

    void reset(std::size_t agents);
    void add_wait(std::size_t waiter, std::size_t holder);

    std::size_t agents() const { return agents_; }
    std::span<const DirectedEdge> waits() const { return waits_; }
    std::vector<std::size_t> holders(std::size_t waiter) const;
    std::vector<std::vector<std::size_t>> cycles() const;

  private:
    void check_agent(std::size_t agent) const;

    std::size_t agents_;
    std::vector<DirectedEdge> waits_;
};
}
