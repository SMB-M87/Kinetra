#include <kinetra/runtime/detail/batch_renderer.h>

#include <kinetra/runtime/detail/lit_renderer.h>
#include <kinetra/runtime/detail/shader_program.h>
#include <kinetra/runtime/detail/solid_renderer.h>
#include <kinetra/runtime/font.h>
#include <kinetra/runtime/lit_scene.h>

#include <glad/glad.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>

namespace kinetra::detail {
namespace {
#include "font_atlas.inc"

constexpr const char *shape_fragment_shader = R"(precision highp float;
in vec4 color;
out vec4 pixel;
void main() { pixel=color; }
)";
constexpr const char *scene_fragment_shader = R"(precision highp float;
centroid in vec4 color;
out vec4 pixel;
void main() { pixel=color; }
)";
constexpr const char *scene_vertex_shader = R"(precision highp float;
layout(location=0) in vec3 point;
layout(location=1) in vec4 tint;
uniform mat4 scene;
centroid out vec4 color;
void main() { gl_Position=scene*vec4(point,1); color=tint; }
)";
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
    vec2 right = dFdx(uv), down = dFdy(uv);
    float across = texture(atlas, uv + right).r - texture(atlas, uv - right).r;
    float along = texture(atlas, uv + down).r - texture(atlas, uv - down).r;
    float soft = max((abs(across) + abs(along)) * 0.35, 1.0 / 255.0);
    float fill = smoothstep(edge - soft, edge + soft, distance);
    if (outline_width <= 0.0) {
        pixel = vec4(color.rgb, color.a * fill);
        return;
    }
    float outer = smoothstep(edge - outline_width - soft, edge - outline_width + soft, distance);
    pixel = vec4(mix(outline_color.rgb, color.rgb, fill), outer * mix(outline_color.a, color.a, fill));
}
)";
}

BatchRenderer::BatchRenderer(Log &log) : log_(log), scene_target_(log), smaller_target_(log) {
    program_ = shader_program(R"(precision highp float;
layout(location=0) in vec2 point;
layout(location=1) in vec4 tint;
out vec4 color;
void main() { gl_Position=vec4(point,0,1); color=tint; }
)",
                              shape_fragment_shader);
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
    glDeleteBuffers(1, &scene_vbo_);
    glDeleteVertexArrays(1, &scene_vao_);
    glDeleteProgram(scene_program_);
    glDeleteProgram(program_);
}

void BatchRenderer::begin(int width, int height, Color background) {
    scene_target_.begin_frame(width, height);
    smaller_target_.begin_frame(width, height);
    if (lit_)
        lit_->begin_frame();
    draw_in({0, 0, width, height, false});
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
    vertices_.clear();
    glyph_vertices_.clear();
}

void BatchRenderer::begin_inset(int x, int y, int width, int height, Color background, float opacity) {
    flush();
    draw_in({x, y, width, height, true});
    if (opacity >= 1) {
        glClearColor(background.r, background.g, background.b, background.a);
        glClear(GL_COLOR_BUFFER_BIT);
        return;
    }
    background.a *= opacity;
    for (const Vec2 corner : {Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, -1}, Vec2{1, 1}, Vec2{-1, 1}})
        vertex(corner, background);
}

void BatchRenderer::end_inset(int width, int height) {
    flush();
    draw_in({0, 0, width, height, false});
}

void BatchRenderer::draw_in(const Window &window) {
    window_ = window;
    glViewport(window.x, window.y, window.width, window.height);
    if (window.inset) {
        glEnable(GL_SCISSOR_TEST);
        glScissor(window.x, window.y, window.width, window.height);
    } else
        glDisable(GL_SCISSOR_TEST);
}

void BatchRenderer::vertex(Vec2 point, Color color) {
    if (!glyph_vertices_.empty())
        flush_glyphs();
    vertices_.push_back({point.x, point.y, color.r, color.g, color.b, color.a});
}

void BatchRenderer::begin_scene(const Mat4 &matrix, const Mat4 &on_tops, bool smooth) {
    if (!scene_program_) {
        scene_program_ = shader_program(scene_vertex_shader, scene_fragment_shader);
        scene_matrix_ = glGetUniformLocation(scene_program_, "scene");
        glGenVertexArrays(1, &scene_vao_);
        glGenBuffers(1, &scene_vbo_);
        glBindVertexArray(scene_vao_);
        glBindBuffer(GL_ARRAY_BUFFER, scene_vbo_);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SceneVertex),
                              reinterpret_cast<void *>(offsetof(SceneVertex, point)));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(SceneVertex),
                              reinterpret_cast<void *>(offsetof(SceneVertex, color)));
        glEnableVertexAttribArray(1);
    }
    flush();
    if (solids_)
        solids_->begin_scene();
    if (smooth)
        scene_target_.open();
    scene_ = Scene{matrix, on_tops};
}

void BatchRenderer::end_scene() {
    flush();
    scene_.reset();
    scene_target_.close();
}

void BatchRenderer::free_released_meshes() {
    if (solids_)
        solids_->free_released_meshes();
}

void BatchRenderer::lit_scene(const LitScene &scene, const EyeCamera &eye, bool smooth, float opacity) {
    if (!lit_)
        lit_ = std::make_unique<LitRenderer>(log_);
    flush();
    lit_->prepare(scene, eye);
    draw_in(window_);
    const float scale = std::clamp(scene.resolution.scale, Resolution::smallest_scale, 1.f);
    const int samples = smooth ? scene.resolution.samples : 1;
    const bool whole = scale >= 1 && scene.resolution.samples > 1;
    SceneTarget &target = whole ? scene_target_ : smaller_target_;
    if (whole && (smooth || opacity < 1))
        target.open();
    else if (!whole && (scale < 1 || opacity < 1))
        target.open({window_.x, window_.y, window_.width, window_.height}, scale, samples);
    lit_->draw();
    target.close(opacity);
}

bool BatchRenderer::shadows_available() const {
    return !lit_ || lit_->shadows_available();
}

void BatchRenderer::scene_vertex(Vec3 point, Color color, BehindSolids behind) {
    flush_solids();
    if (behind != behind_solids_)
        flush_scene_shapes();
    behind_solids_ = behind;
    scene_vertices_.push_back({point, color});
}

SolidRenderer &BatchRenderer::solids() {
    if (!solids_)
        solids_ = std::make_unique<SolidRenderer>();
    flush_scene_shapes();
    return *solids_;
}

void BatchRenderer::flush_solids() {
    if (solids_ && scene_)
        solids_->flush(scene_->matrix);
}

void BatchRenderer::flush() {
    flush_solids();
    flush_scene_shapes();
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

void BatchRenderer::flush_scene_shapes() {
    if (scene_vertices_.empty() || !scene_)
        return;
    const bool hidden = behind_solids_ == BehindSolids::hidden && solids_ && solids_->drawn_in_scene();
    if (hidden) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);
    }
    glUseProgram(scene_program_);
    glUniformMatrix4fv(scene_matrix_, 1, GL_FALSE,
                       (hidden ? scene_->on_tops : scene_->matrix).columns.data());
    glBindVertexArray(scene_vao_);
    glBindBuffer(GL_ARRAY_BUFFER, scene_vbo_);
    glBufferData(GL_ARRAY_BUFFER, GLsizeiptr(scene_vertices_.size() * sizeof(SceneVertex)),
                 scene_vertices_.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, GLsizei(scene_vertices_.size()));
    if (hidden) {
        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
        glDisable(GL_DEPTH_TEST);
    }
    scene_vertices_.clear();
}

bool BatchRenderer::glyphs_ready() {
    if (glyphs_forced_off_)
        return false;
    if (glyph_program_ || glyphs_failed_)
        return !glyphs_failed_;
    try {
        glyph_program_ = shader_program(glyph_vertex_shader, glyph_fragment_shader);
    } catch (const std::runtime_error &) {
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
    glBindVertexArray(vao_);

    while (glGetError() != GL_NO_ERROR) {
    }
    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, &atlas_);
    glBindTexture(GL_TEXTURE_2D, atlas_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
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
    glActiveTexture(GL_TEXTURE0);
    if (uploaded_image_.lock() == image) {
        glBindTexture(GL_TEXTURE_2D, texture_);
        return;
    }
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
}
