#pragma once

#include <kinetra/runtime/frame_reader.h>

#include <cstdint>
#include <vector>

namespace kinetra::detail {
class FrameReader {
  public:
    void enable(bool enabled);
    bool enabled() const { return enabled_; }
    void read(int frame_width, int frame_height);
    const FramePixels &frame() const;

  private:
    bool enabled_{}, has_frame_{};
    FramePixels frame_;
    std::vector<std::uint8_t> read_rows_;
};
}
