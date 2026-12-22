#include <kinetra/runtime/detail/shader_program.h>

#include <glad/glad.h>

#include <array>
#include <stdexcept>
#include <string>

namespace kinetra::detail {
namespace {
#ifdef KINETRA_GLES3
constexpr const char *shader_version = "#version 300 es\n";
#else
constexpr const char *shader_version = "#version 330 core\n";
#endif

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
}

unsigned int shader_program(const char *vertex, const char *fragment) {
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
}
