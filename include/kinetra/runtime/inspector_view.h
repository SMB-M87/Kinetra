#pragma once

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/input.h>
#include <kinetra/view/inspector.h>
#include <kinetra/view/ui/theme.h>

#include <string>

namespace kinetra {
class Runtime;

/// What the read-only inspector did with this frame's pointer.
struct InspectorInput {
    /// The pointer is over the panel. The caller suppresses world pointer actions.
    bool captured{};
    /// The close button was clicked. The caller clears the selection.
    bool close{};
    /// The check LOCKED was clicked, which shows only for a snapshot with a lock. The caller
    /// turns its lock over.
    bool toggle_lock{};
};

/// Scrollable inspector anchored at the top right of a caller-provided area, with a close button
/// and, for a snapshot with a lock, a check LOCKED in its title bar. All geometry uses logical
/// window pixels. The application owns the selection and the snapshot.
/// The explain cards of the inspector's parts, by id (kinetra/view/ui/explain.h); an empty id
/// is a part without a card.
struct InspectorCards {
    /// The panel, its close button and its LOCKED check.
    std::string panel{}, close{}, lock{};
};

class InspectorView {
  public:
    /// The rectangle used for drawing and pointer capture, or a zero-sized box if the
    /// available area cannot fit a title bar and a row.
    Aabb bounds(const InspectorSnapshot &snapshot, Aabb area) const;
    /// Consume the pointer inside the panel and scroll on wheel input.
    InspectorInput update(const Input &input, const InspectorSnapshot &snapshot, Aabb area);
    /// Draw the snapshot inside an active runtime frame, using the same area as update, in
    /// ui::overlay_theme() (runtime/ui/draw.h).
    void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area) const;
    /// Draws as draw() above does, in `theme`.
    void draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area, const ui::Theme &theme) const;
    /// Registers with `frame`, for explain mode, what draw() shows for the same snapshot and
    /// area: the panel, its close button and, when the snapshot has one, its LOCKED check, with
    /// their ids from `cards`. Registers nothing when the panel does not fit.
    void explain(ui::Frame &frame, const InspectorSnapshot &snapshot, Aabb area,
                 const InspectorCards &cards = {}) const;
    /// Return to the first row when the application changes or clears its selection.
    void reset();

  private:
    double first_line_{};
    Vec2 pointer_{-1, -1};
};
} // namespace kinetra
