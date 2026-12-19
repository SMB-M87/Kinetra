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

### `cmake/KinetraTesting.cmake`

- 13: # [LIBRARIES <targets...>] [LABELS <labels...>] [TIMEOUT <seconds>])

### `cmake/KinetraWarnings.cmake`

- 7: # Kinetra applies it to its own targets; Lab applies it to its application
- 8: # directories with its own options, so each repository decides when warnings
- 28: # RECURSE also in its subdirectories. Must be called after those targets exist.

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

### `include/kinetra/runtime/error_view.h`

- 20: /// The pointer is over the panel. The caller keeps the pointer from what lies below.
- 22: /// The close button was clicked. The caller removes the message.
- 24: /// The first line to show next: the caller's, moved by the wheel while the pointer is on
- 26: /// the panel shows from its whole part. The caller keeps it until the message changes.

### `include/kinetra/runtime/font.h`

- 52: /// forward and never reads past the end. Requires `at < text.size()`.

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

### `include/kinetra/view/accessibility.h`

- 9: /// the application owns it, and the settings rows borrow its flags.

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

### `include/kinetra/view/inspector.h`

- 40: /// The details for one selected object at one instant. Owns all text and needs no runtime.
- 48: /// locking does, such as keeping the camera on the selected object, is its own.

### `include/kinetra/view/layer_set.h`

- 2: // Which debug layers an application has on, as one value over the application's own enum,
- 22: /// The parent function of a LayerSet without parts: every layer is its own parent.
- 48: /// its own with its own selection; it is shown only while it and its parent are selected
- 149: /// The rows borrow `layers`, which must outlive them, by the contract of DebugEntry; `rows`

### `include/kinetra/view/modal_pause.h`

- 8: /// Call update() once per frame, after the panel's own update, with the panel's visibility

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
