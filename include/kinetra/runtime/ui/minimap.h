#pragma once
// The minimap of the UI kit (SMB-M87/Kinetra-Lab#631): a small map of a world that is larger
// than the screen, with what the caller shades on it, dots for things to find and the
// camera's view, which a press on the map moves. Evo's open world shows its explored squares
// and its groups of creatures on it; Dotio's maze (SMB-M87/Kinetra-Lab#489) its explored
// passages and fog. The widget draws the map alone: a title, buttons or a legend around it are
// the caller's, from the other widgets (runtime/ui/widgets.h).

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/simulation/math.h>

#include <optional>
#include <span>
#include <string_view>

namespace kinetra::ui {

/// A rectangle of the world that the map shades in `color`, such as an explored square.
struct MinimapArea {
    Aabb area{};
    Color color{};
};

/// A dot on the map at world point `at`: `radius` panel pixels, the same at every map scale, so
/// that a small thing stays visible on a map of a large world.
struct MinimapMark {
    Vec2 at{};
    float radius{3};
    Color color{};
};

/// What a map shows, in world units with Y up, as Camera2D has them. The spans must outlive the
/// minimap() call.
struct MinimapView {
    /// The part of the world the map shows, fitted into it with its aspect kept. Valid when
    /// finite with `min` <= `max`; a world of zero width or height still maps. An invalid world,
    /// such as an empty bounds accumulator, draws the map's frame alone and takes no press.
    Aabb world{};
    /// Shaded in order, over the map's background; parts outside the map are cut off.
    std::span<const MinimapArea> areas{};
    /// Drawn in order, over the areas; a dot whose center lies outside the map is left out, one on
    /// its edge is drawn (MinimapFit::shows()).
    std::span<const MinimapMark> marks{};
    /// What the camera sees, outlined in the theme's accent over everything, cut off at the
    /// map's edge; none draws no outline.
    std::optional<Aabb> camera{};
};

/// How a map over a screen rectangle shows a world: `world` fitted into `inner` with its
/// aspect kept and centered, Y flipped to screen pixels (y down).
struct MinimapFit {
    /// The part of the map's rectangle the world is drawn in: inside its border and a gap.
    Rect inner{};
    Aabb world{};
    /// Screen pixels per world unit; positive, the smallest positive float when the map has no
    /// room on an axis the world spans.
    float pixels_per_unit{1};

    /// Screen point of world `point`.
    Vec2 to_screen(Vec2 point) const;
    /// World point under screen `point`; the inverse of to_screen().
    Vec2 to_world(Vec2 point) const;
    /// Whether screen `point` lies on the map: inside `inner`, its four edges included and a
    /// hundredth of a pixel beyond them, so a thing on the world's edge shows despite rounding.
    bool shows(Vec2 point) const;
    /// The screen rectangle of world box `box`, not cut to `inner`.
    Rect to_screen(Aabb box) const;
};

/// The fit minimap() uses for `world` on a map over `rect` at `frame`'s theme and scale. A world
/// of zero width or height takes the scale of the other axis, and a world of a single point, or
/// an invalid one, one screen pixel per unit, centered.
MinimapFit minimap_fit(const Frame &frame, Rect rect, Aabb world);

/// A map over `rect` showing `view`, registered with `card`. On the frame the left button goes
/// down on it, and on every frame after while it stays down (a drag, also with the pointer
/// beyond the map), returns the world point under the pointer, clamped to `view.world`: the
/// caller moves its camera there. Returns nothing on other frames, also for a press elsewhere
/// dragged onto it.
std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);

} // namespace kinetra::ui
