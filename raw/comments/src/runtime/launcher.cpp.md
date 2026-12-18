# Comments of src/runtime/launcher.cpp

Raw material, not published: the comments removed from `src/runtime/launcher.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// The page's frame in panel pixels: the margin around everything, the top bar's height, a page
````

Before: `constexpr float margin = 12;`

## Line 21

````cpp
/// arrow's width and height, the gap between cards and around the shelf, the band of the page
````

Before: `constexpr float margin = 12;`

## Line 22

````cpp
/// dots and their spacing and radius, and the width of a top-bar button.
````

Before: `constexpr float margin = 12;`

## Line 31

````cpp
/// The narrowest card that takes more columns: below it a page takes fewer, larger cards.
````

Before: `constexpr float min_card_width = 100;`

## Line 34

````cpp
/// The theme whose sizes the menu lays out and draws in, so it picks without a Runtime.
````

Before: `const ui::Theme &sizes() {`

## Line 40

````cpp
/// A picture card's height `width` screen pixels wide at `scale`, as ui::picture_card() draws it.
````

Before: `float card_height(float scale, float width) {`

## Line 48

````cpp
/// Whether `configuration` exists for `choice`: zero for one without configurations.
````

Before: `bool known_configuration(const LaunchChoice &choice, std::size_t configuration) {`

## Line 54

````cpp
/// Whether `entries` and the pages below them are valid for a choice of `count` configurations.
````

Before: `bool valid_entries(const std::vector<LaunchEntry> &entries, std::size_t count) {`

## Line 67

````cpp
/// Appends to `path` the cards that lead to the card of `entries` that starts `configuration`,
````

Before: `bool find_path(const std::vector<LaunchEntry> &entries, std::size_t configuration,`

## Line 68

````cpp
/// the first in reading order; false, with `path` as it was, when no card starts it.
````

Before: `bool find_path(const std::vector<LaunchEntry> &entries, std::size_t configuration,`

## Line 81

````cpp
/// Throws std::invalid_argument for a choice that a LaunchMenu cannot show.
````

Before: `void check_choice(const LaunchChoice &choice) {`

## Line 92

````cpp
/// The cards that lead to `configuration` of `choice`: the configuration itself without entries,
````

Before: `std::vector<std::size_t> path_to(const LaunchChoice &choice, std::size_t configuration) {`

## Line 93

````cpp
/// the cards of the first one that starts it with entries, or the first card when none does;
````

Before: `std::vector<std::size_t> path_to(const LaunchChoice &choice, std::size_t configuration) {`

## Line 94

````cpp
/// none without configurations.
````

Before: `std::vector<std::size_t> path_to(const LaunchChoice &choice, std::size_t configuration) {`

## Line 105

````cpp
/// `configuration` when `choice` has it, otherwise its last configuration (zero without any).
````

Before: `std::size_t clamped_configuration(const LaunchChoice &choice, std::size_t configuration) {`

## Line 111

````cpp
/// The part of `path` that still leads through `entries`: each card is one of its page, and each
````

Before: `std::vector<std::size_t> clamped_path(const std::vector<LaunchEntry> &entries,`

## Line 112

````cpp
/// but the last opens a page. The first card past its page's end clamps to that page's last card
````

Before: `std::vector<std::size_t> clamped_path(const std::vector<LaunchEntry> &entries,`

## Line 113

````cpp
/// and ends the path, as does a card that no longer opens a page. Never empty.
````

Before: `std::vector<std::size_t> clamped_path(const std::vector<LaunchEntry> &entries,`

## Line 137

````cpp
/// The card of `entries` at the end of `path`.
````

Before: `const LaunchEntry &card_at(const std::vector<LaunchEntry> &entries, const std::vector<std::size_t> &path) {`

## Line 145

````cpp
/// `choice` as the menu shows it: with the accent of `theme` when it names none.
````

Before: `LaunchChoice menu_choice(LaunchChoice choice, const std::optional<ui::Theme> &theme) {`

## Line 155

````cpp
/// Whether UiAction::menu asks to leave the running session this frame.
````

Before: `bool menu_requested(const LauncherBindings &bindings, const Runtime &runtime) {`

## Line 159

````cpp
// namespace
````

Before: `MenuLayout::MenuLayout(Vec2 viewport, std::size_t cards) {`

## Line 173

````cpp
// The shelf between the arrows, under the bar and over the dots.
````

Before: `const float side = edge + arrow_size.x * scale + gap_;`

## Line 178

````cpp
// The grid of the most columns whose cards keep min_card_width, the largest cards when none
````

Before: `const std::size_t shown = std::clamp<std::size_t>(cards, 1, page_size);`

## Line 179

````cpp
// does: a card's height grows with its width past the padding, by the picture's 9/16, so the
````

Before: `const std::size_t shown = std::clamp<std::size_t>(cards, 1, page_size);`

## Line 180

````cpp
// width a row's height allows follows from it.
````

Before: `const std::size_t shown = std::clamp<std::size_t>(cards, 1, page_size);`

## Line 186

````cpp
// Three across only for three cards: four would leave one alone on a second row.
````

Before: `if (across > shown || (across == 3 && shown != 3))`

## Line 240

````cpp
// The configuration and the cards that led to it where they still exist; a path of the other
````

Before: `std::size_t configuration = clamped_configuration(choice, configurations_[application]);`

## Line 241

````cpp
// shape (entries against none) means nothing in the new choice, so it starts anew.
````

Before: `std::size_t configuration = clamped_configuration(choice, configurations_[application]);`

## Line 255

````cpp
// Nothing above throws past this point.
````

Before: `choices_[application] = std::move(choice);`

## Line 403

````cpp
// A card that opens a page goes down to it, where the path remembers its card; a card
````

Before: `if (entry.entries.empty()) {`

## Line 404

````cpp
// that only informs keeps the focus and shows its text.
````

Before: `if (entry.entries.empty()) {`

## Line 422

````cpp
// A new message starts at its first line; the wheel scrolls one that does not fit.
````

Before: `if (error != error_text_) {`

## Line 431

````cpp
// After show_configurations the pointer is wherever the session left it; it counts as
````

Before: `const bool pointer_moved = !settle_pointer_ && frame.mouse != real_pointer_;`

## Line 432

````cpp
// resting there, so it does not hover away the configuration that ran. Movement is the
````

Before: `const bool pointer_moved = !settle_pointer_ && frame.mouse != real_pointer_;`

## Line 433

````cpp
// real pointer's: the panel coming or going moves nothing.
````

Before: `const bool pointer_moved = !settle_pointer_ && frame.mouse != real_pointer_;`

## Line 437

````cpp
// Over the error panel the pointer is the panel's: for the menu it is off the window and
````

Before: `Input input = frame;`

## Line 438

````cpp
// did not click, so no card or button below the panel reacts to it.
````

Before: `Input input = frame;`

## Line 455

````cpp
// Left and right step through the list, across the page edges; up and down move a row of the
````

Before: `bool keyed = false;`

## Line 456

````cpp
// grid within the page. A move shows the overlay of the card it reaches.
````

Before: `bool keyed = false;`

## Line 487

````cpp
// The mouse shows the overlay of the card under it, and keeps it while over the overlay. A
````

Before: `if (pointer_moved && !keyed && !touch && !on_overlay(pointer_)) {`

## Line 488

````cpp
// resting pointer must not undo keyboard navigation on the next frame.
````

Before: `if (pointer_moved && !keyed && !touch && !on_overlay(pointer_)) {`

## Line 504

````cpp
// The page arrows first: they lie over the overlay where it reaches them, and are drawn
````

Before: `const std::size_t last = (menu_layout.pages - 1) * page_size;`

## Line 505

````cpp
// over it. Then the overlay: it lies over the cards beside its own and, in a small window,
````

Before: `const std::size_t last = (menu_layout.pages - 1) * page_size;`

## Line 506

````cpp
// the top bar, and is drawn over them.
````

Before: `const std::size_t last = (menu_layout.pages - 1) * page_size;`

## Line 528

````cpp
// The launcher's own menu goes back to the list; a nested menu leaves through its owner.
````

Before: `if (launcher_ == LauncherButton::every_page)`

## Line 537

````cpp
// A mouse starts the card it clicks; touch has no hover, so a first tap shows the
````

Before: `took_click_ = true;`

## Line 538

````cpp
// overlay, and a tap on that starts it.
````

Before: `took_click_ = true;`

## Line 555

````cpp
// The launcher's sizes, so drawing and picking agree, in the colors of the Runtime's theme.
````

Before: `ui::Theme look = sizes();`

## Line 560

````cpp
// the hover look; update() has acted on the input already
````

Before: `ui::FrameState state;`

## Line 564

````cpp
// The cards under the overlay do not light under the pointer that is on the overlay.
````

Before: `frame.cover(parts ? parts->panel : ui::Rect{});`

## Line 567

````cpp
// A control under the overlay does not light: the pointer there is the overlay's. The page
````

Before: `const auto lit = [&](const ui::Rect &rect) {`

## Line 568

````cpp
// arrows lie over it, so they light under the pointer.
````

Before: `const auto lit = [&](const ui::Rect &rect) {`

## Line 614

````cpp
// What starting the card does: open a page (an application with configurations, or a
````

Before: `const bool opens = entries.empty() ? depth_ == 0 && !choices_[row].configurations.empty()`

## Line 615

````cpp
// card with cards of its own), start, or nothing for a card that only informs.
````

Before: `const bool opens = entries.empty() ? depth_ == 0 && !choices_[row].configurations.empty()`

## Line 626

````cpp
// In a low window or under a long text the slot can shrink to nothing; then nothing plays.
````

Before: `if (picture && parts->picture.size.x > 0 && parts->picture.size.y > 0)`

## Line 630

````cpp
// Over the overlay, as update() gives them the click there.
````

Before: `if (layout.pages > 1) {`

## Line 636

````cpp
// Last, so the panel covers what it overlaps, as update() gives it the pointer there.
````

Before: `error_panel::draw(runtime, error, real_pointer_, std::nullopt,`

## Line 659

````cpp
// The menu validates first, so a choice it refuses changes neither.
````

Before: `menu.replace_choice(application, menu_choice(choice, entry.theme));`

## Line 694

````cpp
/// The overlay's picture slot is 16:9: a preview sees the largest such window in `window`.
````

Before: `Vec2 preview_viewport(Vec2 window) {`

## Line 699

````cpp
// namespace
````

Before: `void SessionHost::release_preview() {`

## Line 711

````cpp
// The last card's preview goes first, so two previews never coexist.
````

Before: `release_preview();`

## Line 721

````cpp
// A preview is decoration: a factory that fails keeps the card's still, as one that
````

Before: `preview_selection_ = card;`

## Line 722

````cpp
// opts out does, and is not asked again until the focus comes back. Starting the card
````

Before: `preview_selection_ = card;`

## Line 723

````cpp
// shows the failure.
````

Before: `preview_selection_ = card;`

## Line 764

````cpp
// Destroyed before the menu draws, so a session never coexists with the next one.
````

Before: `return_to_menu();`

## Line 776

````cpp
/// The state of one run_launcher() between frames. On the heap and owned by the frame step,
````

Before: `class LauncherLoop {`

## Line 777

````cpp
/// because a browser calls the step after run_launcher() was left (detail::run_frames).
````

Before: `class LauncherLoop {`

## Line 792

````cpp
/// One frame: poll, switch, advance, draw. False when the run ends.
````

Before: `bool frame(int &frames) {`

## Line 811

````cpp
// A card that opened its configuration page shows the application's choice anew.
````

Before: `if (listing && menu_.configuring())`

## Line 814

````cpp
// Presentation only, through the run's SoundSettings (Audio::apply()): silent while
````

Before: `const auto overlay = menu_.overlay_card();`

## Line 815

````cpp
// sound or UI sounds are off, and the simulation never waits for it. One UI sound a
````

Before: `const auto overlay = menu_.overlay_card();`

## Line 816

````cpp
// frame: a start outranks the click that made it, and a click the overlay it shows.
````

Before: `const auto overlay = menu_.overlay_card();`

## Line 836

````cpp
// World construction must not accrue catch-up simulation time.
````

Before: `if (switched)`

## Line 864

````cpp
/// Titles change only on transitions; the periodic refresh covers a session whose title
````

Before: `static constexpr auto title_refresh = std::chrono::milliseconds(500);`

## Line 865

````cpp
/// changes on its own without asking the window manager every frame.
````

Before: `static constexpr auto title_refresh = std::chrono::milliseconds(500);`

## Line 868

````cpp
/// Gives the launcher's theme back when the loop ends, by an exception too. The first
````

Before: `struct ThemeRestore {`

## Line 869

````cpp
/// member, so the session (in `host_`) is destroyed before.
````

Before: `struct ThemeRestore {`

## Line 885

````cpp
/// The launcher draws in the theme the Runtime had when run_launcher() started; a running
````

Before: `void apply_theme() {`

## Line 886

````cpp
/// application in its own, when it registered one. Set on transitions only, so a session
````

Before: `void apply_theme() {`

## Line 887

````cpp
/// may change it while it runs.
````

Before: `void apply_theme() {`

## Line 901

````cpp
/// The card whose overlay the menu showed last frame, so that only reaching a new one hovers.
````

Before: `std::optional<std::size_t> overlay_seen_{};`

## Line 903

````cpp
// empty until the first frame sets it
````

Before: `};`

## Line 905

````cpp
// namespace
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 911

````cpp
// Shared, because std::function copies its target. Moved in, so the step is the only
````

Before: `auto loop =`

## Line 912

````cpp
// owner: on the web this function is never left, and a copy here would keep the loop
````

Before: `auto loop =`

## Line 913

````cpp
// (and its session) alive after the browser ends it.
````

Before: `auto loop =`

## Line 918

````cpp
// namespace kinetra
````
