#pragma once

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/input.h>
#include <kinetra/view/inspector.h>
#include <kinetra/view/ui/theme.h>

#include <string>

namespace kinetra {
class Runtime;

struct InspectorInput {
    bool captured{};
    bool close{};
    bool toggle_lock{};
};

struct InspectorCards {
    std::string panel{}, close{}, lock{};
};

class InspectorView {
  public:
    Aabb bounds(const InspectorSnapshot &snapshot, Aabb area) const;
    InspectorInput update(const Input &input, const InspectorSnapshot &snapshot, Aabb area);
    void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area) const;
    void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area, const ui::Theme &theme) const;
    void explain(ui::Frame &frame, const InspectorSnapshot &snapshot, Aabb area,
                 const InspectorCards &cards = {}) const;
    void reset();

  private:
    double first_line_{};
    Vec2 pointer_{-1, -1};
};
}
