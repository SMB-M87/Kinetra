#include <kinetra/runtime/detail/batch_renderer.h>

#include <kinetra/runtime/font.h>

#include <glad/glad.h>

#include <array>
#include <stdexcept>
#include <string>

namespace kinetra::detail {
namespace {
// The one line in which the shaders differ per build: GLSL 3.30 for OpenGL 3.3 core, GLSL ES
// 3.00 with KINETRA_GLES3. The bodies keep to the subset both share, and each declares
// `precision highp float;`, which ES fragment shaders need and GLSL 3.30 accepts and ignores.
#ifdef KINETRA_GLES3
constexpr const char *shader_version = "#version 300 es\n";
#else
constexpr const char *shader_version = "#version 330 core\n";
#endif

/// Compiles `source`, a shader body without its `#version` line, for this build's context.
GLuint shader(GLenum type, const char *source) {
    const GLuint id = glCreateShader(type);
    const std::array<const char *, 2> parts{shader_version, source};
    glShaderSource(id, static_cast<GLsizei>(parts.size()), parts.data(), nullptr);
    glCompileShader(id);
    GLint success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) {
        char message[2048]{};
        glGetShaderInfoLog(id, sizeof(message), nullptr, message);
        glDeleteShader(id);
        throw std::runtime_error(std::string("Shader compilation failed: ") + message);
    }
    return id;
}

GLuint shader_program(const char *vertex, const char *fragment) {
    const GLuint vs = shader(GL_VERTEX_SHADER, vertex);
    GLuint fs;
    try {
        fs = shader(GL_FRAGMENT_SHADER, fragment);
    } catch (...) {
        glDeleteShader(vs);
        throw;
    }
    const GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint linked;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char message[2048]{};
        glGetProgramInfoLog(program, sizeof(message), nullptr, message);
        glDeleteProgram(program);
        throw std::runtime_error(std::string("Shader link failed: ") + message);
    }
    return program;
}

#include "font_atlas.inc"

// The glyph shader turns the atlas's distance into coverage: the edge is at 128 / 255, and
// fwidth() makes the soft band one drawable pixel wide at any scale.
constexpr const char *glyph_vertex_shader = R"(precision highp float;
layout(location=0) in vec2 point;
layout(location=1) in vec2 texel;
layout(location=2) in vec4 tint;
out vec2 uv;
out vec4 color;
void main() { gl_Position=vec4(point,0,1); uv=texel; color=tint; }
)";
constexpr const char *glyph_fragment_shader = R"(precision highp float;
uniform sampler2D atlas;
uniform vec4 outline_color;
uniform float outline_width;
in vec2 uv;
in vec4 color;
out vec4 pixel;
const float edge = 128.0 / 255.0;
void main() {
    float distance = texture(atlas, uv).r;
    float soft = max(fwidth(distance) * 0.7, 1.0 / 255.0);
    float fill = smoothstep(edge - soft, edge + soft, distance);
    if (outline_width <= 0.0) {
        pixel = vec4(color.rgb, color.a * fill);
        return;
    }
    float outer = smoothstep(edge - outline_width - soft, edge - outline_width + soft, distance);
    pixel = vec4(mix(outline_color.rgb, color.rgb, fill), outer * mix(outline_color.a, color.a, fill));
}
)";
} // namespace

BatchRenderer::BatchRenderer() {
    program_ = shader_program(R"(precision highp float;
layout(location=0) in vec2 point;
layout(location=1) in vec4 tint;
out vec4 color;
void main() { gl_Position=vec4(point,0,1); color=tint; }
)",
                              R"(precision highp float;
in vec4 color;
out vec4 pixel;
void main() { pixel=color; }
)");
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void *>(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

BatchRenderer::~BatchRenderer() {
    glDeleteTextures(1, &atlas_);
    glDeleteBuffers(1, &glyph_vbo_);
    glDeleteVertexArrays(1, &glyph_vao_);
    glDeleteProgram(glyph_program_);
    glDeleteTextures(1, &texture_);
    glDeleteProgram(image_program_);
    glDeleteBuffers(1, &vbo_);
    glDeleteVertexArrays(1, &vao_);
    glDeleteProgram(program_);
}

void BatchRenderer::begin(int width, int height, Color background) {
    glViewport(0, 0, width, height);
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
    vertices_.clear();
    glyph_vertices_.clear();
}

void BatchRenderer::begin_inset(int x, int y, int width, int height, Color background) {
    flush();
    glViewport(x, y, width, height);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, y, width, height);
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void BatchRenderer::end_inset(int width, int height) {
    flush();
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, width, height);
}

void BatchRenderer::vertex(Vec2 point, Color color) {
    if (!glyph_vertices_.empty())
        flush_glyphs();
    vertices_.push_back({point.x, point.y, color.r, color.g, color.b, color.a});
}

void BatchRenderer::flush() {
    flush_shapes();
    flush_glyphs();
}

void BatchRenderer::flush_shapes() {
    if (vertices_.empty())
        return;
    glUseProgram(program_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, GLsizeiptr(vertices_.size() * sizeof(Vertex)), vertices_.data(),
                 GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, GLsizei(vertices_.size()));
    vertices_.clear();
}

bool BatchRenderer::glyphs_ready() {
    if (glyphs_forced_off_)
        return false;
    if (glyph_program_ || glyphs_failed_)
        return !glyphs_failed_;
    try {
        glyph_program_ = shader_program(glyph_vertex_shader, glyph_fragment_shader);
    } catch (const std::runtime_error &) {
        // The caller falls back to the bitmap font; the error text has no reader here.
        glyphs_failed_ = true;
        return false;
    }
    outline_color_ = glGetUniformLocation(glyph_program_, "outline_color");
    outline_width_ = glGetUniformLocation(glyph_program_, "outline_width");
    glGenVertexArrays(1, &glyph_vao_);
    glGenBuffers(1, &glyph_vbo_);
    glBindVertexArray(glyph_vao_);
    glBindBuffer(GL_ARRAY_BUFFER, glyph_vbo_);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(GlyphVertex), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(GlyphVertex),
                          reinterpret_cast<void *>(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(GlyphVertex),
                          reinterpret_cast<void *>(4 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(vao_); // Leave the shape batch's vertex array bound, as before.

    // An error left pending by an earlier call is not the upload's; read it off first, so the
    // check after the upload sees only its own.
    while (glGetError() != GL_NO_ERROR) {
    }
    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, &atlas_);
    glBindTexture(GL_TEXTURE_2D, atlas_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // Rows of one byte per texel have no padding.
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, font_atlas_width, font_atlas_height, 0, GL_RED, GL_UNSIGNED_BYTE,
                 font_atlas_pixels);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    if (glGetError() != GL_NO_ERROR) {
        glyphs_failed_ = true;
        return false;
    }
    return true;
}

void BatchRenderer::glyph_vertex(Vec2 point, Vec2 uv, Color color) {
    if (!vertices_.empty())
        flush_shapes();
    glyph_vertices_.push_back({point.x, point.y, uv.x, uv.y, color.r, color.g, color.b, color.a});
}

void BatchRenderer::glyph_outline(Color color, float width) {
    const bool same = width == outline_pixels_ && color.r == outline_.r && color.g == outline_.g &&
                      color.b == outline_.b && color.a == outline_.a;
    if (same)
        return;
    flush_glyphs();
    outline_ = color;
    outline_pixels_ = width;
}

void BatchRenderer::flush_glyphs() {
    if (glyph_vertices_.empty())
        return;
    glUseProgram(glyph_program_);
    glUniform4f(outline_color_, outline_.r, outline_.g, outline_.b, outline_.a);
    // The shader compares stored distances: one atlas pixel is 127 / spread steps of 1 / 255.
    glUniform1f(outline_width_, outline_pixels_ * 127.f / static_cast<float>(font_spread) / 255.f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, atlas_);
    glBindVertexArray(glyph_vao_);
    glBindBuffer(GL_ARRAY_BUFFER, glyph_vbo_);
    glBufferData(GL_ARRAY_BUFFER, GLsizeiptr(glyph_vertices_.size() * sizeof(GlyphVertex)),
                 glyph_vertices_.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, GLsizei(glyph_vertices_.size()));
    glBindVertexArray(vao_);
    glyph_vertices_.clear();
}

void BatchRenderer::image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,
                          Vec2 first, Vec2 last, float opacity) {
    if (!image_program_) {
        // A quad from the vertex ID keeps texture coordinates out of the shape batch.
        image_program_ = shader_program(R"(precision highp float;
uniform vec4 bounds;
out vec2 uv;
void main() {
    uv = vec2(gl_VertexID & 1, gl_VertexID >> 1);
    gl_Position = vec4(mix(bounds.xy, bounds.zw, uv), 0, 1);
}
)",
                                        R"(precision highp float;
uniform sampler2D picture;
uniform float opacity;
in vec2 uv;
out vec4 pixel;
void main() { pixel = texture(picture, uv) * opacity; }
)");
        image_bounds_ = glGetUniformLocation(image_program_, "bounds");
        image_opacity_ = glGetUniformLocation(image_program_, "opacity");
    }
    // Flush first: pending glyphs bind the atlas to the unit the image samples.
    flush();
    bind_image_texture(image, pixels);
    glUseProgram(image_program_);
    glBindVertexArray(vao_);
    glUniform4f(image_bounds_, first.x, first.y, last.x, last.y);
    glUniform1f(image_opacity_, opacity);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void BatchRenderer::bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                                       std::span<const std::uint8_t> pixels) {
    glActiveTexture(GL_TEXTURE0); // The shader's sampler uses the default unit, zero.
    if (uploaded_image_.lock() == image) {
        glBindTexture(GL_TEXTURE_2D, texture_);
        return;
    }
    // Report a pending error before mutating the texture so it cannot be mistaken for
    // an upload failure after the cached pixels have already changed.
    if (const auto error = glGetError(); error != GL_NO_ERROR)
        throw std::runtime_error("OpenGL error before RGBA image upload (" + std::to_string(error) + ")");
    GLint max_size;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_size);
    if (image->width() > max_size || image->height() > max_size)
        throw std::invalid_argument("Image exceeds the OpenGL texture size limit");
    uploaded_image_.reset();
    if (!texture_) {
        glGenTextures(1, &texture_);
        glBindTexture(GL_TEXTURE_2D, texture_);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    } else
        glBindTexture(GL_TEXTURE_2D, texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, image->width(), image->height(), 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 pixels.data());
    if (const auto error = glGetError(); error != GL_NO_ERROR)
        throw std::runtime_error("OpenGL could not upload the RGBA image (" + std::to_string(error) + ")");
    uploaded_image_ = image;
}
} // namespace kinetra::detail
