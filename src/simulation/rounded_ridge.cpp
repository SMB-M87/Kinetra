#include <kinetra/simulation/rounded_ridge.h>

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {

constexpr float thin_share = 3e-5f;
constexpr Quaternion half_turn_about_up{0, 0, 0, 1};

void require(bool valid, const char *message) {
    if (!valid)
        throw std::invalid_argument(message);
}
bool positive(float value) {
    return std::isfinite(value) && value > 0;
}
bool zero_or_positive(float value) {
    return std::isfinite(value) && value >= 0;
}

class Extrusion {
  public:
    explicit Extrusion(float width) : width_(width) {}

    void add_layer(Vec2 low, Vec2 high) { add_block({{-low.x, low.y}, low, high, {-high.x, high.y}}); }
    void add_cap(Vec2 low, float top) { add_block({{-low.x, low.y}, low, {0, top}}); }
    void add_feet(float foot, float radius, float height) {
        const Curve curve{
            {.radius = radius, .height = height, .width = width_, .arc = arc_to_height(radius, height)}};
        solids_.emplace_back(curve, Pose{{-foot, 0, 0}, {}});
        solids_.emplace_back(curve, Pose{{foot, 0, 0}, half_turn_about_up});
    }
    std::vector<Solid> taken() { return std::move(solids_); }

  private:
    void add_block(std::initializer_list<Vec2> profile) {
        std::vector<Vec3> corners;
        for (const Vec2 point : profile)
            for (const float side : {-width_ / 2, width_ / 2})
                corners.emplace_back(point.x, side, point.y);
        solids_.emplace_back(Block{corners});
    }

    float width_;
    std::vector<Solid> solids_;
};

}

std::vector<Solid> rounded_ridge(const RidgeSize &size) {
    require(positive(size.half_run) && positive(size.height) && positive(size.width),
            "A ridge needs a positive half run, height and width");
    require(zero_or_positive(size.foot_radius) && zero_or_positive(size.crest_radius),
            "A ridge's radii need to be zero or positive");
    require(size.crest_layers > 0, "A ridge's crest needs at least one layer");
    const float half = size.half_run, height = size.height;
    const float thin = thin_share * length(Vec3{2 * half, size.width, height});
    require(height > thin && half > thin, "A ridge is too thin for its size");

    const bool steep = height > half;
    const float crest =
        std::min(size.crest_radius, steep ? half : (half * half + height * height) / (2 * height));
    const Vec2 crown{0, height - crest};
    const float touching_radius = (dot(crown, crown) + (half - crest) * (half + crest)) / (2 * height);
    const float narrowest_column = std::max(crest, 4 * thin);
    const float widest_foot = std::max(steep ? half - narrowest_column : touching_radius, 0.f);
    const float foot_radius = std::min(size.foot_radius, widest_foot);

    const Vec2 apart = Vec2{half, foot_radius} - crown;
    const float flank = std::sqrt(std::max(2 * height * (touching_radius - foot_radius), 0.f));
    const Vec2 sum = apart * (foot_radius + crest) + perpendicular(apart) * flank;
    const Vec2 outward = normalized({std::max(sum.x, 0.f), std::max(sum.y, 0.f)});

    Extrusion ridge{size.width};
    Vec2 foot{half, 0};
    const float climb = foot_radius * outward.x * outward.x / (1 + outward.y);
    if (climb > thin) {
        ridge.add_feet(half, foot_radius, climb);
        foot = {half - foot_radius * outward.x, climb};
        if (foot.x > thin)
            ridge.add_layer({foot.x, 0}, foot);
    }

    const auto on_crest = [&](Vec2 normal) {
        return Vec2{crest * normal.x, height - crest * normal.x * normal.x / (1 + normal.y)};
    };
    const Vec2 shoulder = on_crest(outward);
    const float tilt = kinetra::atan2(outward.x, outward.y);
    const float most_layers = tilt * std::sqrt(crest / (2 * thin));
    const int layers = 2 * shoulder.x * outward.x > thin
                           ? static_cast<int>(std::min(static_cast<float>(size.crest_layers), most_layers))
                           : 0;
    if (layers == 0) {
        if (foot.x > thin && height > foot.y + thin)
            ridge.add_cap(foot, height);
        return ridge.taken();
    }
    if (foot.x > thin && shoulder.y > foot.y + thin)
        ridge.add_layer(foot, shoulder);

    Vec2 below = shoulder;
    for (int layer = 1; layer < layers; ++layer) {
        const float share = static_cast<float>(layer) / static_cast<float>(layers);
        const float angle = lerp(tilt, 0, share);
        const Vec2 above = on_crest({kinetra::sin(angle), kinetra::cos(angle)});
        ridge.add_layer(below, above);
        below = above;
    }
    ridge.add_cap(below, height);
    return ridge.taken();
}

}
