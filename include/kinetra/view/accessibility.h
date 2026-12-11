#pragma once
// The player's accessibility settings (SMB-M87/Kinetra-Lab#501): one value that an application
// keeps for the whole run, shows as rows of the settings panel (calm_mode_row() in
// runtime/settings_view.h) and turns into a look with ui::theme_for() (view/ui/theme.h).

namespace kinetra {

/// The settings an application keeps for the whole run, across its sessions. A plain value:
/// the application owns it, and the settings rows borrow its flags.
struct Accessibility {
    /// Calm mode: no screen shake, no flashes and no fast transitions (ui::Motion). Movement,
    /// trails and the simulation's speed stay as they are, because they carry the content.
    bool calm{false};
};

/// A brightness or size change that repeats more than this many times a second counts as a
/// flash (WCAG 2.2, success criterion 2.3.1, "Three Flashes or Below Threshold"), as does every
/// full-screen flash. Under calm mode (ui::Motion::flashes false) these are switched off, along
/// with every hit, pickup or surprise flash.
inline constexpr float calm_flashes_per_second = 3;

} // namespace kinetra
