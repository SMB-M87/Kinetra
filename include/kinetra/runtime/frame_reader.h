#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace kinetra {
namespace detail {
class FrameReader;
}

struct FramePixels {
    int width{}, height{};
    std::vector<std::uint8_t> rgba;
    std::array<std::uint8_t, 4> pixel(int x, int y) const;
};

class FrameReader {
  public:
    FrameReader(const FrameReader &) = delete;
    FrameReader &operator=(const FrameReader &) = delete;

    void read_back(bool enabled);
    const FramePixels &frame() const;

  private:
    friend class Runtime;
    explicit FrameReader(detail::FrameReader &reader) : reader_(reader) {}

    detail::FrameReader &reader_;
};
}
