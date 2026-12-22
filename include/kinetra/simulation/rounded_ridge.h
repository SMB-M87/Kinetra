#pragma once

#include <kinetra/simulation/solid3.h>

#include <vector>

namespace kinetra {

struct RidgeSize {
    float half_run{};
    float height{};
    float width{};
    float foot_radius{};
    float crest_radius{};
    int crest_layers{12};
};

std::vector<Solid> rounded_ridge(const RidgeSize &size);

}
