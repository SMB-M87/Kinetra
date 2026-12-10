#pragma once
// The hint strip of the UI kit (SMB-M87/Kinetra-Lab#701): one short line at a time that tells
// a newcomer what to try, such as "Drag to pan the view". A hint goes once the player did what
// it says (Hint::done of view/ui/explain.h) or dismissed it, and stays gone for the run; the
// strip then shows the next. A lab supplies the lines (SMB-M87/Kinetra-Lab#499); the mechanism
// is the kit's. Presentation only.
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/ui/explain.h>

#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::ui {

/// What lasts of the hints from frame to frame; the caller keeps one per run. A new one has
/// every hint still to show.
struct HintState {
    /// The ids of the hints that went this run: done or dismissed.
    std::vector<std::string> gone{};
};

/// Whether the hint with id `id` went this run.
bool hint_gone(const HintState &state, std::string_view id);

/// The first hint of `hints` that has not gone, or null when every one has.
const Hint *current_hint(std::span<const Hint> hints, const HintState &state);

/// The close button of a hint strip over `rect`: a square of the strip's height at its right end.
Rect hint_close_rect(Rect rect);

/// The hint strip over `rect` for one frame. First every hint that has not gone and whose
/// `done()` is true goes, then the first one left is shown: its words for `device` and a close
/// button that dismisses it. The strip and its close button register `card`. Returns the hint
/// shown, or null when none is left; with none left the strip draws and registers nothing.
const Hint *hints(Frame &frame, Rect rect, std::span<const Hint> hints, HintState &state, InputDevice device,
                  std::string_view card);

} // namespace kinetra::ui
