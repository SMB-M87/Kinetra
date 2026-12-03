#pragma once
// The read-back part of a Runtime (Runtime::reader()): copies of the frames that the
// Runtime's end() draws, for tests and programs that render frames into files.

#include <array>
#include <cstdint>
#include <vector>

namespace kinetra {
namespace detail {
class FrameReader;
}

/// The pixels of one frame that Runtime::end() presented, read back before the buffer swap
/// (see FrameReader::read_back()). A plain value: copying it copies the pixels.
struct FramePixels {
    /// Size in drawable pixels: the viewport that the frame's begin() set. With display
    /// scaling this is larger than the window's logical size in `Camera2D::viewport`.
    int width{}, height{};
    /// Rows from the top left, four bytes per pixel (red, green, blue, alpha) and no row
    /// padding: `width * height * 4` bytes, the layout RgbaImage takes. Alpha is always 255,
    /// because the window is opaque.
    std::vector<std::uint8_t> rgba;
    /// Red, green, blue and alpha of the drawable pixel at column `x` and row `y`, counted
    /// from the top left. Throws std::out_of_range outside the frame, or when `rgba` holds
    /// fewer than `width * height * 4` bytes.
    std::array<std::uint8_t, 4> pixel(int x, int y) const;
};

/// The frame read-back of one Runtime, reached through Runtime::reader(). Off by default.
///
/// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
/// only, like the Runtime. Not copyable.
class FrameReader {
  public:
    FrameReader(const FrameReader &) = delete;
    FrameReader &operator=(const FrameReader &) = delete;

    /// Makes every following end() copy the frame into frame() after drawing it and before
    /// presenting it, or stops that and releases the copy for false, the default. The copy is
    /// taken before the buffer swap, when the drawn buffer is defined on every platform; after
    /// the swap it is not. For tests and programs that render frames into files: each frame
    /// then waits for the GPU and copies the whole drawable. Switching it on while it is on
    /// changes nothing.
    void read_back(bool enabled);
    /// The frame that the last end() read back. The reference stays valid for the Runtime's
    /// lifetime; the next end() overwrites what it refers to, and read_back(false) empties it.
    /// Throws std::logic_error while read-back is off, and while no end() has read a frame since
    /// it was switched on.
    const FramePixels &frame() const;

  private:
    friend class Runtime;
    /// Reads with `reader`, owned by the Runtime, which outlives this.
    explicit FrameReader(detail::FrameReader &reader) : reader_(reader) {}

    detail::FrameReader &reader_;
};
} // namespace kinetra
