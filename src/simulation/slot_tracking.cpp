#include <kinetra/simulation/slot_tracking.h>

#include <cmath>
#include <stdexcept>

namespace kinetra {
Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings) {
    if (!finite(position) || !finite(slot) || !finite(slot_velocity) || !std::isfinite(settings.gain) ||
        !std::isfinite(settings.max_speed) || settings.gain < 0 || settings.max_speed < 0)
        throw std::invalid_argument("Slot tracking requires finite input and nonnegative gain and top speed");
    return limited(slot_velocity + (slot - position) * settings.gain, settings.max_speed);
}
} // namespace kinetra
