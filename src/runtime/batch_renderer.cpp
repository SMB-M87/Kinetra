#include <kinetra/runtime/detail/batch_renderer.h>

#include <glad/glad.h>

#include <stdexcept>
#include <string>

namespace kinetra::detail {
namespace {
GLuint shader(GLenum type, const char *source) {
    const GLuint id = glCreateShader(type);
    glShaderSource(id, 1, &source, nullptr);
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

} // namespace

BatchRenderer::BatchRenderer() {
    program_ = shader_program(R"(#version 330 core
layout(location=0) in vec2 point;
layout(location=1) in vec4 tint;
out vec4 color;
void main() { gl_Position=vec4(point,0,1); color=tint; }
)",
                              R"(#version 330 core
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
}

void BatchRenderer::vertex(Vec2 point, Color color) {
    vertices_.push_back({point.x, point.y, color.r, color.g, color.b, color.a});
}

void BatchRenderer::flush() {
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

void BatchRenderer::image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,
                          Vec2 first, Vec2 last) {
    if (!image_program_) {
        // A quad from the vertex ID keeps texture coordinates out of the shape batch.
        image_program_ = shader_program(R"(#version 330 core
uniform vec4 bounds;
out vec2 uv;
void main() {
    uv = vec2(gl_VertexID & 1, gl_VertexID >> 1);
    gl_Position = vec4(mix(bounds.xy, bounds.zw, uv), 0, 1);
}
)",
                                        R"(#version 330 core
uniform sampler2D picture;
in vec2 uv;
out vec4 pixel;
void main() { pixel = texture(picture, uv); }
)");
        image_bounds_ = glGetUniformLocation(image_program_, "bounds");
    }
    bind_image_texture(image, pixels);
    flush();
    glUseProgram(image_program_);
    glBindVertexArray(vao_);
    glUniform4f(image_bounds_, first.x, first.y, last.x, last.y);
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
