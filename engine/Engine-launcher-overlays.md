# Launcher, sessions and overlays

Contracts of the optional application shell: sessions and their requests, the launcher loop, and the screen-space overlays (settings, debug menu, help, inspector and text). Kinetra owns the layout, drawing and input capture of these pieces; applications own the values they change, and supply rows, actions and content. [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab) registers the concrete applications; the README's [shared UI](Project-overview#shared-ui) shows them in use, and [Shared UI in GIFs](Engine-media) says when the GIFs on this page are refreshed.

## Table of contents

- [Sessions and requests](#sessions-and-requests)
- [Launcher](#launcher)
- [Settings overlay](#settings-overlay)
- [Debug menu, help and text](#debug-menu-help-and-text)
- [Agent inspector](#agent-inspector)
- [HUD text and errors](#hud-text-and-errors)
- [Presentation helpers](#presentation-helpers)
- [Tests](#tests)

[Project overview](Project-overview) · [Documentation index](Home)

## Sessions and requests

A [Session](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/session.h) is the application behind a window: `advance`, `render` and `title`. After every advance the host reads `request()` ([ADR 0014](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0014-session-navigation-requests)):

| `SessionRequest` | `run_session` (direct launch) | `run_launcher` |
| --- | --- | --- |
| `none` | Render and continue | Render and continue |
| `menu` | End the run without rendering; there is no menu | Destroy the session and draw the menu in the same frame |
| `configurations` | End the run without rendering, as `menu` | As `menu`, on the configuration page of the application that ran, with its configuration selected; the application list for an application without configurations |
| `exit` | End the run without rendering | End the loop without rendering |

A request is state, not an event: it stays set until the host acts on it, once, and a `menu` or `configurations` request destroys the session, so a session does not reset a request it passes on. `configurations` lets a session offer a way back to its own choice of variant, as Kinetra-Lab's Demo does from its settings panel, without knowing the menu.

A session whose choice of variant is a screen of its own, such as Kinetra-Lab's i4sim, serves the settings panel's `configurations` itself and clears it with `SettingsOverlay::clear_request()` instead of returning it. `close_on_escape()` decides whether Escape closes the window while the session runs; sessions with their own exit action return false.

## Launcher

[`kinetra/runtime/launcher.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/launcher.h) is the `Kinetra::Launcher` target, built with `KINETRA_BUILD_RUNTIME`. It publicly links Runtime. Consumers may use it or call `run_session` directly. It has three parts: `LaunchMenu`, the menu of cards; `SessionHost`, which owns the running session and the menu's preview; and `run_launcher`, the loop that joins them.

![The launcher: cards, an application's page, a scenario started and the way back](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-launcher.gif)

*The GIF:* the pointer rests on each application's card and its overlay grows over it; DEMO opens its page of scenario cards; DOORWAY starts through the `SessionHost`; SCENARIOS in Demo's settings panel asks for `SessionRequest::configurations`, which returns to Demo's page with DOORWAY selected; LAUNCHER returns to the cards.

### The menu

`LaunchMenu` takes the applications as `LaunchChoice` values: a `name` (not empty), a `description`, the names of its `configurations`, a `default_configuration` (0 without configurations), a still (`preview`, an immutable `RgbaImage`; null leaves the picture slot empty), optional `entries` and an optional `accent`. The configuration names mean nothing to the engine: the application's factory interprets the index. An application without configurations starts from its card; one with configurations opens its configuration page first.

Each page is a shelf of picture cards (the kit's `ui::picture_card()`, layout B of [Kinetra-Lab#937](https://github.com/SMB-M87/Kinetra-Lab/issues/937)): a card's still, its name, and its text (`description`, or `LaunchEntry::text`) clipped to two lines; a line break in the text starts a new line. Four cards to a page (`MenuLayout::page_size`); more cards take pages, with `<` and `>` at the shelf's sides and a dot per page under it.

**The grid.** `MenuLayout` takes the most columns (four, two or one) whose cards stay at least 100 panel pixels wide (`min_card_width`): one row of four in a wide window, two by two in a tall one. Three columns only for exactly three cards, because four would leave one alone on a second row. A card's height grows with its width by the picture's 9/16, so the width a row's height allows follows from it; when no grid keeps 100 pixels, the largest cards win. The sizes are those of `ui::default_theme()` at a scale of at most 2, so the menu lays out and picks without a Runtime. `columns * rows` is at least the cards on a page, and `pages` is at least 1.

**Focus and the overlay.** The focus is one card: the arrows, or a game controller's pad or left stick (`Key::pad_up` and so on), move it, left and right across the page edges and wrapping at the ends, up and down within the page's grid; Enter, Space and the controller's A start it. A move shows the overlay of the card it reaches. The overlay (`ui::card_overlay()`) grows over the card under the mouse or the focus with the card's whole text, and a click on a card or its overlay starts it. A resting pointer does not undo keyboard navigation on the next frame: only a pointer that moves takes the overlay.

The page arrows lie over an overlay that reaches them: they take the click there and draw over it, so hovering the card beside `<` and clicking `<` turns the page (Kinetra-Lab#958). The overlay itself lies over the cards beside its own and, in a small window, over the top bar; nothing under it lights while the pointer is on it. Touch has no hover: a first tap on a card shows its overlay, a tap on that overlay starts it, a tap beside the cards hides it.

**The top bar** holds `< LAUNCHER` at its left on a lab's pages (the heading in its place on the launcher's list), the page's name in the middle (`page_title()`: the application's name on its configuration page, the name of the card that opened a deeper page, nothing on the list) and `× EXIT` at its right. LAUNCHER returns to the application list; the M key goes up one page. Exit sets `exit_requested()`, which is never reset and which custom loops must consume.

A nested menu, such as a catalog of resources a session shows inside itself, passes `LauncherButton::every_page`: LAUNCHER shows on every page and only sets `launcher_requested()` (never reset either), for the owner to leave through its own request. `shows(button)` says whether the current page shows a top-bar button.

**Configurations and the way back.** Each application remembers its last configuration and the cards it went through to reach it. `show_configurations(selection)` opens that application's page with the given configuration focused and no overlay, which `run_launcher` uses for a `configurations` request. For an application with entries it opens the page whose card starts the configuration, or the first page when no card does; for one without configurations, the application list with its card focused. The next `update()` takes the pointer as resting where it is, so a pointer that the session left over another card keeps the focus where it was until it moves.

### Pages

An application can arrange its configurations in pages with `LaunchChoice::entries`. Each `LaunchEntry` card does one of three things: it starts a `configuration`, opens a page of its own `entries`, or only informs with a `text`. Confirming a card that only informs keeps the focus and shows its overlay. A card's `name` may be empty only when it starts a configuration, whose name it then takes. A configuration need not have a card: a host can still start it. `LaunchMenu::depth()` says how deep the menu is: 0 on the application list, 1 on the configuration page, 2 on a page a card of it opened, and so on (`configuring()` is depth above 0).

Kinetra-Lab's Evo has HABITATS and SCHOOLS pages beside OPEN WORLD ([Kinetra-Lab#577](https://github.com/SMB-M87/Kinetra-Lab/issues/577)). The LEARN, PLAY and BUILD sections of [Kinetra-Lab#701](https://github.com/SMB-M87/Kinetra-Lab/issues/701) are gone with the cards: a page is a shelf of what it starts.

```mermaid
flowchart LR
    List[Application list] -->|EVO| Page[Configuration page]
    Page -->|HABITATS| Habitats[Page of habitats: cards that start]
    Page -->|SCHOOLS| Schools[Page of schools: cards that inform]
    Page -->|OPEN WORLD| Start((start))
    Habitats --> Start
```

*Takeaway:* a page is a shelf like the others; only a card that starts leaves the menu, so a host still receives an application and a configuration index.

### Geometry

`LaunchMenu::layout(viewport)` gives the current page's `MenuLayout`: `card(slot)` (slots counted from 0 at the top left, row by row), `slot_at(point)` (none between and beside the cards; a slot past the page's last card is the caller's to ignore), `top_bar`, `launcher_button`, `exit_button`, `previous_page`, `next_page` and `dot(page)`, in logical window pixels. `LaunchMenu::overlay(viewport)` gives the parts of the overlay that shows. Drawing and picking use the same layout, and tests and scripted tours click by it, so they follow the menu wherever it puts a card.

The menu lays out in the sizes of `ui::default_theme()` and draws in the colors of the Runtime's theme (`ui::overlay_theme()`). `row_name(row)`, `row_text(row)` and `row_preview(row)` read the cards of the current page; their views stay valid as long as the menu.

### Errors on the menu

An optional heading and error message let applications reuse the menu for their own resource selection. `draw(runtime, error)` shows a non-empty error in the [error panel](#hud-text-and-errors) at the bottom, over the menu, and `update(input, viewport, error)` gives that panel the pointer first: over the panel the pointer is off the window for the menu, so no card or button below it lights or clicks. Pass the same error to both: a panel that only `draw()` knows lets clicks through. Keys still reach the menu.

`error_closed()` reports a click on the panel's close button, after which the application removes its message. The wheel over the panel scrolls a message longer than the window (`error_first_line()`, in lines, moved in fractions), and a new message starts at its first line. The panel coming or going does not count as a pointer move: the menu tracks the real pointer apart from its own view of it.

`took_click()` is true when the last `update()` took a click or a tap: on a card, an overlay, a page arrow, a top-bar button or the error panel's close button. A click beside them, on the panel's text, and a key do not count.

### The session host

`SessionHost` owns at most one session and remembers its `selection()`. Each `ApplicationRegistration` holds a `choice`, a `create` factory (which may move or zoom the camera it is given, and must not return null), and optionally a `theme`, a `preview` factory and a `refresh` hook. `choices()` gives copies of the registered choices in registration order.

`start(selection, camera)` releases the preview, then creates the session on a copy of the camera, and replaces the current session and camera. A factory that throws, or a null result, leaves the current session, its selection and the camera untouched; only the preview is gone, because it goes before the factory runs, so a preview never coexists with a session. The first advance after a start gets zero elapsed time and empty input, so the selecting click and the construction time never reach the new session.

`SessionHost::step()` is one frame of the running session: it advances the session and serves its request, and returns a `SessionStep`: `running`, `menu` (no session runs: it asked for the menu or its configurations and was destroyed, or none ran) or `exit` (the session is still alive; the caller ends its loop). `menu` and `configurations` destroy the session and refresh its application; `configurations` then opens that application's page of the `LaunchMenu` it is given, on the configuration that ran, or the last one when the refresh left fewer. In the menu `step()` does nothing and returns `menu`. A loop of its own, such as a tool that records frames, calls it and so serves the requests as `run_launcher` does.

### Previews

In the menu the host keeps at most one preview, the session of the highlighted card (Kinetra-Lab#937, step 5). `SessionHost::preview(card, elapsed, camera)`, called each menu frame with `LaunchMenu::overlay_selection()`, creates it for a new card through the registration's `preview` factory (its own options, such as no tour, hints or sound), or `create` without one. It runs on a copy of the camera whose viewport is the largest 16:9 window that fits, the shape of the overlay's picture slot, and that viewport follows the window as it changes size. The frame that creates it does not advance it.

On later frames the same card advances it with the menu's elapsed time (zero the first time) and no input; its requests and title are ignored. A new card or none releases it first, so two previews never coexist, and `start()` releases it before creating a session. A `preview` factory that returns null opts that configuration out: the overlay keeps the still, as for Kinetra-Lab's Evo worlds whose schools take seconds. One that throws a `std::exception` keeps the still too: a preview is decoration, so the card is not asked again while it stays highlighted, and starting it shows the failure.

`preview_ready()` is true once it advanced, and `draw_preview(runtime, picture)` draws its `render()` into the slot through `Runtime::draw_into()` ([runtime](Engine-runtime)), in its application's theme; until then the slot shows the card's still. In a low window or under a long text the slot can shrink to nothing, and then nothing plays. `LaunchMenu::draw(runtime, error, picture)` calls `picture` after the overlay's panel and before the page arrows and the error panel.

### Refresh

An application whose configurations change during a run, such as a lab that lists the scenes of its data folder, sets `ApplicationRegistration::refresh`, a function that gives its `LaunchChoice` anew ([#414](https://github.com/SMB-M87/Kinetra/issues/414), for [Kinetra-Lab#919](https://github.com/SMB-M87/Kinetra-Lab/issues/919)). `SessionHost::refresh(application, menu)` calls it and puts the result in the host, whose factories then take its indices, and in the menu through `LaunchMenu::replace_choice()`. The menu validates first, so a choice it refuses changes neither. A running session keeps its `selection()`; the preview goes when it belongs to that application.

The name stays; the configurations may grow or shrink. The menu keeps the application's last configuration and the cards that led to it where they still exist and clamps the rest: an index past the new end to the last, a card that no longer opens a page ends the path there, a page that is gone gives way to the page above it, and an application left without configurations shows its card on the list. A path of the other shape (entries against none) starts anew. Without `refresh` nothing changes.

### The loop

`run_launcher(runtime, applications, initial, frame_limit, bindings)` is the standard loop over a `SessionHost` and a `LaunchMenu`. `initial` starts that session at once instead of showing the menu. A `frame_limit` of zero means unlimited; it returns the frames presented.

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Menu
    [*] --> Running: initial selection
    Menu --> Running: selection, factory succeeds
    Running --> Menu: request() == menu, or UiAction::menu if bound
    Running --> Menu: request() == configurations, on that application's page
    Running --> Shutdown: request() == exit, window closed, or Escape if close_on_escape()
    Menu --> Shutdown: Exit button, window closed, or Escape if escape_closes_menu
    Shutdown --> [*]
```

*Takeaway:* a session leaves through its own request; the two keys the loop handles itself are configurable.

One frame, in order:

1. `Runtime::poll()`, with Escape closing as the running session's `close_on_escape()` says, or as `escape_closes_menu` in the menu; a closed window ends the loop.
2. With a session running and the menu key bound and pressed: the session is destroyed and its application refreshed.
3. In the menu: `LaunchMenu::update()`; a card that opened its configuration page refreshes its application; one UI sound plays; a selection starts its session, otherwise the preview steps.
4. EXIT ends the loop.
5. A running session steps (`SessionHost::step()`): an `exit` request ends the loop, `menu` and `configurations` return to the menu in this frame.
6. On a transition the theme changes; then the session renders, or the menu draws with its preview.
7. The window title updates.

A transition resets the frame clock, so world construction does not count as elapsed simulation time. `run_launcher` refreshes an application with `refresh` at two moments: when a session of it returns to the menu, by its request or the menu key, and when its card opens its configuration page, before that frame draws. So a scene saved with SAVE AS FILE, or a file added to the data folder, is listed without a restart.

`LauncherBindings` holds the switches: `menu_action` (true by default: `UiAction::menu`, M by default ([actions](Engine-runtime#actions)), returns to the menu; false leaves returning to the session's own `menu` and `configurations` requests) and `escape_closes_menu` (true by default). During a run, Escape follows `Session::close_on_escape()`. Kinetra-Lab passes `{false, false}`, so only its sessions' own requests and the window's close button leave a run.

**Sounds.** The menu plays the UI kit's sounds (`sounds::ui`, the felt set the user chose by ear in SMB-M87/Kinetra-Lab#946) on `Runtime::audio()` while the application's `SoundSettings`, given to `Audio::apply()`, have UI sounds on (`ui`, on by default); they also decide how loud it sounds. A card that starts a session plays `sounds::ui::start()`; another click or tap the menu takes (`LaunchMenu::took_click()`) plays `sounds::ui::click()`; and an overlay that grows over a new card, under the pointer or the focus, plays `sounds::ui::hover()`. One sound a frame, in that order: a start outranks the click that made it. Sound is presentation only, and the simulation never waits for it; clicks inside a running session are that session's own ([sound](Engine-runtime#sound)).

**Themes.** An `ApplicationRegistration` may carry a `theme`, the look the application draws in. `run_launcher` makes it the Runtime's theme (`Runtime::set_theme()`) when that application starts, and gives the launcher's own back (the theme the Runtime had when the loop began) when it returns to the menu and when the loop ends, an exception included. It sets the theme on transitions only, so a session may change it while it runs, for calm mode for example. Without a `theme` the application draws in the launcher's.

The launcher's menu draws in the colors of the theme the Runtime holds (`ui::overlay_theme()`): its cards, their overlay and the top bar take their colors from it, its sizes from `ui::default_theme()`. On the application list, an application's card carries its own color, `LaunchChoice::accent`, in its name, on the card and in its overlay. `SessionHost::choices()` fills it from the registration's `theme` (its accent) when the choice names none, so each application reads as itself in the launcher's look ([SMB-M87/Kinetra-Lab#482](https://github.com/SMB-M87/Kinetra-Lab/issues/482)).

**The window title** names what is on screen, nothing more: `launcher_window_title` ("Launcher") while the menu is open, and `Session::title()`, the application's name, while a session runs. The loop sets it on the first frame and on every transition, and otherwise refreshes it every 500 ms, so a title that changes on its own shows without asking the window manager every frame. Status such as pause state or counters belongs in the window, where the application draws it.

**On the web** (Emscripten) `run_launcher` never returns: the browser calls each frame, and the code after the call does not run ([the web build](Engine-runtime#opengl-es-and-the-web-build)). The loop's state lives on the heap, owned by the frame step alone, so it dies when the browser ends the loop. An exception from a frame (a factory called from the menu, a session's advance or render) cannot reach the caller there: it ends the page, which shows the shell's error line. Only the `initial` factory's, thrown before the first frame, propagates.

### Throws and edge cases

- `MenuLayout` throws `std::invalid_argument` for a nonfinite or nonpositive viewport.
- `LaunchMenu`'s constructor (and `SessionHost`'s, which also refuses a missing `create`) throws `std::invalid_argument` for an empty list, an empty name, a default configuration out of range, or entries that are not valid: entries on an application without configurations, a card that both starts and opens a page, an empty page, a configuration out of range, or a card that neither starts nor opens nor has a text.
- `show_configurations` throws `std::out_of_range` for an unknown application or configuration and changes nothing. `row_name`, `row_text` and `row_preview` throw `std::out_of_range` for an invalid row.
- `replace_choice` throws `std::out_of_range` for an unknown application and `std::invalid_argument` for a choice the constructor refuses or one with another name, and changes nothing then. The overlay goes when it showed a card of that application's pages.
- `SessionHost::start` throws `std::out_of_range` for an unknown application or configuration, `std::runtime_error` when the factory returns null, and passes factory exceptions on. `SessionHost::preview` throws `std::out_of_range` for an unknown application or configuration, and does nothing while a session runs.
- `SessionHost::refresh` throws `std::out_of_range` for an unknown application and `std::invalid_argument` for a choice the menu refuses, passes the hook's exceptions on, and leaves host and menu as they were. It does nothing for an application without `refresh`. The `menu` it and `step()` take must be a menu of this host's `choices()`.
- `run_launcher` throws `std::invalid_argument` for a negative frame limit; factory and refresh exceptions propagate (on the web, see above).

## Settings overlay

[`SettingsOverlay`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/settings_view.h) is a modal settings panel ([ADR 0013](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0013-settings-overlay-in-kinetra)). Kinetra owns the title bar, the closed-state toolbar, the action row, the layout and the two shortcuts; applications own the rows and the values behind them.

![The settings panel in Demo's Doorway](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-settings.gif)

*The GIF:* Ctrl opens the panel and Demo pauses, STATISTICS goes off and on, SIM CONTROLS and DEBUG CONTROLS open their help lines and close them, and RESUME closes the panel.

**Who owns the values.** The application owns every value the panel changes, and the panel borrows it: a toggle row's flag and a slider row's number must outlive the overlay's `update()` and `draw()` calls, and the debug flag the application passes to the constructor must outlive the overlay itself. The debug menu borrows the same way: its rows change the application's own settings, such as Demo's UPS and MOTION rows in the GIF below ([rows as data](#rows-as-data)). The panel changes them in place; it keeps only its own state: open or not, the focus, the expanded help sections, a drag and its request.

Applications supply rows in display order:

| Row | Shows | On click |
| --- | --- | --- |
| `ZoomRow` | ZOOM with a `[-]` and a `[+]` button | Zooms by one `zoom_factor` step (1.1), clamped to the limits the row's function returns at that moment, so they may depend on state such as a debug mode |
| `ToggleRow` | A check box and the label | Flips the borrowed flag |
| `SliderRow` | The UI kit's slider across the panel: the label at its left, the value at its right, the bar filled up to it | Sets the borrowed number from where the bar is pressed, and follows the pointer while the button stays down, also beyond the bar |
| `HelpSection` | An arrow and the label, and its lines while expanded | Expands or collapses; each section keeps its own state and starts collapsed |
| `ActionRow` | A button with the label, and its informing text beside it when that fits on one line, or wrapped below it across the panel | The button calls `on_press` once, inside `update()` in the frame of the press; the text only informs and is never clickable |

**Action rows.** An `ActionRow` is a row the host fills: EXPORT or IMPORT of the player's data, or DATA FOLDER with where that data lives ([SMB-M87/Kinetra-Lab#937](https://github.com/SMB-M87/Kinetra-Lab/issues/937)). Because `on_press` runs in the frame of the click or key, a web host can open the browser's file picker from it, which a browser allows only during the input that asked for it. `on_press` must not destroy the overlay or replace its rows: work that does, such as reloading the player's data into new rows, waits until `update()` returns.

Its label is at most `action_label_limit` (92) font pixels wide, about twelve capitals; the button is the label plus `action_padding` (12), from `action_left` (12). Long text, such as a file path, wraps at spaces, and inside a word only where the word is wider than a line, in pieces of whole code points, so a name such as José is never cut inside its UTF-8 sequence. It is measured as the wider of the UI font and the bitmap font that `draw_text()` falls back to, so it fits in either. `info_lines(row)`, `info_origin(row)` (lines 12 panel pixels apart) and `action_right(row)` give what is drawn. Zoom, toggle, slider and action rows come before the help sections.

**Sliders.** A press at panel x `x` sets `min + (x - slider_left) / (slider_right - slider_left) * (max - min)`, with the bar from `slider_left` (12) to `slider_right` (196). The value always ends clamped to its range and on a step (`ui::slider_value()`). Left and right on a focused slider row move it one step, a twentieth of the range for a slider without steps. A drag ends when the button is released or the panel closes.

**Keyboard and gamepad.** Up and down move a focus over the rows, from none each time the panel opens, and wrap around; confirm (Enter, Space or A) applies the focused row as a click on its label does, which presses an action row's button (a slider row ignores it); left and right zoom on a focused zoom row and move a focused slider row one step. The focused row is lit as under the pointer: the focus looks like a hover, not a press.

**Shared rows.** `calm_mode_row(settings)` is the `ToggleRow` of calm mode, CALM MODE over `Accessibility::calm` ([accessibility.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/accessibility.h)), the same in every application. The application keeps its `Accessibility` for the whole run, so the choice holds across sessions, and draws with `ui::theme_for(settings)`, which it passes to `Runtime::set_theme()` so that Kinetra's overlays follow it too. Under calm mode the theme's `Motion` has no shake, no flashes and transitions that end at once, and screen shake, flashes and transitions read it ([SMB-M87/Kinetra-Lab#501](https://github.com/SMB-M87/Kinetra-Lab/issues/501)).

`sound_row(settings)` is the `ToggleRow` of sound, SOUND over `SoundSettings::on` ([sound.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/sound.h)), the same in every application; the application keeps its `SoundSettings` for the run and hands it to `Runtime::audio().apply()` after a change ([sound](Engine-runtime#sound)). `volume_row(settings)` is the `SliderRow` of VOLUME over `SoundSettings::volume`, from 0 to 1 in steps of 0.05, right below SOUND; 0 is silent without switching sound off, and the volume applies to every sound, the UI's included (SMB-M87/Kinetra#355).

**What Kinetra supplies:**
- the title bar: SETTINGS and the `CTRL` hint;
- the closed-state toolbar: SETTINGS at screen pixels `x 0–64`, and DEBUG at `88–136` while the borrowed debug flag is true, both at `y 0–24`. DEBUG is lit while the debug menu shows;
- the action row: the leave button, RESUME and EXIT.

The leave button is the overlay's `LeaveAction`: LAUNCHER with `menu` by default, or the application's own choice of variant with `configurations`, such as Kinetra-Lab's SCENARIOS, DIFFICULTY and BLUEPRINTS. Its label is at most 68 font pixels wide (`text_width`), about ten capitals, to fit the 72-pixel button. A click on it sets `request()` to its request and closes the panel, so a session that serves the request itself shows its own page next; EXIT sets `exit`, and RESUME closes the panel. A session returns the overlay's request from its own `request()`, or serves a `configurations` request itself and calls `clear_request()`.

**Explain cards.** Every row carries an optional `card`, the id of its explain card ([explain mode](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/explain.h)); a help section's card covers its lines and an action row's its text. `SettingsCards` names the cards of the overlay's own parts: `panel`, `settings_button`, `debug_button`, `leave`, `resume` and `exit`; an empty id is a part without a card. `explain(frame, viewport, cards)` registers what `draw()` shows: the toolbar's buttons while closed, and the panel, its rows and the action buttons while open.

### Input

A session calls `update()` and then `update_debug()` every frame.

| Input | Effect |
| --- | --- |
| SETTINGS button | Opens the panel |
| Ctrl | Opens or closes the panel when the key is released, unless Shift was down while it was held or the window lost focus (`Input::focus_lost`). A press whose key is not held, as scripted input sends it, acts at once |
| Shift+Ctrl (`debug_chord`) | On the frame the second key goes down, in either order: sets the borrowed debug flag and shows the debug menu, or hides a showing menu. Nothing while the panel is open |
| DEBUG button | Shows or hides the debug menu |

Ctrl acts on release so that Ctrl followed by Shift is still the debug shortcut and never opens the panel first. A window that loses focus releases Ctrl without the user letting go, as when a system shortcut that starts with Ctrl takes the focus away; that release does not toggle. A key pressed and released within one frame counts as down for `debug_chord`, which is `UiAction::debug_menu` starting. The shortcut is also the way into the debug mode, so it never needs the panel.

The closed overlay draws its buttons on a toolbar row at the top-left corner of the window, in logical window pixels: SETTINGS from x 0 to `SettingsOverlay::settings_button_right` (64), then a square help cell to `help_button_right` (88) that the overlay leaves empty for the application's own help button, then DEBUG to `debug_button_right` (136); all `toolbar_height` (24) high and drawn `toolbar_inset` (3) inside their cells. A whole cell is clickable. The row ends at `debug_button_right` whether DEBUG shows or not, so the help button stays beside SETTINGS and DEBUG appears beside it. These constants are public so an application can put its own buttons on the same row: its help button in the help cell, others right of `debug_button_right`.

The toolbar holds no time controls: pause, one tick and slow motion are the application's keys (Kinetra-Lab binds them in debug mode only, SMB-M87/Kinetra-Lab#939); the kit widget `ui::time_controls` ([time_controls.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/time_controls.h)) still draws them as buttons in any rectangle of a `ui::Frame` for an application that wants them.

`update()` returns true while the panel captures input: whenever it is open, including the frame of the click that closes it. Sessions then ignore gameplay input. `update_debug()` places the `DebugMenu` at screen pixels `(8, 32)` (`SettingsOverlay::debug_menu_origin`), below the toolbar, and returns true while the pointer is on the menu or its button; `menu.keys_captured()` says the same for the keys. It hides the menu and captures nothing while the panel is open or the debug flag is false, so a session needs no conditions around it. An overlay without a debug flag has no debug menu.

### Layout

All positions are logical panel pixels and are shared by picking and drawing:

- **Panel:** 208 wide (`panel_width`), centered; scale `min(2, viewport.x / 228, viewport.y / 440)`, so expanding a section never rescales it. 228 x 440 holds Lab's tallest panel, i4sim's with both sections open, MY DATA and VOLUME (425 high; 407 when measured in SMB-M87/Kinetra-Lab#975, before VOLUME, SMB-M87/Kinetra#355), and a margin. `half_extent()` grows as help sections expand.
- **Rows:** a title bar 22 high; `row_y()` is the top edge of a row's text: the first at 33, then every 18. The click band runs across the whole panel, from 5 above to 13 below a row's `y`, and reaches down to the next row's band, so a help section's lines belong to it.
- **Help sections:** 4 below where the next row would be; a collapsed section takes 18. Expanded lines come every 12, the first 18 below their heading; the next row follows 4 below the last line.
- **Action row:** `actions_y()`, 12 below where the next row would be; the panel ends 22 below it. The leave button (72 wide), RESUME and EXIT sit around `leave_x` (48), `resume_x` (120) and `exit_x` (176).
- **Zoom buttons:** around `zoom_out_x` (171) and `zoom_in_x` (187), 14 wide; each button's zone takes half the gap to the other.

`row_y()`, `actions_y()`, `half_extent()`, `expanded()` and the button centers expose the layout for tests and for callers that click or place things by it. A test or a tool reaches the screen through the panel itself, never through a copy of its layout. `row_point(viewport, row)` is where a click acts on a row: on its label, in the middle of its band, so it stays on the row whichever way the edges round (on a zoom row that is beside the buttons, so it does nothing). `row_point(viewport, row, x)` is the same height at panel x `x`, such as `zoom_in_x`, and `screen_point(viewport, point)` any panel point, such as `{resume_x, actions_y() + 3}`. `update()` and `draw()` map through the same function, so the point is what the panel draws and picks, and it follows the panel as help sections open and close.

**Layout and picking.** `layout()` computes every row's position; `update()` takes that layout *before* applying the click, so the click hits what was drawn in the previous frame, and `draw()` uses the same layout and click bands. An action row's informing text, when it wraps below the button, adds its lines to the row in `layout()`. The keyboard and gamepad focus (`navigate()`) runs only in a frame without a pointer press: a frame with a click takes the click alone, so a confirm never moves the rows under a click or presses a button twice.

### Throws and edge cases

- The constructor throws `std::invalid_argument` when a zoom, toggle, slider or action row follows a help section; for a toggle row without a flag, a slider row without a value, a zoom row without limits; for an action row without `on_press`, with an empty label or one wider than `action_label_limit`; and for a `LeaveAction` with an empty label, a label wider than 68 font pixels, or a request other than `menu` and `configurations`.
- `row_y`, both `row_point`s, `info_lines`, `info_origin`, `action_right` and `expanded` throw `std::out_of_range` for an invalid row index. For a row of another kind, `info_lines` is empty, `action_right` is 0 and `expanded` is false.
- A request stays set until the host acts on it once, or the session calls `clear_request()`, which is only for a session that serves the request itself and whose overlay outlives that action.

## Debug menu, help and text

![The debug menu in Doorway](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-debug-menu.gif)

*The GIF:* Shift+Ctrl opens the menu; the `[+]` stepper of UPS and of MOTION's MAX SPEED; AVOIDANCE choosing LEGACY and then RECIPROCAL again; the LAYERS section with its swatches; Shift+Ctrl closing it.

### Rows as data

[`kinetra/view/debug_menu.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_menu.h) describes a menu as plain data, without `Runtime`, so an application's logic layer builds and tests its menu headless. The values a row shows and changes stay the application's: a row only borrows them.

- **`DebugEntry`** is one row: `label`; `kind`; `action` (a click outside the buttons; empty on a row that only shows something); `active` (the state of every kind but `button`; empty counts as false); `value` (shown right-aligned, a number or a choice's name); `decrease` and `increase` (the `[-]` and `[+]` buttons exist only when set, either alone); `set` (takes a typed whole number and applies its own limits); `depth` (0 for a section heading and rows outside sections, 1 for a section's rows, 2 for an open list's values and a row's parts); `swatch` (a legend square at the right edge); `rule_above` (a line that sets commands apart from sections); `card` (an explain card, `<lab>.<kind>.<name>`, several rows may share) and `id` (the row's own stable id).
- **`DebugEntryKind`:** `button` (a command, no state), `check` (on or off, a check box), `choice` (one value of an open list, a radio mark) and `group` (a heading that opens and closes the rows below it).
- **`DebugFolds`** keeps one section and one list open and makes their heading rows: opening a section closes the other, a click on the open one closes it, and a list closes with its section. Sections and lists are known by their labels, which must be unique among their kind. It starts with the section its constructor names open (none for an empty name), and it is not copyable, because the rows it makes refer to it. `sections()` appends every section's heading and the rows of the open one; `choices()` appends a whole list: its heading, showing the current value's name, and, while it is open, one `choice` row per value.
- **`DebugChoices<Value>`** is what `choices()` takes: a setting's `label`, its `values`, the functions `name`, `current` and `choose`, a `depth` (1; the values one deeper) and a `card`. A click on a value passes it to `choose`, also when it is the value in effect, and closes the list.
- **`debug_check`, `debug_layer`, `debug_number`, `debug_count`** are rows over a borrowed `bool` (with a color swatch for a layer), `float` or `int`. A number steps by an amount or, when `geometric`, a factor (`DebugStep`) within inclusive limits, rounded to four decimals so a step up and a step down return to the same value instead of leaving the last bits of a float product. A count adds or subtracts one.
- **`debug_rate(label, get, set, minimum, maximum)`** is a row over a whole-number rate, such as ticks or frames per second: `[-]` and `[+]` halve and double it, a typed number sets it, and every new value is clamped to the limits, so the buttons work from a typed value. Doubling above the maximum stops at it without overflowing first. UPS rows use it, and `FrameRateSetting`'s FPS row ([runtime](Engine-runtime#sessions-and-timing)).
- **`debug_number_text`** writes three significant digits, and a whole number from 1000 on, short enough to end before the buttons.
- **`DebugSetter<Settings>`** makes rows over a settings value that its owner hands out as a copy (`get`) and takes back whole (`set`), such as settings a simulation validates before it applies them. `check(label, &Settings::flag)` flips a member; `number(label, text, decrease, increase)` shows a text of the value and applies the caller's edits, which keep their own limits and steps; `change(edit)` applies any edit the same way, for a choice list's `choose`. A click reads the value, changes the copy and passes it to `set`; what `set` does with a value it rejects is the owner's, and an exception from it reaches the caller. The rows hold copies of `get` and `set`, so the setter may be a temporary of one menu build.
- **`debug_row_labels(entries)`** gives every row's label and depth, for a tool or a test that finds a row by its label instead of its number.

Rows are rebuilt for every update and every draw, and after any of their functions ran, because open sections, open lists and current settings decide which rows exist. The functions in a row borrow the object that made it: call them only while it is alive. A row over a borrowed `bool` or `float` writes it directly; a row through a `DebugSetter` lets the owner validate first, which is what Kinetra-Lab's i4sim does with its motion settings.

**Row ids.** Every row may carry an `id`, `<lab>.<section>.<name>`: three or more nonempty parts of lowercase ASCII letters, digits and `_`, joined by dots (`debug_id_valid`), such as `dotio.systems.move_enemies`. `debug_id_part` makes a part from a label: letters in lowercase, digits kept, every run of other characters one `_`, none at either end (`RESET PARAMETERS` → `reset_parameters`, `UPS (1/s)` → `ups_1_s`; empty for a label without a letter or digit). An id is unique among the rows of a session: `duplicate_debug_ids` over the rows of every page and section names the repeats, each once, sorted, without empty ids. `find_debug_entry` finds a row by its id, or null (also for an empty id); it refuses a temporary vector, so the pointer never outlives its rows. The `card` is not the id: several rows may share one explain card, never an id.

### Steering through rows

[`kinetra/view/debug_steer.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_steer.h) lets a program switch a pipeline's systems by name and writes every change made through a row to the [run log](Work-workbench#the-run-log). Headless, like the rows.

- **`SystemSwitch`** is one system of a `Pipeline` in an application's table, one per system in tick order: `label` (in capitals), `index`, `row` (false for a system a setting already switches, which stays its switch, though the `systems off` line still names it) and an optional `name`. A `Pipeline` holds its systems by type, so the names live in the application's table, next to the pipeline's type. `system_name()` is the name or `debug_id_part(label)`.
- **`add_system_rows`** appends the check rows of the `SYSTEMS` section (`systems_section`, a debug function, never a setting), one per system with a row, at depth 1, in tick order; with an id prefix (`<lab>.systems`) each row's id is the prefix, a dot and the system's name. The rows borrow the pipeline, a `kinetra::Pipeline` or anything with its run-time switches (`SwitchablePipeline`).
- **`system_index`, `switch_system`** find a system by name and switch it; `switch_system` returns false and changes nothing for an unknown name, and with a `Log` writes a swap record (`op` `switch`, `old` and `new` whether it ran), with the same id even for a system without a row, and an empty id without a prefix.
- **`systems_off`, `systems_off_line`, `enable_systems`** give the labels of the systems that are off, the `systems off: …` line of a run's summary (empty when none is off, so an ordinary summary does not change), and switch them all on again, rowless ones included, so a reset run names no system off.
- **`log_swaps(rows, log, category)`** wraps every row's `action`, `set`, `increase` and `decrease`, headings (`group`) excepted, so each call that returns writes one record: level info, category `debug.swap` by default, message `swap`, at the log's tick, with the fields `id`, `label`, `op`, `input` (for `set` only), `old` and `new`. The state is the row's `value()` as text, else `active()` as a truth value; a button has none. A choice row logs the value of its list heading, so a pick reads `EASY` → `HARD`; without such a heading with a value, it logs its truth value.

The wrapper copies a row's `id`, `label` and state functions when it wraps, so set ids before wrapping, and wrap again whenever the rows are built anew. A call that throws writes nothing, and the exception passes on; while the log would not write the record (`Log::enabled()`), the wrapped function runs alone. The rows borrow the log, which must outlive them.

### Layer sets

[`kinetra/view/layer_set.h`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/layer_set.h) keeps which debug layers an application has on as one value, `LayerSet<Layer, Count, Parent>`, over the application's own enum of `Count` layers with the values 0 to `Count` - 1. The application holds one set: its debug menu changes it and its drawing code reads it, so no flag is copied from a panel to a view per frame. Which layers exist, their labels, their colors and which start selected stay the application's; a starting set is a constant, such as `Layers::all_except({Layer::heatmap})`, and a new set has nothing selected, which is what an application draws outside its debug mode.

![Demo's debug layers in Terrain](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-debug-layers.gif)

*The GIF:* VELOCITY, FORCES (which lists its parts SEEK, AVOIDANCE and RESULT while it is on), PATHS, COLLISION SHAPES and ACTIVE AGENTS toggled away from their defaults and back, HOME RANGE on, and the wheel zooming out over the streamed terrain.

- **`Parent`** is a `constexpr` function of the application that gives the layer a part belongs to, and the layer itself otherwise. Parts have no parts: a set with a deeper tree, or with a parent outside the enum, does not compile. Without it no layer has parts.
- **`selected`, `select`, `deselect`, `toggle`** act on one layer's selection, whatever its parent is; a part keeps its selection while its layer is off. **`shows`** is what the drawing code asks: the layer is selected, and when it is a part, so is its parent.
- **`LayerRow<Layer>`** is one row of the application's menu table: `label`, `layer` and an optional `swatch`. **`add_layer_rows(entries, layers, rows, depth)`** appends a check row per table row, in the table's order: a layer at `depth`, a part one level deeper and only while its parent is selected. The table need not hold every layer, so an application leaves out a part that does not apply at the moment.

A layer value outside the enum's `Count` values throws `std::out_of_range` and changes nothing; `add_layer_rows` throws before it appends a row. The rows borrow the set.

### The panel

[`DebugMenu`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_menu.h) draws those rows and maps clicks to them; all pointer input inside the panel is consumed, held fire included. A row is indented 10 panel pixels per `depth`; its mark (an arrow for a group, a box for a check, a ring for a choice; none for a button) sits in a 10-pixel column before the label; the value is right-aligned before the `[-]` and `[+]` buttons or the swatch. Text is dim on a row that only shows something; a row with buttons or `set` is live. The row under the pointer gets a band when a click would run its action, and a button lights up on its own.

A click on a button runs only `decrease` or `increase`. The gap between the buttons is split between them and the `[+]` zone runs to the panel edge, so a near miss still hits the closest button; a row without buttons keeps that zone as label.

**Typed numbers.** A row with `set` takes a typed number: digits typed while the pointer is on the row (`Input::text`) replace its value with the digits and a cursor, which marks them as not yet applied, at most `max_typed_digits` (seven, which reach a million; more are ignored). Backspace removes one, Enter passes the whole number to `set`, which applies its own limits, and Escape, moving the pointer off the row or hiding the menu discards it, so a half-typed number never applies. Only Enter applies: `UiAction::confirm` would take Space too.

The rows are built anew every frame, so the menu keeps the typed row's label as well as its index, and discards the number when another row takes that index, as an opened section can cause. While a number is typed, and on the frame a digit starts one, Enter applies it or Escape discards it, `keys_captured()` is true: the owner ignores that frame's keys and text (`without_keys`), so a digit or Escape does not also reach the application. `typing()` says whether a number waits for Enter.

**Showing it.** The menu has no key of its own: `SettingsOverlay::update_debug` shows and hides it, and so may any other owner through `visible`; a menu it hides discards the number being typed (`discard_typing()`, which an owner that stops updating a hidden menu calls itself). `entries_while_visible(menu, build)` builds the entries only while the menu shows; hidden, it takes no click and draws nothing, and the entries are built again on the frame after the shortcut shows it.

**Geometry.** `screen_origin` fixes the origin in screen pixels; a negative x keeps the default, right-aligned `screen_margin` (8) from the top-right corner. The scale is `min(1.5, viewport.x / 300, viewport.y / 420)`, so about as many rows fit a 540-pixel window as an 800-pixel one. The layout constants, in panel pixels, are public: `panel_width` (216), `heading_height` (20), `row_height` (16), `text_margin` (6), `text_top` (4), `indent` and `mark_width` (10), `stepper_width` (14) and `stepper_gap` (2), `increase_left` and `decrease_left`, `swatch_size` (7), `bottom_padding` (4), and `row_top()`, `label_left()` and `height()`.

A test or a tool clicks a row at `row_point(viewport, row)`, half way down the row at `label_left(0)`, which runs its action at every depth and takes digits typed for a row with `set`; a row past the last gives a point below the panel. `row_point(viewport, row, x)` reaches a part of the row, such as the middle of `[+]` (`increase_left + stepper_width / 2`), and `screen_point(viewport, point)` any panel point. Drawing and picking map through `screen_point`, so neither copies the layout. Outside a session frame, a menu placed at `SettingsOverlay::debug_menu_origin` gives the points of the menu a session shows. `explain(frame, viewport, entries, card)` registers the panel and each row's card while visible.

### Throws and edge cases

- `DebugFolds::choices` and `sections` throw `std::invalid_argument` for a missing function, before they append anything.
- `debug_number` throws `std::invalid_argument` for limits that are not finite and ordered, or a step that would not change the value (an amount not above 0, a factor not above 1); `debug_count` for limits that are not ordered; `debug_rate` for a zero minimum, limits that are not ordered or a missing function.
- `DebugSetter::change`, `check` and `number` throw `std::invalid_argument` for a missing function (and `check` for a null member), before they read or write.
- A system row for an index outside the pipeline throws `std::out_of_range` when it is read or clicked, as `Pipeline` does.

### Drawing kit, help and text

**Drawing contract.** `LaunchMenu::draw` draws a whole frame itself, from `begin()` to `end()`. Every other drawing function on this page draws inside a frame the caller began: `draw_line`, `draw_error`, `draw_help`, `error_panel::draw`, `InspectorView::draw`, `draw_inspector`, `DebugMenu::draw` and the `draw_debug_*` functions. What they take is borrowed for the call only, such as `draw_inspector`'s view, snapshot and frame times; `DebugMenu::draw` and `InspectorView::draw` take the same rows or area as the frame's `update()`.

- **[The UI kit's drawing](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/draw.h)** holds what the panels share: `draw_frame` with edges rounded to whole pixels, `draw_titled_panel` (body, title bar, outline) and the two button drawings, all in a [theme](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/theme.h)'s colors and icons. `ui::overlay_theme(runtime)` is the theme Kinetra's own overlays draw in: the Runtime's (`Runtime::theme()`), so one screen has one look; it is the one place that would keep them in Kinetra's own look instead. The overlays' `draw()` without a theme uses it. [Overlay style](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/overlay_style.h) keeps the old names: its panels and buttons draw in `overlay_theme()`, its colors stay thin aliases of the default theme.
- **[Help](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/help_view.h).** `draw_help` draws application-owned help lines in a `HelpStyle`, in screen space after the world: the lines 10 panel pixels apart when expanded, the first in the heading color, or only the collapsed line (`H: SHOW CONTROLS` by default, 108 wide). The panel is 286 wide at `origin` (4, 4), its first line at `text_origin` (10, 10); an `expanded_height` of zero sizes it to the lines. The line views must stay valid during the call. `explain_help` registers the panel with `style.card` (empty for none). `help_scale` makes `reference_view` (300 x 210 panel pixels) fill the window, at most 2x, and `help_rect` gives the rectangle. `HelpOverlay` holds `expanded` and toggles it when `UiAction::help` (H) starts. Help never captures input; the application's bindings stay its own.
- **[Text](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/bitmap_text.h).** `draw_text(runtime, text, origin, scale, color, effects)` draws UTF-8 text with the UI font, Nunito SemiBold baked into a signed distance field ([font.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/font.h), [fonts](Resources-fonts)), in logical screen pixels and sharp at any scale. `origin` is the top left of the capitals, which stand `font::cap_height` (7) font pixels tall, so `scale` keeps the meaning it had with the bitmap font; descenders and accents reach past that box.

  The font is proportional and kerned: `text_width` measures a text in font pixels at scale 1 and is `constexpr`, and `fitting_prefix` gives the longest start that fits a width without splitting a character. Text aligned to a right edge or centered is measured with `drawn_text_width(runtime, text)` instead, which gives `bitmap_text_width` when `draw_text` falls back to the bitmap font, so the drawn text ends where the layout expects; wrapping and fitting keep `text_width`. It covers ASCII, Latin-1 and the marks `– — ‘ ’ “ ” … €`; any other character, and invalid UTF-8, draws as `?`.

  `TextEffects` adds an outline and a shadow, each in font pixels. The 5×7 bitmap font stays as `draw_bitmap_text` and `bitmap_text_width`, with `glyph(char)` and `draw_glyph` for one bitmap: a pixel style, and the fallback that `draw_text` takes when the context cannot compile the distance-field shader (`Renderer::text_available()`).

## Agent inspector

![The inspector in Doorway](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-inspector.gif)

*The GIF:* a click on an agent opens the inspector at the top right; FRAME TIMES in the settings panel puts the frame-time graph below it; a click on another agent switches it; its X closes it. Demo offers the check LOCKED beside the X.

**What it shows, and where it reads it.** The inspector reads nothing from the world itself. The application owns the selection, picks what can be selected and how (Kinetra-Lab's labs pick a body by a click on it), and, every frame, builds one [`InspectorSnapshot`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/inspector.h) of the selected object at that instant: a `title` for the fixed title bar and `groups` in reading order, each with an optional `heading` and its `rows`. The snapshot owns all its text and needs no runtime, so headless callers use it too.

An `InspectorRow` is a `label`, a display `value` with its units in the text, and the same value as data (`typed`, an `InspectorValue`: nothing, a truth value, a whole number, a number or a vector in the text's units, or text). A program reads the data instead of parsing the text ([control](Engine-control)). The `inspector_row` overloads fill both from one value: a floating-point number through `inspector_number` (locale-independent, five significant digits by default, clamped to what a double can represent) and its unit; a vector through `inspector_vector`; a whole number as a `std::int64_t`, or as its text for an unsigned number above that range, so the data never contradicts the text; a truth value as `on` or `off`, unless a text is given.

**The view.** [`InspectorView`](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_view.h) anchors the snapshot to the top right of the area the caller gives, in logical window pixels, aligned inward to whole pixels so input and drawing see the same pixels. A row's label takes the left half of the text width less a gap; its value starts at the middle; both wrap to fit, and an empty text still takes one line, so its row keeps its place. The wheel scrolls the rows, and the close button stays fixed. `bounds()` is a zero-sized box when the area cannot fit a title bar and a row.

Use the same area when drawing and handling input. `update()` returns an `InspectorInput`: `captured` tells the caller to suppress pointer actions in the world; `close` asks it to clear its selection. A snapshot whose `lock` holds a value shows a check LOCKED left of the close button, checked when it is true; a click on it gives `toggle_lock`, and the caller turns its own lock over. What locking does is the application's: Kinetra-Lab's labs keep the camera on the selected body. Call `reset()` on a selection change, to return to the first row. `explain()` registers the panel, its close button and its LOCKED check with the ids of `InspectorCards`, and nothing when the panel does not fit.

**Its place.** `inspector_area(menu, viewport, frame_times, bottom_space)` ([inspector_layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_layout.h)) is the space right of the debug menu, `inspector_margin` (8) from what lies beside it (with the menu hidden, from the window's left edge), above the frame-time graph when it shows and above a strip of `bottom_space` pixels the application keeps for its own text. It starts `inspector_margin` below the top and ends that far from the right edge, and it never reaches below the middle of the window (less the margin), so the center of the world stays reachable while inspecting. `draw_inspector` draws the inspector there and the graph below it, scaled into that space (`inspector_graph_scale`, in [0, 1]); without a view or a snapshot only the graph, in its usual corner; without frame times, no graph.

## HUD text and errors

An application's HUD is the text it lays over its view, outside any panel. [hud_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/hud_text.h) gives every application and the launch menu the same HUD style, so an error reads the same everywhere:

- **Lines.** HUD text uses `hud::text_scale` (1.5) and `hud::line_height` (20 screen pixels: the 7-pixel glyph at that scale plus a gap), at `hud::margin` (10) from the left and right. `line_top(viewport, line)` counts lines from the bottom, 1 being the lowest; `lines_below(viewport, top)` is how many whole lines fit below `top`, zero when `top` is at or below the bottom; `line_width(width)` is the font pixels a line may take, never negative. `draw_line` draws one. Statistics are yellow (`statistics_color`) on the lowest lines.
- **Glyphs.** The bitmap font covers every printable ASCII character: letters, digits and all punctuation, so a message such as *expected '[', '{', or a literal;* shows the token it names in the fallback too, and a pixel-style hint such as Dotio's *Press ? and rest the pointer on anything* keeps its `?` (Kinetra-Lab#845).
- **Wrapping.** `wrap(text, max_width)` breaks at the last space that fits and drops the spaces at the break; a word wider than a line, or a break before the first word, cuts at the line's end between two code points. A line holds at least one character, so wrapping always moves forward; empty text gives no lines, and the views point into the text.
- **Errors.** An error is red (`error_color`), clear beside the yellow statistics, in the same font and size, on the lines directly above them. `draw_error(runtime, message, line, max_lines)` wraps the message to the window's width, puts its last line on `line` and the others above, cuts a message that needs more than `max_lines` with `cut_mark` (`...`, or as much of it as fits), and returns the lines drawn, so the caller places its next text above them. An empty message, or a window too narrow for text, draws nothing. `error_lines` gives those lines without drawing, for tests; none is wider than the width it is given.

**Error panel.** A screen without HUD lines to spare, such as a launch menu, shows its error in a panel instead ([error_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/error_view.h)): at the bottom of the window, as wide as it less the HUD margin on each side, as high as the message needs up to the whole window, with the inspector's title bar, close button and scroll bar so the two panels read as one kind. Its edges are whole pixels, so input and painting agree. The panel is a zero-sized box for an empty message, or for a window too small for a title bar, one line and a text area of a few characters.

A message longer than the window scrolls: the caller keeps the first line shown, `error_panel::update` moves it with the wheel while the pointer is on the panel and returns it as `first_line`. It is a fraction, so that a touchpad's small steps add up, kept within the message, and one wheel notch moves one line: an error has few lines, each worth reading. A positive wheel scrolls toward the message's start. `draw` shows the lines from its whole part, so no part of a message is out of reach at any window size; `lines` and `visible_lines` give what it holds and shows. The caller keeps `first_line` until the message changes; a value that is not finite counts as 0. `close_bounds` is a zero-sized box when the panel has none.

A caller may name a region to keep clear, such as a menu's buttons: when the panel would cover it at the bottom, it sits directly above it, a margin away, if the whole message fits there, and only a longer message covers it. Every function takes the same region, so they agree on the panel. `error_panel::update` returns `captured` while the pointer is on the panel and `close` for a click on the button; the caller then removes the message. `LaunchMenu` uses it for its error.

**Throws.** `wrap` and `error_lines` throw `std::invalid_argument` for a width that is not positive; zero `max_lines` gives no lines.

## Presentation helpers

Header-only helpers for the glue every interactive session needs:
- `zoom(camera, steps, limits)` ([camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h)) applies `zoom_factor` per wheel step and clamps to `ZoomLimits`. Zero steps still clamp, so new limits take effect at once.
- `RateCounter` ([timing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/timing.h)) turns counted frames, updates or decisions into a per-second rate over fixed windows (0.5 s by default).
- **A session's frame.** Five small pieces serve the frame of any session with a debug menu and a settings panel. `entries_while_visible(menu, build)` ([runtime/debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_menu.h)) builds the menu's entries only while it shows. `without_keys(input)` ([input.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/input.h)) is the frame's input without the keys a typed number took. `timed_ticks(budget, advance)` ([timing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/timing.h)) runs the frame's ticks and tells the `TickBudget` what they cost.

  `ModalPause` ([modal_pause.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/modal_pause.h)) pauses while a modal panel is open: `update(open, paused)`, once a frame after the panel's own update, pauses on the frame the panel opens and restores the pause state it had then on the frame it closes. Since the panel captures the input, nothing unpauses behind it, so no simulated time passes. It knows no panel, only whether one is open. It writes the paused state of a `TimeControl` ([time_control.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/time_control.h)), which holds the user's pause, a queued single tick and a slow-motion speed, and gives the frame's `RunClock` its `RunMode` (`mode()` consumes the queued tick) and its rate (`rate(base)`, the base rate times 1, ½, ¼ or ⅛).
- **Menu rows.** `DebugFolds::sections` appends every section's heading and the rows of the open one; `debug_layer` is a check row with a swatch of the layer's color over one flag, and `add_layer_rows` ([layer_set.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/layer_set.h)) lists the rows of a whole `LayerSet`; `ZoomControl` ([zoom_control.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/zoom_control.h)) is the zoom row, whose buttons collect steps for the frame's `zoom()`. The labels are the application's.
- **The camera for one frame.** `ScopedCameraShift` ([camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h)) moves the camera for one frame's drawing and puts it back, also after a throw. `Camera2D::world_length(pixels)` is the world length that a number of pixels covers at the camera's zoom, for a line that keeps its width on screen, and `pan_step(camera, elapsed, pixels_per_second)` is how far a camera pans in a frame at a speed in pixels, with a long frame capped at a tenth of a second.
- **Outlines.** `draw_debug_circle` (32 segments) and `draw_debug_box` (half extents, rotated by an angle in radians) ([debug_shapes.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_shapes.h)) draw collision outlines in world coordinates, two pixels wide at every zoom, without covering the body.
- **A body's own lines over that body.** `polyline_within(start, points, radius)` ([math.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math.h)) is the part of a route inside a circle. `draw_debug_route` draws a route `width_pixels` wide on screen at every zoom, with `to_world` mapping the caller's own space (legacy pixels, a factory floor with y down) to the world, `std::identity` when they are the same. `draw_debug_line_within` and `draw_debug_arrow_within` draw the part of a line or arrow within a radius of its start, edges included: the whole arrow when it ends inside, otherwise its shaft up to the edge.

  An application draws its routes under its bodies and then these starts over each body, so no route hides a neighbor and each stays visible on its owner. Kinetra-Lab draws its velocity and force arrows over the bodies instead: they are short, and one that ended under a neighbor would not say how it ends.
- **Trails and labels.** `Trail` ([trail.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/trail.h)) keeps where a body was during the last seconds of a time the caller supplies, dropping older points on each `add` and starting again when the time goes back; the newest point's time replaces that point, so a caller that adds once per frame keeps one point per update. `draw_debug_trail` draws it as a line a number of pixels wide that fades to transparent at its oldest point, so the direction of travel reads without arrows; fewer than two points draw nothing. `draw_debug_label` draws a short text in the bitmap font at an `offset` in screen pixels beside a world point, on whole pixels, such as the time until a predicted contact.
- **Names over many bodies.** `LabelStack` ([label_stack.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/label_stack.h)) places labels in screen pixels without a window: a label stands centered above its anchor at the style's `offset` (16 pixels up by default), and while its text box, grown by `margin` (3) on every side, overlaps a label placed before it, it moves up by `step` (14); touching counts as overlap. It moves at most once more than there are earlier labels and then stays, also where it still overlaps, so a frame never loops on a dense scene.

  `DebugLabels` draws with one, per frame, borrowing the Runtime and reading its camera on every `add`, so make one per frame after the camera is set; it is not thread-safe. For each `add(text, world_point)` it draws a leader line from the point to the middle of the text's bottom edge, then a box behind the text padded by `pad_side` (3), `pad_above` (3) and `pad_below` (4) (which hides the leader under the text), and the text at `scale` (1), with a leader `leader_width` (1) wide; a label is as wide as its characters' cells, six font pixels each, and seven high. Labels are drawn in the order added, so the leader of a label that moved up crosses the labels below it. The defaults of `LabelStackStyle` and `DebugLabelStyle` are the sizes and colors Kinetra-Lab's i4sim names its movers and producers with; the same calls draw the same pixels as i4sim's own code did.

  `DebugLabels` throws `std::invalid_argument` for an invalid stack style, a scale that is not finite and above zero, or a leader width or padding that is not finite and at least zero; `add` throws it, drawing nothing, for a point the camera maps to no finite screen point.
- **Debug arrows.** `debug_arrow(position, vector, reference, pixels_per_unit, style)` ([debug_arrow.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_arrow.h)) gives an arrow's shaft and head in world coordinates without a window, or nothing for a zero vector, so every application draws velocities and forces alike and can draw the part of an arrow within its own body from the same numbers. An arrow is exactly as long as its vector, with no shortest length, and its strokes are fractions of `reference`, a world length: it scales with the world as the bodies do, so the picture is the same at every zoom.

  Only a shaft thinner than one pixel is widened to one, because a thinner line is not drawn, and an arrow shorter than twice its head is the whole arrow scaled down, so the head never reaches past half of it. The application gives the length a meaning: `arrow_vector(value, limit, reference)` is `value * reference / limit`, one `reference` long at the limit and longer above it, zero for a limit that is not positive. So a velocity reads against the top speed and a force against the largest acceleration.

  An `ArrowStyle` has a shaft `width` (0.04) and a `head` length (0.14), both fractions of the reference, a `head_angle` (0.6 radians) and `filled_head`: a filled triangle that the shaft ends at, or two lines from the tip that the shaft runs through; every value must be finite and positive, and the angle below a quarter turn. Three styles keep the roles apart: `velocity_arrow` (a thin shaft and a short filled head), `force_arrow` (a wider shaft and a longer filled head, so it never looks like a velocity) for one part of what changes a velocity, and `result_arrow` (wider still) for the change that is applied. `draw_debug_arrow(runtime, position, vector, reference, color, style)` in [debug_shapes.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_shapes.h) draws one; its overload for a `DebugArrow` draws an arrow already computed.

  A `DebugArrow` is in world units: the shaft runs from `start` to `shaft_end` (the tip for line heads, the middle of the head's base for a filled head), `width` wide; the head is the triangle `tip`, `left`, `right`, with `left` on the left of the arrow's direction, and line heads draw from `tip` to `left` and to `right`; `length()` is the distance from start to tip.

## Tests

| Behavior | Suite | Needs a window |
| --- | --- | --- |
| Menu paging and configuration, sections as rows and the sections refused, the error panel and its capture over the menu, `SessionHost` transitions and the requests its `step()` serves, an application's row accent from its theme, debug-menu clicks, row points, buttons and scale; the menu answers its actions and no other key | `kinetra_launcher` ([launcher_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/launcher_tests.cpp)) | No |
| Overlay layout, rows, row points, capture and actions, Ctrl and Shift+Ctrl, showing and hiding the debug menu, the toolbar's time controls by click and tap; help, settings and debug shortcuts as their actions and no other key | `kinetra_settings_view` ([settings_view_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/settings_view_tests.cpp)) | No |
| Glyph table, font metrics and UTF-8, HUD lines and error wrapping, zoom stepping, rate counter, frame limiter, debug folds, choice lists and rows, rows through a setter | `kinetra_presentation` ([presentation_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/presentation_tests.cpp)) | No |
| Label placement: offset, steps up, margin, the bound on moves, invalid input, on the screen as it is and scaled and moved | `kinetra_label_stack` ([label_stack_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/label_stack_tests.cpp)) | No |
| The UI kit's rectangles, rows and columns by width, rounded outlines, placements of movable elements (anchors, `placed`, `placement_of`, `snapped_drop`, `kept_inside`), the default theme and calm mode's theme (`theme_for`), and the explain card catalog with Kinetra's generated card header | `kinetra_ui_layout` ([ui_layout_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/ui_layout_tests.cpp)) | No |
| The UI kit's panel, button, slider, list, text field, card, legend, named bar, object tag, minimap and time controls: input, text editing by code points, wrapping, folding, size at any zoom and the cards they register; a focused list and text field answer their actions and no other key. The picture card, its overlay and `clipped_lines()`: their layout at several widths, the overlay kept inside the window, the lit look and presses. The end screen: its layout at a desktop and a phone size, the lock and fresh presses | `kinetra_ui_widgets` ([ui_widgets_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/ui_widgets_tests.cpp), [ui_cards_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/ui_cards_tests.cpp), [ui_end_screen_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/ui_end_screen_tests.cpp)) | No |
| Color vision: the simulation of the three dichromacies, OKLab distances and mixes, the clash check, and the default theme's colors with a meaning passing it | `kinetra_ui_layout` ([color_vision_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/color_vision_tests.cpp)) | No |
| Explain mode: the rest before a card, the top-most element, world objects through the camera, input passing through, placement on screen, the check for elements without a card, the `?` button without a tour, the indicator's border and badge, the last device, and the card clear of the badge | `kinetra_ui_explain` ([ui_explain_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/ui_explain_tests.cpp)) | No |
| A layer set's selection, its parts and what it shows, values outside the enum, and the menu rows derived from it | `kinetra_layer_set` ([layer_set_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/layer_set_tests.cpp)) | No |
| Row ids (form, parts from labels, repeats, lookup), system rows and switching by name, and the swap records of every kind of row at their tick | `kinetra_debug_steer` ([debug_steer_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/debug_steer_tests.cpp)) | No |
| `run_session` and `run_launcher` requests, menu key and Escape policy; the launcher's menu in the theme and an application's accent stripe; the drawn panels, the error panel and a HUD error among them; the UI kit's frames and widgets; the toolbar's time controls, pause turning to play; debug labels; bodies and their headings; the renderer's opacity; frame pacing | `kinetra_engine_graphics` ([runtime_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/runtime_tests.cpp)) | Yes |

The external consumer links the public launcher, session and overlay API. Commands are in [testing](Tools-testing).
