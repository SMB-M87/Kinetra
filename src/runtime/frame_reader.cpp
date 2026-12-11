#include <kinetra/runtime/detail/frame_reader.h>
#include <kinetra/runtime/frame_reader.h>

#include <glad/glad.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace kinetra::detail {
namespace {
/// The state glReadPixels reads through: which framebuffer and buffer it reads, where it
/// writes, and how it packs rows. Sets OpenGL's defaults, with the window's draw buffer as
/// the read buffer, and restores what the caller had on destruction, so a read neither
/// depends on nor changes the caller's state. Assumes the window is the draw framebuffer,
/// as it is for every Runtime drawing call: `GL_DRAW_BUFFER0` names the window's buffer only then.
class DefaultReadState {
  public:
    DefaultReadState() {
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &framebuffer_);
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pack_buffer_);
        for (std::size_t i = 0; i < pack_names.size(); ++i)
            glGetIntegerv(pack_names[i], &pack_values_[i]);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
        // The read buffer belongs to the bound read framebuffer: save the window's own, after
        // the unbind, so the destructor restores it onto the window and not a caller's object.
        glGetIntegerv(GL_READ_BUFFER, &read_buffer_);
        // Read the buffer that was drawn: after a swap OpenGL leaves the back buffer
        // undefined, and the front buffer of a composited window need not hold the frame.
        // `GL_DRAW_BUFFER0`, not `GL_DRAW_BUFFER`: OpenGL ES 3.0 knows only the former.
        GLint draw_buffer{};
        glGetIntegerv(GL_DRAW_BUFFER0, &draw_buffer);
        glReadBuffer(static_cast<GLenum>(draw_buffer));
        // With a pack buffer bound, glReadPixels would write into it instead of into memory.
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        // Rows without padding or offsets: an alignment of 8 at an odd width, a row length
        // above the width, or a skip would overrun the destination.
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ROW_LENGTH, 0);
        glPixelStorei(GL_PACK_SKIP_ROWS, 0);
        glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
    }
    ~DefaultReadState() {
        for (std::size_t i = 0; i < pack_names.size(); ++i)
            glPixelStorei(pack_names[i], pack_values_[i]);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, static_cast<GLuint>(pack_buffer_));
        glReadBuffer(static_cast<GLenum>(read_buffer_));
        glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(framebuffer_));
    }
    DefaultReadState(const DefaultReadState &) = delete;
    DefaultReadState &operator=(const DefaultReadState &) = delete;

  private:
    static constexpr std::array<GLenum, 4> pack_names{GL_PACK_ALIGNMENT, GL_PACK_ROW_LENGTH,
                                                      GL_PACK_SKIP_ROWS, GL_PACK_SKIP_PIXELS};
    GLint framebuffer_{}, read_buffer_{}, pack_buffer_{};
    std::array<GLint, 4> pack_values_{};
};
} // namespace

void FrameReader::enable(bool enabled) {
    enabled_ = enabled;
    if (!enabled) {
        has_frame_ = false;
        frame_ = {};
        read_rows_ = {};
    }
}

void FrameReader::read(int frame_width, int frame_height) {
    const auto width = static_cast<std::size_t>(std::max(frame_width, 0)),
               height = static_cast<std::size_t>(std::max(frame_height, 0));
    const std::size_t stride = width * 4;
    read_rows_.resize(stride * height);
    {
        const DefaultReadState state;
        glReadPixels(0, 0, frame_width, frame_height, GL_RGBA, GL_UNSIGNED_BYTE, read_rows_.data());
    }
    frame_.width = frame_width;
    frame_.height = frame_height;
    frame_.rgba.resize(read_rows_.size());
    // OpenGL's rows run bottom-up; FramePixels' top-down, as window coordinates do.
    for (std::size_t y = 0; y < height; ++y)
        std::copy_n(read_rows_.data() + (height - 1 - y) * stride, stride, frame_.rgba.data() + y * stride);
    // The framebuffer's alpha depends on whether the platform gave it an alpha channel and on
    // blending; the window shows the frame opaque.
    for (std::size_t i = 3; i < frame_.rgba.size(); i += 4)
        frame_.rgba[i] = 255;
    has_frame_ = true;
}

const FramePixels &FrameReader::frame() const {
    if (!has_frame_)
        throw std::logic_error("No frame was read back; call read_back(true) and end() first");
    return frame_;
}
} // namespace kinetra::detail

namespace kinetra {
std::array<std::uint8_t, 4> FramePixels::pixel(int x, int y) const {
    if (x < 0 || y < 0 || x >= width || y >= height)
        throw std::out_of_range("Pixel outside the frame");
    if (rgba.size() < static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4)
        throw std::out_of_range("Frame holds fewer bytes than its size needs");
    const auto *p =
        rgba.data() +
        (static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)) * 4;
    return {p[0], p[1], p[2], p[3]};
}

// The public face of the reader (Runtime::reader()): passes each call to the internal reader.

void FrameReader::read_back(bool enabled) {
    reader_.enable(enabled);
}

const FramePixels &FrameReader::frame() const {
    return reader_.frame();
}
} // namespace kinetra
