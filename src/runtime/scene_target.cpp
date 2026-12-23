#include <kinetra/runtime/detail/scene_target.h>

#include <kinetra/runtime/detail/shader_program.h>
#include <kinetra/simulation/log.h>

#include <glad/glad.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace kinetra::detail {
namespace {
constexpr const char *vertex_shader = R"(precision highp float;
void main() { gl_Position = vec4(gl_VertexID == 1 ? 3 : -1, gl_VertexID == 2 ? 3 : -1, 0, 1); }
)";
constexpr const char *fragment_shader = R"(precision highp float;
uniform highp sampler2D picture;
out vec4 pixel;
void main() { pixel = texelFetch(picture, ivec2(gl_FragCoord.xy), 0); }
)";
constexpr const char *scaling_shader = R"(precision highp float;
uniform highp sampler2D picture;
uniform vec4 part, drawn, limits;
out vec4 pixel;
void main() {
    vec2 place = drawn.xy + (gl_FragCoord.xy - part.xy) / part.zw * drawn.zw;
    pixel = texture(picture, clamp(place, limits.xy, limits.zw) / vec2(textureSize(picture, 0)));
}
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
    glDeleteProgram(scaling_.program);
}

void SceneTarget::begin_frame(int width, int height) {
    const bool used = std::exchange(used_, false);
    if (!used || width != width_ || height != height_)
        free_buffers();
    width_ = width;
    height_ = height;
}

int SceneTarget::scaled(int pixels) const {
    return static_cast<int>(std::ceil(static_cast<float>(pixels) * scale_));
}

bool SceneTarget::refused_before() const {
    return scale_ >= refused_from_.one_sample || (samples_ > 1 && scale_ >= refused_from_.more_samples);
}

void SceneTarget::open(const WindowPart &part, float scale, int samples) {
    if (scale != scale_ || samples != samples_)
        free_buffers();
    scale_ = scale;
    samples_ = samples;
    if (!ready())
        return;
    used_ = open_ = true;
    glBindFramebuffer(GL_FRAMEBUFFER, drawn_);
    if (scale_ < 1) {
        const auto cut_off = [&](int corner) {
            return static_cast<int>(std::ceil(static_cast<float>(std::min(corner, 0)) * scale_));
        };
        part_ = part;
        drawn_part_ = {cut_off(part.x), cut_off(part.y), scaled(part.width), scaled(part.height)};
        glViewport(drawn_part_.x, drawn_part_.y, drawn_part_.width, drawn_part_.height);
        glScissor(drawn_part_.x, drawn_part_.y, drawn_part_.width, drawn_part_.height);
    }
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
}

void SceneTarget::close(float opacity) {
    if (!std::exchange(open_, false))
        return;
    if (samples_ > 1) {
        const int width = scaled(width_), height = scaled(height_);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, resolved_);
        glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
    if (glInvalidateFramebuffer) {
        constexpr std::array<GLenum, 2> finished{GL_DEPTH_ATTACHMENT, GL_COLOR_ATTACHMENT0};
        glInvalidateFramebuffer(GL_READ_FRAMEBUFFER, samples_ > 1 ? 2 : 1, finished.data());
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (scale_ < 1)
        scale_up();
    else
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

void SceneTarget::scale_up() {
    glViewport(part_.x, part_.y, part_.width, part_.height);
    glScissor(part_.x, part_.y, part_.width, part_.height);
    glUseProgram(scaling_.program);
    const WindowPart &drawn = drawn_part_;
    const auto last = [](int corner, int size, int all) {
        return static_cast<float>(std::min(corner + size, all)) - 0.5f;
    };
    glUniform4f(scaling_.part, static_cast<float>(part_.x), static_cast<float>(part_.y),
                static_cast<float>(part_.width), static_cast<float>(part_.height));
    glUniform4f(scaling_.drawn, static_cast<float>(drawn.x), static_cast<float>(drawn.y),
                static_cast<float>(drawn.width), static_cast<float>(drawn.height));
    glUniform4f(scaling_.limits, 0.5f, 0.5f, last(drawn.x, drawn.width, scaled(width_)),
                last(drawn.y, drawn.height, scaled(height_)));
}

bool SceneTarget::ready() {
    if (drawn_)
        return true;
    if (width_ <= 0 || height_ <= 0 || refused_before())
        return false;
    forget_errors();
    const auto refusal = make_buffers();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (!refusal)
        return true;
    (samples_ > 1 ? refused_from_.more_samples : refused_from_.one_sample) =
        refusal->at_any_size ? 0 : scale_;
    free_buffers();
    forget_errors();
    const bool whole = scale_ >= 1 && samples_ > 1;
    log_.warn("runtime.scene",
              whole ? "Smooth edges unavailable: tilted views keep hard edges"
                    : "Smaller lit scenes unavailable: drawn at the size of the window with hard edges",
              {{"reason", refusal->reason}});
    return false;
}

void SceneTarget::make_program() {
    if (scale_ >= 1) {
        if (!program_)
            program_ = shader_program(vertex_shader, fragment_shader);
        return;
    }
    if (scaling_.program)
        return;
    const GLuint made = shader_program(vertex_shader, scaling_shader);
    scaling_ = {made, glGetUniformLocation(made, "part"), glGetUniformLocation(made, "drawn"),
                glGetUniformLocation(made, "limits")};
}

std::optional<SceneTarget::Refusal> SceneTarget::make_buffers() {
    try {
        make_program();
    } catch (const std::runtime_error &error) {
        return Refusal{error.what(), true};
    }
    if (!vao_)
        glGenVertexArrays(1, &vao_);
    const bool mixes = samples_ > 1;
    const int width = scaled(width_), height = scaled(height_);
    glGenTextures(1, &texture_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
    const GLint filter = scale_ < 1 ? GL_LINEAR : GL_NEAREST;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenFramebuffers(1, &drawn_);
    glBindFramebuffer(GL_FRAMEBUFFER, drawn_);
    GLint offered = samples_;
    if (mixes) {
        glGenRenderbuffers(1, &color_);
        glBindRenderbuffer(GL_RENDERBUFFER, color_);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples_, GL_RGBA8, width, height);
        glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_SAMPLES, &offered);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, color_);
    } else
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
    glGenRenderbuffers(1, &depth_);
    glBindRenderbuffer(GL_RENDERBUFFER, depth_);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, mixes ? samples_ : 0, GL_DEPTH_COMPONENT24, width,
                                     height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth_);
    const GLenum drawn = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    GLenum resolved = GL_FRAMEBUFFER_COMPLETE;
    if (mixes) {
        glGenFramebuffers(1, &resolved_);
        glBindFramebuffer(GL_FRAMEBUFFER, resolved_);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
        resolved = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    }

    if (const GLenum error = glGetError(); error != GL_NO_ERROR)
        return Refusal{"OpenGL error " + std::to_string(error)};
    if (offered < samples_)
        return Refusal{std::to_string(offered) + " samples per pixel, not " + std::to_string(samples_), true};
    for (const GLenum status : {drawn, resolved})
        if (status != GL_FRAMEBUFFER_COMPLETE)
            return Refusal{"Framebuffer status " + std::to_string(status)};
    return std::nullopt;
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
