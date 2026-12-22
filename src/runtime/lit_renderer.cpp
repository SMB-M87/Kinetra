#include <kinetra/runtime/detail/lit_renderer.h>

#include <kinetra/runtime/detail/shader_program.h>

#include <glad/glad.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string>
#include <utility>

namespace kinetra::detail {
namespace {

enum Attribute : GLuint {
    position,
    normal,
    open,
    color,
    tint,
    turn,
    place,
};

constexpr GLuint air_binding = 0;

struct Air {
    Mat4 scene;
    Vec4 eye, across, above, ahead;
    Vec4 toward_sun, sun, sky, ground, zenith, horizon, haze;
};

constexpr const char *air_shader = R"(precision highp float;
layout(std140) uniform Air {
    mat4 scene;
    vec4 eye, across, above, ahead;
    vec4 toward_sun, sun, sky, ground, zenith, horizon, haze;
};
vec3 linear(vec3 c) { return pow(c, vec3(2.2)); }
vec3 shown(vec3 c) { return pow(clamp(c, 0.0, 1.0), vec3(1.0 / 2.2)); }
vec3 sky_toward(vec3 direction) {
    const float gradient = 3.0, glow_width = 48.0, glow = 0.25;
    float low = pow(1.0 - clamp(direction.z, 0.0, 1.0), gradient);
    float beside_sun = pow(max(dot(direction, toward_sun.xyz), 0.0), glow_width);
    return mix(zenith.rgb, horizon.rgb, low) + sun.rgb * glow * beside_sun;
}
)";

constexpr const char *piece_vertex_shader = R"(
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in float open;
layout(location=3) in vec4 color;
layout(location=4) in vec4 tint;
layout(location=5) in vec4 turn;
layout(location=6) in vec4 place;
centroid out vec3 world;
centroid out vec3 facing;
centroid out float openness;
centroid out vec4 surface;
vec3 turned(vec3 v) {
    vec3 twice = 2.0 * cross(turn.yzw, v);
    return v + turn.x * twice + cross(turn.yzw, twice);
}
void main() {
    world = turned(position) + place.xyz;
    facing = turned(normal);
    openness = open * place.w;
    surface = vec4(linear(color.rgb * tint.rgb), color.a * tint.a);
    gl_Position = scene * vec4(world, 1);
}
)";

constexpr const char *piece_fragment_shader = R"(
centroid in vec3 world;
centroid in vec3 facing;
centroid in float openness;
centroid in vec4 surface;
out vec4 pixel;
void main() {
    vec3 outward = normalize(facing);
    float sky_seen = openness * (0.5 + 0.5 * outward.z);
    vec3 light = mix(ground.rgb, sky.rgb, sky_seen) + sun.rgb * max(dot(outward, toward_sun.xyz), 0.0);
    vec3 ray = world - eye.xyz;
    float away = length(ray);
    float hazed = 1.0 - smoothstep(haze.y, haze.x, 1.0 / max(away, 1e-6));
    vec3 air = sky_toward(ray / max(away, 1e-6));
    pixel = vec4(shown(mix(surface.rgb * light, air, hazed)), surface.a);
}
)";

constexpr const char *sky_vertex_shader = R"(
out vec3 ray;
void main() {
    vec2 corner = vec2(gl_VertexID == 1 ? 3 : -1, gl_VertexID == 2 ? 3 : -1);
    ray = ahead.xyz + corner.x * across.xyz + corner.y * above.xyz;
    gl_Position = vec4(corner, 1, 1);
}
)";

constexpr const char *sky_fragment_shader = R"(
in vec3 ray;
out vec4 pixel;
void main() {
    vec3 direction = normalize(ray);
    float off_sun = distance(direction, toward_sun.xyz), soft = fwidth(off_sun);
    float disc = toward_sun.w > 0.0 ? 1.0 - smoothstep(toward_sun.w - soft, toward_sun.w + soft, off_sun) : 0.0;
    const float disc_brightness = 4.0;
    pixel = vec4(shown(sky_toward(direction) + sun.rgb * disc_brightness * disc), 1);
}
)";

Vec4 four(Vec3 v, float w = 0) {
    return {v.x, v.y, v.z, w};
}

Vec3 linear(Color shown) {
    const auto channel = [](float value) { return std::pow(value, 2.2f); };
    return {channel(shown.r), channel(shown.g), channel(shown.b)};
}

Air air(const Daylight &light, const EyeCamera &eye) {
    const Vec2 viewport = eye.viewport();
    const auto edge = [&](Vec2 pixel) {
        const Vec3 ray = eye.ray(pixel).direction;
        return ray / dot(ray, eye.ahead()) - eye.ahead();
    };
    const Vec3 toward_sun = normalized(light.toward_sun);
    constexpr float sunset = 0.05f;
    const float sun_strength = light.sun_strength * std::clamp(toward_sun.z / sunset, 0.f, 1.f);
    const Vec3 zenith = linear(light.zenith), horizon = linear(light.horizon);
    const float full = std::min(light.haze.full, eye.range().farthest);
    const float latest = std::max(full / 2, full - (light.haze.full - light.haze.begins));
    const float begins = std::min(light.haze.begins, latest);
    return {eye.matrix(),
            four(eye.eye()),
            four(edge({viewport.x, viewport.y / 2})),
            four(edge({viewport.x / 2, 0})),
            four(eye.ahead()),
            four(toward_sun, light.sun_radius),
            four(linear(light.sun) * sun_strength),
            four((zenith + horizon) * (light.sky_strength / 2)),
            four(linear(light.ground) * light.sky_strength),
            four(zenith),
            four(horizon),
            {1 / begins, 1 / full, 0, 0}};
}

unsigned int air_program(const char *vertex, const char *fragment) {
    const std::string shared = air_shader;
    const GLuint program = shader_program((shared + vertex).c_str(), (shared + fragment).c_str());
    glUniformBlockBinding(program, glGetUniformBlockIndex(program, "Air"), air_binding);
    return program;
}

void attribute(Attribute index, int components, std::size_t stride, std::size_t offset, GLuint divisor = 0) {
    glVertexAttribPointer(index, components, GL_FLOAT, GL_FALSE, static_cast<GLsizei>(stride),
                          reinterpret_cast<const void *>(offset));
    glEnableVertexAttribArray(index);
    glVertexAttribDivisor(index, divisor);
}

bool same(Color a, Color b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

bool same(const LitPiece &a, const LitPiece &b) {
    return a.mesh == b.mesh && same(a.surface.color, b.surface.color) && a.pose == b.pose && a.sky == b.sky;
}

bool translucent(const LitPiece &piece) {
    return piece.surface.color.a < 1;
}

}

LitRenderer::LitRenderer() {
    program_ = air_program(piece_vertex_shader, piece_fragment_shader);
    try {
        sky_program_ = air_program(sky_vertex_shader, sky_fragment_shader);
    } catch (...) {
        glDeleteProgram(program_);
        throw;
    }
    glGenVertexArrays(1, &sky_vao_);
    glGenBuffers(1, &air_);
}

LitRenderer::~LitRenderer() {
    for (FixedSet &set : fixed_sets_)
        destroy(set.shape);
    for (MovingShape &moving : moving_shapes_)
        destroy(moving);
    glDeleteBuffers(1, &air_);
    glDeleteVertexArrays(1, &sky_vao_);
    glDeleteProgram(sky_program_);
    glDeleteProgram(program_);
}

void LitRenderer::begin_frame() {
    std::erase_if(fixed_sets_, [](FixedSet &set) {
        if (std::exchange(set.drawn, false))
            return false;
        destroy(set.shape);
        return true;
    });
    std::erase_if(moving_shapes_, [](MovingShape &moving) {
        if (!moving.owner.expired())
            return false;
        destroy(moving);
        return true;
    });
}

void LitRenderer::prepare(const LitScene &scene, const EyeCamera &eye) {
    for (MovingShape &moving : moving_shapes_) {
        moving.opaque.clear();
        moving.translucent.clear();
    }
    std::vector<LitPiece> opaque;
    for (const LitPiece &piece : scene.fixed)
        if (translucent(piece))
            queue(piece);
        else
            opaque.push_back(piece);
    for (const LitPiece &piece : scene.moving)
        queue(piece);
    keep_fixed(std::move(opaque));
    for (const MovingShape &moving : moving_shapes_) {
        upload(moving.opaque_instances, moving.opaque);
        upload(moving.translucent_instances, moving.translucent);
    }
    const Air shared = air(scene.light, eye);
    glBindBuffer(GL_UNIFORM_BUFFER, air_);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(Air), &shared, GL_STREAM_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void LitRenderer::keep_fixed(std::vector<LitPiece> pieces) {
    fixed_ = nullptr;
    if (pieces.empty())
        return;
    for (FixedSet &set : fixed_sets_)
        if (std::ranges::equal(set.pieces, pieces, [](const auto &a, const auto &b) { return same(a, b); })) {
            set.drawn = true;
            fixed_ = &set.shape;
            return;
        }
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    for (const LitPiece &piece : pieces)
        append(piece, vertices, indices);
    FixedSet &added = fixed_sets_.emplace_back(FixedSet{std::move(pieces), {}, true});
    added.shape = created(vertices, indices);
    glBindVertexArray(0);
    fixed_ = &added.shape;
}

void LitRenderer::append(const LitPiece &piece, std::vector<Vertex> &vertices,
                         std::vector<std::uint32_t> &indices) {
    const auto first = static_cast<std::uint32_t>(vertices.size());
    const Pose pose{piece.pose.position, normalized(piece.pose.rotation)};
    const Mesh &mesh = piece.mesh->mesh();
    for (std::size_t i = 0; i < mesh.vertices.size(); ++i)
        vertices.push_back({to_world(pose, mesh.vertices[i].position),
                            rotated(mesh.vertices[i].normal, pose.rotation),
                            piece.mesh->openness()[i] * piece.sky, piece.surface.color});
    for (const auto index : mesh.indices)
        indices.push_back(first + index);
}

LitRenderer::Shape LitRenderer::created(std::span<const Vertex> vertices,
                                        std::span<const std::uint32_t> indices) {
    Shape shape;
    shape.index_count = static_cast<int>(indices.size());
    glGenVertexArrays(1, &shape.vao);
    glGenBuffers(1, &shape.vertices);
    glGenBuffers(1, &shape.indices);
    glBindVertexArray(shape.vao);
    glBindBuffer(GL_ARRAY_BUFFER, shape.vertices);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size_bytes()), vertices.data(),
                 GL_STATIC_DRAW);
    attribute(position, 3, sizeof(Vertex), offsetof(Vertex, position));
    attribute(normal, 3, sizeof(Vertex), offsetof(Vertex, normal));
    attribute(open, 1, sizeof(Vertex), offsetof(Vertex, open));
    attribute(color, 4, sizeof(Vertex), offsetof(Vertex, color));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, shape.indices);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indices.size_bytes()), indices.data(),
                 GL_STATIC_DRAW);
    return shape;
}

void LitRenderer::destroy(Shape &shape) {
    glDeleteBuffers(1, &shape.indices);
    glDeleteBuffers(1, &shape.vertices);
    glDeleteVertexArrays(1, &shape.vao);
}

void LitRenderer::destroy(MovingShape &moving) {
    glDeleteBuffers(1, &moving.translucent_instances);
    glDeleteBuffers(1, &moving.opaque_instances);
    destroy(moving.shape);
}

LitRenderer::MovingShape &LitRenderer::moving_shape(const std::shared_ptr<const LitMesh> &mesh) {
    for (MovingShape &moving : moving_shapes_)
        if (moving.mesh == mesh.get() && !moving.owner.owner_before(mesh) && !mesh.owner_before(moving.owner))
            return moving;
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    append({mesh, {{1, 1, 1}}}, vertices, indices);
    MovingShape &added = moving_shapes_.emplace_back(MovingShape{mesh, mesh.get(), {}, 0, 0, {}, {}});
    added.shape = created(vertices, indices);
    glBindVertexArray(0);
    glGenBuffers(1, &added.opaque_instances);
    glGenBuffers(1, &added.translucent_instances);
    return added;
}

void LitRenderer::queue(const LitPiece &piece) {
    if (piece.surface.color.a <= 0)
        return;
    MovingShape &moving = moving_shape(piece.mesh);
    (translucent(piece) ? moving.translucent : moving.opaque)
        .push_back({piece.surface.color, normalized(piece.pose.rotation), piece.pose.position, piece.sky});
}

void LitRenderer::upload(unsigned int buffer, const std::vector<Instance> &instances) {
    if (instances.empty())
        return;
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(instances.size() * sizeof(Instance)),
                 instances.data(), GL_STREAM_DRAW);
}

void LitRenderer::draw() {
    glBindBufferBase(GL_UNIFORM_BUFFER, air_binding, air_);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_CULL_FACE);
    glUseProgram(program_);
    if (fixed_) {
        glBindVertexArray(fixed_->vao);
        glVertexAttrib4f(tint, 1, 1, 1, 1);
        glVertexAttrib4f(turn, 1, 0, 0, 0);
        glVertexAttrib4f(place, 0, 0, 0, 1);
        glDrawElements(GL_TRIANGLES, fixed_->index_count, GL_UNSIGNED_INT, nullptr);
    }
    for (const MovingShape &moving : moving_shapes_)
        draw(moving, moving.opaque_instances, moving.opaque);
    glUseProgram(sky_program_);
    glBindVertexArray(sky_vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    draw_translucent();
    glBindVertexArray(0);
    glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LESS);
    glDisable(GL_DEPTH_TEST);
    glBindBufferBase(GL_UNIFORM_BUFFER, air_binding, 0);
}

void LitRenderer::draw_translucent() const {
    if (std::ranges::all_of(moving_shapes_, [](const auto &moving) { return moving.translucent.empty(); }))
        return;
    glUseProgram(program_);
    for (const bool colored : {false, true}) {
        glColorMask(colored, colored, colored, colored);
        for (const MovingShape &moving : moving_shapes_)
            draw(moving, moving.translucent_instances, moving.translucent);
    }
}

void LitRenderer::draw(const MovingShape &moving, unsigned int buffer,
                       const std::vector<Instance> &instances) {
    if (instances.empty())
        return;
    glBindVertexArray(moving.shape.vao);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    attribute(tint, 4, sizeof(Instance), offsetof(Instance, tint), 1);
    attribute(turn, 4, sizeof(Instance), offsetof(Instance, turn), 1);
    attribute(place, 4, sizeof(Instance), offsetof(Instance, place), 1);
    glDrawElementsInstanced(GL_TRIANGLES, moving.shape.index_count, GL_UNSIGNED_INT, nullptr,
                            static_cast<GLsizei>(instances.size()));
}

}
