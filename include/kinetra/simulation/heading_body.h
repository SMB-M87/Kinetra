#pragma once
#include <kinetra/simulation/math.h>

namespace kinetra {

struct HeadingBody {
    Vec2 velocity{};
    Vec2 heading{1, 0};
    float angular_velocity{};
};

struct HeadingLimits {
    float forward_drag{1}, side_drag{1};
    float turn_time{};
    float turn_rate{1};
};

struct HeadingCommand {
    float thrust{};
    float turn{};
};

HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,
                              float dt);

}
