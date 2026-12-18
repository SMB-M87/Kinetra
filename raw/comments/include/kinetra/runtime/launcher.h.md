# Comments of include/kinetra/runtime/launcher.h

Raw material, not published: the comments removed from `include/kinetra/runtime/launcher.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Window title run_launcher() shows while the menu is open. A running session supplies
````

Before: `inline constexpr std::string_view launcher_window_title = "Launcher";`

## Line 16

````cpp
/// its own name through Session::title().
````

Before: `inline constexpr std::string_view launcher_window_title = "Launcher";`

## Line 18

````cpp
/// A card of an application's configuration page when the application arranges its
````

Before: `struct LaunchEntry {`

## Line 19

````cpp
/// configurations in pages (LaunchChoice::entries). The card does one of three things: it starts
````

Before: `struct LaunchEntry {`

## Line 20

````cpp
/// `configuration`, it opens a page of its own `entries`, or it only informs, with `text`.
````

Before: `struct LaunchEntry {`

## Line 22

````cpp
/// Card name. Empty takes the name of `configuration`; required for a card that starts none.
````

Before: `std::string name{};`

## Line 24

````cpp
/// Index into LaunchChoice::configurations that the card starts; std::nullopt for a card that
````

Before: `std::optional<std::size_t> configuration{};`

## Line 25

````cpp
/// opens a page or only informs.
````

Before: `std::optional<std::size_t> configuration{};`

## Line 27

````cpp
/// The cards of the page the card opens, in order; empty for a card that starts or informs.
````

Before: `std::vector<LaunchEntry> entries{};`

## Line 29

````cpp
/// What the card says: wrapped in its overlay, and clipped to two lines as the card's
````

Before: `std::string text{};`

## Line 30

````cpp
/// summary; a line break starts a new line. Required for a card that only informs, which
````

Before: `std::string text{};`

## Line 31

````cpp
/// confirming leaves focused.
````

Before: `std::string text{};`

## Line 33

````cpp
/// The card's still, in its picture slot and its overlay's; null leaves the slot empty.
````

Before: `std::shared_ptr<const RgbaImage> preview{};`

## Line 36

````cpp
/// One application of the launcher menu: a card on the application list.
````

Before: `struct LaunchChoice {`

## Line 38

````cpp
/// Card name; must not be empty.
````

Before: `std::string name;`

## Line 40

````cpp
/// What the card says: wrapped in its overlay, and clipped to two lines as its summary.
````

Before: `std::string description;`

## Line 42

````cpp
/// Names of the variants shown on the application's configuration page; empty starts the
````

Before: `std::vector<std::string> configurations;`

## Line 43

````cpp
/// application from its card. The names mean nothing to the engine: the application factory
````

Before: `std::vector<std::string> configurations;`

## Line 44

````cpp
/// interprets the index.
````

Before: `std::vector<std::string> configurations;`

## Line 46

````cpp
/// Index into `configurations` focused first; zero when there are none.
````

Before: `std::size_t default_configuration{};`

## Line 48

````cpp
/// The card's still, in its picture slot and its overlay's; null leaves the slot empty.
````

Before: `std::shared_ptr<const RgbaImage> preview{};`

## Line 50

````cpp
/// The cards of the configuration page when the configurations are arranged in pages, such
````

Before: `std::vector<LaunchEntry> entries{};`

## Line 51

````cpp
/// as a folder of habitats beside a card that only informs; empty makes a card of each of
````

Before: `std::vector<LaunchEntry> entries{};`

## Line 52

````cpp
/// `configurations`. Needs configurations. A configuration need not have a card: a host
````

Before: `std::vector<LaunchEntry> entries{};`

## Line 53

````cpp
/// can still start it, and show_configurations() then opens the first page.
````

Before: `std::vector<LaunchEntry> entries{};`

## Line 55

````cpp
/// The application's own color on its card of the application list and its overlay: the
````

Before: `std::optional<Color> accent{};`

## Line 56

````cpp
/// name, so each application reads as itself in the launcher's look. std::nullopt draws the
````

Before: `std::optional<Color> accent{};`

## Line 57

````cpp
/// card in the launcher's theme alone. SessionHost::choices() takes it from the
````

Before: `std::optional<Color> accent{};`

## Line 58

````cpp
/// registration's theme (its accent) when it is not set here.
````

Before: `std::optional<Color> accent{};`

## Line 61

````cpp
/// Application and configuration index picked in the menu.
````

Before: `struct LaunchSelection {`

## Line 65

````cpp
/// Shared logical-pixel geometry of a LaunchMenu page, for drawing and picking alike: a top bar,
````

Before: `struct MenuLayout {`

## Line 66

````cpp
/// a shelf of up to page_size picture cards (ui::picture_card()) in a grid, the page arrows `<`
````

Before: `struct MenuLayout {`

## Line 67

````cpp
/// and `>` at the shelf's sides and the page dots under it.
````

Before: `struct MenuLayout {`

## Line 68

````cpp
///
````

Before: `struct MenuLayout {`

## Line 69

````cpp
/// The grid takes the most columns (four, two or one; three for three cards) whose cards stay at
````

Before: `struct MenuLayout {`

## Line 70

````cpp
/// least 100 panel pixels wide: one row of four in a wide window, two by two in a tall one. The
````

Before: `struct MenuLayout {`

## Line 71

````cpp
/// sizes are those of ui::default_theme() at `scale`, at most 2, so the menu picks without a
````

Before: `struct MenuLayout {`

## Line 72

````cpp
/// Runtime.
````

Before: `struct MenuLayout {`

## Line 74

````cpp
/// Cards on a page.
````

Before: `static constexpr std::size_t page_size = 4;`

## Line 76

````cpp
/// Layout for a page list of `cards` cards in a viewport of logical window pixels. Throws
````

Before: `explicit MenuLayout(Vec2 viewport, std::size_t cards = 1);`

## Line 77

````cpp
/// std::invalid_argument for a nonfinite or nonpositive viewport.
````

Before: `explicit MenuLayout(Vec2 viewport, std::size_t cards = 1);`

## Line 79

````cpp
/// Screen pixels per panel pixel: the scale of the cards' text and theme metrics.
````

Before: `float scale{};`

## Line 81

````cpp
/// The grid of a page: columns across, rows down. columns * rows is at least the cards on a
````

Before: `std::size_t columns{}, rows{};`

## Line 82

````cpp
/// page.
````

Before: `std::size_t columns{}, rows{};`

## Line 84

````cpp
/// How many pages the cards take: at least 1.
````

Before: `std::size_t pages{};`

## Line 86

````cpp
/// The rectangle of slot `slot` of a page (0 top left, row by row), in window pixels; slots
````

Before: `ui::Rect card(std::size_t slot) const;`

## Line 87

````cpp
/// past the grid lie past its end.
````

Before: `ui::Rect card(std::size_t slot) const;`

## Line 89

````cpp
/// The slot of the grid at `point` (window pixels); std::nullopt between and beside the cards.
````

Before: `std::optional<std::size_t> slot_at(Vec2 point) const;`

## Line 90

````cpp
/// A slot past the page's last card is the caller's to ignore.
````

Before: `std::optional<std::size_t> slot_at(Vec2 point) const;`

## Line 92

````cpp
/// The bar across the top: the launcher button at its left, the page's name in its middle,
````

Before: `ui::Rect top_bar{};`

## Line 93

````cpp
/// the exit button at its right.
````

Before: `ui::Rect top_bar{};`

## Line 95

````cpp
/// `< LAUNCHER` and `× EXIT` in the top bar; the menu decides whether LAUNCHER shows.
````

Before: `ui::Rect launcher_button{}, exit_button{};`

## Line 97

````cpp
/// The page arrows `<` and `>` beside the shelf, shown when there are more pages than one.
````

Before: `ui::Rect previous_page{}, next_page{};`

## Line 99

````cpp
/// The center of the dot of page `page` under the shelf, in window pixels.
````

Before: `Vec2 dot(std::size_t page) const;`

## Line 107

````cpp
/// Which pages of a LaunchMenu show a LAUNCHER button in the top bar, and what it does.
````

Before: `enum class LauncherButton {`

## Line 109

````cpp
/// Only the configuration page and the pages below it, where a click returns to the
````

Before: `configuration_page,`

## Line 110

````cpp
/// application list. The launcher's own menu.
````

Before: `configuration_page,`

## Line 112

````cpp
/// Every page, where a click only sets LaunchMenu::launcher_requested(). For a menu that
````

Before: `every_page,`

## Line 113

````cpp
/// a session shows inside itself and leaves through its own request, such as a catalog
````

Before: `every_page,`

## Line 114

````cpp
/// of resources.
````

Before: `every_page,`

## Line 117

````cpp
/// A button of a LaunchMenu's top bar.
````

Before: `enum class FooterButton { launcher, exit };`

## Line 119

````cpp
/// Value-owned registration metadata; configuration names have no engine semantics.
````

Before: `class LaunchMenu {`

## Line 120

````cpp
///
````

Before: `class LaunchMenu {`

## Line 121

````cpp
/// The application list and, for an application with configurations, its configuration page:
````

Before: `class LaunchMenu {`

## Line 122

````cpp
/// a card for each configuration, or for each of its LaunchChoice::entries, where a card can open
````

Before: `class LaunchMenu {`

## Line 123

````cpp
/// a page of its own and so on. Each page is a shelf of picture cards (MenuLayout), page_size to
````

Before: `class LaunchMenu {`

## Line 124

````cpp
/// a page, with `<` and `>` at its sides when they take more pages than one.
````

Before: `class LaunchMenu {`

## Line 125

````cpp
///
````

Before: `class LaunchMenu {`

## Line 126

````cpp
/// The focus is one card: the arrows, or a controller's pad or stick, move it in two dimensions,
````

Before: `class LaunchMenu {`

## Line 127

````cpp
/// left and right across the page edges and up and down within a page, and Enter, Space or the
````

Before: `class LaunchMenu {`

## Line 128

````cpp
/// controller's A start it. The overlay (ui::card_overlay()) grows over the card under the mouse or
````

Before: `class LaunchMenu {`

## Line 129

````cpp
/// the focus, with the card's text; a click on a card or its overlay starts it. The page arrows lie
````

Before: `class LaunchMenu {`

## Line 130

````cpp
/// over the overlay where it reaches them: they take the click there, and draw over it. Touch has
````

Before: `class LaunchMenu {`

## Line 131

````cpp
/// no hover: a first tap on a card shows its overlay, and a tap on that overlay starts it. Starting
````

Before: `class LaunchMenu {`

## Line 132

````cpp
/// a card that opens a page shows that page; M returns a page, to the page above or from the
````

Before: `class LaunchMenu {`

## Line 133

````cpp
/// configuration page to the list. Each application remembers its last configuration, and the cards
````

Before: `class LaunchMenu {`

## Line 134

````cpp
/// it went through to reach it.
````

Before: `class LaunchMenu {`

## Line 135

````cpp
///
````

Before: `class LaunchMenu {`

## Line 136

````cpp
/// The top bar holds `< LAUNCHER` at its left where the LauncherButton puts it (the heading in
````

Before: `class LaunchMenu {`

## Line 137

````cpp
/// its place on the launcher's application list), the page's name in the middle and `× EXIT` at
````

Before: `class LaunchMenu {`

## Line 138

````cpp
/// its right.
````

Before: `class LaunchMenu {`

## Line 141

````cpp
/// Throws std::invalid_argument for an empty list, an empty name, a default configuration
````

Before: `explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",`

## Line 142

````cpp
/// out of range, or entries that are not valid: on an application without configurations,
````

Before: `explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",`

## Line 143

````cpp
/// a card that both starts and opens a page, an empty page, a configuration out of range, or
````

Before: `explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",`

## Line 144

````cpp
/// a card that neither starts nor opens nor has a text.
````

Before: `explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",`

## Line 147

````cpp
/// Applies one frame of input; `viewport` in logical window pixels. Returns the
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 148

````cpp
/// selection when the user starts a card that starts one, std::nullopt otherwise. A non-empty
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 149

````cpp
/// `error` is the one draw() shows, so pass the same one to both: its panel takes the
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 150

````cpp
/// pointer first, so the menu below it neither highlights nor clicks, and a click on its
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 151

````cpp
/// close button sets error_closed(). The wheel over the panel scrolls a message that does
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 152

````cpp
/// not fit; a new message starts at its first line. Keys still reach the menu, and the panel
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 153

````cpp
/// appearing or going away does not count as a pointer move.
````

Before: `std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});`

## Line 155

````cpp
/// The focused card's index within the current page list.
````

Before: `std::size_t selected() const;`

## Line 157

````cpp
/// The card whose overlay shows, an index within the current page list; std::nullopt while
````

Before: `std::optional<std::size_t> overlay_card() const { return overlay_; }`

## Line 158

````cpp
/// none does.
````

Before: `std::optional<std::size_t> overlay_card() const { return overlay_; }`

## Line 160

````cpp
/// The parts of the overlay that shows (overlay_card()) in `viewport`, as draw() draws it;
````

Before: `std::optional<ui::CardOverlayLayout> overlay(Vec2 viewport) const;`

## Line 161

````cpp
/// std::nullopt while none shows.
````

Before: `std::optional<ui::CardOverlayLayout> overlay(Vec2 viewport) const;`

## Line 163

````cpp
/// The selection that the card of the overlay starts, for a host that plays it in the
````

Before: `std::optional<LaunchSelection> overlay_selection() const;`

## Line 164

````cpp
/// overlay (SessionHost::preview()); std::nullopt while no overlay shows, and for a card
````

Before: `std::optional<LaunchSelection> overlay_selection() const;`

## Line 165

````cpp
/// that opens a page or only informs.
````

Before: `std::optional<LaunchSelection> overlay_selection() const;`

## Line 167

````cpp
/// True once EXIT was clicked; never reset.
````

Before: `bool exit_requested() const { return exit_requested_; }`

## Line 169

````cpp
/// True when the last update() clicked the close button of the error panel; the caller
````

Before: `bool error_closed() const { return error_closed_; }`

## Line 170

````cpp
/// then removes its message.
````

Before: `bool error_closed() const { return error_closed_; }`

## Line 172

````cpp
/// True when the last update() took a click or a tap: on a card, an overlay, a page arrow, a
````

Before: `bool took_click() const { return took_click_; }`

## Line 173

````cpp
/// top-bar button or the error panel's close button. One beside them, on the panel's text,
````

Before: `bool took_click() const { return took_click_; }`

## Line 174

````cpp
/// and a key do not count. For the owner's click sound: run_launcher() plays
````

Before: `bool took_click() const { return took_click_; }`

## Line 175

````cpp
/// sounds::ui::click() on it while SoundSettings::ui is on.
````

Before: `bool took_click() const { return took_click_; }`

## Line 177

````cpp
/// Where the error panel's scroll stands, in lines from the message's start: the wheel moves
````

Before: `double error_first_line() const { return error_first_line_; }`

## Line 178

````cpp
/// it in fractions, and the panel shows from its whole part. Zero for a new message.
````

Before: `double error_first_line() const { return error_first_line_; }`

## Line 180

````cpp
/// True once LAUNCHER was clicked in a LauncherButton::every_page menu; never reset. The
````

Before: `bool launcher_requested() const { return launcher_requested_; }`

## Line 181

````cpp
/// owner leaves the menu for the launcher, as it does for exit_requested().
````

Before: `bool launcher_requested() const { return launcher_requested_; }`

## Line 183

````cpp
/// Whether the current page shows `button` in its top bar: EXIT always, LAUNCHER where the
````

Before: `bool shows(FooterButton button) const;`

## Line 184

````cpp
/// LauncherButton puts it. Its place is MenuLayout::launcher_button or exit_button.
````

Before: `bool shows(FooterButton button) const;`

## Line 186

````cpp
/// Whether a configuration page, or a page below it, is showing.
````

Before: `bool configuring() const { return depth_ > 0; }`

## Line 188

````cpp
/// How many pages down the menu shows: 0 for the application list, 1 for the configuration
````

Before: `std::size_t depth() const { return depth_; }`

## Line 189

````cpp
/// page, 2 for a page that a card of it opened, and so on.
````

Before: `std::size_t depth() const { return depth_; }`

## Line 191

````cpp
/// Shows the configuration page of `selection.application` with
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 192

````cpp
/// `selection.configuration` focused, as a host does when a session asks for
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 193

````cpp
/// SessionRequest::configurations: for an application with entries, the page whose card
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 194

````cpp
/// starts it, or the first page when no card does. For an application without
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 195

````cpp
/// configurations it shows the application list with that application focused. No overlay
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 196

````cpp
/// shows, and the next update() takes the pointer as resting where it finds it, so a pointer
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 197

````cpp
/// that the session left over another card does not replace the focus until it moves.
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 198

````cpp
/// Throws std::out_of_range for an unknown application or configuration, and changes
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 199

````cpp
/// nothing then.
````

Before: `void show_configurations(LaunchSelection selection);`

## Line 201

````cpp
/// Replaces the choice of `application`, as a host does when the application gives it anew
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 202

````cpp
/// (SessionHost::refresh()). The application keeps its place on the list, and its last
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 203

````cpp
/// configuration and the cards that led to it where they still exist: an index past the
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 204

````cpp
/// new end clamps to the last, a card that no longer opens a page ends the path there, and an
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 205

````cpp
/// open page that is gone gives way to the page above it. An application left without
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 206

````cpp
/// configurations closes its pages and shows the application list with its card focused.
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 207

````cpp
/// The overlay goes when it showed a card of that application's pages. Throws
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 208

````cpp
/// std::out_of_range for an unknown application, std::invalid_argument for a choice the
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 209

````cpp
/// constructor refuses or one whose name differs from the current name, and changes nothing
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 210

````cpp
/// then.
````

Before: `void replace_choice(std::size_t application, LaunchChoice choice);`

## Line 212

````cpp
/// The application the menu is on: its card is focused on the application list, or its
````

Before: `std::size_t application() const { return application_; }`

## Line 213

````cpp
/// pages show.
````

Before: `std::size_t application() const { return application_; }`

## Line 215

````cpp
/// Configuration currently chosen for the focused application.
````

Before: `std::size_t configuration() const { return configurations_[application_]; }`

## Line 217

````cpp
/// Number of cards in the current page list.
````

Before: `std::size_t row_count() const;`

## Line 219

````cpp
/// Name of card `row` in the current page list; throws std::out_of_range for an invalid row.
````

Before: `std::string_view row_name(std::size_t row) const;`

## Line 220

````cpp
/// The view stays valid as long as the menu.
````

Before: `std::string_view row_name(std::size_t row) const;`

## Line 222

````cpp
/// Text of card `row` in the current page list: the application's description on the
````

Before: `std::string_view row_text(std::size_t row) const;`

## Line 223

````cpp
/// application list, the entry's text below it, empty for a card without one. Throws
````

Before: `std::string_view row_text(std::size_t row) const;`

## Line 224

````cpp
/// std::out_of_range for an invalid row. Valid as long as the menu.
````

Before: `std::string_view row_text(std::size_t row) const;`

## Line 226

````cpp
/// The still of card `row` in the current page list, null for a card without one. Throws
````

Before: `const std::shared_ptr<const RgbaImage> &row_preview(std::size_t row) const;`

## Line 227

````cpp
/// std::out_of_range for an invalid row.
````

Before: `const std::shared_ptr<const RgbaImage> &row_preview(std::size_t row) const;`

## Line 229

````cpp
/// The name of the page in the middle of the top bar: the application's name on its
````

Before: `std::string_view page_title() const;`

## Line 230

````cpp
/// configuration page, the name of the card that opened a page below it, and nothing on the
````

Before: `std::string_view page_title() const;`

## Line 231

````cpp
/// application list.
````

Before: `std::string_view page_title() const;`

## Line 233

````cpp
/// The page of the shelf that holds the focus, from 0.
````

Before: `std::size_t page() const { return selected() / MenuLayout::page_size; }`

## Line 235

````cpp
/// Description of the focused application; valid as long as the menu.
````

Before: `std::string_view description() const;`

## Line 237

````cpp
/// Layout of the current page list in logical window pixels, shared by drawing and picking.
````

Before: `MenuLayout layout(Vec2 viewport) const;`

## Line 239

````cpp
/// Draws a whole frame (begin() to end()) showing the menu in the sizes of ui::default_theme()
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 240

````cpp
/// and the colors of the Runtime's theme (ui::overlay_theme()), and over it a non-empty
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 241

````cpp
/// `error` in an error panel (error_panel::draw()) at the bottom: the HUD error style, as high
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 242

````cpp
/// as the message needs up to the whole window and scrolled beyond that, with a close button.
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 243

````cpp
/// Pass the same `error` to update(), which gives the panel the pointer and its close button;
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 244

````cpp
/// without it the panel lets clicks through.
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 245

````cpp
///
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 246

````cpp
/// A set `picture` draws the overlay's picture slot instead of the card's still: the overlay
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 247

````cpp
/// shows no still, and `picture` is called with the slot (logical window pixels) after the
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 248

````cpp
/// overlay's panel, before the page arrows and the error panel. SessionHost::draw_preview()
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 249

````cpp
/// is one.
````

Before: `void draw(Runtime &runtime, std::string_view error = {},`

## Line 257

````cpp
/// Per application, the focused card of each page from the configuration page down: the
````

Before: `std::vector<std::vector<std::size_t>> paths_;`

## Line 258

````cpp
/// last is the card focused on the deepest page that was open, and the earlier ones the
````

Before: `std::vector<std::vector<std::size_t>> paths_;`

## Line 259

````cpp
/// cards that opened the pages below. An application without entries has one, the
````

Before: `std::vector<std::vector<std::size_t>> paths_;`

## Line 260

````cpp
/// configuration.
````

Before: `std::vector<std::vector<std::size_t>> paths_;`

## Line 267

````cpp
/// The pointer as the window reports it. pointer_ is the menu's view of it, off the window
````

Before: `Vec2 real_pointer_{-1, -1};`

## Line 268

````cpp
/// while the error panel holds it, so only this one tells whether the pointer moved.
````

Before: `Vec2 real_pointer_{-1, -1};`

## Line 270

````cpp
/// The error update() last saw, and the first of its lines the panel shows.
````

Before: `std::string error_text_;`

## Line 273

````cpp
/// Set by show_configurations: the next update() records the pointer without hovering.
````

Before: `bool settle_pointer_{};`

## Line 276

````cpp
/// The cards of the page at `depth_` (at least 1) of the focused application: its entries,
````

Before: `const std::vector<LaunchEntry> &page_entries() const;`

## Line 277

````cpp
/// or those of the cards its path opened; empty for an application without entries.
````

Before: `const std::vector<LaunchEntry> &page_entries() const;`

## Line 279

````cpp
/// Focuses `row` of the current page list: an application card, or a card of a page whose
````

Before: `void highlight(std::size_t row);`

## Line 280

````cpp
/// deeper path it drops when it is another card; a card that starts remembers its
````

Before: `void highlight(std::size_t row);`

## Line 281

````cpp
/// configuration.
````

Before: `void highlight(std::size_t row);`

## Line 283

````cpp
/// Starts the focused card: the selection of a card that starts one, a page down for one that
````

Before: `std::optional<LaunchSelection> start();`

## Line 284

````cpp
/// opens a page, nothing for one that informs.
````

Before: `std::optional<LaunchSelection> start();`

## Line 287

````cpp
/// An application the launcher can start.
````

Before: `struct ApplicationRegistration {`

## Line 289

````cpp
/// Menu entry and configuration names.
````

Before: `LaunchChoice choice;`

## Line 291

````cpp
/// Creates the session for a configuration index; may move or zoom the camera it is
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> create;`

## Line 292

````cpp
/// given. Must not return null. Exceptions propagate to the caller of start().
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> create;`

## Line 294

````cpp
/// The look the application draws in: run_launcher() makes it the Runtime's theme
````

Before: `std::optional<ui::Theme> theme{};`

## Line 295

````cpp
/// (Runtime::set_theme()) when the application starts, and gives the launcher's own back when
````

Before: `std::optional<ui::Theme> theme{};`

## Line 296

````cpp
/// it returns to the menu and when run_launcher() ends. std::nullopt (the default) keeps the
````

Before: `std::optional<ui::Theme> theme{};`

## Line 297

````cpp
/// launcher's look.
````

Before: `std::optional<ui::Theme> theme{};`

## Line 299

````cpp
/// Creates the session that the launcher's overlay plays while the card of a configuration
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};`

## Line 300

````cpp
/// is highlighted (SessionHost::preview()), for previews that need their own options, such as
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};`

## Line 301

````cpp
/// no tour, hints or sound. It gets no input; its requests and title are ignored. A factory
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};`

## Line 302

````cpp
/// that returns null keeps the card's still for that configuration, as for a world that takes
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};`

## Line 303

````cpp
/// seconds to build; one that throws a std::exception keeps it too. An empty function (the
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};`

## Line 304

````cpp
/// default) uses `create`.
````

Before: `std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};`

## Line 306

````cpp
/// Gives the application's choice anew, for an application whose configurations change
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 307

````cpp
/// during a run, such as a lab that lists the scenes of its data folder. run_launcher()
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 308

````cpp
/// calls it (SessionHost::refresh()) when the application's card opens its configuration
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 309

````cpp
/// page and when a session of the application returns to the menu, and the menu shows the
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 310

````cpp
/// result from that frame on. The result keeps `choice.name`; its configurations may grow or
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 311

````cpp
/// shrink, and `create` and `preview` then take its indices. Exceptions propagate as a
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 312

````cpp
/// factory's do. An empty function (the default) keeps `choice` for the whole run.
````

Before: `std::function<LaunchChoice()> refresh{};`

## Line 315

````cpp
/// What SessionHost::step() left behind.
````

Before: `enum class SessionStep {`

## Line 317

````cpp
/// The session runs on.
````

Before: `running,`

## Line 319

````cpp
/// No session runs: the session asked for the menu or for its configurations and was
````

Before: `menu,`

## Line 320

````cpp
/// destroyed, or none ran to begin with.
````

Before: `menu,`

## Line 322

````cpp
/// The session asked to exit. It is still alive; the caller ends its loop.
````

Before: `exit,`

## Line 325

````cpp
/// Optional host for standard or custom launchers. Factory failure leaves the old
````

Before: `class SessionHost {`

## Line 326

````cpp
/// session and camera intact; successful transitions suppress selection input/time.
````

Before: `class SessionHost {`

## Line 327

````cpp
///
````

Before: `class SessionHost {`

## Line 328

````cpp
/// Owns at most one session, and in the menu at most one preview: the session of the highlighted
````

Before: `class SessionHost {`

## Line 329

````cpp
/// card that the menu's overlay plays (preview()). Starting a session releases the preview first,
````

Before: `class SessionHost {`

## Line 330

````cpp
/// and run_launcher() starts sessions only from the menu, after the previous one was destroyed,
````

Before: `class SessionHost {`

## Line 331

````cpp
/// so a session never coexists with another or with a preview there.
````

Before: `class SessionHost {`

## Line 334

````cpp
/// Throws std::invalid_argument for invalid choices (see LaunchMenu) or a missing factory.
````

Before: `explicit SessionHost(std::vector<ApplicationRegistration> applications);`

## Line 336

````cpp
/// Copies of the registered menu entries, in registration order.
````

Before: `std::vector<LaunchChoice> choices() const;`

## Line 338

````cpp
/// Releases the preview, then creates the selected session on a copy of `camera`, and replaces
````

Before: `void start(LaunchSelection selection, Camera2D &camera);`

## Line 339

````cpp
/// the current session and camera. Throws std::out_of_range for an unknown application or
````

Before: `void start(LaunchSelection selection, Camera2D &camera);`

## Line 340

````cpp
/// configuration, std::runtime_error when the factory returns null, and passes factory
````

Before: `void start(LaunchSelection selection, Camera2D &camera);`

## Line 341

````cpp
/// exceptions on; in all these cases the session, its selection and `camera` stay as they were,
````

Before: `void start(LaunchSelection selection, Camera2D &camera);`

## Line 342

````cpp
/// but the preview is gone: it goes before the factory runs, so it never coexists with a
````

Before: `void start(LaunchSelection selection, Camera2D &camera);`

## Line 343

````cpp
/// session.
````

Before: `void start(LaunchSelection selection, Camera2D &camera);`

## Line 345

````cpp
/// Destroys the current session, if any.
````

Before: `void return_to_menu();`

## Line 347

````cpp
/// Gives `application` the choice its ApplicationRegistration::refresh returns, in this host
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 348

````cpp
/// and in `menu` (LaunchMenu::replace_choice()), which must be a menu of this host's
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 349

````cpp
/// choices(); the accent comes from the registration's theme as in choices(). Releases the
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 350

````cpp
/// preview when it belongs to that application. Does nothing for an application without
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 351

````cpp
/// `refresh`. A running session keeps its selection(). Throws std::out_of_range for an
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 352

````cpp
/// unknown application and std::invalid_argument for a choice the menu refuses, and passes
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 353

````cpp
/// the hook's exceptions on; the host and `menu` stay as they were then.
````

Before: `void refresh(std::size_t application, LaunchMenu &menu);`

## Line 355

````cpp
/// The running session, or null in the menu. Owned by the host.
````

Before: `Session *session() const { return session_.get(); }`

## Line 357

````cpp
/// Application and configuration of the running session; std::nullopt in the menu.
````

Before: `std::optional<LaunchSelection> selection() const { return selection_; }`

## Line 359

````cpp
/// Advances the running session. Its first advance after start() gets zero elapsed time
````

Before: `void advance(double elapsed, const Input &input, Camera2D &camera);`

## Line 360

````cpp
/// and empty input, so the click that started it is not replayed. No-op in the menu.
````

Before: `void advance(double elapsed, const Input &input, Camera2D &camera);`

## Line 362

````cpp
/// One frame of the running session: advances it as advance() does, then serves its
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 363

````cpp
/// Session::request(). `menu` destroys the session, so it never coexists with the next
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 364

````cpp
/// one, and refreshes the application that ran (refresh()); `configurations` does the same
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 365

````cpp
/// and opens `menu` on the configuration page of that application
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 366

````cpp
/// (LaunchMenu::show_configurations), on the configuration that ran, or the last one when the
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 367

````cpp
/// refresh left fewer. `menu` must be a menu of this host's choices(); `exit` is left to the
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 368

````cpp
/// caller. Returns what that left behind.
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 369

````cpp
/// In the menu it does nothing and returns SessionStep::menu.
````

Before: `SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);`

## Line 371

````cpp
/// One menu frame of the preview of `card`, the selection the highlighted card starts
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 372

````cpp
/// (LaunchMenu::overlay_selection()), in the window of `camera`. A new card releases the
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 373

````cpp
/// preview of the last one and creates its own through the registration's
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 374

````cpp
/// ApplicationRegistration::preview, or `create` without one, on a copy of `camera` whose
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 375

````cpp
/// viewport is the largest 16:9 rectangle in the window, the shape of the overlay's picture
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 376

````cpp
/// slot, and that viewport follows the window as it changes size; that frame it does not
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 377

````cpp
/// advance. The same card advances it, by zero time the first time and by `elapsed` after,
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 378

````cpp
/// always without input; its requests are ignored. std::nullopt releases it. A factory that
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 379

````cpp
/// returns null or throws a std::exception leaves no preview for that card, which keeps its
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 380

````cpp
/// still and is not asked again while it stays highlighted. Throws std::out_of_range for an
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 381

````cpp
/// unknown application or configuration. No-op while a session runs.
````

Before: `void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);`

## Line 383

````cpp
/// The preview, null while none plays: no card, a card that opted out, or a session running.
````

Before: `Session *preview_session() const { return preview_.get(); }`

## Line 385

````cpp
/// The card the preview belongs to, also one that opted out; std::nullopt while none.
````

Before: `std::optional<LaunchSelection> preview_selection() const { return preview_selection_; }`

## Line 387

````cpp
/// Whether the preview has a frame to show: it was advanced at least once. Until then the
````

Before: `bool preview_ready() const { return preview_ && preview_frames_ > 0; }`

## Line 388

````cpp
/// overlay shows the card's still.
````

Before: `bool preview_ready() const { return preview_ && preview_frames_ > 0; }`

## Line 390

````cpp
/// Draws the preview's frame (Session::render()) into `picture` (logical window pixels) of
````

Before: `void draw_preview(Runtime &runtime, ui::Rect picture);`

## Line 391

````cpp
/// the frame `runtime` is drawing (Runtime::draw_into()), in its application's theme when it
````

Before: `void draw_preview(Runtime &runtime, ui::Rect picture);`

## Line 392

````cpp
/// registered one; does nothing unless preview_ready() and `picture` has an area. For
````

Before: `void draw_preview(Runtime &runtime, ui::Rect picture);`

## Line 393

````cpp
/// LaunchMenu::draw()'s `picture`.
````

Before: `void draw_preview(Runtime &runtime, ui::Rect picture);`

## Line 395

````cpp
/// Releases the preview, if any.
````

Before: `void release_preview();`

## Line 406

````cpp
/// How often the preview was advanced since it was created.
````

Before: `std::size_t preview_frames_{};`

## Line 409

````cpp
/// Keys the standard launcher loop handles itself; sessions receive all other input.
````

Before: `struct LauncherBindings {`

## Line 411

````cpp
/// Whether UiAction::menu (M by default) returns from a running session to the menu.
````

Before: `bool menu_action = true;`

## Line 412

````cpp
/// false leaves leaving to the session's own requests, SessionRequest::menu and
````

Before: `bool menu_action = true;`

## Line 413

````cpp
/// SessionRequest::configurations.
````

Before: `bool menu_action = true;`

## Line 415

````cpp
/// Whether Escape closes the window while the menu shows. During a run,
````

Before: `bool escape_closes_menu = true;`

## Line 416

````cpp
/// Session::close_on_escape() decides instead.
````

Before: `bool escape_closes_menu = true;`

## Line 419

````cpp
/// Standard menu/session event loop.
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 420

````cpp
///
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 421

````cpp
/// After every advance it reads Session::request(): `menu` destroys the session and draws
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 422

````cpp
/// the menu in the same frame, `configurations` does the same on the configuration page of
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 423

````cpp
/// the application that ran (LaunchMenu::show_configurations), and `exit` ends the loop
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 424

````cpp
/// without rendering. An application with ApplicationRegistration::refresh gets its choice
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 425

````cpp
/// anew (SessionHost::refresh()) when a session of it returns to the menu, by its request or
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 426

````cpp
/// the menu key, and when its card opens its configuration page, before that frame draws.
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 427

````cpp
/// `bindings` adds the menu key and the Escape policy. Factories own application
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 428

````cpp
/// configuration. Zero frame limit means unlimited; returns the frames presented. Throws
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 429

````cpp
/// std::invalid_argument for a negative frame limit; factory and refresh exceptions propagate.
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 430

````cpp
///
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 431

````cpp
/// While the menu shows, the overlay of a card that starts a configuration plays that
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 432

````cpp
/// configuration's preview (SessionHost::preview()), stepped with the menu's frames and drawn into
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 433

````cpp
/// the overlay's picture slot; the card's still shows until its first frame.
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 434

````cpp
///
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 435

````cpp
/// The menu plays the UI kit's sounds (sounds::ui) on the Runtime's Audio while the
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 436

````cpp
/// application's SoundSettings, given to Audio::apply(), have UI sounds on (SoundSettings::ui,
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 437

````cpp
/// on by default); they also decide how loud it sounds. A card that starts a session plays
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 438

````cpp
/// sounds::ui::start(), another click the menu takes (LaunchMenu::took_click()) plays
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 439

````cpp
/// sounds::ui::click(), and an overlay that grows over a new card (the pointer or the focus
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 440

````cpp
/// reaching it) plays sounds::ui::hover(); one sound a frame, in that order. Clicks inside a
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 441

````cpp
/// running session are the session's own to sound.
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 442

````cpp
///
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 443

````cpp
/// `initial` starts that session immediately instead of showing the menu. The loop also
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 444

````cpp
/// ends when the window closes or EXIT is clicked in the menu. In a browser (Emscripten) it
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 445

````cpp
/// never returns: the browser calls each frame, and the code after it does not run
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 446

````cpp
/// (detail::run_frames). There an exception from a frame (a factory called from the menu, a
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 447

````cpp
/// session's advance or render) cannot reach the caller: it ends the page, which shows the
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 448

````cpp
/// shell's error line. Only the `initial` factory's, thrown before the first frame, propagates.
````

Before: `int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,`

## Line 452

````cpp
// namespace kinetra
````
