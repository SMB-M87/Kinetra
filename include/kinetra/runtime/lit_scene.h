#pragma once

#include <kinetra/runtime/surface.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/quaternion.h>
#include <kinetra/view/eye_camera.h>
#include <kinetra/view/input.h>
#include <kinetra/view/surface_mesh.h>

#include <memory>
#include <vector>

namespace kinetra {
class RgbaImage;

class LitMesh {
  public:
    explicit LitMesh(SurfaceMesh shape, const std::vector<float> &sky_seen = {});
    LitMesh(const LitMesh &) = default;
    LitMesh &operator=(const LitMesh &) = delete;

    const Mesh &mesh() const { return shape_.mesh; }
    const std::vector<Vec2> &places() const { return shape_.places; }
    const std::vector<float> &openness() const { return openness_; }

  private:
    SurfaceMesh shape_;
    std::vector<float> openness_;
};

struct LitPiece {
    std::shared_ptr<const LitMesh> mesh;
    Surface surface{};
    Pose pose{};
    float sky{1};
};

struct Haze {
    float begins{60}, full{400};
};

struct Daylight {
    Vec3 toward_sun{0.58f, -0.58f, 0.57f};
    float sun_radius{0.02f};
    Color sun{1, 0.95f, 0.86f};
    float sun_strength{1.1f};
    Color zenith{0.27f, 0.5f, 0.82f};
    Color horizon{0.8f, 0.86f, 0.91f};
    Color ground{0.52f, 0.5f, 0.47f};
    float sky_strength{0.7f};
    Haze haze{};
};

struct Shadows {
    int fixed_pixels{2048}, moving_pixels{1024};
};

struct Resolution {
    static constexpr float smallest_scale{0.5f};

    float scale{1};
    int samples{4};
};

struct LitScene {
    Daylight light{};
    std::vector<LitPiece> fixed, moving;
    Shadows shadows{};
    Resolution resolution{};
    std::shared_ptr<const RgbaImage> murals{};
    bool fine_grain{true};
};

}
