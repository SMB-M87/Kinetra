#pragma once

namespace kinetra {

/// Pauses an application while a modal panel is open, and restores the pause state it had
/// when the panel opened.
///
/// Call update() once per frame, after the panel's own update, with the panel's visibility
/// and the current pause state, and apply the returned state. While the panel is open the
/// application cannot unpause, so no simulated time passes behind the panel. Headless: it
/// knows no panel, only whether one is open.
class ModalPause {
  public:
    /// Returns the pause state to apply this frame.
    bool update(bool open, bool paused) {
        if (open && !was_open_) {
            paused_before_ = paused;
            paused = true;
        } else if (!open && was_open_)
            paused = paused_before_;
        was_open_ = open;
        return paused;
    }

  private:
    bool was_open_{}, paused_before_{};
};

} // namespace kinetra
