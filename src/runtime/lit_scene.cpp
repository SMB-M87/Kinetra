#include <kinetra/runtime/lit_scene.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/engine.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {

void require(bool holds, const char *otherwise) {
    if (!holds)
        throw std::invalid_argument(otherwise);
}

bool drawable(Color color) {
    return std::isfinite(color.r) && std::isfinite(color.g) && std::isfinite(color.b) && color.r >= 0 &&
           color.g >= 0 && color.b >= 0 && color.a >= 0 && color.a <= 1;
}

bool strength(float value) {
    return std::isfinite(value) && value >= 0;
}

void require_light(const Daylight &light) {
    require(finite(light.toward_sun) && length(normalized(light.toward_sun)) > 0.5f,
            "Daylight needs a finite direction toward the sun");
    require(strength(light.sun_radius) && strength(light.sun_strength) && strength(light.sky_strength),
            "Daylight needs finite strengths and a sun radius that are not negative");
    require(drawable(light.sun) && drawable(light.zenith) && drawable(light.horizon) &&
                drawable(light.ground),
            "Daylight needs finite colors that are not negative");
    require(light.haze.begins > 0 && std::isfinite(light.haze.full) && light.haze.full > light.haze.begins,
            "Haze needs to begin beyond 0 and to be full at a finite distance beyond that");
}

void require_mural(const Mural &mural, const LitScene &scene) {
    require(scene.murals != nullptr, "A lit piece with a mural needs the image of the murals in its scene");
    const auto &[center, across, up, depth, corner, size] = mural;
    constexpr float smallest = 1e-4f, square = 1e-3f;
    const float width = length(across), height = length(up);
    require(finite(center) && std::isfinite(width) && std::isfinite(height) && width >= smallest &&
                height >= smallest && std::abs(dot(across / width, up / height)) <= square,
            "A mural needs a finite center, and sides across and up that stand square on each other");
    require(std::isfinite(depth) && depth > 0, "A mural needs a finite depth above 0");
    constexpr float rounding = 1e-5f;
    require(corner.x >= 0 && corner.y >= 0 && size.x > 0 && size.y > 0 && corner.x + size.x <= 1 + rounding &&
                corner.y + size.y <= 1 + rounding,
            "A mural needs a part of the image between 0 and 1");
}

void require_pieces(const std::vector<LitPiece> &pieces, const LitScene &scene) {
    for (const LitPiece &piece : pieces) {
        require(piece.mesh != nullptr, "A lit piece needs a mesh");
        require(drawable(piece.surface.color), "A lit piece needs a finite color that is not negative");
        require(piece.surface.material >= Material::plain && piece.surface.material <= Material::sand,
                "A lit piece needs a known material");
        if (piece.surface.mural)
            require_mural(*piece.surface.mural, scene);
        require(finite(piece.pose.position) && finite(piece.pose.rotation),
                "A lit piece needs a finite pose");
        require(piece.sky >= 0 && piece.sky <= 1, "A lit piece sees a share of the sky from 0 to 1");
    }
}

}

LitMesh::LitMesh(SurfaceMesh shape, const std::vector<float> &sky_seen) : shape_(std::move(shape)) {
    auto &vertices = shape_.mesh.vertices;
    const auto &indices = shape_.mesh.indices;
    require(!indices.empty() && indices.size() % 3 == 0, "A lit mesh needs three indices for each triangle");
    require(std::ranges::all_of(indices, [&](auto index) { return index < vertices.size(); }),
            "A lit mesh has an index without a vertex");
    require(shape_.places.empty() || shape_.places.size() == vertices.size(),
            "A lit mesh needs a place for each vertex, or none");
    require(std::ranges::all_of(shape_.places, [](Vec2 place) { return finite(place); }),
            "A lit mesh needs finite places");
    require(sky_seen.empty() || sky_seen.size() == vertices.size(),
            "A lit mesh needs a share of the sky for each vertex, or none");
    openness_.reserve(vertices.size());
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        MeshVertex &vertex = vertices[i];
        require(finite(vertex.position) && finite(vertex.normal), "A lit mesh needs finite vertices");
        vertex.normal = normalized(vertex.normal);
        require(length(vertex.normal) > 0.5f, "A lit mesh needs normals with a direction");
        const float seen = sky_seen.empty() ? 1 : sky_seen[i];
        require(seen >= 0 && seen <= 1, "A lit mesh sees a share of the sky from 0 to 1");
        const float unblocked = (1 + vertex.normal.z) / 2;
        constexpr float faces_down = 0.05f;
        openness_.push_back(unblocked > faces_down ? std::min(seen / unblocked, 1.f) : 1);
    }
}

void Runtime::draw(const LitScene &scene, const EyeCamera &eye) {
    renderer_.require_screen("A lit scene");
    require_light(scene.light);
    require(scene.shadows.fixed_pixels >= 0 && scene.shadows.moving_pixels >= 0,
            "Shadows need a map of 0 pixels or more");
    require(std::isfinite(scene.resolution.scale), "A lit scene needs a finite scale");
    require(scene.resolution.samples == 1 || scene.resolution.samples == 4,
            "A lit scene takes 1 or 4 samples of each pixel");
    require_pieces(scene.fixed, scene);
    require_pieces(scene.moving, scene);
    if (renderer_.opacity() > 0)
        renderer_.batch_.lit_scene(scene, eye, renderer_.smooth_edges(), renderer_.opacity());
}

}
