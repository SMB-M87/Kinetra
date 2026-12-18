# Names to carry

Not published: the removed comments that name a unit, an ownership rule or a precondition (words such as *must*, *owns*, *non-null*, *metres*, *seconds*, *radians*), per source file and line, written by `tools/strip_comments.py --names` (SMB-M87/Kinetra#438). A rename or a small type that makes one visible in the code is a follow-up issue; the rest goes to its module page (SMB-M87/Kinetra#440).

### `.github/workflows/ci.yml`

- 24: # A newer push to a pull request cancels the run before it. On main every run has its own group,
- 80: # This run uses the pull request's own copy of the filter. A broken pattern or
- 81: # decision must not skip builds, so it first has to keep every one of these paths.
- 103: # The wiki branch's pages: main's wiki URLs must name them, and they must hold against this tree.
- 153: # The mirror gets 90 seconds of the step's 15 minutes to deliver the indexes and the
- 154: # packages, which took about ten seconds in the runs measured on 2026-11-26; a stalled
- 212: # The wiki branch's pages: main's wiki URLs must name them, and they must hold against this tree.
- 371: # One toolchain's failure must not cancel the other's run, which may show another fault.
- 406: # installs its own toolchain's builds; Mesa supplies the software OpenGL.
- 442: # own has no OpenGL 3.3. Every test executable is written to the build directory.
- 458: # The same graphics case without Mesa's opengl32.dll beside it gets Windows' own OpenGL
- 459: # 1.1. It must fail with the runtime's error, not pass (which would mean the cases above
- 501: # 17 to 20 minutes on this runner (measured 2026-12-11), the build 24 seconds with a warm cache,
- 506: # own token reads Lab, also on a fork's pull request. On a push to main it builds the pair of
- 630: # cancelled run this job must still run and fail.

### `.github/workflows/discussion.yml`

- 3: # the work with the workflow's own token, so a post appears as github-actions[bot] and never
- 8: # gh api -X POST repos/<owner>/<repo>/actions/workflows/discussion.yml/dispatches \

### `.github/workflows/lab-pointer.yml`

- 5: # own pointer. See https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#changes-across-kinetra-and-lab.
- 8: # with Contents and Pull requests read and write. The workflow's own token cannot write to

### `.github/workflows/project-sync.yml`

- 12: # owner with the scope project and nothing else. The board belongs to an account, which the
- 13: # workflow's own token cannot reach. GitHub turns off the hourly run after 60 days without

### `.github/workflows/prune-branches.yml`

- 1: # Prunes branches that hold no commits of their own (SMB-M87/Kinetra#443). A branch disappears

### `.github/workflows/record.yml`

- 4: # A workflow of its own, not a job in ci.yml: it also runs when the description is edited, which
- 5: # must not restart the build. It is not part of the required "checks"; merge_pr.py still refuses

### `.github/workflows/usage.yml`

- 7: # Needs no secret: both repositories are public, so the workflow's own token reads them, and

### `.github/workflows/wiki-history.yml`

- 7: # merges it once CI passes. Kinetra-Lab runs the same script in a workflow of its own. See
- 16: # it. A pull request opened with the workflow's own token would not start CI and so could
- 17: # never merge. The wiki is pushed with the workflow's own token. GitHub turns off the hourly
- 45: # contents: write lets the workflow's own token push the wiki; WIKI_TOKEN opens the pull request.

### `CMakeLists.txt`

- 95: # (the project's own code over POSIX sockets and Winsock). Headless, so every lab links it.
- 241: # kinetra_add_doctest does it, so its split entries must fail end to end.

### `cmake/KinetraTesting.cmake`

- 13: # [LIBRARIES <targets...>] [LABELS <labels...>] [TIMEOUT <seconds>])

### `cmake/KinetraWarnings.cmake`

- 7: # Kinetra applies it to its own targets; Lab applies it to its application
- 8: # directories with its own options, so each repository decides when warnings
- 28: # RECURSE also in its subdirectories. Must be called after those targets exist.

### `include/kinetra/control/interpreter.h`

- 38: /// has. The functions and pointers must stay valid while the interpreter lives.
- 47: /// The inspector's details of the object that `inspect` names, in the application's own
- 67: /// | Command | Does | Answer's own keys |
- 128: /// Forgets what an earlier caller left: drops the queued lines, and a waiting command still

### `include/kinetra/control/socket.h`

- 3: // 127.0.0.1 only. The project's own code over POSIX sockets and Winsock; no library.
- 64: /// gets only its own answers. Waits at most `wait` for a line when nothing is queued. Returns

### `include/kinetra/experiment/cma_es.h`

- 15: /// The parameters live in the unit cube [0, 1]^n; the caller scales each to its own range. The
- 20: /// its faces, and the reflected point is both what the caller evaluates and what the update
- 23: /// A result depends only on the settings and the values told: the strategy draws from its own
- 64: /// The seed of the strategy's own generator.
- 81: /// The caller loops: ask() for the generation's candidates, evaluate each, tell() their values
- 113: /// the minimum, which needs no evaluation of its own.

### `include/kinetra/experiment/runner.h`

- 13: /// The runner of an experiment: every variant × scenario × seed, each run on its own on a pool
- 16: /// It knows no lab. What a variant, a scenario and a run are is the caller's: a run is a
- 19: /// and replay commands stay with the caller.
- 57: /// order. `task` runs concurrently with itself for different indices and must synchronize
- 78: // Each run fills its own slot, so no two threads write the same element.

### `include/kinetra/experiment/statistics.h`

- 14: /// a pure function of its arguments: the bootstrap draws from its own generator, seeded from
- 17: /// C libraries in the last bit. Every value must be finite; a function throws
- 70: /// Which of them is a win depends on the metric's direction, which the caller knows.

### `include/kinetra/runtime/audio.h`

- 15: /// again. Use from the thread that owns the Runtime; the mixing runs on SDL's audio thread.

### `include/kinetra/runtime/body_view.h`

- 36: /// Header-only; local_extents() is defined in Kinetra::Simulation, which a caller links too.

### `include/kinetra/runtime/debug_menu.h`

- 40: /// a number is typed the menu takes the keyboard: keys_captured() tells the caller to
- 44: /// scale() converts to screen pixels. The panel is not opened by a key of its own:
- 45: /// SettingsOverlay::update_debug() shows and hides it, and so may any other owner through
- 124: /// pointer is over the visible panel, so the caller must ignore that pointer input; see
- 156: /// start or at its end, or a digit started one: the caller must ignore that frame's keys

### `include/kinetra/runtime/debug_shapes.h`

- 33: /// Outline of a box with half extents `half`, rotated by `angle` radians, at a two-pixel
- 67: /// at every zoom: a route of a debug layer. `to_world` maps a point of the caller's own
- 128: /// the point to the middle of the text's bottom edge, under its own box. Labels are drawn in
- 181: /// that lies within `radius` of its start, edges included: a body's own line drawn over

### `include/kinetra/runtime/detail/batch_renderer.h`

- 20: /// from construction to destruction. Not copyable: it owns its OpenGL objects.
- 65: /// first, so the draw order holds. Requires glyphs_ready().

### `include/kinetra/runtime/detail/frame_loop.h`

- 9: /// is the count of frames the host reports, which the step itself raises. The step owns
- 18: /// the code after it does not run, and the caller's `main` keeps its stack, so what `main`
- 21: /// into the browser's frame callback, where no caller can catch it: it ends the page, which

### `include/kinetra/runtime/detail/frame_pacer.h`

- 20: /// accepted a swap interval. `refresh_interval`: seconds between refreshes of the
- 42: /// Seconds between frames that the pacing aims for (kinetra::FramePacer::frame_interval).
- 47: /// Seconds between refreshes of the display, as given at construction.
- 52: /// Records `seconds` for every frame instead of the measured time, or measures again for
- 68: /// Paces frames while pacing() is `limited`; its times are seconds since `epoch_`.

### `include/kinetra/runtime/detail/frame_reader.h`

- 24: /// caller's OpenGL read state.

### `include/kinetra/runtime/detail/window.h`

- 26: /// Input, and presenting. Own on the main thread; only one may exist at a time. The context
- 61: /// Seconds between refreshes of the display that shows the window now; 1/60 when SDL

### `include/kinetra/runtime/engine.h`

- 26: /// audio() plays sound effects. Own on the main thread; only one Runtime may exist at a time.
- 43: /// (`runtime.window`), as warnings to `log` (simulation/log.h), which the caller owns and
- 44: /// keeps alive for the Runtime's lifetime; without one, to a log of its own that writes
- 55: /// Disable Escape shutdown when the application supplies its own exit action.
- 61: /// actions of its own reads them with read_actions(). The reference stays valid for the
- 82: /// Runtime's camera. Call between begin() and end(); `draw` must call begin() before it
- 105: /// Makes `theme` the look from the next drawing call on. Calm mode is the caller's to
- 107: /// registered application's theme when it starts and its own when it returns.
- 110: /// The view used by all drawing calls. poll() sets its viewport; the application owns

### `include/kinetra/runtime/error_view.h`

- 20: /// The pointer is over the panel. The caller keeps the pointer from what lies below.
- 22: /// The close button was clicked. The caller removes the message.
- 24: /// The first line to show next: the caller's, moved by the wheel while the pointer is on
- 26: /// the panel shows from its whole part. The caller keeps it until the message changes.

### `include/kinetra/runtime/font.h`

- 52: /// forward and never reads past the end. Requires `at < text.size()`.

### `include/kinetra/runtime/frame_pacer.h`

- 30: /// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
- 49: /// Seconds between frames that end() aims for: one over the refresh rate of the window's
- 58: /// Seconds between refreshes of the window's display when it was opened, 1/60 when that is
- 64: /// fix_frame_times(seconds), every new entry is `seconds`. The reference stays valid for
- 67: /// Makes end() record `seconds` in frame_times() for every frame instead of the measured
- 76: /// Paces with `pacer` and asks `window` for VSync, both owned by the Runtime, which

### `include/kinetra/runtime/frame_reader.h`

- 32: /// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
- 54: /// Reads with `reader`, owned by the Runtime, which outlives this.

### `include/kinetra/runtime/frame_time_graph.h`

- 20: /// Frame time at the top of the bar area, in milliseconds.

### `include/kinetra/runtime/help_view.h`

- 54: /// line. The first line uses the heading color. The views must stay valid during the call.

### `include/kinetra/runtime/hud_text.h`

- 110: /// pixels, inside a frame the caller began.
- 118: /// Returns the number of lines drawn, so the caller can place its next text above them; an

### `include/kinetra/runtime/inspector_layout.h`

- 10: /// frame-time graph and above a strip that the application keeps for its own text. Needs the
- 31: /// application keeps at the bottom of the window for its own text, and above the graph when

### `include/kinetra/runtime/inspector_view.h`

- 15: /// The pointer is over the panel. The caller suppresses world pointer actions.
- 17: /// The close button was clicked. The caller clears the selection.
- 19: /// The check LOCKED was clicked, which shows only for a snapshot with a lock. The caller
- 24: /// Scrollable inspector anchored at the top right of a caller-provided area, with a close button
- 26: /// window pixels. The application owns the selection and the snapshot.

### `include/kinetra/runtime/launcher.h`

- 16: /// its own name through Session::title().
- 20: /// `configuration`, it opens a page of its own `entries`, or it only informs, with `text`.
- 38: /// Card name; must not be empty.
- 55: /// The application's own color on its card of the application list and its overlay: the
- 90: /// A slot past the page's last card is the caller's to ignore.
- 110: /// application list. The launcher's own menu.
- 113: /// a session shows inside itself and leaves through its own request, such as a catalog
- 119: /// Value-owned registration metadata; configuration names have no engine semantics.
- 123: /// a page of its own and so on. Each page is a shelf of picture cards (MenuLayout), page_size to
- 169: /// True when the last update() clicked the close button of the error panel; the caller
- 174: /// and a key do not count. For the owner's click sound: run_launcher() plays
- 181: /// owner leaves the menu for the launcher, as it does for exit_requested().
- 292: /// given. Must not return null. Exceptions propagate to the caller of start().
- 295: /// (Runtime::set_theme()) when the application starts, and gives the launcher's own back when
- 300: /// is highlighted (SessionHost::preview()), for previews that need their own options, such as
- 303: /// seconds to build; one that throws a std::exception keeps it too. An empty function (the
- 322: /// The session asked to exit. It is still alive; the caller ends its loop.
- 328: /// Owns at most one session, and in the menu at most one preview: the session of the highlighted
- 348: /// and in `menu` (LaunchMenu::replace_choice()), which must be a menu of this host's
- 355: /// The running session, or null in the menu. Owned by the host.
- 367: /// refresh left fewer. `menu` must be a menu of this host's choices(); `exit` is left to the
- 368: /// caller. Returns what that left behind.
- 373: /// preview of the last one and creates its own through the registration's
- 412: /// false leaves leaving to the session's own requests, SessionRequest::menu and
- 427: /// `bindings` adds the menu key and the Escape policy. Factories own application
- 441: /// running session are the session's own to sound.
- 447: /// session's advance or render) cannot reach the caller: it ends the page, which shows the

### `include/kinetra/runtime/overlay_style.h`

- 4: // draws with them. Kinetra's own overlays draw through the kit with a ui::Theme, so since the

### `include/kinetra/runtime/renderer.h`

- 28: /// Width in pixels.
- 30: /// Height in pixels.
- 60: /// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
- 69: /// Filled rectangle of `half_extents` world units, rotated by `angle` radians.
- 71: /// Filled convex polygon in world coordinates; caller supplies convex ordered vertices.
- 94: /// own answer again. For tests and checks of a layout under the fallback.
- 108: /// Draws into `batch` through `camera`, both owned by the Runtime, which outlive this.

### `include/kinetra/runtime/session.h`

- 15: /// Application-owned behavior. The host owns one session at a time on the runtime thread.
- 19: /// Advances by `elapsed` seconds with this frame's input. The camera is the host's.
- 29: /// Whether Escape closes the window while this session runs. Sessions with their own
- 40: /// the caller: it ends the page, which shows the shell's error line.

### `include/kinetra/runtime/settings_view.h`

- 28: /// Check box and label over a borrowed flag. The flag must outlive the overlay's update()
- 42: /// The value always ends clamped to `range` and on a step (ui::slider_value()). It must
- 53: /// CALM MODE in every application. `settings` must outlive the overlay; an application keeps it
- 60: /// labelled SOUND in every application. `settings` must outlive the overlay, as for
- 68: /// silent without switching sound off. `settings` must outlive the overlay, and the application
- 75: /// collapsed and keeps its own expanded state.
- 91: /// event that caused it, such as a browser's file picker, acts in that call. `on_press` must
- 105: /// The explain cards of the settings overlay's own parts, by id; an empty id is a part without
- 106: /// a card. The rows carry their own.
- 119: /// its own choice of variant names that choice and asks for SessionRequest::configurations.
- 128: /// Modal settings panel that applications fill with their own rows.
- 130: /// Kinetra owns the title bar, the closed-state toolbar (SETTINGS, a cell for the application's
- 133: /// Shift+Ctrl for the debug menu. Applications own the rows. Layout is in logical panel pixels and is shared
- 135: /// including the click that closes it. Why Kinetra owns the panel:
- 155: /// application's own help button) and the DEBUG cell (from `help_button_right`), and the
- 158: /// put its own buttons on the same row: its help button in the help cell, others right
- 166: /// Takes the rows in display order. `debug_mode`, if given, is borrowed and must outlive
- 196: /// the pointer is on the button or on the menu, so the caller must ignore that pointer
- 208: /// lines) with its own card, and the action buttons, with their ids from `cards`.
- 220: /// screen of its own does, and whose overlay outlives that action.

### `include/kinetra/runtime/sound.h`

- 39: /// seconds from the start of the effect; the tone sounds from `delay` to `delay + attack + hold + release`.
- 68: /// The longest each of a tone's times (delay, attack, hold, release) may be, in seconds.
- 74: /// value that an application keeps as a constant; Kinetra's own palette is in `sounds`.
- 88: /// Whether the UI kit's own sounds play (sounds::ui): the click, hover and start
- 91: /// SMB-M87/Kinetra#416 until then); an application's own cues (sounds::hit() and the like) do
- 202: /// A thump: a sine that falls from `from` to `to` Hz while it dies away over `ring` seconds.
- 258: /// the caller serializes play() and the setters with mix(), as Audio does with SDL's lock.

### `include/kinetra/runtime/ui/cards.h`

- 51: /// Whether the card shows its lit look: the pointer is over it, or the caller passed `lit`.
- 70: /// The 16:9 slot for the picture, or for a scenario the caller draws there.
- 93: /// (a null picture leaves the slot dark, for the caller to draw a scenario in); `name` as the

### `include/kinetra/runtime/ui/draw.h`

- 17: /// The theme Kinetra's own overlays draw in: the settings overlay, the debug menu, the
- 20: /// keep Kinetra's own; for now they follow it, so one screen has one look (SMB-M87/Kinetra#220).
- 115: /// Draws `text` as draw_text() above, in `role`'s own color.

### `include/kinetra/runtime/ui/end_screen.h`

- 6: // (runtime/ui/widgets.h); what lasts between frames is the caller's EndScreenState. The
- 7: // application fills the description, with its own words and numbers: a game's round over or a
- 34: /// Already formatted by the caller, units included.
- 66: /// What an end screen shows. Every text is the caller's: the component adds no word of its own.
- 91: /// What an end screen keeps from frame to frame; the caller owns it. Make a new one (or call
- 92: /// reset()) when the screen shows, and advance() it by each frame's real seconds.
- 94: /// Seconds after the screen shows during which no input takes the action, so a player who
- 97: /// Seconds over which the screen fades in from transparent; 0 shows it at once (calm mode).
- 99: /// Real seconds since the screen showed.
- 147: /// other key stay the caller's.
- 150: /// lock, but not against one called before it. So while the screen shows, the caller calls none
- 151: /// of its own widgets inside `area` before it: a HUD button or toolbar under the backdrop would

### `include/kinetra/runtime/ui/explain_mode.h`

- 21: // few frames and requires it to be empty.
- 35: /// How long, in seconds, the pointer rests on one element before its card shows.
- 50: /// What lasts of explain mode from frame to frame; the caller keeps one per screen. Starts off.
- 58: /// seconds.
- 114: /// elements with the same card id for explain_delay seconds, counting this frame's `elapsed`
- 115: /// seconds, draws its card from `catalog` beside the pointer, kept inside `camera.viewport` (a

### `include/kinetra/runtime/ui/frame.h`

- 6: // picked exactly where it is drawn. Widgets keep no state of their own: what lasts from frame
- 7: // to frame is the caller's, in FrameState and in small values such as a list's ListState.
- 30: /// Names one widget across frames. Frame::id() makes one from what the caller passes the
- 42: /// call the widgets, then read explained(). Holds references to its arguments: they must
- 67: /// the order of their calls this frame, so each keeps its own id while that order stays.
- 103: /// first thing, and the overlay uncovers it before its own controls.

### `include/kinetra/runtime/ui/grip.h`

- 5: // element's rectangle, the area, the snap and the cards are the caller's, and the caller
- 16: /// What a grip keeps from frame to frame; the caller owns one per grip. A new one holds no

### `include/kinetra/runtime/ui/minimap.h`

- 3: // than the screen, with what the caller shades on it, dots for things to find and the
- 7: // the caller's, from the other widgets (runtime/ui/widgets.h).
- 32: /// What a map shows, in world units with Y up, as Camera2D has them. The spans must outlive the
- 78: /// caller moves its camera there. Returns nothing on other frames, also for a press elsewhere

### `include/kinetra/runtime/ui/time_controls.h`

- 4: // to its RunClock; the keys for the same actions are the application's own bindings. The kit

### `include/kinetra/runtime/ui/touch_controls.h`

- 11: // never pinches. Two sticks held by two fingers at once (move and aim) each read their own
- 12: // finger. Kinetra's own overlays read the window's Input and see every finger; the controls
- 228: /// did gets no company. A finger first seen after the frame it went down keeps its own. Two

### `include/kinetra/runtime/ui/widgets.h`

- 56: /// right, `theme.metrics.padding` times `scale` from the edges. For a host with its own input,
- 65: /// What a list keeps from frame to frame; the caller owns it. A new one selects the first
- 73: /// elsewhere. The caller may set it, for a list that has the keys from the start.
- 97: /// What a text field keeps from frame to frame; the caller owns it. A new one is empty, holds
- 101: /// it never shortens a text the caller set longer.
- 108: /// elsewhere, by Enter and by Escape. The caller may set it, for a field that has the keys
- 121: /// Escape: the user gave up. The field lets go of the keys and keeps its text; the caller
- 134: /// whatever reads that Input after it. While `state.focused` is true, the caller hands other
- 135: /// readers (its own key bindings, a focused list, the run loop's Escape) an input without them,
- 169: /// What a legend keeps from frame to frame; the caller owns it. A new one is open.
- 187: /// it; a press on a row turns its `on` over. Every shown row registers its own card after the

### `include/kinetra/simulation/assignment.h`

- 42: /// as integers, give the exact optimum. Sums of up to `rows + columns` costs must stay finite.

### `include/kinetra/simulation/avoidance.h`

- 12: /// enclosing circle; use bounding_radius(Body) for convex bodies. IDs must be unique within a
- 17: /// Positions in world units; velocities in units per caller time unit (the same unit as
- 26: /// Whether this agent shares avoidance with the caller. False assigns the full
- 27: /// avoidance responsibility to the caller.
- 29: /// Optional rectangle of fixed orientation. Both components must be positive, or both
- 30: /// zero for a circle. Radius must enclose the rectangle: a circle and a rectangle meet as
- 33: /// Turn of the rectangle in radians, counterclockwise from the world axes, as in Body:
- 39: /// `radius`; `half_extents` must then be zero. Only AvoidanceGuarantee::hard reads it, for
- 41: /// as the circle of `radius`. A view: the vertices must outlive the call that reads them.
- 75: /// it (Kinetra-Lab #245, step 9). Never for motion a caller relies on: every value but `none`
- 90: /// How a caller moves an agent over one update from its velocity `v` to the result's `v'`: the
- 93: /// `v' × dt`: the caller sets `position += velocity × dt` after the update. The default, and
- 104: /// Speed cap and acceleration cap, per caller time unit.
- 114: /// update, `dt`; a caller whose update is a step of adjustable length sets it, so that a
- 126: /// Tolerance of the velocity solver, in world units per caller time unit, and its square
- 150: /// millimetre speeds as at a unit, without the caller scaling them.
- 163: /// Deceleration, per caller time unit squared, at which AvoidanceGuarantee::hard assumes
- 166: /// nonnegative and at most `max_acceleration`; with `hard` the deceleration taken must be
- 169: /// How the caller moves its agents over the update, which AvoidanceGuarantee::hard computes
- 207: /// and horizon use the same caller-selected time units as velocities/acceleration. Infeasible
- 216: /// hard constraint under the ORCA planes. Braking is the caller's update repeated, each taking
- 221: /// direction, and each keeps its lead on its own braking trajectory along it within half the gap
- 224: /// its stopping displacement, the neighbor's also along its own motion over `dt`) are split, and
- 227: /// only, and a result that would violate a hard constraint, measured with the caller's own float
- 230: /// given at least every body whose guarantee_bounds() meet its own (SweptNeighbors), and then
- 251: /// own velocity over `dt`, then by its stopping distance. Two agents whose bounds do not overlap cannot come
- 253: /// constraint on each other, and a caller passes avoid_collisions() at least every agent whose
- 265: /// no neighbor touches within the horizon. avoid_collisions() picks no neighbor of its own:
- 266: /// this names the one a caller draws as the reason for its avoidance, for diagnostics only.

### `include/kinetra/simulation/box_route.h`

- 25: /// Per axis there are two coordinates: the target's own, and the target's moved into the
- 44: /// The cost is up to n² distances and calls of `clear` for n nodes, so the caller bounds n.
- 46: /// never about an edge into `nodes[0]`; it must not change the nodes. Lengths are float sums

### `include/kinetra/simulation/broad_phase.h`

- 18: /// the caller's (collide(), or a test of its own).
- 35: /// tick to tick. The caller names each body by an index that means the same body in the next
- 40: /// The bounds of `body`, which is body `id` of the caller's set, in world units: the Aabb
- 112: /// `area` (touching counts): a superset for a caller that tests each candidate itself.
- 147: /// caller that gives each agent at least the agents it is paired with here, besides those it

### `include/kinetra/simulation/cell_grid.h`

- 38: /// row: cell (row, column) has the index `row * columns() + column`. It owns its values and is
- 45: /// caller's world units.
- 215: /// outside the grid, or a negative amount in the slice. Precondition: the values fit in `T`

### `include/kinetra/simulation/chunk_cache.h`

- 50: /// keeps, generates and evicts as the view moves. A chunk is whatever the caller generates for
- 55: /// the world coordinates of a view: a view must lie within plus or minus it on both axes, which
- 136: /// `generate` must give the same chunk for the same coordinate whenever it is called, so a

### `include/kinetra/simulation/clock.h`

- 18: /// `step`: seconds per tick. `max_steps`: the largest number of ticks one advance() may
- 25: /// Adds `elapsed` seconds and returns how many whole ticks to run now, at most
- 35: /// Seconds per tick.
- 55: /// advance() turns elapsed wall-clock seconds into the whole ticks now due, at most a limit
- 56: /// the caller chooses, typically from a TickBudget; ticks owed beyond the limit are dropped,
- 58: /// the window. The time is kept in ticks, not seconds, so a million ticks per second loses
- 59: /// no precision to a tiny step. Headless and deterministic: it reads no clock of its own.
- 76: /// Adds `elapsed` seconds and returns how many whole ticks to run now, at most `limit`;
- 115: /// advance() takes what the frame does as a RunMode, so the caller keeps its own pause state,
- 118: /// deterministic: it reads no clock of its own.
- 131: /// nothing otherwise, for a caller that passes its setting in every frame. Throws as
- 138: /// seconds, at most `limit`, as TickClock::advance() counts them. `paused`: none.
- 152: /// first of all. Poses remembered from before it belong to another moment: a caller that
- 173: /// The whole ticks that `seconds` last at `ticks_per_second`: `round(seconds *
- 174: /// ticks_per_second)`, and at least one, so a rule given in seconds never shrinks to no
- 188: /// The caller times its ticks and record()s them; ticks() divides a budget by the average
- 193: /// allows `first` ticks, a guess that the first measurement corrects. Headless: the caller
- 202: /// Remembers that `ticks` ticks took `seconds`. Ignores zero ticks. Throws
- 215: /// The ticks that fit in `seconds`, at least one, so the simulation never stops. Throws
- 225: /// The average seconds per tick; zero before the first record.

### `include/kinetra/simulation/clusters.h`

- 21: /// The mean of its points, in the caller's units.
- 38: /// caller's units: a reach below the floor joins only points on top of each other.
- 45: /// the caller's; the result depends only on the points' offsets from each other, so it is the

### `include/kinetra/simulation/collision_grid.h`

- 10: /// A borrowed view: `cells` must stay alive while a query runs, and nothing is copied.
- 65: // Inline, since a caller maps positions to cells in its hottest loops.

### `include/kinetra/simulation/contacts.h`

- 27: /// is the application's. Ids are compared as given, so an id must name the same thing from

### `include/kinetra/simulation/detail/avoidance_guarantee.h`

- 24: /// The update as the caller's float update takes it, and how that update moves an agent.
- 62: /// meet its own, by ascending id. Against a cooperative neighbor the pair is split halfway along
- 72: /// negative where it violates it. The update itself is measured as the caller's float update

### `include/kinetra/simulation/detail/footprint.h`

- 9: /// detection and the right of way, so the targets a caller steers the body's position to are

### `include/kinetra/simulation/diagnostic_record.h`

- 39: /// An index, such as a body's place in the application's own list: the index itself.
- 87: /// writes them into its own bodies. The record then has no forces() and no set_forces(); it
- 120: /// that keeps its forces in its own bodies. Recording changes nothing a tick computes, so a
- 223: /// The aids of `body` in this fill, new and empty, to be filled by the caller. Throws

### `include/kinetra/simulation/distance_field.h`

- 12: /// without a route of its own, so one field serves every agent heading for that goal.
- 75: /// `d` without the components that would leave `own` towards a cell it does not join.

### `include/kinetra/simulation/encounter.h`

- 11: /// units; `time` in the caller's time unit, the one its velocities use.
- 13: /// Index of the neighbor in the span the caller passed to the solver.

### `include/kinetra/simulation/events.h`

- 13: /// A log of the events of a simulation, of the application's own event type, in the order

### `include/kinetra/simulation/flocking.h`

- 16: /// Tuning of flock_forces(), in world units and seconds (or any one set of units). `radius`
- 17: /// must be positive, `separation_radius` within [0, `radius`], and the weights, `max_speed` and

### `include/kinetra/simulation/game_search.h`

- 15: /// Game search over a game the caller describes: minimax with alpha-beta pruning, iterative
- 18: /// game's own order and ties go to the earliest move in it.
- 71: /// a terminal value, which must have at least one move.
- 77: /// Positions with the same key are treated as one, so the key must tell apart every two
- 80: /// All of them must be deterministic and depend only on their arguments: the value of a
- 81: /// position at a depth must not depend on the path to it, so a game that rewards an early end
- 99: /// move. Every sequence of moves of cost 0 must end: a cycle of them never reaches the horizon.
- 230: /// One search of `root` with a fresh AlphaBetaSearch; see there. A caller that searches often
- 294: // A value counts only at its own depth, so each iteration equals plain minimax to its

### `include/kinetra/simulation/geometry.h`

- 87: /// it advances until they are this close. A model threshold: a caller that scales a scene by
- 153: /// Seconds from the start, in [0, seconds]: the bodies stand at `position + velocity * time`
- 165: /// A time within `seconds` at which `a` and `b`, each moving at its velocity and turning at its
- 172: /// `seconds`, it advances by `(d - touching) / mu` instead, over which the distance stays above
- 175: /// within the touching distance before `seconds` gets a time.
- 178: /// `seconds`: the bound keeps them beyond it until `seconds`, or `mu` is zero or less, so that
- 189: /// the settings, and throws std::invalid_argument for a `seconds` that is not finite and positive.

### `include/kinetra/simulation/graph.h`

- 15: /// on no cycle is a component of its own.
- 48: /// caller's rule; the graph holds no time and no positions, and is rebuilt as often as the
- 49: /// caller likes (every tick, say) with `reset`.

### `include/kinetra/simulation/heading_body.h`

- 7: /// how fast that direction turns. Unlike Body, it has no shape, position or angle: the caller
- 11: /// Units are the caller's, one length and one time unit throughout: velocity in length per
- 12: /// time unit, angular velocity in radians per time unit, positive counterclockwise.
- 19: /// Radians per time unit, positive counterclockwise.
- 23: /// The drag and turn limits of a HeadingBody: plain numbers in the caller's time unit. What
- 33: /// The largest angular velocity, in radians per time unit; finite and nonnegative.
- 42: /// The angular velocity asked for, in radians per time unit, clamped to
- 63: /// function is out of line, so Kinetra's own flags compile it (no fast-math, no FMA

### `include/kinetra/simulation/log.h`

- 242: /// Where a Log's records go. A sink has a level of its own, fixed at construction, so one
- 257: /// Takes one record. An exception passes on to the caller of Log::write().
- 300: /// Writes each record as one line of to_json_line() to a stream it borrows: the stream must
- 318: /// std::cerr: the stream must outlive the sink. Flushes after every record, as a terminal
- 330: /// frame, written to the sinks the run added. The run owns it and passes it by reference to
- 352: /// Sets the level of every category that has none of its own.
- 385: /// Adds a sink built from `args`, which the log owns; returns it, valid for the log's

### `include/kinetra/simulation/make_way.h`

- 13: /// Limits for a make-way request. Step counts and the search limit must be positive.
- 118: /// or resetting the caller's clock. Concurrent calls require external synchronization.
- 121: /// Advances the lifecycle at the caller's monotonically increasing step index.
- 127: /// Forget all trips and searches. The caller resets any goal it assigned from them.

### `include/kinetra/simulation/math.h`

- 20: /// Units are whatever the caller uses; the simulation uses world units and seconds.
- 48: /// replayed, such as a position that must not have moved; results of arithmetic that can
- 84: /// Angle in radians of the point (`x`, `y`), in [-pi, pi], with std::atan2's quadrants, signed
- 89: /// Precondition: IEEE-conforming float semantics; `-ffast-math` or
- 91: /// library's float function. The function is inline, so the flags are the caller's.
- 98: /// Arc sine of `x` in radians, in [-pi/2, pi/2]; NaN outside [-1, 1]. Correctly rounded on
- 100: /// precondition as atan2(); GCC and Clang do narrow this one to `asinf` under `-ffast-math`.
- 104: /// The angle in radians by which a shooter leads a target that moves at `target_speed`, so
- 118: /// Positions, velocities and the time in any one set of units (pixels and ticks, meters and
- 119: /// seconds); the result is in the time unit of the speeds.
- 131: /// Sine of `x` radians. Correctly rounded on every C library, in the same way and with the
- 132: /// same exception and precondition as atan2(): `sinf` differs in the last bit between glibc
- 167: /// Cosine of `x` radians, with the rounding, exception and precondition of sin().
- 171: /// e to the power `x`, with the rounding, exception and precondition of sin(). Infinite
- 183: /// The rotation by `angle` radians. A zero angle is its own sine and has cosine one, so
- 192: /// `v` rotated by `angle` radians; positive angles rotate counterclockwise.
- 199: /// steps of about its magnitude times 6e-8 only, so a smaller move added on its own changes
- 204: /// the caller's. Nonfinite input gives a nonfinite position and carry.
- 222: /// Angle in radians from `a` to `b`, in [-pi, pi]; positive is counterclockwise.
- 228: /// the mirror is its own inverse. Scaling between the two spaces stays the caller's.
- 232: /// `angle` in radians brought into [-pi, pi] by whole turns, as `std::remainder(angle, 2 *
- 233: /// pi)` with pi as a float: exact, with no rounding of its own, so an angle that keeps turning
- 239: /// The unit vector at `angle` radians counterclockwise from +X: {cos(angle), sin(angle)}, from
- 250: /// Angle in radians between `a` (`t` = 0) and `b` (`t` = 1) along the shorter way around,
- 259: /// Circle by center and radius, in the caller's units.
- 319: /// One point when `points` is empty or `radius` is not positive. To draw a body's own
- 355: /// Each guard is the value of its field in the settings, in world units, which a caller
- 360: /// fields of the settings are ignored: it holds at every scale without the caller's help,
- 377: /// the gap over relaxation_time(), which the caller then holds for one update `dt` (one step
- 389: /// linear to first order in `dt / τ`; a limit the caller applies after it (a speed or
- 434: /// every finite double whose sums do not overflow. Precondition: IEEE double arithmetic with
- 437: /// are the caller's. A nonfinite term gives an unspecified sign.
- 476: /// it is or negates it, exactly. Precondition: finite input; a nonfinite coordinate gives an

### `include/kinetra/simulation/monte_carlo_search.h`

- 21: /// draws only from a generator the caller owns, and breaks every tie by the game's move order,
- 25: /// A SearchGame with its own playout policy: `playout_move(state, moves)` returns the index in
- 27: /// It must be deterministic, such as a greedy step with ties by the order. Without it a
- 35: /// A SearchGame that maps its own values to rewards: `reward(value)` returns the reward in
- 213: /// One search of `root` with a fresh MonteCarloSearch; see there. A caller that searches often
- 316: /// The most visited tried move of `node`, ties to the earliest; `node.tried` must be positive.

### `include/kinetra/simulation/navigation.h`

- 11: /// The caller selects the envelope and grid resolution; world content stays external.
- 26: /// route in those units, in millimeters as in meters.

### `include/kinetra/simulation/occupancy_raster.h`

- 12: /// An occupancy raster that owns its route planner and keeps both in step: walls for
- 17: /// Cell (row, column) covers `(column, row) * cell_size` to one cell further, in the caller's
- 52: /// Inline, since a caller reads cells in its hottest loops.

### `include/kinetra/simulation/passing.h`

- 19: /// Headings must be normalized or zero. Returns a time in the caller's time unit
- 25: /// Geometry margins in world units. All three values must be finite and nonnegative.
- 44: /// lack formation room or run past a destination. Headings must be normalized or zero.
- 61: /// Prediction parameters in consistent caller-selected time units.
- 70: /// a snapshot and borrows no objects. The caller excludes the partner and decides which
- 71: /// moving neighbors have priority before checking them. It owns the response and its timing.
- 74: /// `participant` must be an axis-aligned box with finite position, velocity and extent.

### `include/kinetra/simulation/passing_coordinator.h`

- 22: /// Follows a route of its own: joins a plan when its heading is not zero, and keeps one.
- 26: /// it): joins no plan and ends its own as PassingOutcome::unavailable. A moving obstacle,
- 30: /// its own as PassingOutcome::unavailable. Blocks a remaining leg it stands on whatever
- 34: /// plan and ends its own as PassingOutcome::unavailable. It loses any retry delay, so the
- 35: /// next occupant of its index starts afresh. A caller with a pool keeps its indices
- 40: /// One mover as a PassingCoordinator sees it at the start of a step. The caller's time unit
- 43: /// The mover's body; it must pass validate(), also for an absent mover. Of it the
- 56: /// Tuning of a PassingCoordinator, in world units and steps. The caller chooses the scale;
- 72: /// Steps the lane ahead of a waiting participant must stay clear before it drives on.
- 80: /// must fall below its best value so far to count as progress; less does not reset the
- 82: /// a caller with a finer step keeps the same threshold.
- 98: /// The caller ended it with cancel() or clear().
- 148: /// clearance included, along one leg from `from` to `to` through the caller's world:
- 155: /// entry, and once both stand there, they cross to their exits. The coordinator owns the
- 156: /// plans and their timing; the caller steers each participant to target() and replans its
- 167: /// Mover indices are positions in the span of a step. A caller that renumbers its movers
- 185: /// Every retry delay ends too, so a caller that renumbers its movers starts afresh.
- 187: /// Moves every point the coordinator keeps by `offset`, for a caller whose origin moved
- 196: /// commutes with step(): when the caller passes its movers from the next step() on in the
- 203: /// infinite; the caller keeps its world within range.

### `include/kinetra/simulation/path_smoothing.h`

- 43: /// the mover's footprint. It must be deterministic and must not depend on earlier calls.
- 96: /// A smoothed route: the waypoints after the start, the last one the route's own last
- 123: /// the route's own. Returns an empty vector for an empty route. Throws
- 171: /// two of its own waypoints, and a route whose segments are clear smooths to a clear path.
- 202: /// called with by smooth_path(). An empty route stays empty. When `fallbacks` is not null,
- 203: /// each plan adds its SmoothedPath::fallbacks to it; it must outlive the planner. Throws

### `include/kinetra/simulation/physics.h`

- 25: /// by contacts, but receives no collision torque or restitution, so the caller keeps
- 29: /// Rigid body state, in world units, seconds and radians; positive angles rotate
- 42: /// in units per second squared. Acceleration persists until the caller changes it.
- 45: /// must still be positive.
- 48: /// `angle`: orientation in radians. `angular_velocity`: radians per second.
- 95: /// suit bodies of about a unit. A caller that scales a scene by a power of two scales every
- 150: /// Semi-implicit Euler integration over `seconds`: acceleration updates velocity, then
- 158: /// The position World::step() gives a body over `seconds` while it meets nothing, sleeps not and
- 160: /// world_step_substeps adds `acceleration × seconds / n` to the velocity and then the velocity
- 161: /// times `seconds / n` to the position. It moves the body by `velocity × seconds +
- 164: /// integrate_velocity() takes them; throws std::invalid_argument for a `seconds` that is negative
- 170: /// caller that integrates by itself runs both halves in that order, as integrate() and
- 171: /// World::step() do. A caller whose time unit is its update passes `dt = 1`, and the result is
- 176: /// Units are the caller's: velocity per time unit, acceleration per squared time unit, `dt`
- 211: /// for an empty path. Each leg is tested on its own, so the bounds of the whole path may cover
- 261: /// position in the caller's world; `gap` is zero or more.
- 278: /// Each component of the result is the move's own or a share of it in [0, 1], so the result
- 287: /// and that `flush`, so it scales with a scene by a power of two bit for bit without a caller's
- 307: /// both boxes' components on that axis become `t` times their own, so the pair stops at the
- 324: /// - **A fixed point.** Passing the result back in returns it bit for bit, so a caller that cuts
- 335: /// Each component of each result is that box's own or a share of it in [0, 1], the same share for
- 336: /// both boxes, so the result never turns a box; a caller that combines several pairs per box takes
- 343: /// scales with a scene by a power of two bit for bit without a caller's tolerance. The same as the
- 387: /// ValidBody need not validate it again: a caller that passes the same bodies to several functions, as
- 406: // Inline and without a branch per component, as a caller moves every body every step.
- 407: // On the bits, so that it holds whatever floating-point flags a caller compiles with: a
- 437: /// that world; another world reads its fields as its own and may hold a body under them.
- 461: /// caller. step() accepts (0, 0.1] seconds; use a fixed timestep. Continuous sweeps cover
- 488: /// sleeps is the caller's decision, and the world never puts a body to sleep or wakes it on
- 489: /// its own. During step() a sleeping body takes part as a fixed body, whose velocity and
- 494: /// goes on from the state it fell asleep with, plus whatever the caller changed in between. A
- 495: /// caller may change a sleeping body through body(); the next step() takes it as a fixed body
- 501: /// `cell_size` is the broad-phase grid cell in world units; it must be finite and
- 562: /// Advances all bodies by `seconds` in two substeps: forces, swept contacts on a shared
- 624: // Broad phase of step(). Fixed bodies never move during a step, so they have their own

### `include/kinetra/simulation/pipeline.h`

- 13: /// application's context. The context is the application's own type, typically references to
- 14: /// its simulation and the tick's input, plus what the systems tell each other or the caller
- 37: /// is made. A system that is switched off is not called at all, so its own state, such as
- 79: /// Whether every system is on, as it is unless the caller switched one off.
- 132: /// so on, and on none in between. It counts its own calls, so a pipeline that switches it off
- 177: /// A timing hook for a Pipeline of `Count` systems: the seconds each system took, summed over
- 181: /// writes only its own sums, so timing a run changes nothing in it. A caller that draws a
- 199: /// Reads the clock as system `index` ends and adds the seconds since before() to its sum.
- 206: /// The seconds system `index` took since the last clear(). Throws std::out_of_range when
- 209: /// The seconds all systems together took since the last clear().

### `include/kinetra/simulation/point_index.h`

- 27: /// `cell` in the caller's units, about the reach of the common query; throws
- 47: /// index), in no fixed order, into `pairs` (cleared first). `reach` must be at least zero

### `include/kinetra/simulation/progress_windows.h`

- 14: /// Tuning of ProgressWindows. There are no defaults: they are the caller's rule of what
- 17: /// Length T of a window, in seconds of simulated time. Positive and finite.
- 30: /// Whether the caller expects the agent to progress toward `destination` in this tick: by
- 61: /// Observes the agents after a tick at simulated time `now`, in seconds, which must not
- 75: /// The total in agent-seconds: `total_waiting_windows() * window`.

### `include/kinetra/simulation/pursuit_game.h`

- 46: /// sight test between the cells they stand on. Must be deterministic.
- 87: /// Vertices the evader reaches strictly before every pursuer, its own included.
- 111: /// caller's (a window's border cells, say) in that territory. A pursuer lowers the territory by
- 118: /// its own vertex. The hash sorts the vertices of pursuers of equal speed where the evader
- 136: /// The vertex the mover goes to; its own vertex to stay.
- 179: // SearchGame. A state must come from start(), apply() or state_at(): these do not check it.

### `include/kinetra/simulation/random.h`

- 9: /// Uniform and normal values from a seeded generator that the caller owns, the same on every
- 17: /// keep no state of their own; a generator shared between threads needs the caller's lock.

### `include/kinetra/simulation/reservations.h`

- 16: /// Times are in seconds on the caller's clock, as double so that a long run keeps its precision;
- 17: /// lengths are in the caller's world units. Nothing here reads a clock or a World: the caller
- 56: /// A closed interval of time in seconds, `begin <= end`; either end may be infinite.
- 65: /// How finely, in seconds, the table resolves the times at which a motion conflicts. The
- 107: /// Reserves `segments` for `owner`, swept by `shape`, keeping the owner's earlier
- 112: /// Removes every reservation of `owner`; the others keep their order.
- 136: /// over `duration` seconds, conflicts with a reservation: open intervals, ascending and
- 141: /// Validates the shape, the points and a duration that must be finite and nonnegative, and
- 167: /// Time in seconds at which the mover stands at `start`.
- 186: /// Time in seconds at which the mover reaches the goal.
- 200: /// exists, and after `max_expansions` states. The mover's own reservations count like any

### `include/kinetra/simulation/retrograde.h`

- 30: /// which must have at least one successor.
- 35: /// All of them must be deterministic and depend only on their arguments, and the two relations
- 36: /// must be each other's inverse; retrograde_analysis() cannot check the second.

### `include/kinetra/simulation/right_of_way.h`

- 24: /// StallReason::pushed_back or StallReason::opposing_mover. For a head-on pair the caller
- 47: /// fixed window. While it has it, the caller keeps steering it at its target and tells its other
- 50: /// Each step the caller passes the movers as for StallDetector. An observed mover whose steps
- 61: /// room. clearing_direction() tells the caller how a head-on holder's neighbor makes room.
- 62: /// The fallback measures no progress itself and changes no motion; the caller applies it.
- 70: /// no longer observed, then grants new ones, at the caller's clock value `now`; returns the
- 80: /// Ends every right of way without events, so a caller that renumbers its movers starts

### `include/kinetra/simulation/roadmap.h`

- 13: /// Nodes are positions in the caller's world units, numbered from zero in the order they were
- 15: /// The roadmap does not decide which moves are clear: the caller adds only edges its movers can
- 48: /// cells in the 3 by 3 block around its own cell, wherever the footprint's straight move between
- 51: /// without edges: a caller can find it by its empty neighbors(). Grid weights play no part.

### `include/kinetra/simulation/route_follower.h`

- 21: /// application's own search.
- 50: /// advance() returns the mover's own position until a later plan succeeds.
- 57: /// and times in the unit of the `dt` it is advanced with, seconds or ticks alike. There are
- 61: /// replans only when the caller asks (invalidate(), replan()).
- 64: /// zero for a caller that decides arrival itself, as arrive() then never ends a trip.
- 74: /// or how it steers: the caller supplies the planner and the target policy with each call,
- 75: /// and its own settings.
- 83: /// One tick of a mover is advance(), with arrive() before or after it as the caller's
- 87: /// Positions, goals and waypoints are finite points in one coordinate space of the caller.
- 135: /// Starts a trip along a route the caller planned: the goal is its last waypoint and the
- 149: /// plans it. The waypoints of an earlier trip stay until then, so what the caller draws
- 171: /// Moves the goal and every waypoint by `offset`, for a caller whose origin moved (a
- 181: /// same replan timing. A sum beyond the range of float becomes infinite; the caller keeps
- 219: /// returns whether it did. False while the follower follows nothing. A caller that needs
- 251: /// caller plans with replan() when replan_due() and its own condition hold. For a mover
- 270: /// its bits: -0 + 0 is +0, and a rebase along one axis must not change the other.

### `include/kinetra/simulation/slot_tracking.h`

- 14: /// Velocity for an agent at `position` that holds a slot of a moving formation: the slot's own
- 18: /// rate and the agent then moves with the slot. Which agent holds which slot is the caller's,

### `include/kinetra/simulation/snapshot.h`

- 34: /// need none. What the stream holds is the state's own format; a state that writes a
- 48: /// The first line of a stored state: whose state it is, the version of that state's own
- 54: /// own format follows on the next line.
- 58: /// The version of the state's own format, which its reader checks.
- 137: /// It borrows `state`, which must outlive it, and reads it only through `fingerprint()`, so

### `include/kinetra/simulation/spatial_grid.h`

- 16: /// most 100,000 cells and its cell coordinates must stay within ±10^9, which keeps the cost
- 20: /// `cell_size` in the caller's units; throws std::invalid_argument unless it is finite

### `include/kinetra/simulation/stall_detector.h`

- 17: /// Follows a route of its own, which the caller wants watched: the detector observes it,
- 33: /// velocities in world units per step, as the caller chooses them.
- 36: /// destination must be finite. Its footprint is the axis-aligned box around its bounds,
- 37: /// centered on its position. A caller whose movers only move from step to step keeps
- 46: /// Consecutive steps without progress along the trip, as the caller measures progress:
- 70: /// of an episode that starts. The span must stay valid until StallDetector::observe()
- 159: /// angle between them is below `opposing_cosine`), and neither moves along its own leg faster
- 185: /// The caller measures progress; the detector observes the motion while the progress count
- 193: /// Mover indices are positions in the span of a step; a caller with a pool marks empty
- 197: /// Observes the movers after a step at the caller's clock value `now`, from their
- 210: /// Observes movers that the caller has in full: the progress of `movers`, and `movers`
- 217: /// Ends every observation without events, so a caller that renumbers its movers starts

### `include/kinetra/simulation/state_machine.h`

- 78: /// **A change during a visit.** A state's own code may change the state while visit() runs it,
- 160: /// The memory of `State`: the current state's own when it is a `State`, else the one the

### `include/kinetra/simulation/steering.h`

- 34: /// look ahead along the desired velocity meets while the agent's own does not blocks the goal:
- 51: /// neighbor comes before any other the agent's own look ahead meets; where no way out is open,
- 64: /// `max_speed` as integrate_velocity() caps it, so `step` must be positive.
- 71: /// the way it came, against its desired velocity, else against its own velocity, else straight
- 80: /// walls, whichever steers first. Without walls, steer() sees none: a caller that keeps its agents
- 81: /// off borders on its own may see one stop the way the escape takes.
- 85: /// Tuning of steer(), in world units and seconds, or in another time unit when every value
- 86: /// with a time in it uses that one. Every value must be finite and nonnegative,
- 93: /// `response_time`: seconds to reach the desired velocity, the time constant with which
- 104: /// The update over which the caller applies steer()'s acceleration, in the time unit of
- 105: /// `response_time` (1 for a caller whose time unit is its update). Read only with
- 106: /// Relaxation::exact and SteerAvoidance::bounded_escape, where it must be positive, and to end
- 109: /// `lookahead`: prediction horizon in seconds. `clearance`: extra gap kept from
- 119: /// `max_speed`: a caller whose time unit is a step converts it with its other speeds, or a
- 148: /// caller's route then passes the waypoint from there, as a route_target() that sees the next
- 167: /// before y, whatever order the caller passes: every order of the same obstacles gives the same
- 172: /// or holds one per obstacle, in their order: where that obstacle heads, its own target as its
- 175: /// and whose way to its own goal runs through the agent; SteerAvoidance::escape ignores them, and
- 208: /// `obstacles` as the caller passed them. Its time is the hit time,
- 211: /// and the obstacle's along its own velocity, or where it stands when it is fixed, at that
- 216: /// exceptions. A caller that draws or inspects the parts calls this instead of steer().
- 249: /// avoidance; the two settings are separate, and a caller that wants one speed and
- 276: /// the same exceptions. A caller that draws or records the parts calls this instead; it
- 286: /// The longest prediction that priority_steer() and tangent_steer() accept, in caller time
- 287: /// units (steps). A caller with a fixed horizon in seconds needs `horizon × steps per second`
- 293: /// Axis-aligned rectangular steering, expressed in caller-selected time units.
- 294: /// Returns bounded acceleration; integration remains the caller's responsibility.
- 296: /// Every float must be finite and positive, and `prediction_steps` lie in
- 298: /// Supply tuning for the caller's distance and time scales. A caller that changes its time
- 301: /// values of a caller whose step never changes.
- 354: /// Uses caller-selected time units with one integration step per call. Overlaps receive
- 363: /// `agent` must be an unrotated box. Throws std::invalid_argument for another body, a
- 374: /// Neighbors exclude the agent. Borders must be horizontal or vertical segments.
- 376: /// `agent` and every neighbor must be unrotated boxes. With `arrival` false the agent
- 390: /// arguments of those names. A caller that uses no other force of priority_steer(), as one
- 399: /// The tuning of tangent_steer() in world units. A caller that scales a scene by a power of
- 424: /// enclosing circle. `max_speed` and `max_force` are per caller time unit; with `arrival`

### `include/kinetra/simulation/traffic.h`

- 24: /// Exclusive, occupancy-aware FIFO admission for one caller-defined conflict zone.
- 28: /// Multiple occupants receive no admission, but callers must allow them to leave.
- 29: /// No timeout revokes an approaching grant: callers must cancel only when they can
- 30: /// safely stop outside. Fair progress requires each admitted agent to clear the zone.
- 41: /// ineligible must contain unique IDs from requests. Invalid input leaves state intact.

### `include/kinetra/simulation/weighted_grid.h`

- 24: /// it must not change the grid. Empty forbids no cell. A caller's own rule goes here, such
- 33: /// Positions are in the caller's world units with the grid's corner at (0, 0); cell ids
- 97: /// own cell is accepted). Empty when `start` is nonfinite, blocked or outside the grid, or
- 99: /// extents. The predicates must not change the grid.
- 123: /// area, a cell of the grid that `hit` takes. The sweep must lie within the grid. Defined
- 154: /// The caller owns arrival and replanning after grid changes. Throws std::invalid_argument

### `include/kinetra/view/accessibility.h`

- 9: /// the application owns it, and the settings rows borrow its flags.

### `include/kinetra/view/actions.h`

- 22: /// The actions Kinetra's own overlays read (the launcher, the UI widgets, the settings panel,
- 43: /// An application's own actions: an enum whose last enumerator `count` is the number of
- 44: /// actions. An application without actions of its own uses NoAction.
- 73: /// down. Each binding starts it on its own, so a second binding going down while the first is
- 108: /// The bindings an application chooses: its own actions, and those Kinetra defines for every
- 265: /// frame's own. The overlays (launcher, widgets, settings, debug menu, help, error and

### `include/kinetra/view/camera.h`

- 15: /// Zoom: screen pixels per world unit. Must be finite and positive.
- 39: /// a line that stays `pixels` wide at every zoom. Does not validate; the zoom must be
- 44: /// Inclusive camera zoom range in pixels per world unit; minimum <= maximum.
- 70: /// panning feels the same at every zoom. A frame longer than `longest_frame` seconds counts
- 72: /// not validate; the camera's zoom must be positive.
- 81: /// For one frame's drawing around a point other than the camera's own, such as the drawn
- 83: /// simulated one. `camera` is borrowed and must outlive the shift.

### `include/kinetra/view/debug_arrow.h`

- 22: /// must be finite and positive, and `head_angle` below a quarter turn.
- 25: /// shaft in radians.

### `include/kinetra/view/debug_menu.h`

- 62: /// function clamps or rejects a number outside its own limits. Empty on a row that takes
- 140: /// `id`, or nullptr when none is (also for an empty `id`): a `const DebugEntry *` for const
- 190: /// and lists are known by their labels, which must be unique among their kind. Not copyable,
- 365: /// Rows of a debug menu over a settings value that its owner hands out as a copy through
- 370: /// value it rejects, such as keeping the old one and showing a message, is the owner's, and an
- 371: /// exception from `set` reaches the caller of the row's function.
- 404: /// value changed by `decrease` or `increase` to `set`. The edits keep their own limits
- 405: /// and steps, so a setting with a rule of its own, such as one that moves in whole steps

### `include/kinetra/view/debug_steer.h`

- 171: /// alone. The rows borrow `log`, which must outlive them; wrap rows again whenever they are

### `include/kinetra/view/frame_rate.h`

- 3: // application's logic layer owns the setting and builds its row with the other rows; the
- 30: /// called once per drawn frame, passes a change on. The runtime outlives sessions and owns the pacing, so the
- 104: /// Seconds between frames at the last apply(): the time a frame may spend, and so the

### `include/kinetra/view/gestures.h`

- 31: /// so an application can time a press (a long press) by its own clock.

### `include/kinetra/view/inspector.h`

- 40: /// The details for one selected object at one instant. Owns all text and needs no runtime.
- 48: /// locking does, such as keeping the camera on the selected object, is its own.

### `include/kinetra/view/layer_set.h`

- 2: // Which debug layers an application has on, as one value over the application's own enum,
- 22: /// The parent function of a LayerSet without parts: every layer is its own parent.
- 48: /// its own with its own selection; it is shown only while it and its parent are selected
- 149: /// The rows borrow `layers`, which must outlive them, by the contract of DebugEntry; `rows`

### `include/kinetra/view/long_press.h`

- 7: // seconds drive every test without a window.
- 13: // caller that wants nothing more from that finger keeps LongPressed::touch itself and drops the
- 45: /// once a frame with that frame's press and the seconds since the frame before.
- 48: /// Seconds a press rests before it presses long: 0.4 by default; a value that is not
- 53: /// Reads the frame's `press`, `elapsed` seconds after the previous frame (a negative or
- 55: /// per touch, in the frame its press has rested `seconds` in all. The frame a press first
- 90: /// Actions::point.started, in this same frame; a caller drops that tap.

### `include/kinetra/view/modal_pause.h`

- 8: /// Call update() once per frame, after the panel's own update, with the panel's visibility

### `include/kinetra/view/slowdown.h`

- 12: /// A slow-down to a stop: over `length` seconds of real time the factor on a run's rate falls
- 13: /// from 1 to 0 as `(1 - t / length)²`, so `length / 3` seconds of the run pass in all; then the
- 14: /// run stands still for `hold` seconds more, after which done() is true. A `length` of zero
- 17: /// Each frame the application advances it by the frame's real seconds and multiplies the run's
- 21: /// start() without the slow-down's own clock, for tests and for callers that keep their own.
- 22: /// Headless and deterministic: it reads no clock of its own.
- 25: /// A slow-down of `length` seconds followed by a hold of `hold` seconds, not yet started.
- 48: /// Real seconds since start(); zero before it.
- 51: /// The factor on the run's rate `elapsed` real seconds after the start: 1 at the start and
- 65: /// Seconds of the run that pass in the first `elapsed` real seconds: the integral of
- 76: /// Whether the run stands still `elapsed` real seconds after the start: from `length` on.
- 81: /// Whether the slow-down and its hold are over `elapsed` real seconds after the start: from

### `include/kinetra/view/synthetic_input.h`

- 17: /// The device keeps what is down. Between two frames the caller changes it (press, release,
- 23: /// pointer position, stays until the caller changes it. So an edge is never reported twice

### `include/kinetra/view/time_control.h`

- 20: /// above the base rate: a faster run is the application's own base rate. A ModalPause writes
- 22: /// and no input of its own.
- 73: /// simulation that keeps a running state of its own runs while this is true.
- 88: /// The most ticks this frame may run, given the application's own `budget`: fewer while

### `include/kinetra/view/timing.h`

- 20: /// advance() by the frame's elapsed seconds, and read rate(). The rate changes once per
- 25: /// `window`: seconds per measurement window.
- 32: /// Adds elapsed seconds; when the window is full, publishes events per second and
- 59: /// Frames kept: four seconds at 60 frames per second.
- 61: /// Adds one frame of `seconds`. Throws std::invalid_argument for negative or non-finite
- 74: /// Frame `index` in seconds, oldest first. Throws std::out_of_range when index >= size().
- 80: /// Mean of the frames held, in seconds; zero when empty.
- 87: /// Longest frame held, in seconds; zero when empty.
- 100: /// Decides until when a frame must wait, to pace frames without VSync.
- 102: /// Times are seconds on any monotonic clock. Deadlines advance by one interval, so the
- 108: /// `interval`: seconds between frames. Throws std::invalid_argument unless it is finite
- 114: /// Seconds between frames.

### `include/kinetra/view/trail.h`

- 13: /// Where a body was during the last `seconds` of a time that the caller supplies: the points
- 14: /// of a debug trail, without a window. The caller adds a point per frame or per update with
- 15: /// its own clock, so a paused simulation adds none and its trail stands still. Points are in
- 16: /// the caller's world units, oldest first. Not thread-safe.
- 19: /// A trail that keeps `seconds` of points. Throws std::invalid_argument unless `seconds`
- 26: /// Adds `point` at `time` and drops the points older than `time - seconds()`. A time before
- 28: /// point replaces that point, so a caller that adds once per frame keeps one point per
- 58: /// How long the trail is, in the caller's seconds.

### `include/kinetra/view/ui/explain.h`

- 22: /// `demo.layer.velocity` (`<lab>.<kind>.<name>`); empty means the caller gave none, which the

### `include/kinetra/view/ui/layout.h`

- 5: // caller measures text itself (text_width() of the runtime) and passes the widths in.

### `include/kinetra/view/ui/placement.h`

- 47: /// The place of an element: its own point `anchor` lies `offset` from the same point of the

### `include/kinetra/view/ui/theme.h`

- 4: // color or a size of their own, so a new look is a new Theme and no widget changes.
- 132: /// An application may hand the kit a theme of its own (#220: a pixel font and pixel icons for

### `include/kinetra/view/zoom_control.h`

- 23: /// The row: `label`, the zoom last observed in pixels per world unit, and `[-]` `[+]`

### `src/experiment/cma_es.cpp`

- 102: // t^2 + 2 tau t - 1 = 0, so the angle stays below 45 degrees.

### `src/runtime/batch_renderer.cpp`

- 190: // The caller falls back to the bitmap font; the error text has no reader here.
- 211: // check after the upload sees only its own.

### `src/runtime/frame_loop.cpp`

- 22: // Ends what the step owns (a session, a theme to restore) as the desktop does. First,
- 34: // the step owns alive after the loop ends.

### `src/runtime/frame_pacer.cpp`

- 60: // A series that was interrupted must not judge the first frame after it as late.

### `src/runtime/frame_reader.cpp`

- 16: /// the read buffer, and restores what the caller had on destruction, so a read neither
- 17: /// depends on nor changes the caller's state. Assumes the window is the draw framebuffer,
- 27: // The read buffer belongs to the bound read framebuffer: save the window's own, after
- 28: // the unbind, so the destructor restores it onto the window and not a caller's object.

### `src/runtime/launcher.cpp`

- 488: // resting pointer must not undo keyboard navigation on the next frame.
- 505: // over it. Then the overlay: it lies over the cards beside its own and, in a small window,
- 528: // The launcher's own menu goes back to the list; a nested menu leaves through its owner.
- 615: // card with cards of its own), start, or nothing for a card that only informs.
- 776: /// The state of one run_launcher() between frames. On the heap and owned by the frame step,
- 836: // World construction must not accrue catch-up simulation time.
- 865: /// changes on its own without asking the window manager every frame.
- 886: /// application in its own, when it registered one. Set on transitions only, so a session
- 912: // owner: on the web this function is never left, and a copy here would keep the loop

### `src/runtime/settings_view.cpp`

- 380: // itself, such as one with its own configuration page, shows that page next.

### `src/runtime/ui/cards.cpp`

- 36: /// The name's color: `accent` when given, else the heading role's own.
- 200: // The overlay is on top: what the caller covered for the cards does not cover its button.

### `src/runtime/ui/draw.cpp`

- 77: // Square corners: the overlays' own pieces, so a panel moved onto the kit keeps its pixels.

### `src/runtime/ui/end_screen.cpp`

- 27: /// The card's padding in screen pixels: twice a panel's, as the card is a screen of its own.

### `src/runtime/window.cpp`

- 40: /// Seconds between refreshes of the display that shows `window`.
- 202: // A context can be older than the one asked for: without a driver, Windows' own

### `src/simulation/assignment.cpp`

- 67: // columns. Column 0 is the virtual start of each path. `owner[j]` is the row in column j

### `src/simulation/avoidance.cpp`

- 71: // The caller expands the speed disc to include current velocity, so it is
- 87: // of its own result: the sum of the products, the boundary, the threshold and the margin.
- 152: /// constant, the caller's or one update, itself when linear, or its exact relaxation over `dt`.
- 196: // Equal-distance escape faces must choose opposite sides for reciprocal
- 428: // Away from the velocity, or toward it from inside; the boundary's own normal when the
- 494: // Equal-distance escapes must choose opposite sides for reciprocal calls, as in
- 681: // A passing convention must start before a perfectly symmetric crowd
- 797: /// The result nearest `solution` along the line from the braking result `stop` whose own
- 808: // result's own float velocity does. Braking satisfies them, so the braking result is the
- 865: // The hard constraint that holds the result back: its own slack over `dt`, or its plane's,

### `src/simulation/avoidance_guarantee.cpp`

- 15: // Braking is modelled as the caller's own update repeated: each update takes `b dt` off the
- 23: // split by a line along their separating direction, and each keeps its lead on its own trajectory
- 25: // needs about its own motion over two updates beyond the clearance, not its stopping distance.
- 59: /// caller's float update and the float corners of the shapes round by a few epsilons of those,
- 191: /// displacement, or for a noncooperative body its own motion over the update and then its
- 374: /// noncooperative one, its own velocity over `dt` and its stopping displacement.
- 444: /// How far the caller's own float update moves an agent at `position` from `current` to `next`
- 447: /// no room must not close by the update's rounding, which, repeated at every update, would
- 490: // The agent avoids, so it reaches as a cooperative agent does, whatever its own flag says.

### `src/simulation/box_route.cpp`

- 16: /// calls it with its own edge test, whose nodes are already checked, without a std::function
- 20: // for the nearest unvisited node costs no more than a heap would. The caller bounds the
- 82: // A clamped coordinate can round onto the next cell's edge; the point must stay in
- 83: // the target's cell, which is the one the caller asked about.

### `src/simulation/broad_phase.cpp`

- 102: // an inverted area into a valid wider one, so neither would reach the index's own check.

### `src/simulation/distance_field.cpp`

- 192: // own.
- 253: // cancels out, the cell's own descent, which points at lower cells it joins, decides.

### `src/simulation/geometry.cpp`

- 50: // closing speed, a thin body turning fast past a corner, converges slowly, and a frame must end.

### `src/simulation/navigation.cpp`

- 26: // many cells in a scene of millimeters as in one of meters; a cell fixed in world units would,
- 364: // Intermediate endpoints must also be in free cells, even when a point sweep only touches a corner.

### `src/simulation/passing_coordinator.cpp`

- 17: /// below SpatialGrid's own limit, so a query never throws, and still cheap per query.
- 22: /// Tolerance on the length of a heading, which must be one or zero.
- 63: /// bits: -0 + 0 is +0, and a rebase along one axis must not change the other.
- 121: // An absent mover's index may get a new occupant, which must not inherit a retry delay.
- 160: // A caller cancels when a new occupant takes the index, which must not wait for its
- 171: // The caller renumbers its movers after clear(), so no delay may stay with an index.
- 398: // Each participant's two legs must stay clear of the caller's world, of third movers and

### `src/simulation/path_smoothing.cpp`

- 16: /// caller's error, reported before the walk allocates the corridor.
- 20: /// exactly, and rounding must not decide which side cell the corridor takes.
- 329: /// does a sharp one. Before a kept corner is appended, the segment into it must be a whole

### `src/simulation/physics.cpp`

- 110: // A contained circle must exit via the nearest face. The contact normal is
- 596: // Face hits must project onto the original edge; vertex circles handle corners.
- 640: // Test the box axes in its own frame, where small footprints stay representable.
- 881: // Both boxes travel the same share of their own component on the axis of entry, so the
- 885: // result clear by box_entry()'s own test, so passing it back in returns it unchanged.
- 1212: // A fixed body never moves, whatever velocity the caller left in it.
- 1228: // The box that holds the body along its travel over `seconds`. A turning body swept by its time
- 1240: // Force integration: gravity and each body's acceleration act on the velocity for `seconds`.
- 1250: // Moves every body along its velocity for `seconds`, without looking at contacts.
- 1260: // The sweep of a pair with a turning box or polygon over `remaining` seconds, as a fraction of it:
- 1265: // A pair that starts within the touching distance, as after its own event, and does not close
- 1295: // The earliest contact that two approaching bodies reach within `remaining` seconds, among
- 1354: // The swept event loop: moves all bodies along one shared timeline of `seconds`. Each event
- 1426: // The caller may have changed a fixed body since the last step. The index itself is
- 1453: // Each substep has its own force integration, swept event loop and correction passes.

### `src/simulation/priority_steering.cpp`

- 210: // mover's predicted position must lie within the neighbor's whole predicted path,

### `src/simulation/pursuit_game.cpp`

- 90: // search of their own; a distance below pursuit_table_vertices fits in two bytes. The rows
- 388: /// Appends `index` with the piece that moves at `step` on its own vertex and on each linked

### `src/simulation/reservations.cpp`

- 95: /// The departure times at which `a`, leaving `from` at `velocity` for `duration` seconds,

### `src/simulation/spatial_grid.cpp`

- 31: /// returns it. Only the sign of a zero can differ, which no caller sees.
- 51: // differ, by one, which no caller sees.

### `src/simulation/stall_detector.cpp`

- 23: /// Whether the detector watches the mover in this step: it follows its own route and has
- 114: /// legs point against each other, and neither makes headway along its own.
- 212: // A caller can restart its progress count and count the next step at once, with the

### `src/simulation/state.cpp`

- 278: // construction. Its size is the rule it was built with, so it must match.

### `src/simulation/steering.cpp`

- 154: /// correction leaves the agent half of the rest each update, and where that neighbor's own
- 243: // The reciprocal tested velocity changes twice as fast as the agent's own.
- 389: /// and, inside, tests against the neighbor's velocity, would only drive the agent across its own
- 410: /// edge, which seek would then turn it back across. Whole where the agent's own velocity does
- 581: /// would enter or, within them, close in on. A wall has no clearance and no push of its own; it
- 633: /// agent's own approach `approach`: `away` less its part along `heading`, out of the neighbor's
- 650: /// of back_offs() after its own approach, against its velocity, is allowed (may_back_off()) and
- 702: /// whose way to `met_goal`, its own goal, ran through the agent waited too, for good (i4sim,
- 715: /// own goal, where stepping aside only moves the agent away from its goal, from one held up by the
- 774: /// step_out() for `agent`, whose own goal is `agent_goal` where known, where it may step aside. Where
- 779: /// the agent sees it with its own `obstacles` and `walls` (step_out() from that one's side); else it
- 780: /// steps aside too. Once it moves along its own step faster than `travel_speed`, it carries the step on
- 805: /// blocks the way to the goal while the agent's own velocity does not head into it: the velocity
- 813: /// normal `normal`: its own look ahead is clear, and turning that part away would have seek
- 829: /// `around` when the look ahead along the desired velocity met it and the agent's own velocity
- 835: /// `met_goal` is the goal of `met` where the caller gave one, which step_aside() reads.
- 880: // The escape must not stand while the other side is free: an agent between two neighbors
- 950: /// bounds of 9); now it goes around to that point, and the caller's route passes the waypoint from
- 1031: /// in canonically_before() order, whatever order the caller passed; validates each obstacle when
- 1037: /// as for a waypoint). The encounter still names the caller's index.
- 1171: // the caller's route, which may turn before the obstacle. Taken as blocking, it closed
- 1190: // steps out of its way or stands at its edge. Its own look ahead meets another neighbor first
- 1192: // one carried it on at `max_speed` past the end of the lane; with the agent's own look ahead
- 1201: // agent's own velocity does not head into it: one that the look ahead along the desired
- 1202: // velocity meets, the agent's own look ahead being clear of it or, below `travel_speed`,
- 1302: // the agent's own fields are validated by avoid_collisions() below.
- 1309: // The same expression, in the same order, as a caller that adds seek to the velocity

### `tests/action_tests.cpp`

- 27: /// An application's own actions, as an application declares them.
- 505: // the tap a caller drops
- 607: // the lift's tap, which the caller drops

### `tests/avoidance_guarantee_tests.cpp`

- 12: // guarantee_crowd.h's own geometry.
- 248: // A noncooperative body's bounds follow its own motion and stopping displacement only.

### `tests/avoidance_shape_tests.cpp`

- 6: // from the origin, turned, and at another scale. Overlap is measured with geometry of its own
- 27: /// A turned box: center, half extents along its own axes, and its angle.
- 84: /// `v` placed by this frame, brought back to the scene's own frame.
- 118: // A little above the rectangle's own radius, so that it still encloses it once scaled.
- 204: /// How the rectangles of a ring turn: all by one angle, or each by its own, so that pairs meet
- 330: // sampling the path with geometry of its own. Seeded scenes in every frame.
- 430: // A unit square turned by 45 degrees reaches 0.7071 along x; an axis-aligned one 0.5;
- 506: // A circle ignores its angle, which must still be finite.

### `tests/avoidance_tests.cpp`

- 3: // scenarios that must arrive without physical overlap.
- 47: /// Avoidance of one encounter, once in seconds and once rescaled to 60 Hz ticks.
- 53: /// Avoids a head-on encounter in seconds, then again with every time-dependent value
- 54: /// rescaled to 60 Hz ticks, so a consistent conversion must give the same motion.
- 173: /// snapshot per tick. Requires every result to respect the motion limits and returns the

### `tests/box_move_tests.cpp`

- 302: // The overload on two centers, with a flush of its own: at these coordinates 2 epsilons of
- 512: // and on y at 0.75: both y components are cut to 0.75 of their own, both x kept, and
- 585: // Each component is the box's own or a share of it, on one axis at most, the same
- 631: // The run must exercise the cut, not only clear moves.

### `tests/broad_phase_tests.cpp`

- 152: // Each field on its own: a cache that left one out of its comparison would return the
- 396: // hold every box of the area itself. The caller's buffer is left alone.

### `tests/cma_es_tests.cpp`

- 114: // n >= 4; a restart with another seed is the remedy, which is the caller's. So every seed

### `tests/contact_response_tests.cpp`

- 19: /// Collides two equal elastic bodies head-on at `speed` for `duration` seconds in

### `tests/control_tests.cpp`

- 686: // The client is gone; sending to it must drop the line, not end the process.

### `tests/convergence_tests.cpp`

- 79: /// The steps of a scenario that lasts `seconds` at `dt`; every `dt` here divides it.
- 106: /// bounded by its own case.
- 208: /// priority_steer() alone, as a caller whose time unit is its step uses it: every value with a
- 266: /// steer() as Kinetra-Lab's i4sim calls it, a caller whose time unit is its step, at `rate`
- 313: /// What a passing scene did over three seconds at `rate` steps per second.
- 365: // A caller whose time unit is its update: limited(v + a, limit), as i4sim computed it.
- 681: /// When it had first moved 1 mm, in seconds; negative if it never did.
- 740: /// What a crossing did over three seconds at `rate` steps per second.
- 745: /// When A first passed B along x, in seconds; negative if it never did.
- 782: // edge already behind a mover within the clearance: zero, and the mover stood for seconds. It now
- 918: // Neighbors within the clearance on every side close every way out: the agent stands, as it must,
- 976: /// When the mover's velocity first came within 1 mm/s of `desired_way`, in seconds;
- 1034: // speed and tested against the neighbor's velocity, so the mover went across its own way; with a
- 1122: /// `start` and seeks `target` among the fixed `neighbors` for `seconds` at `rate` steps per second,
- 1126: /// When it had first moved 1 mm, in seconds; negative if it never did.
- 1206: /// When A first passed B along x, in seconds; negative if it never did.
- 1285: // its side, into its wall, which steer() did not see, and both stood for seconds. With the walls
- 1357: /// What they did over five seconds.
- 1359: /// When each first came within 1 mm of its goal, in seconds; negative if it never did.
- 1564: /// What i4sim's movers 8 and 9 did in the crossing of lane_walls over eight seconds at `rate` steps
- 1570: /// When each first came within 1 mm of its goal, in seconds; negative if it never did.
- 1644: /// What i4sim's mover 8 did over six seconds at `rate` steps per second with its waypoint (840, 600)
- 1651: /// Seconds until it passed the waypoint and reached its goal, or -1 where it did not.
- 1716: /// What i4sim's mover 8 did over eight seconds at `rate` steps per second, from its stand 32 mm west
- 1720: /// own order, whatever order steer() takes, so that only steer() sees the order.
- 1862: // the edge as before: an arm that closes both sides, a neighbor whose own goal lies short of the
- 1863: // agent, one with no goal of its own, a fixed one, and a wall across the neighbor's way. With an arm
- 1884: // A in a lane of its own, walls along both its sides: it stands.
- 1894: // way by position and steps aside; B, from its own side, finds no way out of A's lane in the
- 1925: /// of one into the other; mover 4 keeps its velocity. What they did over eight seconds.
- 2000: /// What two movers did over six seconds at `rate` steps per second where each one's goal lies within
- 2058: // the other's lane, 25 reaches its goal and 93 its own, both within 2.5 s; whichever of the two is
- 2108: /// velocity. What they did over `seconds`, both steered from the same state, each given every
- 2207: /// What the movers of `scene` did over `seconds`.
- 2307: // lane: 9 steps east, 8 passes north to its waypoint and its goal, and 9 then reaches its own.

### `tests/debug_steer_tests.cpp`

- 25: /// The second system has no row: a setting is its switch. The third has a name of its own.
- 143: // A system with a name of its own is not found by its label's part.

### `tests/distance_field_tests.cpp`

- 173: // With equal weights, a few percent apart on the whole: the octile metric's own error
- 356: // Each goal's own cell starts at the least of the goals' times there.

### `tests/doctest_guard_tests.cpp`

- 3: // must fail that run; CMakeLists.txt marks the discovered entries WILL_FAIL. Run directly,

### `tests/failure_artifacts_tests.cpp`

- 165: // The case must fail to show that a failed check is seen: expected_failures(1) passes it with
- 194: // Cases from the tester session (SMB-M87/Kinetra#455). A case that must fail to show that a
- 260: // Changed after the review of #455: a later subcase that passes must not overwrite the
- 264: // Not a TempFolder: doctest runs the case once per subcase, and the folder must outlive

### `tests/flocking_tests.cpp`

- 42: // Outside `radius`, and at the boid's own position: ignored, not divided by.

### `tests/game_search_tests.cpp`

- 364: // Against opposite corners O must take an edge to draw; the first edge in order is cell 1.

### `tests/geometry_tests.cpp`

- 56: /// The overlap of two shapes along unit `normal` (from a toward b): how far b must move along it
- 206: // Two axes overlap within rounding of each other: EPA's normal must then separate the

### `tests/guarantee_crowd.h`

- 3: // between two envelopes measured with geometry of its own (segments and separating axes, not the

### `tests/launcher_tests.cpp`

- 774: // Its own factory, as for a preview without tour, hints or sound.
- 851: // takes seconds to build: the still stays
- 922: // A hover must not end the launcher: the failure keeps the still, as an opt-out does.

### `tests/monte_carlo_search_tests.cpp`

- 3: // same generator state per seed; playouts by depth, by the game's own policy and by its own
- 167: /// A tree game with its own rewards: the value's square over 25, so only extremes count.

### `tests/passing_coordinator_tests.cpp`

- 463: // The younger plan yields to the older one, whichever of them strayed: when its own
- 479: // The caller moved a participant far away without cancelling its plan.
- 502: // The caller renumbers: clear(), then a new head-on pair on the same indices, close
- 558: // translate(), for a caller whose origin moved: a floating origin that rebases by whole chunks
- 586: /// A distance in grid units; it must be a whole number of them.
- 678: /// What a caller sees of a coordinator after a step: its events, each mover's target and the
- 748: /// A phase of a scene's plans in which the caller moves the origin.

### `tests/pipeline_tests.cpp`

- 18: /// the caller.
- 29: /// Counts its own runs and writes the count: state that a system keeps between ticks.
- 72: /// A system that moves a HandClock on by its own cost while it runs, as real work takes

### `tests/presentation_tests.cpp`

- 310: // The checks every wrap must pass: no line wider than `width`, and the lines are the words of
- 596: /// Settings that an owner hands out as a copy and validates before it applies them, as a
- 604: /// The owner of a Motion: it counts what it was given and rejects a speed that is not above
- 660: // An edit with a rule of its own: whole steps, at least one.
- 1143: // Four ticks took at least two milliseconds: at least half a millisecond each.

### `tests/progress_windows_tests.cpp`

- 39: /// Observes one agent from tick 0 through the tick at `seconds`, at `rate`.

### `tests/pursuit_game_tests.cpp`

- 579: // The base game keeps its own rules, and rules out of range throw as in the constructor.

### `tests/reciprocal_steering_tests.cpp`

- 65: /// Seek tuning in seconds, as an application at 60 updates per second might choose it.
- 100: /// The body that a caller who calls steer() itself passes for `agent`: a circle, or a box
- 140: /// the other's start; integrates `steps` updates of `step` seconds. Returns the smallest gap
- 142: /// to its target and speed, all in the scene's own units (divided by the frame's scale).
- 192: /// gap between any two and the largest last distance to a target, in the scene's own units.
- 306: // Alone, avoidance accelerates toward the preferred velocity within its own cap.

### `tests/reservations_tests.cpp`

- 160: /// reserved standing from time zero first, each mover releases its own, plans, and reserves its
- 218: /// by time_of_impact() against `movers`, with the outer polygon. The mover must then be able to
- 304: // cell 7, its own
- 409: // the least distance can end beside the conflict and must allow for how fast the distance
- 535: // The table's own check, the pairs of segments by time of impact, and positions at a

### `tests/right_of_way_tests.cpp`

- 518: // Holder 1, heading west, sends mover 0 west and to its own side.

### `tests/route_follower_tests.cpp`

- 59: /// A planner that must not be called.
- 84: /// A target policy that must not be called.
- 115: // Nothing to follow: the mover's own position, and neither callable runs.
- 272: // Without a route the mover's own position is the target.
- 318: // Time in ticks, as a caller that counts steps passes it.
- 323: // Still due while the caller's own condition does not hold; the route is followed on.
- 386: // The route comes back with the plan the caller asks for.
- 591: // translate(), for a caller whose origin moved: a floating origin that rebases by whole chunks

### `tests/runtime_tests.cpp`

- 3: // exist at a time; each case owns its own and closes it before the next case starts.
- 50: /// job, 2026-11-30). sdl2-compat reports patch 50 or later; SDL2's own releases end at 2.32.10.
- 51: /// Text typed there arrives as SDL3's own events, which a test cannot push this way.
- 358: // The mouse's own motion still moves it, to where SDL has it.
- 770: // A square, shadowless panel frame draws exactly what the overlays' own pieces draw: the
- 948: // The selected row is banded; the others keep the list's own fill.
- 1083: // State a caller may leave behind. Each piece alone would make glReadPixels overrun its
- 1098: // A framebuffer object bound for reading, with its own read buffer: the read must take the
- 1209: /// `point` (Y down), within rounding. The case must have called reader().read_back(true).
- 1564: // where its own width says.
- 2721: // Off every card, so the overlay hovers nothing: the system's own pointer can
- 2846: // application here never calls Audio::apply(), so the Runtime's own defaults decide.

### `tests/scaling.h`

- 40: /// run at run time rounds twice: base and scaled run must both run.

### `tests/scaling_bodies_tests.cpp`

- 2: // with every length and speed times 2^k, time unchanged, must give the result times 2^k bit

### `tests/scaling_motion_tests.cpp`

- 2: // D13): a scene with every length and speed times 2^k, time unchanged, must give the result
- 156: // away; route_target() on a Navigation, with its lookahead scaled, has a case of its own below.
- 286: // agent's own look ahead is clear of it, and up to a box whose widened bounds hold the goal.
- 386: // The boxes here never overlap, so the overlap push takes no part (it has a case of its own
- 704: // rounding grows with the scale, so the tolerance must too: unscaled, it alone parts the runs

### `tests/settings_view_tests.cpp`

- 82: /// Clicks at a position in the panel's own layout coordinates (centered modal).

### `tests/simulation_tests.cpp`

- 44: /// Box at `p` with half extents `size`, rotated by `angle` radians.
- 318: // An angle of many turns keeps the float's own precision.
- 338: // projectile meets it at 30 degrees off that line.
- 510: // run time, must give the same bits, the sign of a zero included.
- 598: // Exact: the angle less a whole number of float turns, with no rounding of its own.
- 821: // Rebuilds keep the storage of cells in use; boxes that leave and return must still be found,
- 850: // hash map. Both must match an exhaustive search, also through the caller's buffer.
- 876: // State left from one storage must not leak into the other, and a rejected rebuild keeps
- 908: // edges of cell sizes whose reciprocal is not exact must still meet every query that
- 1207: // caller's time unit in seconds, so the second pass is the same scene at a step of an eighth.
- 1239: // Integrated avoidance must pass a single obstacle without relying on collision correction.
- 1524: // The agent moves up past a fixed box to its right whose far side holds the target: its own look
- 2219: // validate() tests the fields together, without a branch per field; it must accept and
- 2354: // own (Kinetra 73adc66). The pairs' order decides ties between equal-time events and the
- 2360: // World indexes fixed bodies once and must notice every change a caller makes through
- 2420: // Insertion order must not drop moving/fixed pairs when fixed queries are skipped.
- 2528: /// must be an integer below 2^60 in magnitude, so differences and products stay exact in 128

### `tests/slot_tracking_tests.cpp`

- 16: /// A slot on a circle of `radius` about `center`, turning at `rate` radians per second.
- 41: // away and must close the offset, then hold the slot within the explicit step's error.

### `tests/slowdown_tests.cpp`

- 99: // Tester's cases (SMB-M87/Kinetra#418): the slow-down driven frame by frame through its own
- 103: // As step 2b drives it: advance by each frame's real seconds, run the clock at the factor

### `tests/snapshot_tests.cpp`

- 235: // The state's own line changed after the header: the fingerprint no longer matches.
- 369: /// A state whose store() changes it keeps no contract: a store must leave the run as it was.

### `tests/sound_tests.cpp`

- 29: /// `seconds` of the mixer's output at full volume, unless the test set another.
- 560: /// `seconds` of one tone at full mixer volume and `sample_rate`.

### `tests/stall_detector_tests.cpp`

- 352: // A fresh track's goal and anchor are zero: with a goal at the world origin, it must not
- 412: /// The progress of `movers`, as a caller that has them in full would pass it.
- 440: // gets a count of its own.

### `tests/state_machine_tests.cpp`

- 18: /// The owner of the test machines: a log of the hooks, in order.
- 23: /// A state with hooks that take the owner, as an application's state does.
- 88: /// The owner of a machine that Jumpy's exit hook reaches.
- 98: /// Every hook call of `owner` since the last call, then a clean log.

### `tests/state_tests.cpp`

- 579: // line left out is not the state that was stored: each restore must throw.
- 867: // Read into values that hold something else, which the restore must replace.
- 931: // An optional that says it holds a value must hold one.

### `tests/statistics_reference.py`

- 2: """Reference values for tests/statistics_tests.cpp, computed outside Kinetra. Run `python3 tests/statistics_reference.py`; it prints the constants that the C++ suite pins. It needs Python 3 and numpy.
- 107: # numpy's own quantile must agree to rounding: the interpolation is the same definition.

### `tests/statistics_tests.cpp`

- 3: // Kinetra: numpy for the descriptive statistics, and its own Mersenne Twister and quantile for

### `tests/support/kinetra/testing/failure_artifacts.h`

- 63: /// part's own file (`evidence.json`, `seed.txt`, `log.jsonl`, `inspector.txt`).
- 95: /// The ring to copy on failure; borrowed, so it must outlive this object.
- 102: /// A file on disk to copy in on failure under its own name, such as a run log the test

### `tests/translation_sweep_tests.cpp`

- 3: // impacts, repeated impacts and the free rotational integration sweeps must not change.

### `tests/ui_end_screen_tests.cpp`

- 254: // Tester's cases (SMB-M87/Kinetra#418): the keys and pointers the end screen must leave alone,
- 343: // when the finger lifts, so a finger that touched during the lock must not count as a tap
- 459: // The contract for the caller's widgets under `area`: the end screen holds a press in its

### `tests/ui_explain_tests.cpp`

- 66: /// One frame of `elapsed` seconds with what the device holds.

### `tests/ui_grip_tests.cpp`

- 37: /// One frame: the grip of the element at `place`, which follows the drag as a caller's would.

### `tests/ui_layout_tests.cpp`

- 196: // An application's own theme keeps its look under calm mode.
- 327: // Each axis on its own: x snaps to the middle while y stays.

### `tests/ui_touch_controls_tests.cpp`

- 293: // two more seconds at rest

### `tests/ui_widgets_tests.cpp`

- 737: // The world's height fills the map: its top and bottom edges land on the map's own.

### `tests/weighted_navigation_tests.cpp`

- 645: // corner meets the end of the drop exactly; that touch must not block the slide.
- 670: // the body: moving up along the side is clear and must not be braked.
- 878: // coordinates, and the long horizons of a fine step: i4sim's 0.16 seconds at 1600 steps
- 881: // copies of the expression must round alike: this holds without contraction into fused
- 1174: // A neighbor at the agent's own position takes the contact normal instead.

### `tests/world_sleep_tests.cpp`

- 325: // The copy is its own world.

### `tools/agent_map.py`

- 46: # The map's navigation: a file of the mapped repository, else, in this script's own repository,
- 138: """The declaration without its leading ``template <...>`` heads and ``requires`` clauses."""
- 173: """(name, whether it is a type) of a C++ declaration, or None for an operator or none. ``declaration`` runs from its first line up to the first ``{`` or ``;``, template heads and ``requires`` clauses 
- 198: """(name, is a type) of each column-0 declaration, in order (SMB-M87/Kinetra#438). A declaration may span lines (a template head, a ``requires`` clause, a return type on its own line): its lines are j
- 274: # a skill's own pages: its SKILL.md and README stand for them
- 277: # a top-level, docs/ or .agents/ page, or a module's own page

### `tools/check_docs.py`

- 2: """Check relative Markdown links and heading anchors in a Git repository. Usage: python3 tools/check_docs.py [--pages <dir>] [repository-root] python3 tools/check_docs.py --wiki <dir> Scans tracked an

### `tools/cloud_setup.sh`

- 6: # hook, and Kinetra-Lab's tools/cloud_setup.sh with Lab's own package, to check that they
- 86: # session's start until the hook's own limit, while stopping dpkg halfway would break
- 119: # finds Ubuntu's first; install only when uv's own copy is missing or another version.
- 136: # Ubuntu's clang-format in /usr/bin must not win over the pinned one.

### `tools/format_changes.sh`

- 27: # Each file finds the .clang-format of its own repository.

### `tools/lab_pointer.sh`

- 11: # workflow passes the LAB_POINTER_TOKEN secret); without it, gh's own login.
- 12: # KINETRA_TOKEN a token that reads Kinetra (the workflow's own); without it, gh's own login.
- 23: # links pointing at the wikis (tools/wiki_history.py relink, as Lab's own wiki-history run would
- 38: # Each repository is called with its own token: the Lab token may be limited to Kinetra-Lab.
- 157: # A branch left by a closed pull request is this script's own; start it again from main.

### `tools/lab_ref.py`

- 57: """Whether a description links Kinetra pull request `number`: `SMB-M87/Kinetra#n`, `Kinetra#n` or its URL. `Kinetra-Lab#n` and `#n` alone are Lab's own numbers."""
- 89: """Open Lab pull requests from Lab's own branches that link Kinetra pull request `number` and move the pointer, newest first. A fork's pull request is never built: see the top."""

### `tools/make_cards.py`

- 35: # Kinetra's own card blocks: build input, kept on main apart from the pages that explain them.

### `tools/make_font.py`

- 47: # Width of the atlas in pixels; its height follows from the packing.

### `tools/merge_pr.py`

- 151: """Whether the description closes the issue with a closing keyword, as GitHub reads it: by ``#N``, ``OWNER/NAME#N`` or the issue's URL."""
- 200: """The check runs once the record run started by our own edit has finished. GitHub lists the latest run per name, so that run is a record run whose id was not there before the edit. Polls every POLL s

### `tools/project_sync.py`

- 207: # A reference to an issue: "#648" in the milestone's own repository, or "SMB-M87/Kinetra#217".
- 264: """When an issue closed, in seconds since the epoch; minus infinity without a closing time, so it sorts as the oldest."""

### `tools/prune_branches.py`

- 133: # repository's own heads guard a branch. GitHub keeps the owner's and name's case, which
- 135: # is a branch that a merge must still find.

### `tools/tests/check_cloud_setup.sh`

- 149: # Lab's hook passes its own package: the hook names exactly that one when only it is missing.

### `tools/tests/test_check_docs.py`

- 1: """Tests for checks of tools/check_docs.py: every YAML file in .github/ISSUE_TEMPLATE must parse (SMB-M87/Kinetra#389), every file in .agents/budget.txt stays within its size limit (SMB-M87/Kinetra#43
- 137: """Edges of the budget check that a caller sees: odd input, several problems, and main's exit status."""
- 149: # "²" passes str.isdigit() but int() refuses it: the check must report the line, not crash.
- 261: # docs/a.md leaves main, so its page must be on the branch.

### `tools/tests/test_ci_concurrency.py`

- 1: """Tests of the concurrency group of .github/workflows/ci.yml (SMB-M87/Kinetra#394). Every run on main must finish: two runs on main never share a group, so neither cancels the other. Runs of one pull
- 230: # Groups are shared across the repository's workflows: another workflow's group must not
- 240: # workflow_dispatch and no clang-tidy job (#394). A trigger added later must revisit the

### `tools/tests/test_impact_table.py`

- 1: """Checks tools/verify/impact.md, Kinetra's table of targeted tests, against the build and the sources; no build, no network. Kinetra-Lab's tools/verify/verify_impact.py reads the table on a pointer m

### `tools/tests/test_project_sync.py`

- 641: """What starts the workflow (#435): a round of label changes starts no run of its own."""

### `tools/tests/test_usage_ledger.py`

- 299: # One tester session across two sprints: each sprint gets the cost posted on its own places.

### `tools/tests/test_wiki_publish.py`

- 473: """Tester's cases: the branch export writes passes its own docs check, and main keeps no page that moves (#436)."""

### `tools/usage_ledger.py`

- 164: """The issues a pull request's text closes, as OWNER/NAME#N."""
- 356: """Pull request reviews, newest pull request update first, down to `since`. A review has no time filter of its own; its pull request's update time covers it. """
- 406: """Reads the posts since `since` (default: the ledger's last run) into the ledger. Only a complete run from the ledger's own mark moves `collected_at`. A stop at the budget's reserve or a refused quer
- 448: """Each post row with its own cost: the difference from the same session's previous block. A session's totals only grow, so its blocks are ordered by their totals, not by `at`; the first block counts 
- 494: """The issue or pull request a row was posted on, as OWNER/NAME#N."""
- 507: """Per role: its sessions, the places they posted on, how many of those are pull requests (all of them when `pulls` is None), the spend, the median per session, the findings, and how many sessions of 

### `tools/web_smoke.mjs`

- 8: // A stand-in visualViewport smaller than the layout viewport, as a real phone's is, must be
- 42: // What each page must print; the launcher also destroys its session when the loop ends.
- 175: // script runs, set to such a smaller (and scrolled) rectangle; the canvas must follow it. Without
- 176: // visualViewport at all (an older browser) the canvas must still fill the window.
- 221: // Inside and centered also holds for a smaller canvas; the view must use all of it.
- 254: // holds PLACE while a third taps. Each touch must act in a frame soon after the page got it
- 257: // emulated mouse event may reach the page, and the canvas must cancel touchstart and touchmove,
- 274: // In the bubble phase on the window: after the canvas's own handlers.
- 335: // Its own event: the first one after the dispatch of the DOM type it makes, so an event of

### `tools/wiki_history.sh`

- 16: # REPO OWNER/NAME of this repository (the workflow's github.repository).
- 17: # OTHER_REPO OWNER/NAME of the other repository, whose wiki is read for its links.
- 19: # WIKI_PUSH_TOKEN pushes the wiki; default WIKI_TOKEN. The workflow passes its own token
- 21: # GH_TOKEN a token that reads REPO's pull requests (the workflow's own).
- 26: # While its own pull request or Lab's pointer pull request (chore/kinetra-pointer, opened by
- 156: # A branch left by a closed pull request is this script's own; start it again.

### `tools/wiki_publish.py`

- 64: # Files with a name of their own; every other name comes from the path (page_name).
- 149: """The sidebar section of a published path: a lab, a tool and a release each have their own."""
