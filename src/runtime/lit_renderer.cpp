#include <kinetra/runtime/detail/lit_renderer.h>

#include <kinetra/runtime/detail/shader_program.h>
#include <kinetra/runtime/detail/surface_shader.h>
#include <kinetra/simulation/log.h>

#include <glad/glad.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>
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
    grain,
    painted,
    part,
    kind,
    mural_across,
    mural_up,
    mural_ahead,
};

constexpr GLuint air_binding = 0, parts_binding = 1;
constexpr GLint mural_unit = 0, fixed_map_unit = 1, moving_map_unit = 2;

struct Air {
    Mat4 scene;
    Vec4 eye, across, above, ahead;
    Vec4 toward_sun, sun, sky, ground, zenith, horizon, haze;
    Mat4 fixed_shadow;
    Vec4 fixed_texel;
    Vec4 detail;
};

struct Parts {
    std::array<Mat4, ShadowParts::most> from_sun;
    std::array<Vec4, ShadowParts::most> around, tile;
    Vec4 seen_across, seen_above, division;
};

constexpr const char *air_shader = R"(precision highp float;
layout(std140) uniform Air {
    mat4 scene;
    vec4 eye, across, above, ahead;
    vec4 toward_sun, sun, sky, ground, zenith, horizon, haze;
    mat4 fixed_shadow;
    vec4 fixed_texel;
    vec4 detail;
};
vec3 linear(vec3 c) { return pow(c, vec3(2.2)); }
vec3 shown(vec3 c) { return pow(clamp(c, 0.0, 1.0), vec3(1.0 / 2.2)); }
vec3 sky_toward(vec3 direction, float sun_seen) {
    const float gradient = 3.0, glow_width = 48.0, glow = 0.25;
    float low = pow(1.0 - clamp(direction.z, 0.0, 1.0), gradient);
    float beside_sun = pow(max(dot(direction, toward_sun.xyz), 0.0), glow_width);
    return mix(zenith.rgb, horizon.rgb, low) + sun.rgb * glow * beside_sun * sun_seen;
}
)";

constexpr const char *turned_shader = R"(precision highp float;
vec3 turned(vec3 v, vec4 turn) {
    vec3 twice = 2.0 * cross(turn.yzw, v);
    return v + turn.x * twice + cross(turn.yzw, twice);
}
)";

static_assert(ShadowParts::most == 24, "The shader names the number of parts");
constexpr const char *parts_shader = R"(precision highp float;
layout(std140) uniform Parts {
    mat4 from_sun[24];
    vec4 around[24], tile[24];
    vec4 seen_across, seen_above, division;
};
vec2 seen_from_sun(vec3 at) {
    return vec2(dot(seen_across.xyz, at), dot(seen_above.xyz, at));
}
bool within(vec2 seen, float radius, vec4 square) {
    vec4 inside = vec4(seen - radius - square.xy, square.zw - seen - radius);
    return min(min(inside.x, inside.y), min(inside.z, inside.w)) >= 0.0;
}
int part_of(vec3 at, float radius) {
    vec2 seen = seen_from_sun(at);
    int part = -1;
    if (within(seen, radius, around[0])) part = 0;
    if (within(seen, radius, around[1])) part = 1;
    if (within(seen, radius, around[2])) part = 2;
    if (within(seen, radius, around[3])) part = 3;
    if (within(seen, radius, around[4])) part = 4;
    if (within(seen, radius, around[5])) part = 5;
    if (within(seen, radius, around[6])) part = 6;
    if (within(seen, radius, around[7])) part = 7;
    if (within(seen, radius, around[8])) part = 8;
    if (division.x > 9.0) {
        if (within(seen, radius, around[9])) part = 9;
        if (within(seen, radius, around[10])) part = 10;
        if (within(seen, radius, around[11])) part = 11;
        if (within(seen, radius, around[12])) part = 12;
        if (within(seen, radius, around[13])) part = 13;
        if (within(seen, radius, around[14])) part = 14;
        if (within(seen, radius, around[15])) part = 15;
        if (within(seen, radius, around[16])) part = 16;
        if (within(seen, radius, around[17])) part = 17;
    }
    if (division.x > 18.0) {
        if (within(seen, radius, around[18])) part = 18;
        if (within(seen, radius, around[19])) part = 19;
        if (within(seen, radius, around[20])) part = 20;
        if (within(seen, radius, around[21])) part = 21;
        if (within(seen, radius, around[22])) part = 22;
        if (within(seen, radius, around[23])) part = 23;
    }
    return part;
}
)";

constexpr const char *caster_vertex_shader = R"(
layout(location=0) in vec3 position;
layout(location=5) in vec4 turn;
layout(location=6) in vec4 place;
uniform vec4 ball;
out float depth;
bool past_casters(vec3 center, float radius, int part) {
    return !within(seen_from_sun(center), radius + division.y * tile[part].z, around[part]);
}
void main() {
    vec3 center = turned(ball.xyz, turn) + place.xyz;
    int part = division.x > 1.0 ? part_of(center, ball.w) : 0;
    depth = 0.0;
    gl_Position = vec4(2, 2, 2, 1);
    if (part < 0 || (division.x > 1.0 && past_casters(center, ball.w, part)))
        return;
    vec4 spot = from_sun[part] * vec4(turned(position, turn) + place.xyz, 1);
    depth = spot.z * 0.5 + 0.5;
    gl_Position = vec4(spot.xy * tile[part].w + tile[part].xy, 0, 1);
}
)";

constexpr const char *caster_fragment_shader = R"(precision highp float;
in float depth;
void main() { gl_FragDepth = clamp(depth, 0.0, 1.0); }
)";

constexpr const char *piece_vertex_shader = R"(
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in float open;
layout(location=3) in vec4 color;
layout(location=4) in vec4 tint;
layout(location=5) in vec4 turn;
layout(location=6) in vec4 place;
layout(location=7) in vec3 grain;
layout(location=8) in vec4 painted;
layout(location=9) in vec4 part;
layout(location=10) in vec3 kind;
layout(location=11) in vec4 mural_across;
layout(location=12) in vec4 mural_up;
layout(location=13) in vec4 mural_ahead;
centroid out vec3 world;
centroid out vec3 facing;
centroid out float openness;
centroid out vec4 surface;
centroid out vec3 grain_at;
centroid out vec3 grain_facing;
centroid out vec4 on_mural;
out vec3 grain_spread;
out vec2 mural_spread;
flat out vec4 mural_part;
flat out vec2 made_of;
void main() {
    world = turned(position, turn) + place.xyz;
    facing = turned(normal, turn);
    openness = open * place.w;
    surface = vec4(linear(color.rgb * tint.rgb), color.a * tint.a);
    const float in_world = 1.0, along_piece = 2.0;
    grain_at = kind.z == in_world ? world : grain;
    grain_facing = kind.z == in_world ? facing : normal;
    if (kind.z == along_piece)
        grain_at = turned(world, vec4(turn.x, -turn.yzw));
    vec4 own = vec4(position, 1);
    on_mural = painted + vec4(dot(mural_across, own), dot(mural_up, own), dot(mural_ahead, own),
                              dot(mural_ahead.xyz, normal));
    grain_spread = grain_at;
    mural_spread = on_mural.xy;
    mural_part = part;
    made_of = kind.xy;
    gl_Position = scene * vec4(world, 1);
}
)";

constexpr const char *shadowed_shader = R"(
uniform highp sampler2DShadow fixed_map, moving_map;
vec3 lifted(vec3 at, vec3 outward, float straight, float texel, float farthest_along_surface) {
    const float toward_light = 1.5, lift_on_slope = 2.2;
    float slope = sqrt(max(1.0 - straight * straight, 0.0));
    float height = lift_on_slope * slope + toward_light * straight;
    float along_ray = height / max(straight, height * slope / farthest_along_surface);
    return at + texel * (outward * (height - along_ray * straight) + toward_sun.xyz * along_ray);
}
float unblocked(highp sampler2DShadow map, vec3 spot) {
    spot = spot * 0.5 + 0.5;
    spot.z = clamp(spot.z, 0.0, 1.0);
    vec2 aside = 0.5 / vec2(textureSize(map, 0));
    float open = textureLod(map, spot + vec3(-aside.x, -aside.y, 0), 0.0) +
                 textureLod(map, spot + vec3(aside.x, -aside.y, 0), 0.0) +
                 textureLod(map, spot + vec3(-aside.x, aside.y, 0), 0.0) +
                 textureLod(map, spot + vec3(aside.x, aside.y, 0), 0.0);
    return open / 4.0;
}
float past_fixed(vec3 at, vec3 outward, float straight) {
    if (fixed_texel.x <= 0.0)
        return 1.0;
    const float farthest_along_surface = 1.7;
    vec3 from = lifted(at, outward, straight, fixed_texel.x, farthest_along_surface);
    return unblocked(fixed_map, (fixed_shadow * vec4(from, 1)).xyz);
}
float past_moving(vec3 at, vec3 outward, float straight) {
    int part = part_of(at, 0.0);
    if (part < 0)
        return 1.0;
    const float farthest_along_surface = 2.6;
    vec3 from = lifted(at, outward, straight, tile[part].z, farthest_along_surface);
    vec3 spot = (from_sun[part] * vec4(from, 1)).xyz;
    spot.xy = clamp(spot.xy, -1.0, 1.0) * tile[part].w + tile[part].xy;
    return unblocked(moving_map, spot);
}
float sun_reaching(vec3 at, vec3 outward, float straight) {
    if (straight <= 0.0)
        return 0.0;
    return min(past_fixed(at, outward, straight), past_moving(at, outward, straight));
}
)";

constexpr const char *unshadowed_shader = R"(
float sun_reaching(vec3 at, vec3 outward, float straight) { return 1.0; }
)";

constexpr const char *piece_fragment_shader = R"(
centroid in vec3 world;
centroid in vec3 facing;
centroid in float openness;
centroid in vec4 surface;
centroid in vec3 grain_at;
centroid in vec3 grain_facing;
centroid in vec4 on_mural;
in vec3 grain_spread;
in vec2 mural_spread;
flat in vec4 mural_part;
flat in vec2 made_of;
out vec4 pixel;
void main() {
    vec3 outward = normalize(facing);
    float sky_seen = openness * (0.5 + 0.5 * outward.z);
    float straight = max(dot(outward, toward_sun.xyz), 0.0);
    float reached = sun_reaching(world, outward, straight);
    vec3 light = mix(ground.rgb, sky.rgb, sky_seen) + sun.rgb * straight * reached;
    vec3 ray = world - eye.xyz;
    float away = length(ray);
    float hazed = 1.0 - smoothstep(haze.y, haze.x, 1.0 / max(away, 1e-6));
    vec3 air = sky_toward(ray / max(away, 1e-6), 1.0);
    vec3 base = surface.rgb;
    float grain_pixel = length(max(abs(dFdx(grain_spread)), abs(dFdy(grain_spread))));
    vec4 paint = painted(on_mural, mural_part, made_of.y, dFdx(mural_spread), dFdy(mural_spread));
    if (paint.a > 0.0)
        base = base * (1.0 - paint.a) + paint.rgb;
    int material = int(made_of.x + 0.5);
    if (material > 0)
        base *= pattern(material, grain_at, normalize(grain_facing), grain_pixel, detail.x > 0.5);
    if (material == metal)
        light = metal_light(ray / max(away, 1e-6), outward, light, openness, straight, reached);
    pixel = vec4(shown(mix(base * light, air, hazed)), surface.a);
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
    pixel = vec4(shown(sky_toward(direction, 1.0) + sun.rgb * disc_brightness * disc), 1);
}
)";

Vec4 four(Vec3 v, float w = 0) {
    return {v.x, v.y, v.z, w};
}

Vec3 linear(Color shown) {
    const auto channel = [](float value) { return std::pow(value, 2.2f); };
    return {channel(shown.r), channel(shown.g), channel(shown.b)};
}

float sun_strength(const Daylight &light) {
    constexpr float sunset = 0.05f;
    return light.sun_strength * std::clamp(normalized(light.toward_sun).z / sunset, 0.f, 1.f);
}

Air air(const LitScene &scene, const EyeCamera &eye, const ShadowView &fixed) {
    const Daylight &light = scene.light;
    const Vec2 viewport = eye.viewport();
    const auto edge = [&](Vec2 pixel) {
        const Vec3 ray = eye.ray(pixel).direction;
        return ray / dot(ray, eye.ahead()) - eye.ahead();
    };
    const Vec3 toward_sun = normalized(light.toward_sun);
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
            four(linear(light.sun) * sun_strength(light)),
            four((zenith + horizon) * (light.sky_strength / 2)),
            four(linear(light.ground) * light.sky_strength),
            four(zenith),
            four(horizon),
            {1 / begins, 1 / full, 0, 0},
            fixed.matrix,
            {fixed.texel, 0, 0, 0},
            {scene.fine_grain ? 1.f : 0.f, 0, 0, 0}};
}

unsigned int air_program(const std::string &vertex, const std::string &fragment) {
    const std::string shared = air_shader;
    const GLuint program = shader_program((shared + vertex).c_str(), (shared + fragment).c_str());
    glUniformBlockBinding(program, glGetUniformBlockIndex(program, "Air"), air_binding);
    return program;
}

unsigned int piece_program(const std::string &sun_reaching) {
    return air_program(std::string(turned_shader) + piece_vertex_shader,
                       surface_shader + sun_reaching + piece_fragment_shader);
}

void bind_parts_of(unsigned int program) {
    glUniformBlockBinding(program, glGetUniformBlockIndex(program, "Parts"), parts_binding);
}

Parts shared(const ShadowParts &parts) {
    Parts shared{};
    shared.seen_across = four(parts.across);
    shared.seen_above = four(parts.above);
    shared.division = {static_cast<float>(parts.count),
                       ShadowPart::room_for_filter - ShadowPart::room_for_rounding, 0, 0};
    shared.around.fill({1, 1, -1, -1});
    for (std::size_t i = 0; i < parts.count; ++i) {
        const auto &[view, around, middle, share] = parts.part[i];
        shared.from_sun[i] = view.matrix;
        shared.around[i] = around;
        shared.tile[i] = {middle.x, middle.y, view.texel, share};
    }
    return shared;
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

bool same(const Mural &a, const Mural &b) {
    return a.center == b.center && a.across == b.across && a.up == b.up && a.depth == b.depth &&
           a.image_corner == b.image_corner && a.image_size == b.image_size;
}

bool same(const Surface &a, const Surface &b) {
    return same(a.color, b.color) && a.material == b.material && a.mural.has_value() == b.mural.has_value() &&
           (!a.mural || same(*a.mural, *b.mural));
}

bool grain_runs_along(Material material) {
    return material == Material::wood || material == Material::metal;
}

bool same(const LitPiece &a, const LitPiece &b) {
    return a.mesh == b.mesh && same(a.surface, b.surface) && a.pose == b.pose && a.sky == b.sky;
}

bool same_triangles(const LitMesh &a, const LitMesh &b) {
    const auto at = [](const auto &vertex) { return vertex.position; };
    return &a == &b || (a.mesh().indices == b.mesh().indices &&
                        std::ranges::equal(a.mesh().vertices, b.mesh().vertices, {}, at, at));
}

bool same_shadow(const LitPiece &a, const LitPiece &b) {
    return a.pose == b.pose && same_triangles(*a.mesh, *b.mesh);
}

bool translucent(const LitPiece &piece) {
    return piece.surface.color.a < 1;
}

}

LitRenderer::LitRenderer(Log &log) : log_(log) {
    program_ = piece_program(unshadowed_shader);
    try {
        sky_program_ = air_program(sky_vertex_shader, sky_fragment_shader);
    } catch (...) {
        glDeleteProgram(program_);
        throw;
    }
    glGenVertexArrays(1, &sky_vao_);
    glGenBuffers(1, &air_);
    glGenBuffers(1, &parts_);
}

LitRenderer::~LitRenderer() {
    for (FixedSet &set : fixed_sets_)
        destroy(set.shape);
    for (MovingShape &moving : moving_shapes_)
        destroy(moving);
    glDeleteBuffers(1, &parts_);
    glDeleteBuffers(1, &air_);
    glDeleteVertexArrays(1, &sky_vao_);
    glDeleteProgram(caster_program_);
    glDeleteProgram(shadowed_program_);
    glDeleteProgram(sky_program_);
    glDeleteProgram(program_);
}

void LitRenderer::begin_frame() {
    murals_.free_released();
    groups_before_ = std::exchange(groups_, {});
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
    mural_image_ = murals_.of(scene.murals);
    for (MovingShape &moving : moving_shapes_) {
        moving.opaque.clear();
        moving.translucent.clear();
    }
    std::vector<LitPiece> opaque;
    for (const LitPiece &piece : scene.fixed)
        if (translucent(piece))
            queue(piece, true);
        else
            opaque.push_back(piece);
    for (const LitPiece &piece : scene.moving)
        queue(piece, false);
    keep_fixed(std::move(opaque));
    for (const MovingShape &moving : moving_shapes_) {
        upload(moving.opaque_instances, moving.opaque);
        upload(moving.translucent_instances, moving.translucent);
    }
    cast_shadows(scene, eye.eye());
    const Air shared = air(scene, eye, fixed_map_ ? fixed_map_->view() : ShadowView{});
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
            fixed_ = &set;
            return;
        }
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    std::vector<Extent> extents;
    for (const LitPiece &piece : pieces) {
        const std::size_t before = vertices.size();
        append(piece, vertices, indices);
        extents.push_back(extent(std::span(vertices).subspan(before)));
    }
    FixedSet &added = fixed_sets_.emplace_back(FixedSet{std::move(pieces), std::move(extents), {}, true});
    added.shape = created(vertices, indices);
    glBindVertexArray(0);
    fixed_ = &added;
}

LitRenderer::Projection LitRenderer::projection(const Surface &surface) {
    if (!surface.mural)
        return {};
    const Mural &mural = *surface.mural;
    const Vec3 across = mural.across / dot(mural.across, mural.across),
               up = mural.up / dot(mural.up, mural.up);
    const Vec3 ahead = normalized(cross(normalized(mural.across), normalized(mural.up)));
    return {four(across, -dot(across, mural.center)),
            four(up, -dot(up, mural.center)),
            four(ahead, -dot(ahead, mural.center)),
            {mural.image_corner.x, mural.image_corner.y, mural.image_size.x, mural.image_size.y},
            mural.depth};
}

LitRenderer::Extent LitRenderer::extent(std::span<const Vertex> vertices) {
    Extent found{vertices[0].position, vertices[0].position};
    for (const Vertex &vertex : vertices) {
        const Vec3 at = vertex.position;
        found.low = {std::min(found.low.x, at.x), std::min(found.low.y, at.y), std::min(found.low.z, at.z)};
        found.high = {std::max(found.high.x, at.x), std::max(found.high.y, at.y),
                      std::max(found.high.z, at.z)};
    }
    return found;
}

void LitRenderer::append(const LitPiece &piece, std::vector<Vertex> &vertices,
                         std::vector<std::uint32_t> &indices) {
    const auto first = static_cast<std::uint32_t>(vertices.size());
    const Pose pose{piece.pose.position, normalized(piece.pose.rotation)};
    const Mesh &mesh = piece.mesh->mesh();
    const auto &[across, up, ahead, part, depth] = projection(piece.surface);
    const Kind kind{static_cast<float>(piece.surface.material), depth, Grain::given};
    const auto along = [](Vec4 row, Vec3 v, float w) {
        return row.x * v.x + row.y * v.y + row.z * v.z + row.w * w;
    };
    for (std::size_t i = 0; i < mesh.vertices.size(); ++i) {
        const auto [own, normal] = mesh.vertices[i];
        const Vec3 at = to_world(pose, own);
        vertices.push_back(
            {at,
             rotated(normal, pose.rotation),
             piece.mesh->openness()[i] * piece.sky,
             piece.surface.color,
             grain_runs_along(piece.surface.material) ? to_local({{}, pose.rotation}, at) : at,
             {along(across, own, 1), along(up, own, 1), along(ahead, own, 1), along(ahead, normal, 0)},
             part,
             kind});
    }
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
    attribute(grain, 3, sizeof(Vertex), offsetof(Vertex, grain));
    attribute(painted, 4, sizeof(Vertex), offsetof(Vertex, painted));
    attribute(part, 4, sizeof(Vertex), offsetof(Vertex, part));
    attribute(kind, 3, sizeof(Vertex), offsetof(Vertex, kind));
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
    const Extent box = extent(vertices);
    const Vec3 center = (box.low + box.high) / 2;
    float radius = 0;
    for (const Vertex &vertex : vertices)
        radius = std::max(radius, length(vertex.position - center));
    MovingShape &added =
        moving_shapes_.emplace_back(MovingShape{mesh, mesh.get(), center, radius, {}, 0, 0, {}, {}});
    added.shape = created(vertices, indices);
    glBindVertexArray(0);
    glGenBuffers(1, &added.opaque_instances);
    glGenBuffers(1, &added.translucent_instances);
    return added;
}

void LitRenderer::queue(const LitPiece &piece, bool fixed) {
    if (piece.surface.color.a <= 0)
        return;
    MovingShape &moving = moving_shape(piece.mesh);
    const float grain = !fixed                                     ? Grain::given
                        : grain_runs_along(piece.surface.material) ? Grain::along_piece
                                                                   : Grain::in_world;
    const auto &[across, up, ahead, part, depth] = projection(piece.surface);
    (translucent(piece) ? moving.translucent : moving.opaque)
        .push_back({piece.surface.color,
                    normalized(piece.pose.rotation),
                    piece.pose.position,
                    piece.sky,
                    part,
                    {static_cast<float>(piece.surface.material), depth, grain},
                    across,
                    up,
                    ahead});
}

void LitRenderer::upload(unsigned int buffer, const std::vector<Instance> &instances) {
    if (instances.empty())
        return;
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(instances.size() * sizeof(Instance)),
                 instances.data(), GL_STREAM_DRAW);
}

void LitRenderer::cast_shadows(const LitScene &scene, Vec3 eye) {
    fixed_map_ = moving_map_ = nullptr;
    const std::size_t shown = groups_.size();
    groups_.emplace_back();
    const CasterGroups before = shown < groups_before_.size() ? groups_before_[shown] : CasterGroups{};
    const auto [fixed_pixels, moving_pixels] = scene.shadows;
    if (fixed_pixels == 0 && fixed_)
        fixed_->shadow.reset();
    if (moving_pixels == 0)
        moving_shadow_.reset();
    if (shadows_refused_ || sun_strength(scene.light) <= 0)
        return;
    const float sight = scene.light.haze.full;
    CastersFromSun fixed(scene.light.toward_sun);
    MovingCasters moving(scene.light.toward_sun, before);
    if (fixed_ && fixed_pixels > 0)
        for (const auto &[low, high] : fixed_->extents)
            if (high.x - low.x <= sight && high.y - low.y <= sight)
                for (const float x : {low.x, high.x})
                    for (const float y : {low.y, high.y})
                        for (const float z : {low.z, high.z})
                            fixed.add({x, y, z}, 0);
    if (moving_pixels > 0)
        for (const MovingShape &shape : moving_shapes_)
            for (const Instance &instance : shape.opaque) {
                const Vec3 center = instance.place + rotated(shape.center, instance.turn);
                const float away = length(center - eye);
                if (2 * shape.radius <= sight && away <= sight + shape.radius)
                    moving.add(center, shape.radius, away);
                else
                    moving.add_uncounted();
            }
    if (fixed.empty() && moving.empty())
        return;
    try {
        make_shadow_programs();
        if (!fixed.empty()) {
            const int pixels = drawable_pixels(fixed_pixels);
            const ShadowView view = fixed.view(pixels);
            take_unused_map(*fixed_, view);
            keep_map(fixed_->shadow, pixels);
            if (!fixed_->shadow->shows(view)) {
                open_map(*fixed_->shadow, ShadowParts::whole(view));
                draw_fixed();
            }
            fixed_map_ = fixed_->shadow.get();
        }
        if (!moving.empty()) {
            const int pixels = drawable_pixels(moving_pixels);
            keep_map(moving_shadow_, pixels);
            open_map(*moving_shadow_, moving.parts(pixels));
            cast_moving();
            moving_map_ = moving_shadow_.get();
            groups_.back() = moving.groups();
        } else {
            show_parts({});
        }
    } catch (const std::runtime_error &refusal) {
        shadows_refused_ = true;
        fixed_map_ = moving_map_ = nullptr;
        moving_shadow_.reset();
        for (FixedSet &set : fixed_sets_)
            set.shadow.reset();
        log_.warn("runtime.scene", "Cast shadows unavailable: lit scenes are drawn without them",
                  {{"reason", refusal.what()}});
    }
    glBindVertexArray(0);
    glDepthFunc(GL_LESS);
    glDisable(GL_DEPTH_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void LitRenderer::make_shadow_programs() {
    if (caster_program_)
        return;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &most_pixels_);
    if (!shadowed_program_)
        shadowed_program_ = piece_program(std::string(parts_shader) + shadowed_shader);
    glUseProgram(shadowed_program_);
    glUniform1i(glGetUniformLocation(shadowed_program_, "fixed_map"), fixed_map_unit);
    glUniform1i(glGetUniformLocation(shadowed_program_, "moving_map"), moving_map_unit);
    bind_parts_of(shadowed_program_);
    caster_program_ = shader_program(
        (std::string(turned_shader) + parts_shader + caster_vertex_shader).c_str(), caster_fragment_shader);
    bind_parts_of(caster_program_);
    ball_ = glGetUniformLocation(caster_program_, "ball");
}

int LitRenderer::drawable_pixels(int asked) const {
    constexpr int fewest = 16;
    return std::clamp(asked, fewest, std::max(most_pixels_, fewest));
}

void LitRenderer::take_unused_map(FixedSet &set, const ShadowView &view) {
    if (set.shadow)
        return;
    const auto unused = [](const FixedSet &other) { return !other.drawn && other.shadow; };
    const auto fitting = std::ranges::find_if(fixed_sets_, [&](const FixedSet &other) {
        return unused(other) && other.shadow->shows(view) &&
               std::ranges::equal(other.pieces, set.pieces, same_shadow);
    });
    if (fitting != fixed_sets_.end()) {
        set.shadow = std::move(fitting->shadow);
        return;
    }
    const auto any = std::ranges::find_if(fixed_sets_, unused);
    if (any == fixed_sets_.end())
        return;
    set.shadow = std::move(any->shadow);
    set.shadow->outdate();
}

void LitRenderer::keep_map(std::unique_ptr<ShadowMap> &map, int pixels) {
    if (map && map->pixels() == pixels)
        return;
    map.reset();
    map = std::make_unique<ShadowMap>(pixels);
}

void LitRenderer::show_parts(const ShadowParts &parts) const {
    const Parts now = shared(parts);
    glBindBuffer(GL_UNIFORM_BUFFER, parts_);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(Parts), &now, GL_STREAM_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void LitRenderer::open_map(ShadowMap &map, const ShadowParts &parts) const {
    map.open(parts.part[0].view);
    show_parts(parts);
    glBindBufferBase(GL_UNIFORM_BUFFER, parts_binding, parts_);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glUseProgram(caster_program_);
}

void LitRenderer::bind_shadows(const ShadowMap *fixed, const ShadowMap *moving, unsigned int parts) {
    glBindBufferBase(GL_UNIFORM_BUFFER, parts_binding, parts);
    glActiveTexture(GL_TEXTURE0 + fixed_map_unit);
    glBindTexture(GL_TEXTURE_2D, fixed ? fixed->texture() : 0);
    glActiveTexture(GL_TEXTURE0 + moving_map_unit);
    glBindTexture(GL_TEXTURE_2D, moving ? moving->texture() : 0);
    glActiveTexture(GL_TEXTURE0);
}

void LitRenderer::draw_fixed() const {
    if (!fixed_)
        return;
    glBindVertexArray(fixed_->shape.vao);
    glVertexAttrib4f(tint, 1, 1, 1, 1);
    glVertexAttrib4f(turn, 1, 0, 0, 0);
    glVertexAttrib4f(place, 0, 0, 0, 1);
    for (const Attribute row : {mural_across, mural_up, mural_ahead})
        glVertexAttrib4f(row, 0, 0, 0, 0);
    glDrawElements(GL_TRIANGLES, fixed_->shape.index_count, GL_UNSIGNED_INT, nullptr);
}

void LitRenderer::draw_moving() const {
    for (const MovingShape &moving : moving_shapes_)
        draw(moving, moving.opaque_instances, moving.opaque);
}

void LitRenderer::cast_moving() const {
    for (const MovingShape &moving : moving_shapes_) {
        glUniform4f(ball_, moving.center.x, moving.center.y, moving.center.z, moving.radius);
        draw(moving, moving.opaque_instances, moving.opaque);
    }
}

void LitRenderer::draw() {
    const bool shadowed = fixed_map_ || moving_map_;
    const unsigned int piece_program = shadowed ? shadowed_program_ : program_;
    if (shadowed)
        bind_shadows(fixed_map_ ? fixed_map_ : moving_map_, moving_map_ ? moving_map_ : fixed_map_, parts_);
    glActiveTexture(GL_TEXTURE0 + mural_unit);
    glBindTexture(GL_TEXTURE_2D, mural_image_);
    glBindBufferBase(GL_UNIFORM_BUFFER, air_binding, air_);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_CULL_FACE);
    glUseProgram(piece_program);
    draw_fixed();
    draw_moving();
    glUseProgram(sky_program_);
    glBindVertexArray(sky_vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    draw_translucent(piece_program);
    if (shadowed)
        bind_shadows(nullptr, nullptr, 0);
    glActiveTexture(GL_TEXTURE0 + mural_unit);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LESS);
    glDisable(GL_DEPTH_TEST);
    glBindBufferBase(GL_UNIFORM_BUFFER, air_binding, 0);
}

void LitRenderer::draw_translucent(unsigned int program) const {
    if (std::ranges::all_of(moving_shapes_, [](const auto &moving) { return moving.translucent.empty(); }))
        return;
    glUseProgram(program);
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
    attribute(part, 4, sizeof(Instance), offsetof(Instance, part), 1);
    attribute(kind, 3, sizeof(Instance), offsetof(Instance, kind), 1);
    attribute(mural_across, 4, sizeof(Instance), offsetof(Instance, across), 1);
    attribute(mural_up, 4, sizeof(Instance), offsetof(Instance, up), 1);
    attribute(mural_ahead, 4, sizeof(Instance), offsetof(Instance, ahead), 1);
    glDrawElementsInstanced(GL_TRIANGLES, moving.shape.index_count, GL_UNSIGNED_INT, nullptr,
                            static_cast<GLsizei>(instances.size()));
}

}
