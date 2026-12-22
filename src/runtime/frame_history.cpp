#include <kinetra/runtime/detail/frame_history.h>

#include <kinetra/runtime/detail/shader_program.h>
#include <kinetra/simulation/log.h>

#include <glad/glad.h>

#include <algorithm>
#include <memory>
#include <span>
#include <stdexcept>
#include <utility>

#ifdef __EMSCRIPTEN__
extern "C" void emscripten_glGetBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, void *data);
#endif

namespace kinetra::detail {
namespace {
constexpr const char *vertex_shader = R"(precision highp float;
void main() { gl_Position = vec4(gl_VertexID == 1 ? 3 : -1, gl_VertexID == 2 ? 3 : -1, 0, 1); }
)";
constexpr const char *fragment_shader = R"(precision highp float;
precision highp int;
uniform highp sampler2D picture;
uniform int rows;
uniform ivec2 block;
out vec4 pixel;
void main() {
    ivec2 corner = ivec2(gl_FragCoord.xy) * block;
    vec3 sum = vec3(0);
    for (int y = 0; y < block.y; ++y)
        for (int x = 0; x < block.x; ++x)
            sum += texelFetch(picture, ivec2(corner.x + x, rows - 1 - corner.y - y), 0).rgb;
    pixel = vec4(sum / float(block.x * block.y), 1);
}
)";

void forget_errors() {
    while (glGetError() != GL_NO_ERROR) {
    }
}

void make_target(GLuint &texture, GLuint &framebuffer, int width, int height) {
    glGenTextures(1, &texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
}

bool read_buffer(std::span<std::uint8_t> pixels) {
    const auto size = static_cast<GLsizeiptr>(pixels.size());
#ifdef __EMSCRIPTEN__
    emscripten_glGetBufferSubData(GL_PIXEL_PACK_BUFFER, 0, size, pixels.data());
    return true;
#else
    const auto *mapped =
        static_cast<const std::uint8_t *>(glMapBufferRange(GL_PIXEL_PACK_BUFFER, 0, size, GL_MAP_READ_BIT));
    if (!mapped)
        return false;
    std::copy_n(mapped, pixels.size(), pixels.data());
    return glUnmapBuffer(GL_PIXEL_PACK_BUFFER) == GL_TRUE;
#endif
}
}

FrameHistory::~FrameHistory() {
    keep(std::nullopt);
}

void FrameHistory::keep(const std::optional<FrameHistorySettings> &settings) {
    if (settings && ring_ && ring_->settings() == *settings)
        return;
    std::optional<FrameRing> ring;
    if (settings)
        ring.emplace(*settings);
    free_buffers();
    ring_ = std::move(ring);
    refused_ = false;
    if (ring_)
        return;
    glDeleteVertexArrays(1, &vao_);
    glDeleteProgram(program_);
    vao_ = program_ = 0;
    pixels_ = {};
}

void FrameHistory::drawn(int frame_width, int frame_height) {
    if (!ring_ || refused_ || frame_width < 1 || frame_height < 1)
        return;
    if (!ready(frame_width, frame_height))
        return;
    copy();
    fresh_ = true;
}

void FrameHistory::presented(double seconds) {
    if (!ring_)
        return;
    ring_->advance(seconds);
    if (!std::exchange(fresh_, false))
        return;
    collect();
    const auto slot = ring_->take_due();
    if (!slot || free_.empty())
        return;
    shrink();
    start_reading(*slot);
}

bool FrameHistory::ready(int frame_width, int frame_height) {
    if (copied_ && frame_width == frame_width_ && frame_height == frame_height_)
        return true;
    free_buffers();
    ring_->forget();
    frame_width_ = frame_width;
    frame_height_ = frame_height;
    shrink_ = shrink_for(ring_->settings(), frame_width, frame_height);
    forget_errors();
    const std::string refusal = make_buffers();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (refusal.empty())
        return true;
    refused_ = true;
    free_buffers();
    forget_errors();
    log_.warn("runtime.history", "The last seconds of frames are not kept", {{"reason", refusal}});
    return false;
}

std::string FrameHistory::make_buffers() {
    if (!program_) {
        try {
            program_ = shader_program(vertex_shader, fragment_shader);
        } catch (const std::runtime_error &error) {
            return error.what();
        }
        rows_ = glGetUniformLocation(program_, "rows");
        block_ = glGetUniformLocation(program_, "block");
        glGenVertexArrays(1, &vao_);
    }
    make_target(copy_, copied_, frame_width_, frame_height_);
    const GLenum copied = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    make_target(small_, shrunk_, shrink_.width, shrink_.height);
    const GLenum shrunk = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    pixels_.resize(static_cast<std::size_t>(shrink_.width) * static_cast<std::size_t>(shrink_.height) * 4);
    glGenBuffers(static_cast<GLsizei>(buffers_.size()), buffers_.data());
    for (const GLuint buffer : buffers_) {
        glBindBuffer(GL_PIXEL_PACK_BUFFER, buffer);
        glBufferData(GL_PIXEL_PACK_BUFFER, static_cast<GLsizeiptr>(pixels_.size()), nullptr, GL_STREAM_READ);
        free_.push_back(buffer);
    }
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    if (copied == GL_FRAMEBUFFER_COMPLETE) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        copy();
    }
    if (const GLenum error = glGetError(); error != GL_NO_ERROR)
        return "OpenGL error " + std::to_string(error);
    for (const GLenum status : {copied, shrunk})
        if (status != GL_FRAMEBUFFER_COMPLETE)
            return "Framebuffer status " + std::to_string(status);
    return {};
}

void FrameHistory::free_buffers() {
    for (const auto &reading : readings_)
        glDeleteSync(static_cast<GLsync>(reading.fence));
    readings_.clear();
    free_.clear();
    glDeleteBuffers(static_cast<GLsizei>(buffers_.size()), buffers_.data());
    buffers_ = {};
    glDeleteFramebuffers(1, &shrunk_);
    glDeleteTextures(1, &small_);
    glDeleteFramebuffers(1, &copied_);
    glDeleteTextures(1, &copy_);
    shrunk_ = small_ = copied_ = copy_ = 0;
    fresh_ = false;
}

void FrameHistory::copy() {
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, copied_);
    glBlitFramebuffer(0, 0, frame_width_, frame_height_, 0, 0, frame_width_, frame_height_,
                      GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FrameHistory::shrink() {
    glBindFramebuffer(GL_FRAMEBUFFER, shrunk_);
    glViewport(0, 0, shrink_.width, shrink_.height);
    glDisable(GL_BLEND);
    glUseProgram(program_);
    glUniform1i(rows_, frame_height_);
    glUniform2i(block_, shrink_.columns, shrink_.rows);
    glBindVertexArray(vao_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, copy_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    glEnable(GL_BLEND);
}

void FrameHistory::start_reading(FrameRing::Slot slot) {
    const GLuint buffer = free_.front();
    free_.pop_front();
    glBindBuffer(GL_PIXEL_PACK_BUFFER, buffer);
    glReadPixels(0, 0, shrink_.width, shrink_.height, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    readings_.push_back({buffer, glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0), slot});
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, frame_width_, frame_height_);
}

void FrameHistory::collect() {
    while (!readings_.empty()) {
        const Reading reading = readings_.front();
        const auto fence = static_cast<GLsync>(reading.fence);
        if (glClientWaitSync(fence, 0, 0) == GL_TIMEOUT_EXPIRED)
            return;
        glDeleteSync(fence);
        readings_.pop_front();
        free_.push_back(reading.buffer);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, reading.buffer);
        const bool whole = read_buffer(pixels_);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        if (whole)
            ring_->add(reading.slot,
                       std::make_shared<const KeptFrame>(shrink_.width, shrink_.height, pixels_));
        else
            forget_errors();
    }
}
}

namespace kinetra {
void FrameHistory::keep(const std::optional<FrameHistorySettings> &settings) {
    history_.keep(settings);
}

bool FrameHistory::keeping() const {
    return history_.keeping();
}

KeptFrames FrameHistory::frames() const {
    return history_.frames();
}
}
