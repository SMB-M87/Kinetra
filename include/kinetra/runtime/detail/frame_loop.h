#pragma once

#include <functional>

namespace kinetra::detail {
using FrameStep = std::function<bool(int &frames)>;

int run_frames(FrameStep step);
}
