# Comments of tools/capture/include/capture/stage.h

Raw material, not published: the comments removed from `tools/capture/include/capture/stage.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Scripted driving of one Lab session for a capture: frames with fixed time steps, clicks on
````

Before: `#include "launcher/applications.h"`

## Line 3

````cpp
// the overlays' rows, and frames written as PNG files.
````

Before: `#include "launcher/applications.h"`

## Line 32

````cpp
/// Seed of every captured session, so a refresh shows the same worlds.
````

Before: `inline constexpr std::uint32_t capture_seed = 42;`

## Line 34

````cpp
/// Tick rate of a captured i4sim blueprint: the session's default, which the showcase
````

Before: `inline constexpr unsigned i4sim_updates_per_second = 200;`

## Line 35

````cpp
/// measurement (showcase.h) shares.
````

Before: `inline constexpr unsigned i4sim_updates_per_second = 200;`

## Line 38

````cpp
/// Drives one session in a Runtime and writes what it draws.
````

Before: `class Stage {`

## Line 39

````cpp
///
````

Before: `class Stage {`

## Line 40

````cpp
/// Every step advances the session by `step_seconds` with the kinetra::Input of a
````

Before: `class Stage {`

## Line 41

````cpp
/// kinetra::SyntheticInput the stage holds, the same call the launcher makes once per frame,
````

Before: `class Stage {`

## Line 42

````cpp
/// so a capture shows the real session and every key or click acts once. The pointer stays
````

Before: `class Stage {`

## Line 43

````cpp
/// where the last click, point_at() or aim() put it; at the start it rests in the bottom-right
````

Before: `class Stage {`

## Line 44

````cpp
/// corner, away from every menu. A frame script holds keys and the button with hold() and
````

Before: `class Stage {`

## Line 45

````cpp
/// hold_button(); every other call releases them first, so it starts with nothing down. Not
````

Before: `class Stage {`

## Line 46

````cpp
/// copyable; borrows the Runtime, which must outlive the stage, and switches on its frame
````

Before: `class Stage {`

## Line 47

````cpp
/// read-back, from which it writes the pictures.
````

Before: `class Stage {`

## Line 50

````cpp
/// Time one step advances a session, in seconds: a 60 Hz display, so the rate counters
````

Before: `static constexpr int steps_per_second = 60;`

## Line 51

````cpp
/// in the statistics read as in the real application.
````

Before: `static constexpr int steps_per_second = 60;`

## Line 52

````cpp
/// Steps per second: a 60 Hz display.
````

Before: `static constexpr int steps_per_second = 60;`

## Line 55

````cpp
/// Steps per clip frame.
````

Before: `static constexpr int steps_per_frame = 4;`

## Line 57

````cpp
/// Frames per second a clip plays at: one clip frame per steps_per_frame steps.
````

Before: `static constexpr int clip_fps = steps_per_second / steps_per_frame;`

## Line 60

````cpp
/// The script of clip frame `frame` (counted from 0), called before the frame: it says
````

Before: `using FrameScript = std::function<void(int frame)>;`

## Line 61

````cpp
/// where the pointer is (aim()) and what is down (hold(), hold_button()). A key or the
````

Before: `using FrameScript = std::function<void(int frame)>;`

## Line 62

````cpp
/// button that goes down acts on the frame's first step only; what is down stays down
````

Before: `using FrameScript = std::function<void(int frame)>;`

## Line 63

````cpp
/// for all its steps and later frames, until a script changes it.
````

Before: `using FrameScript = std::function<void(int frame)>;`

## Line 66

````cpp
/// A stage for scene `scene`, writing into the directory `output`, which must exist.
````

Before: `Stage(kinetra::Runtime &runtime, std::filesystem::path output, std::string scene);`

## Line 68

````cpp
/// Makes every picture the stage writes show what `vision` sees (simulate_vision in
````

Before: `void set_color_vision(kinetra::ColorVision vision) { vision_ = vision; }`

## Line 69

````cpp
/// png.h); normal vision, the default, writes the frames as drawn.
````

Before: `void set_color_vision(kinetra::ColorVision vision) { vision_ = vision; }`

## Line 74

````cpp
/// Starts `variant` through the bundled launcher registration with capture_seed.
````

Before: `void start(launcher::Variant variant, std::optional<std::size_t> configuration = std::nullopt);`

## Line 75

````cpp
/// `configuration` overrides the default scenario or difficulty when supplied.
````

Before: `void start(launcher::Variant variant, std::optional<std::size_t> configuration = std::nullopt);`

## Line 77

````cpp
/// Starts Dotio as the bundled launcher does, at the default difficulty with capture_seed,
````

Before: `void start_dotio();`

## Line 78

````cpp
/// and keeps its application for dotio(), so a script can play against the world.
````

Before: `void start_dotio();`

## Line 80

````cpp
/// The application of the session start_dotio() started, for reading between steps; valid
````

Before: `dotio::Application &dotio();`

## Line 81

````cpp
/// until the next start. Throws std::logic_error when the running session is not such one.
````

Before: `dotio::Application &dotio();`

## Line 83

````cpp
/// The application of the running Demo session, for reading between steps; valid until
````

Before: `const demo::Application &demo() const;`

## Line 84

````cpp
/// the next start. Throws std::logic_error when Demo does not run.
````

Before: `const demo::Application &demo() const;`

## Line 86

````cpp
/// The application of the running Evo session, for a script that brings a place of its
````

Before: `evo::Application &evo();`

## Line 87

````cpp
/// world into view; valid until the next start. Throws std::logic_error when Evo does not
````

Before: `evo::Application &evo();`

## Line 88

````cpp
/// run.
````

Before: `evo::Application &evo();`

## Line 90

````cpp
/// Starts i4sim with the blueprint file `blueprint` from the bundled catalog, paused, at
````

Before: `void start_i4sim(std::string_view blueprint);`

## Line 91

````cpp
/// i4sim_updates_per_second.
````

Before: `void start_i4sim(std::string_view blueprint);`

## Line 92

````cpp
/// `blueprint` is relative to the catalog directory.
````

Before: `void start_i4sim(std::string_view blueprint);`

## Line 94

````cpp
/// What the Lab session's last frame registered for explain mode, such as i4sim's after
````

Before: `const kinetra::ui::ExplainRegistry &explained() const;`

## Line 95

````cpp
/// start_i4sim(). Throws std::logic_error when no Lab session runs.
````

Before: `const kinetra::ui::ExplainRegistry &explained() const;`

## Line 97

````cpp
/// The Lab session's status line (kinetra_lab::Session::status()), such as i4sim's
````

Before: `std::string status();`

## Line 98

````cpp
/// `... | RUNNING`. Throws std::logic_error when no Lab session runs.
````

Before: `std::string status();`

## Line 101

````cpp
/// Releases what a frame script holds and advances the session one step.
````

Before: `void step();`

## Line 103

````cpp
/// Advances `count` steps without input or drawing.
````

Before: `void steps(int count);`

## Line 105

````cpp
/// Advances `seconds` of steps without input or drawing.
````

Before: `void wait(double seconds);`

## Line 107

````cpp
/// Advances `frames` clip frames with `script`, without drawing.
````

Before: `void play(int frames, const FrameScript &script);`

## Line 109

````cpp
/// Advances clip frames with `script`, without drawing, until `done()` holds or `limit`
````

Before: `int play_until(int limit, const FrameScript &script, const std::function<bool()> &done);`

## Line 110

````cpp
/// frames have passed; `done` is asked before every frame. Returns the frames advanced,
````

Before: `int play_until(int limit, const FrameScript &script, const std::function<bool()> &done);`

## Line 111

````cpp
/// so a recording can continue the count.
````

Before: `int play_until(int limit, const FrameScript &script, const std::function<bool()> &done);`

## Line 113

````cpp
/// For a frame script: holds exactly `keys` down from the next step on, pressing those
````

Before: `void hold(std::initializer_list<kinetra::Key> keys);`

## Line 114

````cpp
/// that are up and releasing the others.
````

Before: `void hold(std::initializer_list<kinetra::Key> keys);`

## Line 116

````cpp
/// For a frame script: holds the left button down from the next step on, or releases it.
````

Before: `void hold_button(bool down);`

## Line 117

````cpp
/// Going down is a click.
````

Before: `void hold_button(bool down);`

## Line 119

````cpp
/// One step with `key` pressed and held; it is released before the next step.
````

Before: `void press(kinetra::Key key);`

## Line 121

````cpp
/// One step with the wheel turned `notches` notches (negative toward the user).
````

Before: `void scroll(float notches);`

## Line 123

````cpp
/// One step with Shift+Ctrl, the debug shortcut: it shows the debug menu and switches
````

Before: `void toggle_debug_menu();`

## Line 124

````cpp
/// Debug Mode on when it was off, or hides a showing menu.
````

Before: `void toggle_debug_menu();`

## Line 126

````cpp
/// Moves the pointer to `point` (logical window pixels) and clicks there.
````

Before: `void click(kinetra::Vec2 point);`

## Line 128

````cpp
/// Moves the pointer to `point` and advances one step with it there.
````

Before: `void point_at(kinetra::Vec2 point);`

## Line 130

````cpp
/// Moves the pointer to `point` for the following steps, without advancing; for a
````

Before: `void aim(kinetra::Vec2 point) { pointer_ = point; }`

## Line 131

````cpp
/// frame script that aims or clicks somewhere else.
````

Before: `void aim(kinetra::Vec2 point) { pointer_ = point; }`

## Line 133

````cpp
/// Opens the settings panel with Ctrl, clicks the row labelled `label`
````

Before: `void toggle_setting(std::string_view label);`

## Line 134

````cpp
/// (kinetra_lab::settings_row), and closes it again. Requires that no help section is
````

Before: `void toggle_setting(std::string_view label);`

## Line 135

````cpp
/// expanded: the click takes its point from a panel with the same rows, collapsed.
````

Before: `void toggle_setting(std::string_view label);`

## Line 137

````cpp
/// Opens the settings panel with a tap of Ctrl, or closes an open one, and leaves it so.
````

Before: `void open_settings();`

## Line 139

````cpp
/// Clicks the row labelled `label` of the open settings panel; same layout requirement as
````

Before: `void click_setting(std::string_view label);`

## Line 140

````cpp
/// toggle_setting(). Throws std::runtime_error when no settings row has that label.
````

Before: `void click_setting(std::string_view label);`

## Line 142

````cpp
/// Clicks the first debug-menu row whose label is `label`, as the session lists its rows
````

Before: `void click_debug_label(std::string_view label);`

## Line 143

````cpp
/// now, on its label. Throws std::runtime_error when no row has that label or the row is
````

Before: `void click_debug_label(std::string_view label);`

## Line 144

````cpp
/// below the window (kinetra_lab::debug_row_point), and std::logic_error when the session lists no
````

Before: `void click_debug_label(std::string_view label);`

## Line 145

````cpp
/// rows by label.
````

Before: `void click_debug_label(std::string_view label);`

## Line 148

````cpp
/// Draws the session and writes `<output>/<scene>.png`.
````

Before: `void shot();`

## Line 150

````cpp
/// Records a clip: frame `i` advances with `script(i)`, draws and is written as
````

Before: `void record(int frames, const FrameScript &script);`

## Line 151

````cpp
/// `<output>/<scene>/frame-NNNN.png`, counted from 1. Also writes
````

Before: `void record(int frames, const FrameScript &script);`

## Line 152

````cpp
/// `<output>/<scene>/framerate`, holding clip_fps, for the GIF encoder.
````

Before: `void record(int frames, const FrameScript &script);`

## Line 154

````cpp
/// Writes the frame the Runtime presented last as `<output>/<scene>.png`, for scenes
````

Before: `void write_frame() const;`

## Line 155

````cpp
/// that draw without a session.
````

Before: `void write_frame() const;`

## Line 158

````cpp
/// Where a clip of this scene writes its frames: `<output>/<scene>`.
````

Before: `std::filesystem::path clip_directory() const { return output_ / scene_; }`

## Line 160

````cpp
/// Size of the window in logical pixels.
````

Before: `kinetra::Vec2 viewport() const { return runtime_.camera.viewport; }`

## Line 162

````cpp
/// The Runtime, for scenes that draw without a session.
````

Before: `kinetra::Runtime &runtime() { return runtime_; }`

## Line 164

````cpp
/// Draws the session's frame without writing a picture, for a check that reads the
````

Before: `void render();`

## Line 165

````cpp
/// Runtime's pixels (the flash check of calm mode).
````

Before: `void render();`

## Line 170

````cpp
/// Advances the session one step with the device's next frame, the pointer at pointer_.
````

Before: `void advance();`

## Line 172

````cpp
/// Advances one clip frame: `script(frame)`, then steps_per_frame steps.
````

Before: `void advance_frame(const FrameScript &script, int frame);`

## Line 174

````cpp
/// Releases every key and the button that a frame script holds.
````

Before: `void release();`

## Line 176

````cpp
/// What is down now, read from a copy of the device, so no event is consumed.
````

Before: `kinetra::Input state() const;`

## Line 178

````cpp
/// Where a click acts on the settings row labelled `label` of the collapsed panel, in
````

Before: `kinetra::Vec2 settings_point(std::string_view label) const;`

## Line 179

````cpp
/// logical window pixels.
````

Before: `kinetra::Vec2 settings_point(std::string_view label) const;`

## Line 187

````cpp
/// The application inside session_ after start_dotio(); null for every other session.
````

Before: `dotio::Application *dotio_{};`

## Line 189

````cpp
/// The action rows the running lab's settings panel adds after MY DATA's, which a capture
````

Before: `std::size_t settings_actions_{};`

## Line 190

````cpp
/// has none of: Dotio's RESET HUD (dotio::settings_action_rows), none for the others.
````

Before: `std::size_t settings_actions_{};`

## Line 192

````cpp
/// The keyboard, button and wheel of every step.
````

Before: `kinetra::SyntheticInput input_;`

## Line 198

````cpp
/// The launcher's options of every capture and of the tour: capture_seed, and a MemoryStore
````

Before: `launcher::Options capture_options();`

## Line 199

````cpp
/// for the run's store, so a person's saved data never changes a picture.
````

Before: `launcher::Options capture_options();`

## Line 202

````cpp
/// The applications' menu entries as the bundled launcher builds them, for the launcher
````

Before: `std::vector<kinetra::LaunchChoice> launcher_choices();`

## Line 203

````cpp
/// pages.
````

Before: `std::vector<kinetra::LaunchChoice> launcher_choices();`

## Line 206

````cpp
/// Makes a session the stage or the tour just started run every tick that falls due
````

Before: `void run_every_due_tick(kinetra::Session *session);`

## Line 207

````cpp
/// (kinetra_lab::Session::run_every_due_tick()), so it draws the same on every run however
````

Before: `void run_every_due_tick(kinetra::Session *session);`

## Line 208

````cpp
/// long its ticks take on this machine. A session of no Lab application, or none, is left as
````

Before: `void run_every_due_tick(kinetra::Session *session);`

## Line 209

````cpp
/// it is.
````

Before: `void run_every_due_tick(kinetra::Session *session);`

## Line 211

````cpp
// namespace capture
````
