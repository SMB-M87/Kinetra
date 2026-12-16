#pragma once
// Explain mode of the UI kit (SMB-M87/Kinetra-Lab#701): while it is on, the pointer resting on
// something for a moment shows the card that says what it is, why, and what to try, beside the
// pointer. Widgets register their cards themselves (runtime/ui/widgets.h); an application
// registers world objects with explain() below, in drawing order with its widgets. After every
// widget of the frame, the application calls explain_mode(), which looks up the top-most
// element under the pointer and draws its card on top of everything.
//
// Explain mode only reads the frame's input: clicks, keys and the wheel go on to the world and
// the widgets unchanged, so the simulation keeps running while it is on. It is switched only
// by the `?` button, help_button() below (no key). Presentation only: nothing in the simulation
// reads it.
//
// While it is on, explain_mode() also shows that it is on, with no text and no pop-up: a thin
// border in the theme's accent around the viewport, and a small `?` badge just below and right
// of the pointer's tip (SMB-M87/Kinetra-Lab#938). The badge is not drawn while the last device
// was a finger, which has no resting pointer; the lit `?` button and the border say it there.
// The indicator only draws: it registers no card and takes no input.
//
// unexplained() is the check that everything on screen has a card: a test runs each scene a
// few frames and requires it to be empty.
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/simulation/geometry.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/ui/explain.h>

#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

/// How long, in seconds, the pointer rests on one element before its card shows.
inline constexpr double explain_delay = 0.4;
/// The width of a shown card, in panel pixels (multiplied by the frame's scale).
inline constexpr float explain_card_width = 260;
/// Distance in panel pixels from the pointer to the shown card's nearest corner; while the `?`
/// badge shows, the card moves explain_mark_size further, so it never covers the badge.
inline constexpr float explain_card_offset = 16;
/// The width of the border around the viewport while explain mode is on, in panel pixels.
inline constexpr float explain_border_width = 2;
/// The side of the `?` badge beside the pointer, in panel pixels.
inline constexpr float explain_mark_size = 14;
/// Distance in panel pixels from the pointer's tip to the `?` badge's nearest corner, right and
/// down, clear of the arrow of most pointers.
inline constexpr Vec2 explain_mark_offset{10, 14};

/// What lasts of explain mode from frame to frame; the caller keeps one per screen. Starts off.
struct ExplainModeState {
    /// Whether explain mode is on; the `?` button turns it over.
    bool on{};
    /// The card id of the element under the pointer last frame; empty for none. The rest is
    /// counted per card id: moving onto another element with the same card keeps it.
    std::string resting{};
    /// How long the pointer has rested on elements with that card, this frame included, in
    /// seconds.
    double rested{};
    /// The overlay actions of the last frame explain_mode() saw, for the device that acted
    /// last: a finger hides the `?` badge until the mouse or a key acts again.
    Actions<> actions{};
};

/// Where explain mode's indicator goes, in logical screen pixels.
struct ExplainIndicator {
    /// The border: top, bottom, left and right, inside the viewport's edge.
    std::array<Rect, 4> border{};
    /// The `?` badge; empty (zero size) when it is not drawn.
    Rect mark{};
};

/// The indicator of explain mode for a viewport of `viewport` pixels, at the frame's `scale`:
/// the border explain_border_width panel pixels wide (at least one pixel), and the `?` badge
/// explain_mark_offset beyond `pointer`, flipped to the pointer's other side where the viewport
/// ends on that axis. No badge while `device` is Device::touch or `pointer` is outside the
/// viewport, such as the launcher's `{-1, -1}` for "no pointer".
ExplainIndicator explain_indicator(Vec2 viewport, Vec2 pointer, float scale, Device device);

/// What explain_mode() showed this frame: the card and where it was drawn, or a null card.
struct ExplainShown {
    const ExplainCard *card{};
    Rect rect{};
};

/// Registers a world object with `card`: `shape` in world units, as convex_shape() of
/// simulation/geometry.h gives it for a body (its core in either winding). Call it where the
/// object is drawn, in drawing order with the widgets.
inline void explain(Frame &frame, const ConvexShape &shape, std::string_view card) {
    frame.explain_world(shape.core(), shape.radius, card);
}

/// Whether `entry` of `registry` lies under `pointer` (logical screen pixels): a widget when its
/// rectangle contains the pointer, a world object when its shape contains the world point that
/// `camera` shows at the pointer (edges included). A pointer outside `camera.viewport`, such as
/// the launcher's `{-1, -1}` for "no pointer", is over no world object.
bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,
                    const Camera2D &camera);

/// The top-most entry of `registry` under `pointer`, the last one registered; null for none.
/// `camera` is the camera the world was drawn with this frame.
const ExplainEntry *explained_at(const ExplainRegistry &registry, Vec2 pointer, const Camera2D &camera);

/// Every entry of `registry` that has no card: drawn with no card id at all, or with one that
/// `catalog` does not hold. In drawing order; empty when everything on screen is explained.
std::vector<ExplainEntry> unexplained(const ExplainRegistry &registry, const CardCatalog &catalog);

/// The body of `card` for the card widget: what, why and "Try: " what to try, one paragraph
/// each with a blank line between them, the empty ones left out.
std::string card_body(const ExplainCard &card);

/// Explain mode for one frame; call it after every widget and world object of the frame. While
/// `state.on`, finds the top-most element under the pointer; once the pointer has rested on
/// elements with the same card id for explain_delay seconds, counting this frame's `elapsed`
/// seconds, draws its card from `catalog` beside the pointer, kept inside `camera.viewport` (a
/// taller card is cut to it), and returns it. Then, on top of everything, draws the indicator
/// of explain_indicator() for `camera.viewport`; the card keeps clear of its badge, except where
/// the viewport is too small to hold both. Shows nothing for an element without a card in
/// `catalog`, and while off, which also forgets the resting element. Consumes no input.
ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const Camera2D &camera, double elapsed);

/// The `?` button over `rect`: the help icon, lit while the pointer is over it or explain mode
/// is on. A press turns explain mode over. Returns true on the frame of the press.
bool help_button(Frame &frame, Rect rect, ExplainModeState &explain, std::string_view card);

} // namespace kinetra::ui
