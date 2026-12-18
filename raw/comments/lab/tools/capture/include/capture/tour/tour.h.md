# Comments of tools/capture/include/capture/tour/tour.h

Raw material, not published: the comments removed from `tools/capture/include/capture/tour/tour.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The tour: the launcher and its sessions played by a scripted user, written as video
````

Before: `#include "capture/stage.h"`

## Line 3

````cpp
// frames with a visible pointer, click rings, keycaps and captions.
````

Before: `#include "capture/stage.h"`

## Line 36

````cpp
// namespace evo
````

Before: `namespace capture {`

## Line 39

````cpp
/// Receives every frame of the tour, in order.
````

Before: `using FrameSink = std::function<void(const Canvas &)>;`

## Line 42

````cpp
/// Size and rate of the tour video.
````

Before: `inline constexpr int tour_width = 1920, tour_height = 1080, tour_frames_per_second = 60;`

## Line 45

````cpp
/// A scripted user in front of the bundled launcher.
````

Before: `class Tour {`

## Line 46

````cpp
///
````

Before: `class Tour {`

## Line 47

````cpp
/// The tour owns the launcher's session host and menu and drives them as
````

Before: `class Tour {`

## Line 48

````cpp
/// kinetra::run_launcher does, one frame of 1/60 s at a time, with the input a person would
````

Before: `class Tour {`

## Line 49

````cpp
/// give: a pointer that travels (PointerPath), buttons and keys that go down and up again.
````

Before: `class Tour {`

## Line 50

````cpp
/// After every frame it reads the picture back, draws the pointer, click rings, the keys
````

Before: `class Tour {`

## Line 51

````cpp
/// that are down and the caption on it, and hands it to the sink.
````

Before: `class Tour {`

## Line 52

````cpp
///
````

Before: `class Tour {`

## Line 53

````cpp
/// Besides the picture it keeps the video's chapters and the lines a voice speaks, each with
````

Before: `class Tour {`

## Line 54

````cpp
/// the frame it starts at (Narration): chapter() and say() record them, and transcript() returns
````

Before: `class Tour {`

## Line 55

````cpp
/// them for the description and the voice track.
````

Before: `class Tour {`

## Line 56

````cpp
///
````

Before: `class Tour {`

## Line 57

````cpp
/// Positions are logical window pixels. Every verb returns when it is done and has emitted
````

Before: `class Tour {`

## Line 58

````cpp
/// the frames it took. Not copyable; borrows the Runtime, which must outlive the tour and
````

Before: `class Tour {`

## Line 59

````cpp
/// have the size of the video without display scaling, and switches on its frame read-back.
````

Before: `class Tour {`

## Line 62

````cpp
/// `seed` seeds the pointer's bends and the pauses between actions.
````

Before: `Tour(kinetra::Runtime &runtime, FrameSink sink, std::uint32_t seed = capture_seed);`

## Line 67

````cpp
// Time.
````

Before: `void frame();`

## Line 69

````cpp
/// Plays one frame with the keys and buttons that are down.
````

Before: `void frame();`

## Line 71

````cpp
/// Plays `seconds` of frames.
````

Before: `void wait(double seconds);`

## Line 73

````cpp
/// Plays a pause as a person leaves between two actions: between `shortest` and
````

Before: `void pause(double shortest = 0.25, double longest = 0.5);`

## Line 74

````cpp
/// `longest` seconds, drawn from the tour's random source.
````

Before: `void pause(double shortest = 0.25, double longest = 0.5);`

## Line 76

````cpp
/// Plays `seconds` of frames and calls `before(frame)` ahead of each, counted from 0, so
````

Before: `void play(double seconds, const std::function<void(int frame)> &before);`

## Line 77

````cpp
/// a script can steer by what it reads from the session: set_held(), aim_at(), press_mouse().
````

Before: `void play(double seconds, const std::function<void(int frame)> &before);`

## Line 79

````cpp
/// Fades the picture in from black, or out to black, over `seconds` of frames.
````

Before: `void fade_in(double seconds);`

## Line 83

````cpp
// Pointer.
````

Before: `kinetra::Vec2 pointer() const { return pointer_; }`

## Line 86

````cpp
/// Moves the pointer to `point` along a planned path.
````

Before: `void move_to(kinetra::Vec2 point);`

## Line 88

````cpp
/// Moves the pointer a part of the way to `point` for the coming frame: the fraction a
````

Before: `void aim_at(kinetra::Vec2 point);`

## Line 89

````cpp
/// hand that tracks a moving target covers in one frame. For play().
````

Before: `void aim_at(kinetra::Vec2 point);`

## Line 91

````cpp
/// Presses or releases the left button for the coming frames. For play().
````

Before: `void press_mouse(bool down);`

## Line 93

````cpp
/// Presses the left button where the pointer is, holds it a moment and releases it.
````

Before: `void click();`

## Line 95

````cpp
/// The same with the right button.
````

Before: `void right_click();`

## Line 97

````cpp
/// Moves to `point`, rests a moment and clicks.
````

Before: `void click_at(kinetra::Vec2 point);`

## Line 99

````cpp
/// Follows the point `target()` returns, which may move, until the pointer is on it, and
````

Before: `void click_on(const std::function<kinetra::Vec2()> &target, double longest = 3);`

## Line 100

````cpp
/// clicks. After `longest` seconds it finishes with one planned move to where the target
````

Before: `void click_on(const std::function<kinetra::Vec2()> &target, double longest = 3);`

## Line 101

````cpp
/// then is.
````

Before: `void click_on(const std::function<kinetra::Vec2()> &target, double longest = 3);`

## Line 103

````cpp
/// Turns the wheel `notches` notches (negative toward the user), one every few frames.
````

Before: `void scroll(int notches);`

## Line 106

````cpp
// Keys.
````

Before: `void hold(std::initializer_list<kinetra::Key> keys, double seconds);`

## Line 108

````cpp
/// Presses `keys` together, holds them for `seconds` and releases them.
````

Before: `void hold(std::initializer_list<kinetra::Key> keys, double seconds);`

## Line 110

````cpp
/// A short press of `keys` together.
````

Before: `void tap(std::initializer_list<kinetra::Key> keys) { hold(keys, 0.14); }`

## Line 112

````cpp
/// Replaces the set of keys that are down for the coming frames. For play().
````

Before: `void set_held(std::initializer_list<kinetra::Key> keys);`

## Line 115

````cpp
// What the viewer reads.
````

Before: `void caption(std::string text);`

## Line 117

````cpp
/// Shows `text` at the bottom of the picture until the next caption; empty hides it.
````

Before: `void caption(std::string text);`

## Line 119

````cpp
/// Shows `text` large in the middle of the picture for `seconds`, while frames go on.
````

Before: `void title(std::string text, double seconds);`

## Line 121

````cpp
/// Shows `text` below the caption for `seconds`, while frames go on: a term with its
````

Before: `void term(std::string text, double seconds = 7);`

## Line 122

````cpp
/// meaning, the first time the voice uses it.
````

Before: `void term(std::string text, double seconds = 7);`

## Line 124

````cpp
/// Dims the picture and shows `heading` over it until end_slide(): a page of text for what
````

Before: `void slide(std::string heading);`

## Line 125

````cpp
/// no application can show. slide_line() adds a line below the ones before it.
````

Before: `void slide(std::string heading);`

## Line 130

````cpp
// What the viewer hears, and how the video is divided.
````

Before: `void chapter(std::string title, std::string summary, Audience audience = Audience::everyone);`

## Line 132

````cpp
/// Starts a chapter: lets the voice finish, records the chapter at this frame and shows
````

Before: `void chapter(std::string title, std::string summary, Audience audience = Audience::everyone);`

## Line 133

````cpp
/// `title` on a card across the picture for a few seconds, while frames go on. A chapter
````

Before: `void chapter(std::string title, std::string summary, Audience audience = Audience::everyone);`

## Line 134

````cpp
/// for programmers is marked on the card and beside the chapter's name, which stays in a
````

Before: `void chapter(std::string title, std::string summary, Audience audience = Audience::everyone);`

## Line 135

````cpp
/// corner. Throws as Narration::begin_chapter() does.
````

Before: `void chapter(std::string title, std::string summary, Audience audience = Audience::everyone);`

## Line 137

````cpp
/// Keeps `pixels` at the right edge free of the chapter's name in the corner, for a
````

Before: `void keep_corner_free(float pixels) { corner_inset_ = pixels; }`

## Line 138

````cpp
/// session that draws there itself; zero puts the name back in the corner.
````

Before: `void keep_corner_free(float pixels) { corner_inset_ = pixels; }`

## Line 140

````cpp
/// The voice speaks `text`: lets it finish the line before, records this one at the frame
````

Before: `void say(std::string text);`

## Line 141

````cpp
/// reached, and returns, so what follows plays while the voice speaks. Throws as
````

Before: `void say(std::string text);`

## Line 142

````cpp
/// Narration::speak() does.
````

Before: `void say(std::string text);`

## Line 144

````cpp
/// Plays frames until the voice has finished its line.
````

Before: `void listen();`

## Line 146

````cpp
/// Whether the voice is still speaking its line at the frame reached.
````

Before: `bool speaking() const { return frames_ < narration_.voice_free(); }`

## Line 148

````cpp
/// Frames played so far.
````

Before: `long frames() const { return frames_; }`

## Line 150

````cpp
/// The chapters and spoken lines of the tour that was played. Throws as Narration::finish()
````

Before: `Transcript transcript() const { return narration_.finish(frames_); }`

## Line 151

````cpp
/// does when they do not make a chapter list.
````

Before: `Transcript transcript() const { return narration_.finish(frames_); }`

## Line 153

````cpp
/// The same of a tour played in part or cut short, which need not make a chapter list.
````

Before: `Transcript partial_transcript() const { return narration_.partial(frames_); }`

## Line 156

````cpp
// The launcher and its sessions.
````

Before: `bool in_menu() const { return host_.session() == nullptr; }`

## Line 158

````cpp
/// Whether the launcher menu shows instead of a session.
````

Before: `bool in_menu() const { return host_.session() == nullptr; }`

## Line 160

````cpp
/// The launcher menu, for a script that checks which page and row it shows.
````

Before: `const kinetra::LaunchMenu &menu() const { return menu_; }`

## Line 162

````cpp
/// Whether EXIT was chosen, in the menu or in a settings panel; frames then repeat the
````

Before: `bool finished() const { return finished_; }`

## Line 163

````cpp
/// last picture.
````

Before: `bool finished() const { return finished_; }`

## Line 165

````cpp
/// The running session. Throws std::logic_error in the menu.
````

Before: `kinetra_lab::Session &session();`

## Line 169

````cpp
/// Current launcher layout in the launcher, or the layout of `cards` cards of i4sim's
````

Before: `kinetra::MenuLayout menu_layout(std::size_t cards) const;`

## Line 170

````cpp
/// blueprint screen while i4sim runs.
````

Before: `kinetra::MenuLayout menu_layout(std::size_t cards) const;`

## Line 172

````cpp
/// Clicks the card in slot `slot` of the kinetra::LaunchMenu page that shows, of a list of
````

Before: `void click_menu_card(std::size_t slot, std::size_t cards);`

## Line 173

````cpp
/// `cards` cards: the launcher's own list, a configuration page, or i4sim's blueprint screen.
````

Before: `void click_menu_card(std::size_t slot, std::size_t cards);`

## Line 175

````cpp
/// Clicks the page arrow `>` (`forward`) or `<` beside the shelf of a list of `cards` cards.
````

Before: `void click_menu_page(bool forward, std::size_t cards);`

## Line 177

````cpp
/// Clicks card `card` of the launcher's page that shows, a list of `cards` cards of which a
````

Before: `void click_listed_card(std::size_t card, std::size_t cards);`

## Line 178

````cpp
/// page holds kinetra::MenuLayout::page_size: first `>` or `<` until the card's page shows,
````

Before: `void click_listed_card(std::size_t card, std::size_t cards);`

## Line 179

````cpp
/// as a person does. Throws std::logic_error outside the launcher's menu.
````

Before: `void click_listed_card(std::size_t card, std::size_t cards);`

## Line 181

````cpp
/// Clicks `button` in the top bar of the menu page that shows, of a list of `cards` cards:
````

Before: `void click_menu_button(kinetra::FooterButton button, std::size_t cards);`

## Line 182

````cpp
/// the launcher's own page, or, while i4sim runs, its blueprint screen, whose LAUNCHER shows
````

Before: `void click_menu_button(kinetra::FooterButton button, std::size_t cards);`

## Line 183

````cpp
/// on every page. Throws std::runtime_error when the page does not show the button, or when
````

Before: `void click_menu_button(kinetra::FooterButton button, std::size_t cards);`

## Line 184

````cpp
/// a session runs that is not on i4sim's blueprint screen.
````

Before: `void click_menu_button(kinetra::FooterButton button, std::size_t cards);`

## Line 187

````cpp
// The debug menu of the running session.
````

Before: `void toggle_debug_menu();`

## Line 189

````cpp
/// Shows or hides the debug menu with Shift+Ctrl.
````

Before: `void toggle_debug_menu();`

## Line 191

````cpp
/// Clicks the label of the row `label`, found through kinetra_lab::Session::debug_rows().
````

Before: `void click_row(std::string_view label);`

## Line 192

````cpp
/// Throws std::runtime_error as kinetra_lab::debug_row_point() does: no such row, or one below the
````

Before: `void click_row(std::string_view label);`

## Line 193

````cpp
/// window.
````

Before: `void click_row(std::string_view label);`

## Line 195

````cpp
/// Clicks the `[+]` button of the row `label` `times` times, or with `up` false its `[-]`;
````

Before: `void step_row(std::string_view label, bool up, int times = 1);`

## Line 196

````cpp
/// throws as click_row() does.
````

Before: `void step_row(std::string_view label, bool up, int times = 1);`

## Line 199

````cpp
// The settings panel of the running session.
````

Before: `void open_settings(std::size_t sim_lines, std::size_t debug_lines, std::size_t actions = 0);`

## Line 201

````cpp
/// Opens the settings panel with Ctrl. `sim_lines` and `debug_lines` are the numbers of
````

Before: `void open_settings(std::size_t sim_lines, std::size_t debug_lines, std::size_t actions = 0);`

## Line 202

````cpp
/// help lines of the session's SIM CONTROLS and DEBUG CONTROLS sections, which decide
````

Before: `void open_settings(std::size_t sim_lines, std::size_t debug_lines, std::size_t actions = 0);`

## Line 203

````cpp
/// where the rows and buttons below an open section are; `actions` is the number of action
````

Before: `void open_settings(std::size_t sim_lines, std::size_t debug_lines, std::size_t actions = 0);`

## Line 204

````cpp
/// rows the lab adds after MY DATA's (Dotio's RESET HUD, dotio::settings_action_rows), which
````

Before: `void open_settings(std::size_t sim_lines, std::size_t debug_lines, std::size_t actions = 0);`

## Line 205

````cpp
/// move every row of the centered panel.
````

Before: `void open_settings(std::size_t sim_lines, std::size_t debug_lines, std::size_t actions = 0);`

## Line 207

````cpp
/// Clicks the row labelled `label` of the open settings panel
````

Before: `void click_setting(std::string_view label);`

## Line 208

````cpp
/// (kinetra_lab::settings_row). Throws std::runtime_error when no settings row has it.
````

Before: `void click_setting(std::string_view label);`

## Line 210

````cpp
/// Clicks the action button of the open panel whose center is at panel x `x`:
````

Before: `void click_settings_action(float x);`

## Line 211

````cpp
/// SettingsOverlay::leave_x (SCENARIOS, DIFFICULTY or BLUEPRINTS), resume_x or exit_x. The
````

Before: `void click_settings_action(float x);`

## Line 212

````cpp
/// panel is closed afterwards.
````

Before: `void click_settings_action(float x);`

## Line 216

````cpp
/// Clicks `target` of the menu that shows, card `card` of its list or no card: from the
````

Before: `void click_menu_point(kinetra::Vec2 target, std::optional<std::size_t> card);`

## Line 217

````cpp
/// window's edge when a card's overlay other than `card`'s covers it.
````

Before: `void click_menu_point(kinetra::Vec2 target, std::optional<std::size_t> card);`

## Line 219

````cpp
/// A ring that spreads from a click.
````

Before: `struct Ring {`

## Line 225

````cpp
/// A settings panel with the rows of the session's, which takes the same clicks and so
````

Before: `struct PanelMirror;`

## Line 226

````cpp
/// lays its rows out as the session's panel does; the tour asks it where they are.
````

Before: `struct PanelMirror;`

## Line 232

````cpp
/// What is down now, read from a copy of the device, so no event is consumed.
````

Before: `kinetra::Input state() const;`

## Line 238

````cpp
/// A line of a slide with how far it has faded in, 0 to 1.
````

Before: `struct SlideLine {`

## Line 256

````cpp
/// The keyboard, the buttons and the wheel; every frame's Input comes from it.
````

Before: `kinetra::SyntheticInput input_;`

## Line 260

````cpp
/// The picture as it was read back, and the frame with the overlays on it.
````

Before: `Canvas scene_, canvas_;`

## Line 264

````cpp
/// The running chapter's name for the corner, and its card while that shows.
````

Before: `std::string chapter_title_;`

## Line 269

````cpp
/// The slide over the dimmed picture, while one shows or fades.
````

Before: `bool slide_shown_{};`

## Line 274

````cpp
/// How bright each key's cap is: 1 while it is down, fading after its release.
````

Before: `std::array<float, key_count> key_glow_{};`

## Line 276

````cpp
/// The wheel's cap, and which way it last turned.
````

Before: `float wheel_glow_{};`

## Line 284

````cpp
/// The Demo application of the tour's running session. Throws std::bad_cast when another
````

Before: `const demo::Application &demo_application(Tour &tour);`

## Line 285

````cpp
/// application runs, and std::logic_error in the launcher menu.
````

Before: `const demo::Application &demo_application(Tour &tour);`

## Line 287

````cpp
/// Screen position of the awake Demo agent nearest to screen point `near`, or `near` itself
````

Before: `kinetra::Vec2 nearest_demo_agent(Tour &tour, kinetra::Vec2 near);`

## Line 288

````cpp
/// when no agent is awake. Same requirements as demo_application().
````

Before: `kinetra::Vec2 nearest_demo_agent(Tour &tour, kinetra::Vec2 near);`

## Line 291

````cpp
/// The parts of the tour in the order they play, by name. Each starts on the launcher's menu
````

Before: `std::span<const std::string_view> tour_parts();`

## Line 292

````cpp
/// and returns to it, so any selection of them plays on its own.
````

Before: `std::span<const std::string_view> tour_parts();`

## Line 295

````cpp
/// The Evo application of the tour's running session. Throws std::bad_cast when another
````

Before: `const evo::Application &evo_application(Tour &tour);`

## Line 296

````cpp
/// application runs, and std::logic_error in the launcher menu.
````

Before: `const evo::Application &evo_application(Tour &tour);`

## Line 299

````cpp
/// The id of the creature of `world` that `rank` puts highest among those that are still alive
````

Before: `std::optional<std::uint32_t>`

## Line 300

````cpp
/// `seconds` from now, or nothing when `rank` returns nothing for every one of them. `rank` sees
````

Before: `std::optional<std::uint32_t>`

## Line 301

````cpp
/// the creatures as they are now. The future is that of a copy of the world run on by its own
````

Before: `std::optional<std::uint32_t>`

## Line 302

````cpp
/// ticks (WorldSettings::tick_seconds), which is what `world` itself does when nothing but time
````

Before: `std::optional<std::uint32_t>`

## Line 303

````cpp
/// reaches it: selecting a creature and moving the camera change no enclosed habitat. It does
````

Before: `std::optional<std::uint32_t>`

## Line 304

````cpp
/// not hold for the open world, where the camera reveals terrain. Throws std::invalid_argument
````

Before: `std::optional<std::uint32_t>`

## Line 305

````cpp
/// for negative `seconds`.
````

Before: `std::optional<std::uint32_t>`

## Line 310

````cpp
/// Throws std::invalid_argument naming the first of `names` that tour_parts() does not hold.
````

Before: `void require_tour_parts(std::span<const std::string> names);`

## Line 313

````cpp
/// Plays the tour: through the launcher, Demo, Dotio, i4sim and Evo, and how the project is
````

Before: `void play_tour(Tour &tour, std::span<const std::string> parts = {});`

## Line 314

````cpp
/// made. With `parts` it plays only those, in the tour's order, for a trial of one part. A click
````

Before: `void play_tour(Tour &tour, std::span<const std::string> parts = {});`

## Line 315

````cpp
/// that no longer finds what the script expects ends it with an exception from Tour or the
````

Before: `void play_tour(Tour &tour, std::span<const std::string> parts = {});`

## Line 316

````cpp
/// session casts. Throws std::invalid_argument for a name tour_parts() does not hold. The start
````

Before: `void play_tour(Tour &tour, std::span<const std::string> parts = {});`

## Line 317

````cpp
/// of Evo sends its founders to school, which takes seconds and no frame.
````

Before: `void play_tour(Tour &tour, std::span<const std::string> parts = {});`

## Line 319

````cpp
// namespace capture
````
