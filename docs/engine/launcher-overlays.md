# Launcher, sessions and overlays

Contracts of the optional application shell: sessions and their requests, the launcher loop, and the screen-space overlays (settings, debug menu, help and text). Kinetra owns the layout, drawing and input capture of these pieces; applications supply rows, actions and content. [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab) registers the concrete applications; the README's [shared UI](../../README.md#shared-ui) shows them in use.

## Table of contents

- [Sessions and requests](#sessions-and-requests)
- [Launcher](#launcher)
- [Settings overlay](#settings-overlay)
- [Debug menu, help and text](#debug-menu-help-and-text)
- [Agent inspector](#agent-inspector)
- [HUD text and errors](#hud-text-and-errors)
- [Presentation helpers](#presentation-helpers)
- [Tests](#tests)

[Project overview](../../README.md) · [Documentation index](../README.md)

## Sessions and requests

A [Session](../../include/kinetra/runtime/session.h) is the application behind a window: `advance`, `render` and `title`. After every advance the host reads `request()` ([ADR 0014](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0014-session-navigation-requests)):

| `SessionRequest` | `run_session` (direct launch) | `run_launcher` |
| --- | --- | --- |
| `none` | Render and continue | Render and continue |
| `menu` | End the run without rendering; there is no menu | Destroy the session and draw the menu in the same frame |
| `configurations` | End the run without rendering, as `menu` | As `menu`, on the configuration page of the application that ran, with its configuration selected; the application list for an application without configurations |
| `exit` | End the run without rendering | End the loop without rendering |

A request is state, not an event: it stays set until the host acts on it, once, and a `menu` or `configurations` request destroys the session, so a session does not reset a request it passes on. `configurations` lets a session offer a way back to its own choice of variant, as Kinetra-Lab's Demo does from its settings panel, without knowing the menu. A session whose choice of variant is a screen of its own, such as Kinetra-Lab's i4sim, serves the settings panel's `configurations` itself and clears it with `SettingsOverlay::clear_request()` instead of returning it. `close_on_escape()` decides whether Escape closes the window while the session runs; sessions with their own exit action return false.

## Launcher

[`kinetra/runtime/launcher.h`](../../include/kinetra/runtime/launcher.h) is the `Kinetra::Launcher` target, built with `KINETRA_BUILD_RUNTIME`. It publicly links Runtime. Consumers may use it or call `run_session` directly.

- **`LaunchMenu`** draws the centered KINETRA LAUNCHER menu: up to six entries per page, Previous and Next buttons that wrap, arrow keys that reveal the selected page, and pointer hover that preselects without confirming. An application with configurations asks for one before launching. `show_configurations(selection)` opens that page with a given configuration selected, which `run_launcher` uses for a `configurations` request; a pointer that the session left over another row keeps that selection until it moves. The configuration page has a LAUNCHER button that returns to the application list, as the M key does. Exit sets `LaunchMenu::exit_requested()`, which custom loops must consume. An optional heading and error message let applications reuse the menu for their own resource selection: `draw(runtime, error)` shows a non-empty error in the [error panel](#hud-text-and-errors) over the menu, `update(input, viewport, error)` gives that panel the pointer first, and `error_closed()` reports a click on its close button, after which the application removes its message. Pass the same error to both: a panel that only `draw()` knows lets clicks through. The panel keeps clear of the footer (`MenuLayout::footer_bounds()`) when the message fits above it, so EXIT and LAUNCHER stay clickable; the wheel over the panel scrolls a message longer than the window, and a new message starts at its first line. The panel coming or going does not count as a pointer move. A nested menu passes `LauncherButton::every_page`, which shows LAUNCHER on every page and only sets `launcher_requested()`, for the owner to leave through its own request.
- **Pages.** An application can arrange its configurations in pages with `LaunchChoice::entries`: each `LaunchEntry` row starts a configuration, opens a page of its own rows, or only informs with a `text`. A page with a text or a `preview` picture on one of its rows shows the preview card beside the list (the kit's `ui::card`): the highlighted row's name and text, and its picture below the text in what the text leaves of the card; confirming a row that only informs keeps it highlighted. M and the footer's button go up one page, the button reads LAUNCHER on the configuration page and BACK below it, and the line under the heading names the row that opened the page. `LaunchMenu::depth()` says how deep the menu is. Each application remembers the rows that led to its last configuration, and `show_configurations` opens the page whose row starts the configuration. Kinetra-Lab's Evo has HABITATS and SCHOOLS pages beside OPEN WORLD ([Kinetra-Lab#577](https://github.com/SMB-M87/Kinetra-Lab/issues/577)).
- **Sections.** `LaunchChoice::sections` gives every application the same configuration page: up to three `LaunchSection`s, LEARN, PLAY and BUILD in that order, each a row that opens a page of its `entries`, which work as the rows of `LaunchChoice::entries` do; its `text` fills the section row's preview card, as `LaunchEntry::text` does, to say where the section leads. A section without entries is not shown, so an application leaves BUILD empty until it has an editor; with no section that has entries, the page lists the configurations as before. Sections exclude `entries` ([Kinetra-Lab#701](https://github.com/SMB-M87/Kinetra-Lab/issues/701)).

```mermaid
flowchart LR
    List[Application list] -->|EVO| Page[Configuration page]
    Page -->|HABITATS| Habitats[Page of habitats: rows that start]
    Page -->|SCHOOLS| Schools[Page of schools: rows that inform, with a preview card]
    Page -->|OPEN WORLD| Start((start))
    Habitats --> Start
```

*Takeaway:* a page is a list like the others; only a row that starts leaves the menu, so a host still receives an application and a configuration index.

- **Footer.** EXIT, LAUNCHER where the menu shows it, and PREVIOUS and NEXT when the list has more than one page: the buttons that leave on the left, the two that turn a page together on the right, so BACK never stands between them ([Kinetra-Lab#753](https://github.com/SMB-M87/Kinetra-Lab/issues/753)). Without LAUNCHER, EXIT stands alone at panel x 150, or with paging at 50 before PREVIOUS (150) and NEXT (250); with it at 100 (LAUNCHER) and 200 (EXIT), or with paging at 37.5, 112.5, 187.5 and 262.5 in the order LAUNCHER, EXIT, PREVIOUS, NEXT. A list of more than one page shows PAGE n/m at the right of the line under the heading. Each is clickable `MenuLayout::footer_half_width` (36) panel pixels either side of its center. `LaunchMenu::footer_x(button)` gives a button's x on the current page, for `MenuLayout::footer_center(x)`, which has no default because a button's place depends on the page.
- **Previews.** Supply an immutable `RgbaImage` in at least one `LaunchChoice::preview` to enable the preview panel on the application list. It shows the highlighted application's image and up to four lines of its description. The panel sits beside the list in landscape windows and below it in portrait windows. Configuration pages use the centered list unless a row of the page has a text. Use `LaunchMenu::layout(viewport)` to position scripted clicks on the current page.
- **`SessionHost`** owns one session and remembers its `selection()`. A factory that throws leaves the current session and camera untouched. The first advance after a transition gets zero elapsed time and empty input, so the selecting click and the construction time never reach the new session.
  `SessionHost::step()` is one frame of the running session: it advances the session and serves its request, and returns a `SessionStep` (`running`, `menu` or `exit`). `menu` and `configurations` destroy the session, the latter on that application's page of the `LaunchMenu` it is given; `exit` is left to the caller. A loop of its own, such as a tool that records frames, calls it and so serves the requests as `run_launcher` does.
- **`run_launcher`** is the standard loop over a `SessionHost` and a `LaunchMenu`:

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Menu
    Menu --> Running: selection, factory succeeds
    Running --> Menu: request() == menu, or UiAction::menu if bound
    Running --> Menu: request() == configurations, on that application's page
    Running --> Shutdown: request() == exit, window closed, or Escape if close_on_escape()
    Menu --> Shutdown: Exit button, window closed, or Escape if escape_closes_menu
    Shutdown --> [*]
```

*Takeaway:* a session leaves through its own request; the two keys the loop handles itself are configurable.

`LauncherBindings` holds those switches: `menu_action` (true by default: `UiAction::menu`, M by default, returns to the menu; false leaves returning to the session's own `menu` and `configurations` requests) and `escape_closes_menu` (true by default). During a run, Escape follows `Session::close_on_escape()`. Kinetra-Lab passes `{false, false}`, so only its sessions' own requests and the window's close button leave a run.

An `ApplicationRegistration` may carry a `theme`, the look the application draws in. `run_launcher` makes it the Runtime's theme (`Runtime::set_theme()`) when that application starts, and gives the launcher's own back (the theme the Runtime had when the loop began) when it returns to the menu and when the loop ends, an exception included. It sets the theme on transitions only, so a session may change it while it runs, for calm mode for example. Without a `theme` the application draws in the launcher's. The launcher's menu draws in the theme the Runtime holds (`ui::overlay_theme()`): its rows, preview panel and footer take their colors from it. On the application list, an application's row carries its own color, `LaunchChoice::accent`: a stripe at the row's left, the name, and the lit row's edge. `SessionHost::choices()` fills it from the registration's `theme` (its accent) when the choice names none, so each application reads as itself in the launcher's look ([SMB-M87/Kinetra-Lab#482](https://github.com/SMB-M87/Kinetra-Lab/issues/482)).

The window title names what is on screen, nothing more: `launcher_window_title` ("Launcher") while the menu is open, and `Session::title()`, the application's name, while a session runs. The loop sets it on the first frame and on every transition, and otherwise refreshes it every 500 ms. Status such as pause state or counters belongs in the window, where the application draws it.

## Settings overlay

[`SettingsOverlay`](../../include/kinetra/runtime/settings_view.h) is a modal settings panel ([ADR 0013](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0013-settings-overlay-in-kinetra)). Applications supply rows in display order:

| Row | Shows | On click |
| --- | --- | --- |
| `ZoomRow` | ZOOM with a `[-]` and a `[+]` button | Zooms by one `zoom_factor` step (1.1), clamped to the limits the row's function returns at that moment |
| `ToggleRow` | A check box and the label | Flips the borrowed flag |
| `HelpSection` | An arrow and the label, and its lines while expanded | Expands or collapses; each section keeps its own state and starts collapsed |

`calm_mode_row(settings)` is the `ToggleRow` of calm mode, CALM MODE over `Accessibility::calm` ([accessibility.h](../../include/kinetra/view/accessibility.h)), the same in every application. The application keeps its `Accessibility` for the whole run, so the choice holds across sessions, and draws with `ui::theme_for(settings)`, which it passes to `Runtime::set_theme()` so that Kinetra's overlays follow it too: under calm mode the theme's `Motion` has no shake, no flashes and transitions that end at once, and screen shake, flashes and transitions read it ([SMB-M87/Kinetra-Lab#501](https://github.com/SMB-M87/Kinetra-Lab/issues/501)).

`sound_row(settings)` is the `ToggleRow` of sound, SOUND over `SoundSettings::on` ([sound.h](../../include/kinetra/runtime/sound.h)), the same in every application; the application keeps its `SoundSettings` for the run and hands it to `Runtime::audio().apply()` after a change ([sound](runtime.md#sound)).

Kinetra supplies the rest:
- the title bar: SETTINGS and the `CTRL` hint;
- the closed-state toolbar: SETTINGS at screen pixels `x 0–64`, and DEBUG at `64–112` while the borrowed debug flag is true, both at `y 0–24`. DEBUG is lit while the debug menu shows;
- the action row: the leave button, RESUME and EXIT.

The leave button is the overlay's `LeaveAction`: LAUNCHER with `menu` by default, or the application's own choice of variant with `configurations`, such as Kinetra-Lab's SCENARIOS, DIFFICULTY and BLUEPRINTS. Its label is at most 68 font pixels wide (`text_width`), about ten capitals, and the constructor throws `std::invalid_argument` for an empty or wider label and for any other request. A click on it sets `request()` to its request and closes the panel; EXIT sets `exit`, and RESUME closes the panel. A session returns the overlay's request from its own `request()`, or serves a `configurations` request itself and calls `clear_request()`.

**Input.** A session calls `update()` and then `update_debug()` every frame.

| Input | Effect |
| --- | --- |
| SETTINGS button | Opens the panel |
| Ctrl | Opens or closes the panel when the key is released, unless Shift was down while it was held or the window lost focus (`Input::focus_lost`). A press whose key is not held, as scripted input sends it, acts at once |
| Shift+Ctrl (`debug_chord`) | On the frame the second key goes down, in either order: sets the borrowed debug flag and shows the debug menu, or hides a showing menu. Nothing while the panel is open |
| DEBUG button | Shows or hides the debug menu |

The closed overlay draws its buttons on a toolbar row at the top-left corner of the window, in logical window pixels: SETTINGS from x 0 to `SettingsOverlay::settings_button_right` (64), DEBUG from there to `debug_button_right` (112), both `toolbar_height` (24) high and drawn `toolbar_inset` (3) inside their cells. These constants are public so an application can put its own buttons on the same row, right of `debug_button_right`.

`update()` returns true while the panel captures input: whenever it is open, including the frame of the click that closes it. Sessions then ignore gameplay input. `update_debug()` places the `DebugMenu` at screen pixels `(8, 32)` (`SettingsOverlay::debug_menu_origin`), below the toolbar, and returns true while the pointer is on the menu or its button. It hides the menu and captures nothing while the panel is open or the debug flag is false, so a session needs no conditions around it. An overlay without a debug flag has no debug menu.

**Layout.** All positions are logical panel pixels and are shared by picking and drawing:

| Element | Position |
| --- | --- |
| Panel | 208 wide, centered; scale `min(2, viewport.x / 228, viewport.y / 315)`, so expanding a section never rescales it |
| Title bar | 22 high |
| Rows | `row_y()` is the top edge of a row's text: the first at 33, then every 18 |
| Help sections | 4 below where the next row would be; a collapsed section takes 18 |
| Expanded help lines | every 12, the first 18 below their heading; the next row follows 4 below the last line |
| Action row | `actions_y()`: 12 below where the next row would be; the panel ends 22 below it |
| Buttons | The leave button (72 wide), RESUME and EXIT around `leave_x`, `resume_x` and `exit_x`; the zoom buttons around `zoom_out_x` and `zoom_in_x` |
| Click band | across the whole panel, from 5 above to 13 below a row's `y` |

Zoom and toggle rows must come before help sections; the constructor throws `std::invalid_argument` otherwise, and for a toggle without a flag or a zoom row without limits. `row_y()`, `actions_y()`, `half_extent()`, `expanded()` and the button centers expose the layout for tests and for callers that click or place things by it. A test or a tool reaches the screen through the panel itself, never through a copy of its layout: `row_point(viewport, row)` is where a click acts on a row (on its label, in the middle of its band; on a zoom row that is beside the buttons), `row_point(viewport, row, x)` the same height at panel x `x`, such as `zoom_in_x`, and `screen_point(viewport, point)` any panel point, such as `{resume_x, actions_y() + 3}`. `update()` and `draw()` map through the same function, so the point is what the panel draws and picks, and it follows the panel as help sections open and close.

## Debug menu, help and text

- **Debug entries.** [`kinetra/view/debug_menu.h`](../../include/kinetra/view/debug_menu.h) describes a menu as plain data, without `Runtime`, so an application's logic layer builds and tests its menu headless.

  | Piece | Role |
  | --- | --- |
  | `DebugEntry` | One row: `label`, `kind`, `action`, `active`, `value`, `decrease` / `increase`, `set`, `depth`, `swatch`, `rule_above` |
  | `DebugEntryKind` | `button` (a command), `check` (on or off), `choice` (one value of a list), `group` (a heading that opens rows) |
  | `DebugFolds` | Keeps one section and one list open and makes their heading rows; a list closes with its section. `choices()` appends a whole list: its heading and, while it is open, one `choice` row per value |
  | `DebugChoices<Value>` | What `DebugFolds::choices()` takes: a setting's `label`, its `values`, and the functions `name`, `current` and `choose`; a click on a value passes it to `choose` and closes the list |
  | `debug_check`, `debug_number`, `debug_count` | Rows over a borrowed `bool`, `float` or `int`; a number steps by an amount or a factor within limits, rounded to four decimals so a step up and down returns to the same value |
  | `debug_number_text` | Three significant digits, short enough to end before the buttons |
  | `DebugSetter<Settings>` | Rows over a settings value that its owner hands out as a copy (`get`) and takes back whole (`set`), such as settings a simulation validates before it applies them. `check(label, &Settings::flag)` flips a member; `number(label, text, decrease, increase)` shows a text of the value and applies the caller's edits, which keep their own limits and steps; `change(edit)` applies any edit the same way, for a choice list's `choose`. A click reads the value, changes the copy and passes it to `set`; what `set` does with a value it rejects is the owner's, and an exception from it reaches the caller. The rows hold copies of `get` and `set`, so the setter may be a temporary of one menu build |

  Rows are rebuilt for every update and every draw, because open sections, open lists and current settings decide which rows exist. The functions in a row borrow the object that made it. A row over a borrowed `bool` or `float` writes it directly; a row through a `DebugSetter` lets the owner validate first, which is what Kinetra-Lab's i4sim does with its motion settings.
- **Layer sets.** [`kinetra/view/layer_set.h`](../../include/kinetra/view/layer_set.h) keeps which debug layers an application has on as one value, `LayerSet<Layer, Count, Parent>`, over the application's own enum of `Count` layers with the values 0 to `Count` - 1. The application holds one set: its debug menu changes it and its drawing code reads it, so no flag is copied from a panel to a view per frame. Which layers exist, their labels, their colors and which start selected stay the application's; a starting set is a constant, such as `Layers::all_except({Layer::heatmap})`, and a new set has nothing selected, which is what an application draws outside its debug mode.

  | Piece | Role |
  | --- | --- |
  | `Parent` | A `constexpr` function of the application that gives the layer a part belongs to, and the layer itself otherwise. Parts have no parts: a set with a deeper tree, or with a parent outside the enum, does not compile. Without it no layer has parts |
  | `selected`, `select`, `deselect`, `toggle` | The selection of one layer, whatever its parent is; a part keeps its selection while its layer is off |
  | `shows` | What the drawing code asks: the layer is selected, and when it is a part, so is its parent |
  | `LayerRow<Layer>` | One row of the application's menu table: `label`, `layer` and an optional `swatch` |
  | `add_layer_rows(entries, layers, rows, depth)` | Appends a check row per table row, in the table's order: a layer at `depth`, a part one level deeper and only while its parent is selected. The table need not hold every layer, so an application leaves out a part that does not apply at the moment |

  A layer value outside the enum's `Count` values throws `std::out_of_range` and changes nothing; `add_layer_rows` throws before it appends a row. The rows borrow the set.
- **[DebugMenu](../../include/kinetra/runtime/debug_menu.h)** draws those rows and maps clicks to them. A row is indented 10 panel pixels per `depth`; its mark (an arrow for a group, a box for a check, a ring for a choice) sits in a 10-pixel column before the label; the value is right-aligned before the `[-]` and `[+]` buttons or the swatch. The row under the pointer gets a band when a click would run its action, and a button lights up on its own. A click on a button runs only `decrease` or `increase`; the gap between the buttons is split between them and the `[+]` zone runs to the panel edge. A row with `set` takes a typed number: digits typed while the pointer is on the row (`Input::text`) replace its value with the digits and a cursor, at most `max_typed_digits` (seven); Backspace removes one, Enter passes the whole number to `set`, which applies its own limits, and Escape, moving the pointer off the row or hiding the menu discards it, so a half-typed number never applies. The rows are built anew every frame, so the menu keeps the typed row's label as well as its index, and discards the number when another row takes that index. While a number is typed, and on the frame a digit starts one, Enter applies it or Escape discards it, `keys_captured()` is true: the owner ignores that frame's keys and text, so a digit or Escape does not also reach the application. `debug_rate(label, get, set, minimum, maximum)` in [view/debug_menu.h](../../include/kinetra/view/debug_menu.h) builds such a row over a whole-number rate: `[-]` and `[+]` halve and double it, a typed number sets it, and every value is clamped to the limits, so the buttons work from a typed value; UPS rows use it, and `FrameRateSetting`'s FPS row ([runtime](runtime.md#sessions-and-timing)). The menu has no key of its own: `SettingsOverlay::update_debug` shows and hides it, and so may any other owner through `visible`; a menu it hides discards the number being typed (`discard_typing()`). `screen_origin` fixes the origin in screen pixels; a negative x keeps the menu right-aligned. The scale is `min(1.5, viewport.x / 300, viewport.y / 420)`. The layout constants (`panel_width`, `heading_height`, `row_height`, `row_top()`, `label_left()`, `height()` and the button edges) are public, in panel pixels. A test or a tool clicks a row at `row_point(viewport, row)`, half way down the row at `label_left(0)`, which runs its action at every depth and takes digits typed for a row with `set`; `row_point(viewport, row, x)` reaches a part of the row, such as the middle of `[+]`, and `screen_point(viewport, point)` any panel point. Drawing and picking map through `screen_point`, so neither copies the layout. Outside a session frame, a menu placed at `SettingsOverlay::debug_menu_origin` gives the points of the menu a session shows.
- **[The UI kit's drawing](../../include/kinetra/runtime/ui/draw.h)** holds what the panels share: `draw_frame` with edges rounded to whole pixels, `draw_titled_panel` (body, title bar, outline) and the two button drawings, all in a [theme](../../include/kinetra/view/ui/theme.h)'s colors and icons. `ui::overlay_theme(runtime)` is the theme Kinetra's own overlays draw in: the Runtime's (`Runtime::theme()`), so one screen has one look; it is the one place that would keep them in Kinetra's own look instead. The overlays' `draw()` without a theme uses it. [Overlay style](../../include/kinetra/runtime/overlay_style.h) keeps the old names: its panels and buttons draw in `overlay_theme()`, its colors stay thin aliases of the default theme.
- **[HelpOverlay](../../include/kinetra/runtime/help_view.h)** and `draw_help` draw application-owned help text in an application-owned style. Help never captures input.
- **[Text](../../include/kinetra/runtime/bitmap_text.h).** `draw_text(runtime, text, origin, scale, color, effects)` draws UTF-8 text with the UI font, Nunito SemiBold baked into a signed distance field ([font.h](../../include/kinetra/runtime/font.h), [fonts](../../resources/fonts/README.md)), in logical screen pixels and sharp at any scale. `origin` is the top left of the capitals, which stand `font::cap_height` (7) font pixels tall, so `scale` keeps the meaning it had with the bitmap font; descenders and accents reach past that box. The font is proportional and kerned: `text_width` measures a text in font pixels at scale 1 and is `constexpr`, and `fitting_prefix` gives the longest start that fits a width without splitting a character. Text aligned to a right edge or centered is measured with `drawn_text_width(runtime, text)` instead, which gives `bitmap_text_width` when `draw_text` falls back to the bitmap font, so the drawn text ends where the layout expects; wrapping and fitting keep `text_width`. It covers ASCII, Latin-1 and the marks `– — ‘ ’ “ ” … €`; any other character, and invalid UTF-8, draws as `?`. `TextEffects` adds an outline and a shadow, each in font pixels. The 5×7 bitmap font stays as `draw_bitmap_text` and `bitmap_text_width`, with `glyph(char)` and `draw_glyph` for one bitmap: a pixel style, and the fallback that `draw_text` takes when the context cannot compile the distance-field shader (`Renderer::text_available()`).

## Agent inspector

An application supplies one `InspectorSnapshot` with a title and ordered groups of display rows. The value type owns all strings and is available to headless callers. Units belong to the row value. [Snapshot model](../../include/kinetra/view/inspector.h)

`InspectorView` anchors the snapshot to the top right of the available area. The view wraps rows to fit, scrolls them with the wheel and keeps the close button fixed. Use the same area when drawing and handling input. An input result with `captured` tells the caller to suppress pointer actions in the world. A result with `close` also asks the caller to clear its selection. A snapshot whose `lock` holds a value shows a check LOCKED left of the close button, checked when it is true; a click on it gives `toggle_lock`, and the caller turns its own lock over. What locking does is the application's: Kinetra-Lab's labs keep the camera on the selected body. Reset the view's scroll position on a selection change. [Runtime view](../../include/kinetra/runtime/inspector_view.h)

## HUD text and errors

An application's HUD is the text it lays over its view, outside any panel. [hud_text.h](../../include/kinetra/runtime/hud_text.h) gives every application the same HUD style, so an error reads the same everywhere:

- **Lines.** HUD text uses `hud::text_scale` (1.5) and `hud::line_height` (20 screen pixels), at `hud::margin` from the left. `line_top(viewport, line)` counts lines from the bottom, 1 being the lowest; `draw_line` draws one. Statistics are yellow (`statistics_color`) on the lowest lines.
- **Glyphs.** The bitmap font covers every printable ASCII character: letters, digits and all punctuation, so a message such as *expected '[', '{', or a literal;* shows the token it names in the fallback too, and a pixel-style hint such as Dotio's *Press ? and rest the pointer on anything* keeps its `?` (Kinetra-Lab#845).
- **Errors.** An error is red (`error_color`), in the same font and size as the statistics, on the lines directly above them. `draw_error(runtime, message, line, max_lines)` wraps the message to the window's width in font pixels (`wrap`, at spaces where it can, never inside a UTF-8 character), puts its last line on `line` and the others above, cuts a message that needs more than `max_lines` with `cut_mark`, and returns the lines drawn, so the caller places its next text above them. `error_lines` gives those lines without drawing, for tests.
- **Error panel.** A screen without HUD lines to spare, such as a launch menu, shows its error in a panel instead ([error_view.h](../../include/kinetra/runtime/error_view.h)): at the bottom of the window and as wide as it, as high as the message needs up to the whole window, with the inspector's title bar, close button and scroll bar. A message longer than the window scrolls: the caller keeps the first line shown, `error_panel::update` moves it with the wheel while the pointer is on the panel and returns it as `first_line`, a fraction so that a touchpad's small steps add up, and `draw` shows the lines from its whole part, so no part of a message is out of reach at any window size. A caller may name a region to keep clear, such as a menu's buttons: when the panel would cover it at the bottom, it sits directly above it if the whole message fits there, and only a longer message covers it. `error_panel::update` returns `captured` while the pointer is on the panel and `close` for a click on the button; the caller then removes the message. `LaunchMenu` uses it for its error.

## Presentation helpers

Header-only helpers for the glue every interactive session needs:
- `zoom(camera, steps, limits)` ([camera.h](../../include/kinetra/view/camera.h)) applies `zoom_factor` per wheel step and clamps to `ZoomLimits`. Zero steps still clamp, so new limits take effect at once.
- `RateCounter` ([timing.h](../../include/kinetra/view/timing.h)) turns counted frames, updates or decisions into a per-second rate over fixed windows (0.5 s by default).
- **A session's frame.** Four small pieces serve the frame of any session with a debug menu and a settings panel. `entries_while_visible(menu, build)` ([runtime/debug_menu.h](../../include/kinetra/runtime/debug_menu.h)) builds the menu's entries only while it shows. `without_keys(input)` ([input.h](../../include/kinetra/view/input.h)) is the frame's input without the keys a typed number took. `ModalPause` ([modal_pause.h](../../include/kinetra/view/modal_pause.h)) pauses while a modal panel is open and restores the earlier state; it writes the paused state of a `TimeControl` ([time_control.h](../../include/kinetra/view/time_control.h)), which holds the user's pause, a queued single tick and a slow-motion speed, and gives the frame's `RunClock` its `RunMode` (`mode()` consumes the queued tick) and its rate (`rate(base)`, the base rate times 1, ½, ¼ or ⅛). `timed_ticks(budget, advance)` ([timing.h](../../include/kinetra/view/timing.h)) runs the frame's ticks and tells the `TickBudget` what they cost.
- **Menu rows.** `DebugFolds::sections` appends every section's heading and the rows of the open one; `debug_layer` is a check row with a swatch of the layer's color over one flag, and `add_layer_rows` ([layer_set.h](../../include/kinetra/view/layer_set.h)) lists the rows of a whole `LayerSet`; `ZoomControl` ([zoom_control.h](../../include/kinetra/view/zoom_control.h)) is the zoom row, whose buttons collect steps for the frame's `zoom()`. The labels are the application's.
- **The camera for one frame.** `ScopedCameraShift` ([camera.h](../../include/kinetra/view/camera.h)) moves the camera for one frame's drawing and puts it back, also after a throw. `Camera2D::world_length(pixels)` is the world length that a number of pixels covers at the camera's zoom, for a line that keeps its width on screen, and `pan_step(camera, elapsed, pixels_per_second)` is how far a camera pans in a frame at a speed in pixels, with a long frame capped at a tenth of a second.
- **A body's own lines over that body.** `polyline_within(start, points, radius)` ([math.h](../../include/kinetra/simulation/math.h)) is the part of a route inside a circle, and `draw_debug_route`, `draw_debug_line_within` and `draw_debug_arrow_within` ([debug_shapes.h](../../include/kinetra/runtime/debug_shapes.h)) draw a route at a width in pixels and the part of a line or arrow inside a radius. An application draws its routes under its bodies and then these starts over each body, so no route hides a neighbor and each stays visible on its owner. Kinetra-Lab draws its velocity and force arrows over the bodies instead: they are short, and one that ended under a neighbor would not say how it ends.
- **Trails and labels.** `Trail` ([trail.h](../../include/kinetra/view/trail.h)) keeps where a body was during the last seconds of a time the caller supplies, dropping older points on each `add` and starting again when the time goes back; the newest point's time replaces that point, so a caller that adds once per frame keeps one point per update. `draw_debug_trail` ([debug_shapes.h](../../include/kinetra/runtime/debug_shapes.h)) draws it as a line a number of pixels wide that fades to transparent at its oldest point, and `draw_debug_label` draws a short text in screen pixels beside a world point, such as the time until a predicted contact.
- **Names over many bodies.** `LabelStack` ([label_stack.h](../../include/kinetra/view/label_stack.h)) places labels in screen pixels without a window: a label stands centered above its anchor at the style's `offset` (16 pixels up by default), and while its text box, grown by `margin` (3) on every side, overlaps a label placed before it, it moves up by `step` (14); touching counts as overlap. It moves at most once more than there are earlier labels and then stays, also where it still overlaps, so a frame never loops on a dense scene. `DebugLabels` ([debug_shapes.h](../../include/kinetra/runtime/debug_shapes.h)) draws with one, per frame: for each `add(text, world_point)` a leader line from the point to the middle of the text's bottom edge, a box behind the text padded by `pad_side`, `pad_above` and `pad_below`, and the text at `scale`; labels are drawn in the order added, so the leader of a label that moved up crosses the labels below it. The defaults of `LabelStackStyle` and `DebugLabelStyle` are the sizes and colors Kinetra-Lab's i4sim names its movers and producers with; the same calls draw the same pixels as i4sim's own code did.
- **The inspector's place.** `inspector_area(menu, viewport, frame_times, bottom_space)` and `draw_inspector` ([inspector_layout.h](../../include/kinetra/runtime/inspector_layout.h)) put the inspector right of the debug menu, above the frame-time graph and above a strip of `bottom_space` pixels that the application keeps for its own text.
- **Debug arrows.** `debug_arrow(position, vector, reference, pixels_per_unit, style)` ([debug_arrow.h](../../include/kinetra/view/debug_arrow.h)) gives an arrow's shaft and head in world coordinates without a window, so every application draws velocities and forces alike and can draw the part of an arrow within its own body from the same numbers. An arrow is exactly as long as its vector, with no shortest length, and its strokes are fractions of `reference`, a world length: it scales with the world as the bodies do, so the picture is the same at every zoom. Only a shaft thinner than one pixel is widened to one, because a thinner line is not drawn, and an arrow shorter than twice its head is the whole arrow scaled down. The application gives the length a meaning: `arrow_vector(value, limit, reference)` is the vector for a value as its share of a limit, one `reference` long at the limit, so a velocity reads against the top speed and a force against the largest acceleration. Three styles keep the roles apart: `velocity_arrow` (a thin shaft and a short filled head), `force_arrow` (a wider shaft and a longer filled head) for one part of what changes a velocity, and `result_arrow` (wider still) for the change that is applied. `draw_debug_arrow(runtime, position, vector, reference, color, style)` in [debug_shapes.h](../../include/kinetra/runtime/debug_shapes.h) draws one; its overload for a `DebugArrow` draws an arrow already computed.

## Tests

| Behavior | Suite | Needs a window |
| --- | --- | --- |
| Menu paging and configuration, sections as rows and the sections refused, the error panel and its capture over the menu, `SessionHost` transitions and the requests its `step()` serves, an application's row accent from its theme, debug-menu clicks, row points, buttons and scale; the menu answers its actions and no other key | `kinetra_launcher` ([launcher_tests.cpp](../../tests/launcher_tests.cpp)) | No |
| Overlay layout, rows, row points, capture and actions, Ctrl and Shift+Ctrl, showing and hiding the debug menu; help, settings and debug shortcuts as their actions and no other key | `kinetra_settings_view` ([settings_view_tests.cpp](../../tests/settings_view_tests.cpp)) | No |
| Glyph table, font metrics and UTF-8, HUD lines and error wrapping, zoom stepping, rate counter, frame limiter, debug folds, choice lists and rows, rows through a setter | `kinetra_presentation` ([presentation_tests.cpp](../../tests/presentation_tests.cpp)) | No |
| Label placement: offset, steps up, margin, the bound on moves, invalid input, on the screen as it is and scaled and moved | `kinetra_label_stack` ([label_stack_tests.cpp](../../tests/label_stack_tests.cpp)) | No |
| The UI kit's rectangles, rows and columns by width, rounded outlines, the default theme and calm mode's theme (`theme_for`), and the explain card catalog with Kinetra's generated card header | `kinetra_ui_layout` ([ui_layout_tests.cpp](../../tests/ui_layout_tests.cpp)) | No |
| The UI kit's panel, button, slider, list, text field, card, legend, named bar, object tag and minimap: input, text editing by code points, wrapping, folding, size at any zoom and the cards they register; a focused list and text field answer their actions and no other key | `kinetra_ui_widgets` ([ui_widgets_tests.cpp](../../tests/ui_widgets_tests.cpp)) | No |
| Color vision: the simulation of the three dichromacies, OKLab distances and mixes, the clash check, and the default theme's colors with a meaning passing it | `kinetra_ui_layout` ([color_vision_tests.cpp](../../tests/color_vision_tests.cpp)) | No |
| Explain mode: the rest before a card, the top-most element, world objects through the camera, input passing through, placement on screen, and the check for elements without a card | `kinetra_ui_explain` ([ui_explain_tests.cpp](../../tests/ui_explain_tests.cpp)) | No |
| The tour's steps, buttons, outlines and `on_enter`, its card beside the target (else below it), the `?` button, the cover that keeps the tour's press from controls under its card, and the hint strip | `kinetra_ui_tour` ([ui_tour_tests.cpp](../../tests/ui_tour_tests.cpp)) | No |
| A layer set's selection, its parts and what it shows, values outside the enum, and the menu rows derived from it | `kinetra_layer_set` ([layer_set_tests.cpp](../../tests/layer_set_tests.cpp)) | No |
| `run_session` and `run_launcher` requests, menu key and Escape policy; the launcher's menu in the theme and an application's accent stripe; the drawn panels, the error panel and a HUD error among them; the UI kit's frames and widgets; debug labels; bodies and their headings; frame pacing | `kinetra_engine_graphics` ([runtime_tests.cpp](../../tests/runtime_tests.cpp)) | Yes |

The external consumer links the public launcher, session and overlay API. Commands are in [testing](../testing.md).
