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
// by the `?` button (no key). Presentation only: nothing in the simulation reads it.
//
// unexplained() is the check that everything on screen has a card: a test runs each scene a
// few frames and requires it to be empty.
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/simulation/geometry.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/ui/explain.h>

#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

/// How long, in seconds, the pointer rests on one element before its card shows.
inline constexpr double explain_delay = 0.4;
/// The width of a shown card, in panel pixels (multiplied by the frame's scale).
inline constexpr float explain_card_width = 260;
/// Distance in panel pixels from the pointer to the shown card's nearest corner.
inline constexpr float explain_card_offset = 16;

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
};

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
/// taller card is cut to it), and returns it. Shows nothing for an element without a card in
/// `catalog`, and while off, which also forgets the resting element. Consumes no input.
ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,
                          const Camera2D &camera, double elapsed);

} // namespace kinetra::ui
