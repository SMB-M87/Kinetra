#pragma once
// Internal to Kinetra::Runtime: reads a drawn frame back from the window's buffer.

#include <kinetra/runtime/frame_reader.h>

#include <cstdint>
#include <vector>

namespace kinetra::detail {
/// Copies drawn frames of one Runtime out of the window's draw buffer, for
/// kinetra::FrameReader::read_back and kinetra::FrameReader::frame. read() needs the
/// Runtime's OpenGL context current, with the window as the draw framebuffer; the other
/// functions make no OpenGL call.
class FrameReader {
  public:
    /// Switches reading on or off. Off releases the frame and its memory; on while it is on
    /// changes nothing, so the frame read before stays.
    void enable(bool enabled);
    /// Whether the Runtime reads each frame back.
    bool enabled() const { return enabled_; }
    /// Reads `frame_width` x `frame_height` drawable pixels of the window's draw buffer into
    /// frame(): the viewport that the drawn frame's begin() set. Call after drawing and before
    /// the buffer swap, when the drawn buffer is defined. Neither depends on nor changes the
    /// caller's OpenGL read state.
    void read(int frame_width, int frame_height);
    /// The frame of the last read(). Throws std::logic_error when none was read since
    /// reading was switched on.
    const FramePixels &frame() const;

  private:
    /// Whether the Runtime reads frames back, and whether `frame_` holds one since that was
    /// switched on.
    bool enabled_{}, has_frame_{};
    FramePixels frame_;
    /// OpenGL's rows of the last read, bottom-up; kept so that each read reuses its memory.
    std::vector<std::uint8_t> read_rows_;
};
} // namespace kinetra::detail
