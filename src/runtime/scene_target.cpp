#include <kinetra/runtime/detail/scene_target.h>

#include <kinetra/runtime/detail/shader_program.h>
#include <kinetra/simulation/log.h>

#include <glad/glad.h>

#include <array>
#include <stdexcept>
#include <utility>

namespace kinetra::detail {
namespace {
constexpr GLint samples = 4;

constexpr const char *vertex_shader = R"(precision highp float;
void main() { gl_Position = vec4(gl_VertexID == 1 ? 3 : -1, gl_VertexID == 2 ? 3 : -1, 0, 1); }
)";
constexpr const char *fragment_shader = R"(precision highp float;
uniform highp sampler2D picture;
out vec4 pixel;
void main() { pixel = texelFetch(picture, ivec2(gl_FragCoord.xy), 0); }
)";

void forget_errors() {
    while (glGetError() != GL_NO_ERROR) {
    }
}
}

SceneTarget::~SceneTarget() {
    free_buffers();
    glDeleteVertexArrays(1, &vao_);
    glDeleteProgram(program_);
}

void SceneTarget::begin_frame(int width, int height) {
    const bool used = std::exchange(used_, false);
    if (!used || width != width_ || height != height_)
        free_buffers();
    width_ = width;
    height_ = height;
}

void SceneTarget::open() {
    if (!ready())
        return;
    used_ = open_ = true;
    glBindFramebuffer(GL_FRAMEBUFFER, drawn_);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
}

void SceneTarget::close(float opacity) {
    if (!std::exchange(open_, false))
        return;
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, resolved_);
    glBlitFramebuffer(0, 0, width_, height_, 0, 0, width_, height_, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    if (glInvalidateFramebuffer) {
        constexpr std::array<GLenum, 2> finished{GL_COLOR_ATTACHMENT0, GL_DEPTH_ATTACHMENT};
        glInvalidateFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLsizei>(finished.size()), finished.data());
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glUseProgram(program_);
    glBindVertexArray(vao_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
    if (opacity < 1) {
        glBlendColor(0, 0, 0, opacity);
        glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
    } else
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
}

bool SceneTarget::ready() {
    if (drawn_)
        return true;
    if (refused_ || width_ <= 0 || height_ <= 0)
        return false;
    forget_errors();
    const std::string refusal = make_buffers();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (refusal.empty())
        return true;
    refused_ = true;
    free_buffers();
    forget_errors();
    log_.warn("runtime.scene", "Smooth edges unavailable: tilted views keep hard edges",
              {{"reason", refusal}});
    return false;
}

std::string SceneTarget::make_buffers() {
    if (!program_) {
        try {
            program_ = shader_program(vertex_shader, fragment_shader);
        } catch (const std::runtime_error &error) {
            return error.what();
        }
        glGenVertexArrays(1, &vao_);
    }
    glGenRenderbuffers(1, &color_);
    glBindRenderbuffer(GL_RENDERBUFFER, color_);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_RGBA8, width_, height_);
    GLint offered = 0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_SAMPLES, &offered);
    glGenRenderbuffers(1, &depth_);
    glBindRenderbuffer(GL_RENDERBUFFER, depth_);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_DEPTH_COMPONENT24, width_, height_);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    glGenFramebuffers(1, &drawn_);
    glBindFramebuffer(GL_FRAMEBUFFER, drawn_);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, color_);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth_);
    const GLenum drawn = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    glGenTextures(1, &texture_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width_, height_, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);
    glGenFramebuffers(1, &resolved_);
    glBindFramebuffer(GL_FRAMEBUFFER, resolved_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
    const GLenum resolved = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    if (const GLenum error = glGetError(); error != GL_NO_ERROR)
        return "OpenGL error " + std::to_string(error);
    if (offered < samples)
        return std::to_string(offered) + " samples per pixel, not " + std::to_string(samples);
    for (const GLenum status : {drawn, resolved})
        if (status != GL_FRAMEBUFFER_COMPLETE)
            return "Framebuffer status " + std::to_string(status);
    return {};
}

void SceneTarget::free_buffers() {
    glDeleteFramebuffers(1, &resolved_);
    glDeleteTextures(1, &texture_);
    glDeleteFramebuffers(1, &drawn_);
    glDeleteRenderbuffers(1, &depth_);
    glDeleteRenderbuffers(1, &color_);
    resolved_ = texture_ = drawn_ = depth_ = color_ = 0;
}

}
