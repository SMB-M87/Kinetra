#pragma once
#include <kinetra/simulation/math.h>

namespace kinetra {
struct SlotTracking {
    float gain{2};
    float max_speed{1};
};

Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});
}
