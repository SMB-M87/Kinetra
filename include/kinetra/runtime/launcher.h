#pragma once

#include <functional>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/ui/cards.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {
/// Window title run_launcher() shows while the menu is open. A running session supplies
/// its own name through Session::title().
inline constexpr std::string_view launcher_window_title = "Launcher";
/// A card of an application's configuration page when the application arranges its
/// configurations in pages (LaunchChoice::entries). The card does one of three things: it starts
/// `configuration`, it opens a page of its own `entries`, or it only informs, with `text`.
struct LaunchEntry {
    /// Card name. Empty takes the name of `configuration`; required for a card that starts none.
    std::string name{};
    /// Index into LaunchChoice::configurations that the card starts; std::nullopt for a card that
    /// opens a page or only informs.
    std::optional<std::size_t> configuration{};
    /// The cards of the page the card opens, in order; empty for a card that starts or informs.
    std::vector<LaunchEntry> entries{};
    /// What the card says: wrapped in its overlay, and clipped to two lines as the card's
    /// summary; a line break starts a new line. Required for a card that only informs, which
    /// confirming leaves focused.
    std::string text{};
    /// The card's still, in its picture slot and its overlay's; null leaves the slot empty.
    std::shared_ptr<const RgbaImage> preview{};
};
/// One application of the launcher menu: a card on the application list.
struct LaunchChoice {
    /// Card name; must not be empty.
    std::string name;
    /// What the card says: wrapped in its overlay, and clipped to two lines as its summary.
    std::string description;
    /// Names of the variants shown on the application's configuration page; empty starts the
    /// application from its card. The names mean nothing to the engine: the application factory
    /// interprets the index.
    std::vector<std::string> configurations;
    /// Index into `configurations` focused first; zero when there are none.
    std::size_t default_configuration{};
    /// The card's still, in its picture slot and its overlay's; null leaves the slot empty.
    std::shared_ptr<const RgbaImage> preview{};
    /// The cards of the configuration page when the configurations are arranged in pages, such
    /// as a folder of habitats beside a card that only informs; empty makes a card of each of
    /// `configurations`. Needs configurations. A configuration need not have a card: a host
    /// can still start it, and show_configurations() then opens the first page.
    std::vector<LaunchEntry> entries{};
    /// The application's own color on its card of the application list and its overlay: the
    /// name, so each application reads as itself in the launcher's look. std::nullopt draws the
    /// card in the launcher's theme alone. SessionHost::choices() takes it from the
    /// registration's theme (its accent) when it is not set here.
    std::optional<Color> accent{};
};
/// Application and configuration index picked in the menu.
struct LaunchSelection {
    std::size_t application{}, configuration{};
};
/// Shared logical-pixel geometry of a LaunchMenu page, for drawing and picking alike: a top bar,
/// a shelf of up to page_size picture cards (ui::picture_card()) in a grid, the page arrows `<`
/// and `>` at the shelf's sides and the page dots under it.
///
/// The grid takes the most columns (four, two or one; three for three cards) whose cards stay at
/// least 100 panel pixels wide: one row of four in a wide window, two by two in a tall one. The
/// sizes are those of ui::default_theme() at `scale`, at most 2, so the menu picks without a
/// Runtime.
struct MenuLayout {
    /// Cards on a page.
    static constexpr std::size_t page_size = 4;
    /// Layout for a page list of `cards` cards in a viewport of logical window pixels. Throws
    /// std::invalid_argument for a nonfinite or nonpositive viewport.
    explicit MenuLayout(Vec2 viewport, std::size_t cards = 1);
    /// Screen pixels per panel pixel: the scale of the cards' text and theme metrics.
    float scale{};
    /// The grid of a page: columns across, rows down. columns * rows is at least the cards on a
    /// page.
    std::size_t columns{}, rows{};
    /// How many pages the cards take: at least 1.
    std::size_t pages{};
    /// The rectangle of slot `slot` of a page (0 top left, row by row), in window pixels; slots
    /// past the grid lie past its end.
    ui::Rect card(std::size_t slot) const;
    /// The slot of the grid at `point` (window pixels); std::nullopt between and beside the cards.
    /// A slot past the page's last card is the caller's to ignore.
    std::optional<std::size_t> slot_at(Vec2 point) const;
    /// The bar across the top: the launcher button at its left, the page's name in its middle,
    /// the exit button at its right.
    ui::Rect top_bar{};
    /// `< LAUNCHER` and `× EXIT` in the top bar; the menu decides whether LAUNCHER shows.
    ui::Rect launcher_button{}, exit_button{};
    /// The page arrows `<` and `>` beside the shelf, shown when there are more pages than one.
    ui::Rect previous_page{}, next_page{};
    /// The center of the dot of page `page` under the shelf, in window pixels.
    Vec2 dot(std::size_t page) const;

  private:
    ui::Rect shelf_{};
    Vec2 card_size_{};
    float gap_{};
};
/// Which pages of a LaunchMenu show a LAUNCHER button in the top bar, and what it does.
enum class LauncherButton {
    /// Only the configuration page and the pages below it, where a click returns to the
    /// application list. The launcher's own menu.
    configuration_page,
    /// Every page, where a click only sets LaunchMenu::launcher_requested(). For a menu that
    /// a session shows inside itself and leaves through its own request, such as a catalog
    /// of resources.
    every_page,
};
/// A button of a LaunchMenu's top bar.
enum class FooterButton { launcher, exit };
/// Value-owned registration metadata; configuration names have no engine semantics.
///
/// The application list and, for an application with configurations, its configuration page:
/// a card for each configuration, or for each of its LaunchChoice::entries, where a card can open
/// a page of its own and so on. Each page is a shelf of picture cards (MenuLayout), page_size to
/// a page, with `<` and `>` at its sides when they take more pages than one.
///
/// The focus is one card: the arrows, or a controller's pad or stick, move it in two dimensions,
/// left and right across the page edges and up and down within a page, and Enter, Space or the
/// controller's A start it. The overlay (ui::card_overlay()) grows over the card under the mouse or
/// the focus, with the card's text; a click on a card or its overlay starts it. The page arrows lie
/// over the overlay where it reaches them: they take the click there, and draw over it. Touch has
/// no hover: a first tap on a card shows its overlay, and a tap on that overlay starts it. Starting
/// a card that opens a page shows that page; M returns a page, to the page above or from the
/// configuration page to the list. Each application remembers its last configuration, and the cards
/// it went through to reach it.
///
/// The top bar holds `< LAUNCHER` at its left where the LauncherButton puts it (the heading in
/// its place on the launcher's application list), the page's name in the middle and `× EXIT` at
/// its right.
class LaunchMenu {
  public:
    /// Throws std::invalid_argument for an empty list, an empty name, a default configuration
    /// out of range, or entries that are not valid: on an application without configurations,
    /// a card that both starts and opens a page, an empty page, a configuration out of range, or
    /// a card that neither starts nor opens nor has a text.
    explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",
                        LauncherButton launcher = LauncherButton::configuration_page);
    /// Applies one frame of input; `viewport` in logical window pixels. Returns the
    /// selection when the user starts a card that starts one, std::nullopt otherwise. A non-empty
    /// `error` is the one draw() shows, so pass the same one to both: its panel takes the
    /// pointer first, so the menu below it neither highlights nor clicks, and a click on its
    /// close button sets error_closed(). The wheel over the panel scrolls a message that does
    /// not fit; a new message starts at its first line. Keys still reach the menu, and the panel
    /// appearing or going away does not count as a pointer move.
    std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});
    /// The focused card's index within the current page list.
    std::size_t selected() const;
    /// The card whose overlay shows, an index within the current page list; std::nullopt while
    /// none does.
    std::optional<std::size_t> overlay_card() const { return overlay_; }
    /// The parts of the overlay that shows (overlay_card()) in `viewport`, as draw() draws it;
    /// std::nullopt while none shows.
    std::optional<ui::CardOverlayLayout> overlay(Vec2 viewport) const;
    /// The selection that the card of the overlay starts, for a host that plays it in the
    /// overlay (SessionHost::preview()); std::nullopt while no overlay shows, and for a card
    /// that opens a page or only informs.
    std::optional<LaunchSelection> overlay_selection() const;
    /// True once EXIT was clicked; never reset.
    bool exit_requested() const { return exit_requested_; }
    /// True when the last update() clicked the close button of the error panel; the caller
    /// then removes its message.
    bool error_closed() const { return error_closed_; }
    /// True when the last update() took a click or a tap: on a card, an overlay, a page arrow, a
    /// top-bar button or the error panel's close button. One beside them, on the panel's text,
    /// and a key do not count. For the owner's click sound: run_launcher() plays
    /// sounds::ui::click() on it while SoundSettings::ui is on.
    bool took_click() const { return took_click_; }
    /// Where the error panel's scroll stands, in lines from the message's start: the wheel moves
    /// it in fractions, and the panel shows from its whole part. Zero for a new message.
    double error_first_line() const { return error_first_line_; }
    /// True once LAUNCHER was clicked in a LauncherButton::every_page menu; never reset. The
    /// owner leaves the menu for the launcher, as it does for exit_requested().
    bool launcher_requested() const { return launcher_requested_; }
    /// Whether the current page shows `button` in its top bar: EXIT always, LAUNCHER where the
    /// LauncherButton puts it. Its place is MenuLayout::launcher_button or exit_button.
    bool shows(FooterButton button) const;
    /// Whether a configuration page, or a page below it, is showing.
    bool configuring() const { return depth_ > 0; }
    /// How many pages down the menu shows: 0 for the application list, 1 for the configuration
    /// page, 2 for a page that a card of it opened, and so on.
    std::size_t depth() const { return depth_; }
    /// Shows the configuration page of `selection.application` with
    /// `selection.configuration` focused, as a host does when a session asks for
    /// SessionRequest::configurations: for an application with entries, the page whose card
    /// starts it, or the first page when no card does. For an application without
    /// configurations it shows the application list with that application focused. No overlay
    /// shows, and the next update() takes the pointer as resting where it finds it, so a pointer
    /// that the session left over another card does not replace the focus until it moves.
    /// Throws std::out_of_range for an unknown application or configuration, and changes
    /// nothing then.
    void show_configurations(LaunchSelection selection);
    /// Replaces the choice of `application`, as a host does when the application gives it anew
    /// (SessionHost::refresh()). The application keeps its place on the list, and its last
    /// configuration and the cards that led to it where they still exist: an index past the
    /// new end clamps to the last, a card that no longer opens a page ends the path there, and an
    /// open page that is gone gives way to the page above it. An application left without
    /// configurations closes its pages and shows the application list with its card focused.
    /// The overlay goes when it showed a card of that application's pages. Throws
    /// std::out_of_range for an unknown application, std::invalid_argument for a choice the
    /// constructor refuses or one whose name differs from the current name, and changes nothing
    /// then.
    void replace_choice(std::size_t application, LaunchChoice choice);
    /// The application the menu is on: its card is focused on the application list, or its
    /// pages show.
    std::size_t application() const { return application_; }
    /// Configuration currently chosen for the focused application.
    std::size_t configuration() const { return configurations_[application_]; }
    /// Number of cards in the current page list.
    std::size_t row_count() const;
    /// Name of card `row` in the current page list; throws std::out_of_range for an invalid row.
    /// The view stays valid as long as the menu.
    std::string_view row_name(std::size_t row) const;
    /// Text of card `row` in the current page list: the application's description on the
    /// application list, the entry's text below it, empty for a card without one. Throws
    /// std::out_of_range for an invalid row. Valid as long as the menu.
    std::string_view row_text(std::size_t row) const;
    /// The still of card `row` in the current page list, null for a card without one. Throws
    /// std::out_of_range for an invalid row.
    const std::shared_ptr<const RgbaImage> &row_preview(std::size_t row) const;
    /// The name of the page in the middle of the top bar: the application's name on its
    /// configuration page, the name of the card that opened a page below it, and nothing on the
    /// application list.
    std::string_view page_title() const;
    /// The page of the shelf that holds the focus, from 0.
    std::size_t page() const { return selected() / MenuLayout::page_size; }
    /// Description of the focused application; valid as long as the menu.
    std::string_view description() const;
    /// Layout of the current page list in logical window pixels, shared by drawing and picking.
    MenuLayout layout(Vec2 viewport) const;
    /// Draws a whole frame (begin() to end()) showing the menu in the sizes of ui::default_theme()
    /// and the colors of the Runtime's theme (ui::overlay_theme()), and over it a non-empty
    /// `error` in an error panel (error_panel::draw()) at the bottom: the HUD error style, as high
    /// as the message needs up to the whole window and scrolled beyond that, with a close button.
    /// Pass the same `error` to update(), which gives the panel the pointer and its close button;
    /// without it the panel lets clicks through.
    ///
    /// A set `picture` draws the overlay's picture slot instead of the card's still: the overlay
    /// shows no still, and `picture` is called with the slot (logical window pixels) after the
    /// overlay's panel, before the page arrows and the error panel. SessionHost::draw_preview()
    /// is one.
    void draw(Runtime &runtime, std::string_view error = {},
              const std::function<void(Runtime &, ui::Rect)> &picture = {}) const;

  private:
    std::vector<LaunchChoice> choices_;
    std::string heading_;
    std::vector<std::size_t> configurations_;
    /// Per application, the focused card of each page from the configuration page down: the
    /// last is the card focused on the deepest page that was open, and the earlier ones the
    /// cards that opened the pages below. An application without entries has one, the
    /// configuration.
    std::vector<std::vector<std::size_t>> paths_;
    LauncherButton launcher_;
    std::size_t application_{}, depth_{};
    std::optional<std::size_t> overlay_;
    bool exit_requested_{}, launcher_requested_{}, error_closed_{}, took_click_{};
    Vec2 pointer_{-1, -1};
    /// The pointer as the window reports it. pointer_ is the menu's view of it, off the window
    /// while the error panel holds it, so only this one tells whether the pointer moved.
    Vec2 real_pointer_{-1, -1};
    /// The error update() last saw, and the first of its lines the panel shows.
    std::string error_text_;
    double error_first_line_{};
    /// Set by show_configurations: the next update() records the pointer without hovering.
    bool settle_pointer_{};

    /// The cards of the page at `depth_` (at least 1) of the focused application: its entries,
    /// or those of the cards its path opened; empty for an application without entries.
    const std::vector<LaunchEntry> &page_entries() const;
    /// Focuses `row` of the current page list: an application card, or a card of a page whose
    /// deeper path it drops when it is another card; a card that starts remembers its
    /// configuration.
    void highlight(std::size_t row);
    /// Starts the focused card: the selection of a card that starts one, a page down for one that
    /// opens a page, nothing for one that informs.
    std::optional<LaunchSelection> start();
};
/// An application the launcher can start.
struct ApplicationRegistration {
    /// Menu entry and configuration names.
    LaunchChoice choice;
    /// Creates the session for a configuration index; may move or zoom the camera it is
    /// given. Must not return null. Exceptions propagate to the caller of start().
    std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> create;
    /// The look the application draws in: run_launcher() makes it the Runtime's theme
    /// (Runtime::set_theme()) when the application starts, and gives the launcher's own back when
    /// it returns to the menu and when run_launcher() ends. std::nullopt (the default) keeps the
    /// launcher's look.
    std::optional<ui::Theme> theme{};
    /// Creates the session that the launcher's overlay plays while the card of a configuration
    /// is highlighted (SessionHost::preview()), for previews that need their own options, such as
    /// no tour, hints or sound. It gets no input; its requests and title are ignored. A factory
    /// that returns null keeps the card's still for that configuration, as for a world that takes
    /// seconds to build; one that throws a std::exception keeps it too. An empty function (the
    /// default) uses `create`.
    std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> preview{};
    /// Gives the application's choice anew, for an application whose configurations change
    /// during a run, such as a lab that lists the scenes of its data folder. run_launcher()
    /// calls it (SessionHost::refresh()) when the application's card opens its configuration
    /// page and when a session of the application returns to the menu, and the menu shows the
    /// result from that frame on. The result keeps `choice.name`; its configurations may grow or
    /// shrink, and `create` and `preview` then take its indices. Exceptions propagate as a
    /// factory's do. An empty function (the default) keeps `choice` for the whole run.
    std::function<LaunchChoice()> refresh{};
};
/// What SessionHost::step() left behind.
enum class SessionStep {
    /// The session runs on.
    running,
    /// No session runs: the session asked for the menu or for its configurations and was
    /// destroyed, or none ran to begin with.
    menu,
    /// The session asked to exit. It is still alive; the caller ends its loop.
    exit,
};
/// Optional host for standard or custom launchers. Factory failure leaves the old
/// session and camera intact; successful transitions suppress selection input/time.
///
/// Owns at most one session, and in the menu at most one preview: the session of the highlighted
/// card that the menu's overlay plays (preview()). Starting a session releases the preview first,
/// and run_launcher() starts sessions only from the menu, after the previous one was destroyed,
/// so a session never coexists with another or with a preview there.
class SessionHost {
  public:
    /// Throws std::invalid_argument for invalid choices (see LaunchMenu) or a missing factory.
    explicit SessionHost(std::vector<ApplicationRegistration> applications);
    /// Copies of the registered menu entries, in registration order.
    std::vector<LaunchChoice> choices() const;
    /// Releases the preview, then creates the selected session on a copy of `camera`, and replaces
    /// the current session and camera. Throws std::out_of_range for an unknown application or
    /// configuration, std::runtime_error when the factory returns null, and passes factory
    /// exceptions on; in all these cases the session, its selection and `camera` stay as they were,
    /// but the preview is gone: it goes before the factory runs, so it never coexists with a
    /// session.
    void start(LaunchSelection selection, Camera2D &camera);
    /// Destroys the current session, if any.
    void return_to_menu();
    /// Gives `application` the choice its ApplicationRegistration::refresh returns, in this host
    /// and in `menu` (LaunchMenu::replace_choice()), which must be a menu of this host's
    /// choices(); the accent comes from the registration's theme as in choices(). Releases the
    /// preview when it belongs to that application. Does nothing for an application without
    /// `refresh`. A running session keeps its selection(). Throws std::out_of_range for an
    /// unknown application and std::invalid_argument for a choice the menu refuses, and passes
    /// the hook's exceptions on; the host and `menu` stay as they were then.
    void refresh(std::size_t application, LaunchMenu &menu);
    /// The running session, or null in the menu. Owned by the host.
    Session *session() const { return session_.get(); }
    /// Application and configuration of the running session; std::nullopt in the menu.
    std::optional<LaunchSelection> selection() const { return selection_; }
    /// Advances the running session. Its first advance after start() gets zero elapsed time
    /// and empty input, so the click that started it is not replayed. No-op in the menu.
    void advance(double elapsed, const Input &input, Camera2D &camera);
    /// One frame of the running session: advances it as advance() does, then serves its
    /// Session::request(). `menu` destroys the session, so it never coexists with the next
    /// one, and refreshes the application that ran (refresh()); `configurations` does the same
    /// and opens `menu` on the configuration page of that application
    /// (LaunchMenu::show_configurations), on the configuration that ran, or the last one when the
    /// refresh left fewer. `menu` must be a menu of this host's choices(); `exit` is left to the
    /// caller. Returns what that left behind.
    /// In the menu it does nothing and returns SessionStep::menu.
    SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);
    /// One menu frame of the preview of `card`, the selection the highlighted card starts
    /// (LaunchMenu::overlay_selection()), in the window of `camera`. A new card releases the
    /// preview of the last one and creates its own through the registration's
    /// ApplicationRegistration::preview, or `create` without one, on a copy of `camera` whose
    /// viewport is the largest 16:9 rectangle in the window, the shape of the overlay's picture
    /// slot, and that viewport follows the window as it changes size; that frame it does not
    /// advance. The same card advances it, by zero time the first time and by `elapsed` after,
    /// always without input; its requests are ignored. std::nullopt releases it. A factory that
    /// returns null or throws a std::exception leaves no preview for that card, which keeps its
    /// still and is not asked again while it stays highlighted. Throws std::out_of_range for an
    /// unknown application or configuration. No-op while a session runs.
    void preview(std::optional<LaunchSelection> card, double elapsed, const Camera2D &camera);
    /// The preview, null while none plays: no card, a card that opted out, or a session running.
    Session *preview_session() const { return preview_.get(); }
    /// The card the preview belongs to, also one that opted out; std::nullopt while none.
    std::optional<LaunchSelection> preview_selection() const { return preview_selection_; }
    /// Whether the preview has a frame to show: it was advanced at least once. Until then the
    /// overlay shows the card's still.
    bool preview_ready() const { return preview_ && preview_frames_ > 0; }
    /// Draws the preview's frame (Session::render()) into `picture` (logical window pixels) of
    /// the frame `runtime` is drawing (Runtime::draw_into()), in its application's theme when it
    /// registered one; does nothing unless preview_ready() and `picture` has an area. For
    /// LaunchMenu::draw()'s `picture`.
    void draw_preview(Runtime &runtime, ui::Rect picture);
    /// Releases the preview, if any.
    void release_preview();

  private:
    std::vector<ApplicationRegistration> applications_;
    std::unique_ptr<Session> session_;
    std::optional<LaunchSelection> selection_;
    bool fresh_{};
    std::unique_ptr<Session> preview_;
    std::optional<LaunchSelection> preview_selection_;
    Camera2D preview_camera_;
    /// How often the preview was advanced since it was created.
    std::size_t preview_frames_{};
};
/// Keys the standard launcher loop handles itself; sessions receive all other input.
struct LauncherBindings {
    /// Whether UiAction::menu (M by default) returns from a running session to the menu.
    /// false leaves leaving to the session's own requests, SessionRequest::menu and
    /// SessionRequest::configurations.
    bool menu_action = true;
    /// Whether Escape closes the window while the menu shows. During a run,
    /// Session::close_on_escape() decides instead.
    bool escape_closes_menu = true;
};
/// Standard menu/session event loop.
///
/// After every advance it reads Session::request(): `menu` destroys the session and draws
/// the menu in the same frame, `configurations` does the same on the configuration page of
/// the application that ran (LaunchMenu::show_configurations), and `exit` ends the loop
/// without rendering. An application with ApplicationRegistration::refresh gets its choice
/// anew (SessionHost::refresh()) when a session of it returns to the menu, by its request or
/// the menu key, and when its card opens its configuration page, before that frame draws.
/// `bindings` adds the menu key and the Escape policy. Factories own application
/// configuration. Zero frame limit means unlimited; returns the frames presented. Throws
/// std::invalid_argument for a negative frame limit; factory and refresh exceptions propagate.
///
/// While the menu shows, the overlay of a card that starts a configuration plays that
/// configuration's preview (SessionHost::preview()), stepped with the menu's frames and drawn into
/// the overlay's picture slot; the card's still shows until its first frame.
///
/// The menu plays the UI kit's sounds (sounds::ui) on the Runtime's Audio while the
/// application's SoundSettings, given to Audio::apply(), have UI sounds on (SoundSettings::ui,
/// on by default); they also decide how loud it sounds. A card that starts a session plays
/// sounds::ui::start(), another click the menu takes (LaunchMenu::took_click()) plays
/// sounds::ui::click(), and an overlay that grows over a new card (the pointer or the focus
/// reaching it) plays sounds::ui::hover(); one sound a frame, in that order. Clicks inside a
/// running session are the session's own to sound.
///
/// `initial` starts that session immediately instead of showing the menu. The loop also
/// ends when the window closes or EXIT is clicked in the menu. In a browser (Emscripten) it
/// never returns: the browser calls each frame, and the code after it does not run
/// (detail::run_frames). There an exception from a frame (a factory called from the menu, a
/// session's advance or render) cannot reach the caller: it ends the page, which shows the
/// shell's error line. Only the `initial` factory's, thrown before the first frame, propagates.
int run_launcher(Runtime &runtime, std::vector<ApplicationRegistration> applications,
                 std::optional<LaunchSelection> initial = std::nullopt, int frame_limit = 0,
                 LauncherBindings bindings = {});
} // namespace kinetra
