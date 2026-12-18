#pragma once

#include <kinetra/simulation/math.h>

#include <cstddef>

namespace kinetra {

struct Encounter {
    std::size_t neighbor{};
    float time{};
    Vec2 agent{}, other{};
};

}
