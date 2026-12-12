#pragma once

#include <functional>
#include <kinetra/runtime/session.h>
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
/// A row of an application's configuration page when the application arranges its
/// configurations in pages (LaunchChoice::entries). The row does one of three things: it starts
/// `configuration`, it opens a page of its own `entries`, or it only informs, with `text`.
struct LaunchEntry {
    /// Row label. Empty takes the name of `configuration`; required for a row that starts none.
    std::string name{};
    /// Index into LaunchChoice::configurations that the row starts; std::nullopt for a row that
    /// opens a page or only informs.
    std::optional<std::size_t> configuration{};
    /// The rows of the page the row opens, in order; empty for a row that starts or informs.
    std::vector<LaunchEntry> entries{};
    /// Text of the row's preview card, the panel beside the page while the row is highlighted,
    /// under the row's name and wrapped to the card; a line break starts a new line. Required for
    /// a row that only informs, which confirming leaves highlighted.
    std::string text{};
    /// Picture on the row's preview card, the panel beside the page, below its `text`, fitted into
    /// what the text leaves of the card. The panel shows on a page when one of its rows has a text
    /// or a picture.
    std::shared_ptr<const RgbaImage> preview{};
};
/// The three sections an application's configuration page can hold, the same in every
/// application: learn what the engine shows, play with it, build something of your own.
enum class LaunchSectionKind { learn, play, build };
/// The row label of `kind` on the configuration page: LEARN, PLAY or BUILD.
std::string_view section_name(LaunchSectionKind kind);
/// One section of an application's configuration page (LaunchChoice::sections): a row that
/// opens a page of `entries`.
struct LaunchSection {
    LaunchSectionKind kind{};
    /// The rows of the section's page, as LaunchChoice::entries; empty hides the section.
    std::vector<LaunchEntry> entries{};
    /// Text of the section row's preview card, as LaunchEntry::text: where the section leads.
    std::string text{};
};
/// One application entry of the launcher menu.
struct LaunchChoice {
    /// Row label; must not be empty.
    std::string name;
    /// Text for the main menu's preview panel. Wraps to four lines when previews are enabled.
    std::string description;
    /// Names of the variants shown on the second menu page; empty skips that page. The
    /// names mean nothing to the engine: the application factory interprets the index.
    std::vector<std::string> configurations;
    /// Index into `configurations` selected first; zero when there are none.
    std::size_t default_configuration{};
    /// Optional still shown when this application is highlighted. One image enables
    /// the preview panel for the whole application list.
    std::shared_ptr<const RgbaImage> preview{};
    /// The rows of the configuration page when the configurations are arranged in pages, such
    /// as a folder of habitats beside a page that only informs; empty lists `configurations`
    /// as the page's rows. Needs configurations. A configuration need not have a row: a host
    /// can still start it, and show_configurations() then opens the first page.
    std::vector<LaunchEntry> entries{};
    /// The configuration page as sections: each section with entries is a row, in the order
    /// LEARN, PLAY, BUILD, that opens a page of its entries; a section without entries is not
    /// shown. Each kind at most once, in that order. Needs configurations and excludes `entries`;
    /// with no section that has entries, the page is as without sections.
    std::vector<LaunchSection> sections{};
    /// The application's own color on its row of the main list: a stripe at the row's left, its
    /// name and the lit row's edge, so each application reads as itself in the launcher's look. std::nullopt
    /// draws the row in the launcher's theme alone. SessionHost::choices() takes it from the registration's
    /// theme (its accent) when it is not set here.
    std::optional<Color> accent{};
};
/// Application and configuration index picked in the menu.
struct LaunchSelection {
    std::size_t application{}, configuration{};
};
/// Shared logical-pixel geometry for both rendering and picking.
///
/// The list is 300 panel pixels wide, with a heading, up to page_size rows of 40 pixels,
/// and a footer. It is centered with its preview panel when present. Scale is at most 2x.
struct MenuLayout {
    /// Top-left corner of the panel in logical window pixels.
    Vec2 origin;
    /// Screen pixels per panel pixel.
    float scale;
    /// Layout for `rows` rows in a viewport of logical window pixels. Throws
    /// std::invalid_argument for a nonfinite or nonpositive viewport.
    explicit MenuLayout(Vec2 viewport, std::size_t rows = 3);
    /// Center of visible row `index` (0 = top of the page) in window pixels.
    Vec2 row_center(std::size_t index) const;
    /// Whether `point` (window pixels) hits visible row `index`.
    bool contains(std::size_t index, Vec2 point) const;
    /// Rows per page.
    static constexpr std::size_t page_size = 6;
    /// Rows on screen: the row count, at most page_size.
    std::size_t visible_rows;
    /// Top-left of the optional preview panel in logical window pixels.
    std::optional<Vec2> preview_origin;
    /// Center of the footer button at panel x-coordinate `x`, in window pixels. There is no
    /// default: a button's place depends on the page (EXIT moves when LAUNCHER shows), so
    /// callers take `x` from LaunchMenu::footer_x() for the current page.
    Vec2 footer_center(float x) const;
    /// Whether `point` (window pixels) hits the footer button at panel x-coordinate `x`:
    /// within footer_half_width of its center across, 14 panel pixels up or down.
    bool footer_contains(Vec2 point, float x) const;
    /// The footer's band in window pixels: the panel's width, and every button's clickable
    /// height. LaunchMenu keeps its error panel off it when the message fits above it.
    Aabb footer_bounds() const;
    /// Half the clickable width of a footer button in panel pixels. Four buttons, 75 apart,
    /// leave a gap between their zones.
    static constexpr float footer_half_width = 36;

  private:
    friend class LaunchMenu;
    MenuLayout(Vec2 viewport, std::size_t rows, bool with_preview);
};
/// Which pages of a LaunchMenu show a LAUNCHER button in the footer, and what it does.
enum class LauncherButton {
    /// Only the configuration page, where a click returns to the application list as M
    /// does. The launcher's own menu.
    configuration_page,
    /// Every page, where a click only sets LaunchMenu::launcher_requested(). For a menu that
    /// a session shows inside itself and leaves through its own request, such as a catalog
    /// of resources.
    every_page,
};
/// A button of a LaunchMenu's footer.
enum class FooterButton { previous, launcher, exit, next };
/// Value-owned registration metadata; configuration names have no engine semantics.
///
/// The application list and, for an application with configurations, its configuration page:
/// the list of its configurations, or the rows of its LaunchChoice::entries, where a row can
/// open a page of its own and so on. Up/Down, the pointer and Enter/Space or a click select;
/// M returns a page, to the page above or from the configuration page to the list, and so does
/// the footer's LAUNCHER button in the default LauncherButton::configuration_page menu: it reads
/// LAUNCHER on the configuration page and BACK on a page below it. A
/// LauncherButton::every_page menu only reports it. Each application remembers its last
/// configuration, and the rows it went through to reach it.
///
/// The footer holds EXIT, LAUNCHER where the LauncherButton puts it, and PREVIOUS and NEXT
/// when the list has more than one page: leaving on the left, paging on the right. Without
/// LAUNCHER, EXIT stands alone at panel x 150, or with paging at 50 before PREVIOUS (150) and
/// NEXT (250); with LAUNCHER at 100
/// (LAUNCHER) and 200 (EXIT), or with paging at 37.5, 112.5, 187.5 and 262.5 in the order
/// LAUNCHER, EXIT, PREVIOUS, NEXT. A list of more than one page shows PAGE n/m on the line
/// under the heading, at its right.
class LaunchMenu {
  public:
    /// Throws std::invalid_argument for an empty list, an empty name, a default configuration
    /// out of range, or entries that are not valid: on an application without configurations,
    /// a row that both starts and opens a page, an empty page, a configuration out of range, or
    /// a row that neither starts nor opens nor has a text; or sections that are not valid: a kind
    /// twice or out of order, on an application without configurations or beside entries, or with
    /// entries that are not valid.
    explicit LaunchMenu(std::vector<LaunchChoice> choices, std::string heading = "KINETRA LAUNCHER",
                        LauncherButton launcher = LauncherButton::configuration_page);
    /// Applies one frame of input; `viewport` in logical window pixels. Returns the
    /// selection when the user confirms a final row, std::nullopt otherwise. A non-empty
    /// `error` is the one draw() shows, so pass the same one to both: its panel takes the
    /// pointer first, so the menu below it neither highlights nor clicks, and a click on its
    /// close button sets error_closed(). The wheel over the panel scrolls a message that does
    /// not fit; a new message starts at its first line. Keys still reach the menu, and the panel
    /// appearing or going away does not count as a pointer move.
    std::optional<LaunchSelection> update(const Input &input, Vec2 viewport, std::string_view error = {});
    /// Highlighted row index within the current page's list.
    std::size_t selected() const;
    /// True once EXIT was clicked; never reset.
    bool exit_requested() const { return exit_requested_; }
    /// True when the last update() clicked the close button of the error panel; the caller
    /// then removes its message.
    bool error_closed() const { return error_closed_; }
    /// True when the last update() took a click: on a row, on a footer button or on the error
    /// panel's close button. A click beside them or on the panel's text, and a key, do not count.
    /// For the owner's click sound: run_launcher() plays sounds::click() on it.
    bool took_click() const { return took_click_; }
    /// Where the error panel's scroll stands, in lines from the message's start: the wheel moves
    /// it in fractions, and the panel shows from its whole part. Zero for a new message.
    double error_first_line() const { return error_first_line_; }
    /// True once LAUNCHER was clicked in a LauncherButton::every_page menu; never reset. The
    /// owner leaves the menu for the launcher, as it does for exit_requested().
    bool launcher_requested() const { return launcher_requested_; }
    /// Panel x-coordinate of `button` on the current page, for MenuLayout::footer_center();
    /// std::nullopt when the page does not show it.
    std::optional<float> footer_x(FooterButton button) const;
    /// Whether a configuration page, or a page below it, is showing.
    bool configuring() const { return depth_ > 0; }
    /// How many pages down the menu shows: 0 for the application list, 1 for the configuration
    /// page, 2 for a page that a row of it opened, and so on.
    std::size_t depth() const { return depth_; }
    /// Shows the configuration page of `selection.application` with
    /// `selection.configuration` selected, as a host does when a session asks for
    /// SessionRequest::configurations: for an application with entries, the page whose row
    /// starts it, or the first page when no row does. For an application without
    /// configurations it shows the application list with that application selected. The next update() takes
    /// the pointer as resting where it finds it, so a pointer that the session left over another row does not
    /// replace the selection until it moves. Throws std::out_of_range for an unknown application or
    /// configuration, and changes nothing then.
    void show_configurations(LaunchSelection selection);
    /// Configuration currently chosen for the highlighted application.
    std::size_t configuration() const { return configurations_[application_]; }
    /// Number of rows in the current list.
    std::size_t row_count() const;
    /// Label of `row` in the current list; throws std::out_of_range for an invalid row.
    /// The view stays valid as long as the menu.
    std::string_view row_name(std::size_t row) const;
    /// Text of `row` in the current list (LaunchEntry::text), empty for a row without one and on
    /// the application list; throws std::out_of_range for an invalid row. Valid as long as the
    /// menu.
    std::string_view row_text(std::size_t row) const;
    /// What the page shows under the heading: SELECT CONFIGURATION on the configuration page,
    /// the name of the row that opened a page below it, and nothing on the application list.
    std::string_view page_title() const;
    /// Description of the highlighted application; valid as long as the menu.
    std::string_view description() const;
    /// Layout of the current page in logical window pixels, shared by drawing and picking.
    MenuLayout layout(Vec2 viewport) const;
    /// Draws a whole frame (begin() to end()) showing the menu, and over it a non-empty
    /// `error` in an error panel (error_panel::draw()) at the bottom, keeping clear of the
    /// footer when the message fits above it: the HUD error style, as high as the message needs
    /// up to the whole window and scrolled beyond that, with a close button. Pass the same `error` to
    /// update(), which gives the panel the pointer and its close button; without it the panel lets clicks
    /// through.
    void draw(Runtime &runtime, std::string_view error = {}) const;

  private:
    std::vector<LaunchChoice> choices_;
    std::string heading_;
    std::vector<std::size_t> configurations_;
    /// Per application, the highlighted row of each page from the configuration page down: the
    /// last is the row highlighted on the deepest page that was open, and the earlier ones the
    /// rows that opened the pages below. An application without entries has one, the
    /// configuration.
    std::vector<std::vector<std::size_t>> paths_;
    LauncherButton launcher_;
    std::size_t application_{}, depth_{};
    bool exit_requested_{}, launcher_requested_{}, error_closed_{}, took_click_{};
    bool has_previews_{};
    Vec2 pointer_{-1, -1};
    /// The pointer as the window reports it. pointer_ is the menu's view of it, off the window
    /// while the error panel holds it, so only this one tells whether the pointer moved.
    Vec2 real_pointer_{-1, -1};
    /// The error update() last saw, and the first of its lines the panel shows.
    std::string error_text_;
    double error_first_line_{};
    /// Set by show_configurations: the next update() records the pointer without hovering.
    bool settle_pointer_{};

    /// The rows of the page at `depth_` (at least 1) of the highlighted application: its entries,
    /// or those of the rows its path opened; empty for an application without entries.
    const std::vector<LaunchEntry> &page_entries() const;
    /// Whether a row of the current page has a text or a picture, which shows the preview card.
    bool page_has_text() const;
    /// Highlights `row` of the current page: an application row, or a row of a page whose
    /// deeper path it drops when it is another row; a row that starts remembers its configuration.
    void highlight(std::size_t row);
};
/// An application the launcher can start.
struct ApplicationRegistration {
    /// Menu entry and configuration names.
    LaunchChoice choice;
    /// Creates the session for a configuration index; may move or zoom the camera it is
    /// given. Must not return null. Exceptions propagate to the caller of start().
    std::function<std::unique_ptr<Session>(Camera2D &, std::size_t)> create;
    /// The look the application draws in: run_launcher() makes it the Runtime's theme
    /// (Runtime::set_theme()) when the application starts, and gives the launcher's own back
    /// when it returns to the menu and when run_launcher() ends. std::nullopt (the default) keeps the
    /// launcher's look.
    std::optional<ui::Theme> theme{};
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
/// Owns at most one session. run_launcher() starts sessions only from the menu, after the
/// previous one was destroyed, so two sessions never exist at the same time there.
class SessionHost {
  public:
    /// Throws std::invalid_argument for invalid choices (see LaunchMenu) or a missing factory.
    explicit SessionHost(std::vector<ApplicationRegistration> applications);
    /// Copies of the registered menu entries, in registration order.
    std::vector<LaunchChoice> choices() const;
    /// Creates the selected session on a copy of `camera`, then replaces the current session
    /// and camera. Throws std::out_of_range for an unknown application or configuration,
    /// std::runtime_error when the factory returns null, and passes factory exceptions on;
    /// in all these cases nothing changes.
    void start(LaunchSelection selection, Camera2D &camera);
    /// Destroys the current session, if any.
    void return_to_menu();
    /// The running session, or null in the menu. Owned by the host.
    Session *session() const { return session_.get(); }
    /// Application and configuration of the running session; std::nullopt in the menu.
    std::optional<LaunchSelection> selection() const { return selection_; }
    /// Advances the running session. Its first advance after start() gets zero elapsed time
    /// and empty input, so the click that started it is not replayed. No-op in the menu.
    void advance(double elapsed, const Input &input, Camera2D &camera);
    /// One frame of the running session: advances it as advance() does, then serves its
    /// Session::request(). `menu` destroys the session, so it never coexists with the next
    /// one; `configurations` does the same and opens `menu` on the configuration page of
    /// the application that ran (LaunchMenu::show_configurations), which must be a menu of
    /// this host's choices(); `exit` is left to the caller. Returns what that left behind.
    /// In the menu it does nothing and returns SessionStep::menu.
    SessionStep step(double elapsed, const Input &input, Camera2D &camera, LaunchMenu &menu);

  private:
    std::vector<ApplicationRegistration> applications_;
    std::unique_ptr<Session> session_;
    std::optional<LaunchSelection> selection_;
    bool fresh_{};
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
/// without rendering. `bindings` adds the menu key and the Escape policy. Factories own
/// application configuration. Zero frame limit means unlimited; returns the frames
/// presented. Throws std::invalid_argument for a negative frame limit; factory exceptions
/// propagate.
///
/// A click the menu takes (LaunchMenu::took_click()) plays sounds::click() on the Runtime's
/// Audio, so the application's SoundSettings, given to Audio::apply(), decide whether and how
/// loud it sounds. Clicks inside a running session are the session's own to sound.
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
