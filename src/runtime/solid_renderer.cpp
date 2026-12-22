#include <kinetra/runtime/detail/solid_renderer.h>

#include <kinetra/runtime/detail/shader_program.h>

#include <glad/glad.h>

#include <algorithm>
#include <cstddef>

namespace kinetra::detail {
namespace {

enum Attribute : GLuint {
    position,
    normal,
    place,
    size,
    tint,
};

constexpr const char *vertex_shader = R"(precision highp float;
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec4 place;
layout(location=3) in vec4 size;
layout(location=4) in vec4 tint;
uniform mat4 scene;
out vec4 color;
const vec3 light = vec3(-2, -3, 6) / 7.0;
const float contrast = 0.45;
vec2 turned(vec2 v) { return vec2(place.z * v.x - place.w * v.y, place.w * v.x + place.z * v.y); }
vec3 scaled_normal() {
    const float thinnest = 1e-6;
    if (size.w <= 0.0)
        return vec3(0, 0, 1);
    vec3 scale = max(size.xyw / max(size.x, max(size.y, size.w)), thinnest);
    return normalize(normal * scale.yxx * scale.zzy);
}
void main() {
    vec3 facing = scaled_normal();
    facing.xy = turned(facing.xy);
    float shade = 1.0 - contrast * (light.z - dot(facing, light));
    color = vec4(tint.rgb * shade, tint.a);
    gl_Position = scene * vec4(place.xy + turned(position.xy * size.xy), size.z + position.z * size.w, 1);
}
)";
constexpr const char *fragment_shader = R"(precision highp float;
in vec4 color;
out vec4 pixel;
void main() { pixel = color; }
)";

void attribute(Attribute index, int components, std::size_t stride, std::size_t offset, GLuint divisor = 0) {
    glVertexAttribPointer(index, components, GL_FLOAT, GL_FALSE, static_cast<GLsizei>(stride),
                          reinterpret_cast<const void *>(offset));
    glEnableVertexAttribArray(index);
    glVertexAttribDivisor(index, divisor);
}

}

template <typename Item> void SolidRenderer::upload(unsigned int buffer, const std::vector<Item> &items) {
    if (items.empty())
        return;
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(items.size() * sizeof(Item)), items.data(),
                 GL_STREAM_DRAW);
}

SolidRenderer::SolidRenderer() {
    const Mesh box = box_mesh(), cylinder = cylinder_mesh();
    program_ = shader_program(vertex_shader, fragment_shader);
    scene_ = glGetUniformLocation(program_, "scene");
    create(boxes_, box);
    create(cylinders_, cylinder);
    glGenVertexArrays(1, &loose_vao_);
    glGenBuffers(1, &loose_vertices_);
    glBindVertexArray(loose_vao_);
    glBindBuffer(GL_ARRAY_BUFFER, loose_vertices_);
    attribute(position, 3, sizeof(LooseVertex), offsetof(LooseVertex, position));
    attribute(normal, 3, sizeof(LooseVertex), offsetof(LooseVertex, normal));
    attribute(tint, 4, sizeof(LooseVertex), offsetof(LooseVertex, color));
    glBindVertexArray(0);
}

SolidRenderer::~SolidRenderer() {
    glDeleteBuffers(1, &loose_vertices_);
    glDeleteVertexArrays(1, &loose_vao_);
    each_shape([](Shape &shape) { destroy(shape); });
    glDeleteProgram(program_);
}

void SolidRenderer::create(Shape &shape, const Mesh &mesh) {
    shape.index_count = static_cast<int>(mesh.indices.size());
    glGenVertexArrays(1, &shape.vao);
    glGenBuffers(1, &shape.vertices);
    glGenBuffers(1, &shape.indices);
    glGenBuffers(1, &shape.instances);
    glBindVertexArray(shape.vao);
    glBindBuffer(GL_ARRAY_BUFFER, shape.vertices);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(mesh.vertices.size() * sizeof(MeshVertex)),
                 mesh.vertices.data(), GL_STATIC_DRAW);
    attribute(position, 3, sizeof(MeshVertex), offsetof(MeshVertex, position));
    attribute(normal, 3, sizeof(MeshVertex), offsetof(MeshVertex, normal));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, shape.indices);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(mesh.indices.size() * sizeof(mesh.indices.front())),
                 mesh.indices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, shape.instances);
    attribute(place, 4, sizeof(Instance), offsetof(Instance, center), 1);
    attribute(size, 4, sizeof(Instance), offsetof(Instance, half_extents), 1);
    attribute(tint, 4, sizeof(Instance), offsetof(Instance, color), 1);
}

void SolidRenderer::destroy(Shape &shape) {
    glDeleteBuffers(1, &shape.instances);
    glDeleteBuffers(1, &shape.indices);
    glDeleteBuffers(1, &shape.vertices);
    glDeleteVertexArrays(1, &shape.vao);
}

void SolidRenderer::begin_scene() {
    depth_is_clear_ = false;
}

void SolidRenderer::free_released_meshes() {
    std::erase_if(free_shapes_, [](FreeShape &free) {
        if (!free.owner.expired())
            return false;
        destroy(free.shape);
        return true;
    });
}

void SolidRenderer::box(Vec2 center, Vec2 half_extents, Rotation rotation, SolidHeight rise, Color color) {
    boxes_.queue.of(color).push_back({center, rotation.cosine, rotation.sine, half_extents, rise, color});
}

void SolidRenderer::cylinder(Vec2 center, float radius, SolidHeight rise, Color color) {
    cylinders_.queue.of(color).push_back({center, 1, 0, {radius, radius}, rise, color});
}

SolidRenderer::Shape &SolidRenderer::shape_of(const std::shared_ptr<const SolidMesh> &mesh) {
    for (auto &free : free_shapes_)
        if (free.mesh == mesh.get() && !free.owner.owner_before(mesh) && !mesh.owner_before(free.owner))
            return free.shape;
    auto &added = free_shapes_.emplace_back(FreeShape{mesh, mesh.get(), {}});
    create(added.shape, mesh->mesh());
    return added.shape;
}

void SolidRenderer::mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale,
                         Rotation rotation, Color color) {
    shape_of(mesh).queue.of(color).push_back(
        {{place.x, place.y}, rotation.cosine, rotation.sine, {scale.x, scale.y}, {place.z, scale.z}, color});
}

void SolidRenderer::prism(const Mesh &mesh, SolidHeight rise, Color color) {
    auto &vertices = loose_.of(color);
    for (const auto index : mesh.indices) {
        MeshVertex vertex = mesh.vertices[index];
        vertex.position.z = rise.base + vertex.position.z * rise.height;
        vertices.push_back({vertex.position, vertex.normal, color});
    }
}

bool SolidRenderer::pending() const {
    return !boxes_.queue.empty() || !cylinders_.queue.empty() || !loose_.empty() ||
           std::ranges::any_of(free_shapes_, [](const FreeShape &free) { return !free.shape.queue.empty(); });
}

void SolidRenderer::flush(const Mat4 &matrix) {
    if (!pending())
        return;
    glUseProgram(program_);
    glUniformMatrix4fv(scene_, 1, GL_FALSE, matrix.columns.data());
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_CULL_FACE);
    if (!depth_is_clear_)
        glClear(GL_DEPTH_BUFFER_BIT);
    depth_is_clear_ = true;
    draw_opaque();
    bool translucent = !loose_.translucent.empty();
    each_shape([&](Shape &shape) { translucent = translucent || !shape.queue.translucent.empty(); });
    if (translucent) {
        upload_translucent();
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        draw_translucent();
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        draw_translucent();
    }
    glBindVertexArray(0);
    glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LESS);
    glDisable(GL_DEPTH_TEST);
    each_shape([](Shape &shape) { shape.queue.clear(); });
    loose_.clear();
}

void SolidRenderer::upload_translucent() {
    each_shape([](Shape &shape) { upload(shape.instances, shape.queue.translucent); });
    upload(loose_vertices_, loose_.translucent);
}

void SolidRenderer::draw_opaque() {
    each_shape([](Shape &shape) {
        upload(shape.instances, shape.queue.opaque);
        draw(shape, shape.queue.opaque);
    });
    upload(loose_vertices_, loose_.opaque);
    draw(loose_.opaque);
}

void SolidRenderer::draw_translucent() {
    each_shape([](Shape &shape) { draw(shape, shape.queue.translucent); });
    draw(loose_.translucent);
}

void SolidRenderer::draw(const Shape &shape, const std::vector<Instance> &instances) {
    if (instances.empty())
        return;
    glBindVertexArray(shape.vao);
    glDrawElementsInstanced(GL_TRIANGLES, shape.index_count, GL_UNSIGNED_SHORT, nullptr,
                            static_cast<GLsizei>(instances.size()));
}

void SolidRenderer::draw(const std::vector<LooseVertex> &loose) const {
    if (loose.empty())
        return;
    glBindVertexArray(loose_vao_);
    glVertexAttrib4f(place, 0, 0, 1, 0);
    glVertexAttrib4f(size, 1, 1, 0, 1);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(loose.size()));
}

}
