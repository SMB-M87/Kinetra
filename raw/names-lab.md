# Lab's names to carry

Not published: the removed comments of Kinetra-Lab's own source that name a unit, an ownership rule or a precondition, per source file and line, written by `tools/strip_comments.py --names` (SMB-M87/Kinetra-Lab#1002). Lab's raw comments are under `raw/comments/lab/<source path>.md`; a follow-up renames or documents each on its module page.

### `.github/workflows/after-ci.yml`

- 10: # jobs ask for more than the caller grants, whatever their if.

### `.github/workflows/alert-mirror.yml`

- 5: # in vendored code (third_party/) and in external/Kinetra/ (Kinetra scans it and mirrors its own)

### `.github/workflows/ci.yml`

- 5: # build with GCC (UCRT64) and with Clang (CLANG64); "checks" requires them
- 17: # (CLANG64), on every run that builds (#1000), and "checks" requires both. After CI's
- 20: # requires it too.
- 38: # its own group, so each merge commit's run finishes (#915): with one shared group and no
- 60: # tip, so a pull request cannot decide its own CI with a changed script and an older
- 61: # branch decides with the newest filter; a pull request that changes the script must also
- 62: # make its own copy decide to build. Any doubt, such as a failed Kinetra fetch, means a
- 121: # A pull request that changes the script must make its own copy decide to build it,
- 131: # cannot skip its own build with a changed script, and an older branch does not keep
- 148: # own, and the allowlist's `current` lines may not count more than at the merge base.
- 192: # installation; each has its own compiler cache, and "checks" requires every entry that runs.
- 199: # - fuzz: the fuzz preset, Clang's libFuzzer on i4sim's blueprint loaders for 20 seconds
- 202: # Lab's own code in the run's summary and as an artifact, which site.yml publishes at
- 220: # One entry's failure must not cancel the others, which may show another fault.
- 245: # the submodule: the headless part here, the entry's own packages from the matrix
- 271: # The mirror gets 90 seconds of the step's 15 minutes to deliver the indexes and the
- 272: # packages, which took about ten seconds in the runs measured on 2026-11-26; a stalled
- 366: # of seconds each even in Release. The release-shot checks test a choice of scene, not code,
- 413: # 90 days: a quiet month must not leave the site without one.
- 501: # The runner's own GCC and CMake; the harness's JSON library, Ninja and ccache from apt.
- 567: # cancelled run this job must still run and fail.
- 604: # One toolchain's failure must not cancel the other's run, which may show another fault.
- 633: # environment's prefix, so each entry installs its own toolchain's builds; zlib is named
- 658: # its own; the msys2 shell then runs the retry's install (SMB-M87/Kinetra-Lab#957).
- 706: # own has no OpenGL 3.3. Every test executable and application is written to the
- 748: # Runs when linux and windows do; "checks" requires it. Keep the SDK steps the same as the

### `.github/workflows/discussion.yml`

- 4: # the work with the workflow's own token, so a post appears as github-actions[bot] and never
- 9: # gh api -X POST repos/<owner>/<repo>/actions/workflows/discussion.yml/dispatches \

### `.github/workflows/labeler.yml`

- 10: # pull request's merge commit, so a change to ../labeler.yml labels its own pull request.

### `.github/workflows/prune-branches.yml`

- 1: # Prunes branches that hold no commits of their own (SMB-M87/Kinetra#443). A branch disappears

### `.github/workflows/record.yml`

- 6: # A workflow of its own, not a job in ci.yml: it also runs when the description is edited, which
- 7: # must not restart the build. It is not a required check; merge_pr.py still refuses to merge

### `.github/workflows/release.yml`

- 23: # tag with this workflow, for a tag whose own workflow had no web job yet; the zip jobs
- 24: # ignore it. The tag must contain the web build (SMB-M87/Kinetra-Lab#483).
- 277: # must exist.
- 353: # The version's own text (tools/release/README.md#versions); without one, GitHub's

### `.github/workflows/shorts.yml`

- 7: # them ("01", "01 02 05", or "all"). Each renders in a job of its own, side by side. Run by

### `.github/workflows/site.yml`

- 13: # read, and GitHub refuses a called workflow whose jobs ask for more than the caller grants.
- 17: # with its commit and time by tools/progress/main_page.py; a version keeps its own page as
- 32: # run stays green. Asked in a job of its own, so that no run before the switch makes the
- 118: # into a folder of its own, nothing in it runs, and main_page.py from main checks the run's

### `.github/workflows/tour.yml`

- 77: # commit: the draft is the version's own, so its texts name this version. Any doubt renders.

### `.github/workflows/wiki-history.yml`

- 7: # own. See https://github.com/SMB-M87/Kinetra/wiki/Tools#wiki_historypy and #wiki_publishpy.
- 11: # it. A pull request opened with the workflow's own token would not start CI and so could
- 12: # never merge. The wiki is pushed with the workflow's own token. GitHub turns off the hourly
- 30: # contents: write lets the workflow's own token push the wiki; WIKI_TOKEN opens the pull request.

### `CMakeLists.txt`

- 79: # `expected`: a check of an executable's command line. The arguments must be ones the program
- 91: # The arguments must stop the program before it opens a window.

### `cmake/FetchJson.cmake`

- 3: # search only their own sysroot. The official json.tar.xz release, pinned by version and

### `cmake/WindowsDependencies.cmake`

- 42: # scoped, so Kinetra's own find_package(SDL2) reuses this target.

### `labs/CMakeLists.txt`

- 44: # A library of its own, so file I/O and JSON stay out of kinetra_lab, which logic links: only

### `labs/demo/CMakeLists.txt`

- 11: # Helpers of Demo's own suites (demo/testing/scenes.h): the tick, the session's camera,
- 41: # models as variants, one headless run per seed; tested here for its own small cases.
- 128: # Window-free: a number that is not one stops kinetra_demo with its own words.

### `labs/demo/include/demo/application.h`

- 23: /// (AidTrails). The caller supplies elapsed time, intent and the current logical camera
- 28: /// `seed`. An authored scenario sets its own layout and population.
- 35: /// Applies one frame of intent, then runs the fixed ticks that `elapsed` seconds are
- 71: /// How long a trail of the AIDS layer is, in simulated seconds.

### `labs/demo/include/demo/control.h`

- 50: /// as swap records and each command to `log`, when given, which must outlive the run.

### `labs/demo/include/demo/debug/menu.h`

- 43: /// and `choices`, which must both outlive them.

### `labs/demo/include/demo/debug/trails.h`

- 20: /// seconds, in world units. A trail is kept by the home of its agent, or as the player's,
- 25: /// Trails that keep `seconds` of simulated time.

### `labs/demo/include/demo/frame/snapshots.h`

- 13: /// Position and angle of a body as drawn, in world units and radians.

### `labs/demo/include/demo/input/commands.h`

- 9: /// Simulated seconds per tick: the simulation's physics step, the same at every UPS.

### `labs/demo/include/demo/input/mapping.h`

- 9: /// Demo's own actions, beyond the Lab's move.
- 28: /// application-owned commands: the move keys or stick move the player and the ghost camera,

### `labs/demo/include/demo/presentation/renderer.h`

- 18: /// The colors of a body by its motion, and the player's own: they tell the bodies apart, so

### `labs/demo/include/demo/presentation/scene_file.h`

- 60: /// scene_largest_radius, a pause or speed that is not positive where it must be, and stops or

### `labs/demo/include/demo/presentation/session.h`

- 30: /// and uses `seed` for terrain and population. The caller sets the camera's initial zoom.

### `labs/demo/include/demo/presentation/theme.h`

- 11: /// frame (kinetra_lab::apply_accessibility()), so Kinetra's overlays and Demo's own panels draw in it

### `labs/demo/include/demo/scenario.h`

- 12: /// scenario is a showcase whose agents repeat their motion on their own.

### `labs/demo/include/demo/simulation.h`

- 39: /// Application-owned population, routes and terrain, on a world whose bodies are named by
- 42: /// Distances are world units, times simulated seconds. The world (a BodyStore) holds the
- 71: /// start with their own bodies. Throws std::invalid_argument for a count outside the
- 74: /// `length_scale` is world units per unit of the simulation's own lengths: the world's
- 78: /// goals, areas, gravity and `tuning()` are the caller's to scale; the authored layouts
- 92: // Views of the parts, each with the part's own queries. A reference stays valid as long
- 209: /// moved by whole chunks runs bit for bit as the unmoved one, in the simulation's own
- 257: /// route again as a load does. The camera's view moves with it; the caller moves its
- 271: /// the route is planned again every two seconds and after streaming, a plan that finds
- 278: /// Returns false when the click did neither, so the caller can walk the player.
- 297: /// World units per unit of the simulation's own lengths; before the parts built with it.
- 374: /// agent, and it puts the dormant agents' bodies to sleep, which StepWorld must keep still.

### `labs/demo/include/demo/world/agent.h`

- 21: /// Patrol entity driving a simulation-owned physics body, which it names by its stable
- 34: /// again every two seconds, its goal moves to the end of every route found, a plan that
- 69: /// Simulated seconds until the trip's route is planned again; zero or less means at the
- 87: /// seconds; a dormant agent ignores it, and so does every agent for a `destination`
- 118: /// Wakes the agent when `body`, its own body, overlaps `view`, and puts it to sleep
- 127: /// Returns the point to steer `body` toward during this tick of `dt` seconds. `tuning`
- 128: /// must pass validate(); it may change between ticks, and a change of wander mode takes
- 139: /// (#247, step 11): until the agent is within the guide's radius of its own goal or at the
- 142: /// route; then it plans a route of its own, afresh when it leaves the field. An agent on the field steers
- 150: /// Returns whether it arrived. advance_navigation() calls it first; a caller may call it
- 157: /// Simulated seconds until the next wander leg is chosen; a new visit starts at zero,
- 163: /// Active simulated seconds the travel has left; at zero it ends where the agent stands.
- 195: /// Active simulated seconds a command lasts.
- 200: /// Simulated seconds between two plans of the same route.
- 208: /// One full turn in radians.
- 218: /// Radians per second by which a stalled steering wanderer turns its heading: half a
- 219: /// turn in about 1.5 seconds, slower than a moving agent can turn.
- 221: /// Seconds of being stalled after which the pull toward home has faded completely; it
- 237: /// `heading_`: direction in radians of the last wander leg, or of the last travel while
- 238: /// steering. `wander_angle_`: where on the wander circle the agent aims, in radians
- 239: /// relative to its direction of travel. `stalled_`: seconds a steering wanderer was
- 242: /// Seconds of steering wander not yet covered by a drift of the wander angle, below

### `labs/demo/include/demo/world/body_store.h`

- 24: /// Distances are world units, times seconds. A value type: a copy is an independent store,
- 91: /// Advances the physics by `dt` seconds.

### `labs/demo/include/demo/world/flow_fields.h`

- 23: /// coordinates (a position is turned into the field's own by subtracting `origin`).
- 39: /// leaves the field there for a route of its own, so the agents spread over the ways in.
- 42: /// field: an agent there plans a route of its own at once, the safety net (settled with
- 59: /// a route of its own, so the crowd spreads over the ways in. A kept field keeps its group:

### `labs/demo/include/demo/world/motion_aids.h`

- 18: /// The predicted first contact that a body's steering answers, in world units and seconds.
- 20: /// Seconds until the contact; zero for a pair that touches already.
- 27: /// under legacy steering the obstacle's own body, under reciprocal avoidance the shape

### `labs/demo/include/demo/world/passing_adapter.h`

- 14: /// The passing coordinator's tuning for a tick of `dt` seconds under `motion`, in world units
- 17: /// progress a plan must make keep their values at reference_tick_seconds, so that they mean

### `labs/demo/include/demo/world/player_walker.h`

- 15: /// end of the first route and stays there, the route is planned again every two seconds
- 18: /// times seconds. A value type.
- 52: /// Counts `dt` seconds down, plans again when due, and returns the point to steer the

### `labs/demo/include/demo/world/population.h`

- 37: /// A population whose agents scale their own lengths by `length_scale` (Agent).

### `labs/demo/include/demo/world/route.h`

- 19: /// smoothing's fallbacks to `fallbacks` and one to `plans` when they are not null. Refers to
- 20: /// `navigation`, `fallbacks` and `plans`, which must outlive the planners and policies made
- 77: /// route_planner() of `navigation` without smoothing. Refers to `navigation`, which must

### `labs/demo/include/demo/world/scene_layout.h`

- 42: /// Seconds each agent waits at a stop.
- 50: /// Seconds each agent holds at a point.

### `labs/demo/include/demo/world/showcase.h`

- 20: /// Agent::retarget(), and each agent must hold on arrival (Agent::hold_on_arrival()), which
- 26: /// Distances are world units, times simulated seconds. A value type: a copy is an
- 31: /// seconds at each stop; `turn` says whether agents turn together or alone. The first
- 37: /// seconds and choose the next point; the points come from `seed`. Throws
- 71: /// awake agent the script owns that holds, after an update whose SlotKeeping tracked; none
- 77: /// Advances the script by `dt` seconds and commands the awake agents whose leg begins.
- 84: /// the caller can end what their old goal started (a passing plan). A follow script keeps
- 101: /// Per agent, the seconds held and the user's release, and the agents commanded by the
- 105: /// Runs `script`, whose agents have held for `held` seconds already.

### `labs/demo/include/demo/world/showcase_legs.h`

- 11: /// What every showcase script keeps of its agents alike: per agent, the seconds it has held
- 12: /// since its last command and whether a command of the user owns it, and the agents the
- 16: /// Times are simulated seconds. A value type: a copy is independent.
- 19: /// `count` agents, each owned by the script and having held for `held` seconds already.
- 24: /// Seconds agent `index` has held since its last command, or since it last moved.
- 27: /// Whether a command of the user owns agent `index` until it holds. Throws
- 33: /// Starts an update of `dt` seconds: forgets the commanded agents; an agent of `agents`
- 34: /// that holds is the script's again and has held `dt` seconds longer, any other has held
- 35: /// for none. `agents` holds size() agents; the caller checks it.

### `labs/demo/include/demo/world/showcase_runner.h`

- 34: /// script runs (Showcase::release()); nothing without one. The caller releases only an
- 51: /// Advances the script by `dt` seconds, keeping its slots as `keeping` says, and ends the

### `labs/demo/include/demo/world/showcase_scripts.h`

- 22: /// Each agent on its own, when it has held for the pause.
- 46: /// agent i owns slot i and is sent to it every quarter second.
- 62: // simulated seconds. Value types: a copy is an independent script.
- 64: /// Agents cycle through their own stops and wait at each one.
- 68: /// seconds at each stop; `turn` says whether agents turn together or alone. The agents
- 76: /// Seconds an agent waits at a stop.
- 85: /// Sends on, after `dt` more seconds, the agents whose pause is over: together, the
- 88: /// alone, every agent that has held for the pause, to its own next stop.
- 97: /// Together: seconds every agent has held at once.
- 110: /// seconds and choose the next point; the points come from `seed`. The agents hold for
- 118: /// Seconds an agent waits at a point.
- 167: /// Moves the lures on by `dt` seconds and, every quarter second, sends every agent that
- 179: /// Share of the current assignment's total cost by which a new assignment must be cheaper
- 184: /// Seconds between two commands of a following agent.
- 186: /// Seconds of its lure's travel by which a following agent's target leads the lure.
- 202: /// Seconds until the next command; in double, so that the remainder it keeps does not
- 206: /// Whether a command is due after `dt` more seconds, as update() describes.

### `labs/demo/include/demo/world/terrain_streamer.h`

- 76: /// coordinate, then in their chunk's order; an arranged layout in its own order. The
- 77: /// world holds them in an order of its own.
- 92: /// goals. The caller invalidates every route.
- 109: /// is the caller's to rebuild (load()), since it covers an area of the caller's.

### `labs/demo/include/demo/world/tick.h`

- 84: /// every tick by Simulation::update(). The references are the simulation's parts and must outlive the
- 85: /// run; distances are world units, times seconds.
- 89: /// World units per unit of the simulation's own lengths (Simulation's `length_scale`).
- 134: // The systems of a simulation tick that keep no state of their own, in the order Simulation's tick
- 136: // systems with state have their own headers: ShowcaseRunner (first) and PassingAdapter

### `labs/demo/include/demo/world/tuning.h`

- 26: /// The tick, in seconds, at which Demo's rules that once counted in ticks were tuned: one tick
- 60: /// world units and seconds.
- 66: /// Seconds a mover takes to reach the velocity it wants.
- 68: /// Legacy steering only: seconds of travel that are checked for obstacles.
- 78: /// Reciprocal avoidance only: seconds ahead in which conflicts are predicted.
- 104: /// (FlowFields) instead of a route each, and plan a route of their own within
- 110: /// group's anchor to share its field, and how close to its own goal an agent leaves the
- 111: /// field for a route of its own; zero or more. Zero shares a field only among equal goals,
- 121: /// How agents wander, in world units, seconds and radians.
- 130: /// Steering wander only: largest drift of the wander angle in radians per second. Zero

### `labs/demo/include/demo/zoom.h`

- 5: /// Camera zoom policy of the Demo, in pixels per world unit. Kept apart from the simulation

### `labs/demo/src/application.cpp`

- 114: // Simulated seconds of the drawn poses: between the last two ticks by the share of the

### `labs/demo/src/debug/menu.cpp`

- 140: // Each model reads its own values; the other model's rows would change nothing.

### `labs/demo/src/main.cpp`

- 192: // Alone, SCENARIOS opens Demo's own page instead of ending the program. Every start of

### `labs/demo/src/presentation/renderer.cpp`

- 116: /// Draws `body` in the color of its motion, the player's own, with its heading over a body
- 206: // Distant Ghost terrain is sampled for presentation only; it owns no physics or agents.
- 248: // and a part that decides the result alone shows in its own color with a white edge.
- 286: // The start of the body's own route, over this body only, up to its inner radius so

### `labs/demo/src/presentation/scene_file.cpp`

- 28: /// A wall's half size, a slot's offset: at most the field's own size.
- 31: /// The longest pause at a stop or point, in seconds; the fastest lure, in units per second;

### `labs/demo/src/presentation/session.cpp`

- 30: /// The SIM CONTROLS lines of Demo's settings panel: its own keys. The shared time keys are
- 38: /// The graphical Demo session: it orders a frame and owns the panels. What the debug menu

### `labs/demo/src/world/passing_adapter.cpp`

- 26: /// which the participants of a plan must come closer to their targets, together, to count as
- 30: /// seconds are rounded to whole ticks of the run.
- 33: /// Seconds the lane ahead of a waiting agent stays clear before it drives on; the longest

### `labs/demo/src/world/population.cpp`

- 154: // Movers keep their distance; terrain only must not overlap the new body (below).

### `labs/demo/src/world/scenarios.cpp`

- 150: // within its 20 seconds of commanded travel.
- 239: /// Forty agents travel to random points between five pillars, each on its own.
- 254: /// each holds a slot of its own in a block around the point, so the crowd shares one

### `labs/demo/src/world/showcase_legs.cpp`

- 10: // The user's goal is reached: the script owns the agent again.

### `labs/demo/src/world/showcase_scripts.cpp`

- 20: /// Sends every agent that holds and has held for `pause` seconds; `send(index, agent)`
- 43: // turn rejoins in step with its group; alone, each goes on to its own next stop.
- 57: // script owns, and turns only when it owns one. After CLICK SETS GOAL, which releases

### `labs/demo/src/world/tick.cpp`

- 35: /// Turn rate in radians per second that turns `body` toward its direction of travel within
- 36: /// about 0.2 seconds, at most 5 radians per second either way.
- 90: // Terrain stands still, so only the body's own travel within the time that its avoidance
- 314: // Navigation reads only the agent's own body and steering only the tick's snapshot, so
- 359: // A route keeps its own clearance from terrain; an agent without one relies on

### `labs/demo/tests/application_tests.cpp`

- 76: // Six simulated seconds: the agent reaches the obstacle in under one. Reciprocal
- 153: // The engine's own defaults are where the scene's literals for acceleration, response
- 176: // Values that must be positive.
- 230: // Three simulated seconds.
- 1003: // Five simulated seconds at 120 frames a second: the trail keeps the last three.

### `labs/demo/tests/bench_adapter.cpp`

- 292: /// One full turn in radians.
- 297: /// Mixed into the seed of the start offsets, so that they draw apart from the agents' own
- 419: // the destination that must not change. A holding agent expects no progress.
- 765: // Rounded up, so a run lasts at least the seconds asked; the tolerance keeps 60 s at 7,200

### `labs/demo/tests/bench_adapter_tests.cpp`

- 171: // The geometry switches of #245 are off unless a variant turns them on, each on its own.
- 355: // 400,000 seconds are 48,000,000 ticks at 120 ticks per second, but 192,000,000 at 480.
- 399: // Every rate in seconds counts the run's ticks at its own rate.
- 417: /// `variant`, as a session without input runs them: the reference for the adapter's own frame.
- 529: // Sixteen agents cross the circle, which takes less than fifteen seconds, and all arrive.
- 670: // decides; the first other tier must exclude zero, with legacy steering on the worse side.
- 753: // minute, 3 in ten seconds.
- 817: // Fleet's agents arrive at their slots many times in ten seconds.
- 938: // corner of the search's box must build an adapter, so no candidate fails as invalid.

### `labs/demo/tests/crowd_characterization_tests.cpp`

- 33: /// One seeded crowd run and the summary line it must reproduce.

### `labs/demo/tests/crowd_stability_tests.cpp`

- 1: // Soak tests for Demo crowds. The dense runs cover 60 simulated seconds per seed. These seeds stalled

### `labs/demo/tests/debug_menu_tests.cpp`

- 111: // FORCES is drawn in the colors of its parts, so its own row has none.

### `labs/demo/tests/include/demo/testing/bench_adapter.h`

- 6: // seeded Demo played headless for the experiment's simulated seconds, with an idle player and
- 38: /// that moves at most 0.01 world units in 0.1 simulated seconds waits. 0.1 units per second is
- 77: /// contact slop, so pair-seconds in contact shrink with the tick where episodes do not
- 101: /// radians of heading change per world unit travelled; the 95th percentile of the heading
- 107: /// Spans of a smoothed route that failed the obstacle check and fell back to the route's own
- 116: /// Wall time of the ticks alone, without the observation, in seconds. Not compared:
- 120: /// Simulated seconds of `ticks` ticks of this run.
- 122: /// Pair-seconds in contact.
- 130: /// Agent-seconds waiting by displacement.
- 148: /// 1/N simulated seconds, and the run plays the experiment's seconds at that rate.
- 174: /// Initial agents of Terrain; zero for a showcase, which places its own.
- 182: /// What one run gives; kinetra_bench reads its `ticks` and its wall time `seconds`.
- 196: /// `experiment.variants`. Each run plays `seconds` at its variant's ticks per second (see
- 199: /// that is not a JSON object, an unknown property or value in it, or seconds that would
- 207: /// Ticks a run of `variant` takes to play the experiment's seconds at its ticks per second,
- 208: /// rounded up: 60 seconds are 7,200 ticks at 120 ticks per second.
- 237: /// that two outputs compare without running anything. runs.csv holds every rate in seconds at
- 238: /// the run's own ticks per second, so a line alone gives its values; tier 1 counts pair-ticks
- 295: // tick rate, where pair-seconds in contact shrink with the tick (#244, step 10; tier 2
- 334: /// counts contact episodes since 2026-12-04 (#244), pair-seconds stay descriptive.
- 343: /// in the metric's units, for runs of `seconds` simulated seconds: for legs per minute half
- 371: /// Plays `ticks` ticks of `scenario` with `seed` under `variant`, each of 1/N simulated seconds

### `labs/demo/tests/include/demo/testing/scenes.h`

- 27: /// The Demo's fixed tick in seconds, for Simulation::update().
- 29: /// Elapsed time of one frame in seconds that runs exactly one tick at the real-time UPS,
- 112: /// Requires the crowd invariants of `scene` after frame `frame` of a run: an intact
- 114: /// body of its own that is not the player's, and, every overlap_interval_frames frames, no

### `labs/demo/tests/metamorphic_tests.cpp`

- 8: // transformed scene is the same scene, so the run must give the transformed outcome: each
- 46: /// Ticks within which an agent's arrival must agree: 0.05 s at 120 ticks per second.
- 48: /// World units within which the closest approach of two agents must agree.
- 206: /// Requires of `scene` that its run transformed by `transform` gives its authored run, within
- 423: /// Requires the run of `scene` scaled by 2^-2, 2^3 and 2^10 to be its run at scale 1, scaled.
- 535: // so a run far out computes near its own origin. Terrain is seeded by its chunks, so a moved
- 536: // run is another run; what a run that rebased on its way must give is the run that got there
- 623: // Far out the simulation computes near its own origin: within the area it keeps around the

### `labs/demo/tests/passing_tests.cpp`

- 6: // and so on), then requires the outcome: every agent reaches its goal and no two moving
- 29: /// Distance from its goal within which an agent has arrived; the agent's own threshold.

### `labs/demo/tests/presentation_tests.cpp`

- 126: // The doorway scenario places its own six agents, in two groups of three.
- 140: // middle of one, away from that agent's own route start and heading line.
- 163: // heading line and own route start begin.
- 228: // clear of that agent's own arrow, which starts over it.
- 290: // clear of that agent's own vector, which starts over it.

### `labs/demo/tests/scenario_tests.cpp`

- 157: // The route winds through the labyrinth: about 75 units, 23 seconds alone, and the

### `labs/demo/tests/scene_characterization_tests.cpp`

- 8: // frame and must reproduce a recorded line. The line ends in a 64-bit fingerprint of the
- 12: // what the run exercised, and every case requires the counts it is about, so a line
- 48: /// Frames of an authored run: 20 simulated seconds, enough for every shuttle to turn.
- 248: /// Initial agents of Terrain; an authored scenario has its own.
- 318: /// `scenario` under legacy steering; requires that forces and aids were recorded.
- 346: /// requires that plans formed and ended.
- 383: /// Passing in streamed Terrain. Every two seconds a pair of awake agents is sent to each
- 495: // The ten authored scenarios, each for 20 simulated seconds with an idle player and the
- 602: // lanes. Each run must form and end plans.

### `labs/demo/tests/scene_file_tests.cpp`

- 30: /// Ticks each pair of worlds runs side by side: ten seconds.
- 121: // Bit for bit the same motion for ten seconds, so every recorded fingerprint of the

### `labs/demo/tests/showcase_tests.cpp`

- 1: // Demo showcases: the scripts and their shared legs on their own, agents that hold on arrival
- 38: /// Distance within which an agent counts as at a stop: the agent's own arrival threshold
- 94: // The first agent left: the second must leave in the same tick.
- 102: // Two seconds after the last one arrived, within the tick in which the pause ends.
- 246: // In 16 seconds the lure has travelled 32 units around the square.
- 285: // A plan that survives a new goal must have been agreed after it, in this tick.
- 346: // Agent 1 holds, so the user's goal is reached and the script owns it again.
- 669: /// five seconds, in world units; zero for the other scripts.
- 672: // Shuttles that turn together complete a leg in 6 to 14 seconds, Maze's agents in up

### `labs/demo/tests/terrain_tests.cpp`

- 63: /// A fixed 2 by 14 box wall at the origin, rotated by `angle` radians.
- 88: /// Fixed step of the Demo's clock in seconds.
- 150: // An exact negative boundary must use floor, not truncation toward zero.
- 382: // The wait between attempts is the replan interval, two seconds.
- 400: // Ten of the twenty seconds the command lasts, without moving.
- 522: // Eight seconds of legs lead out of the default home range, so the agent roams freely.
- 553: // Never rebuilt, so every route query fails: steering wander must not need one.
- 580: // Five seconds at up to 4 units per second.
- 616: // The 18 units back to the range take 4.5 seconds at top speed; allow 10.
- 782: // Both navigation clients must recover after manual movement or a crowd contact
- 883: // Past the first replan, two seconds into the walk around the wall.

### `labs/demo/tests/world_classes_tests.cpp`

- 2: // on their own, without a scene around them. The scene's suites and characterizations cover them in use.
- 158: // of the route's own.
- 331: // Every loaded body is found near its own bounds.
- 937: // rate; the timeout was in seconds already.
- 1002: // After the same seconds, the same angle: the same draws, each of one reference tick.

### `labs/dotio/CMakeLists.txt`

- 36: # Helpers of Dotio's own suites (dotio/testing/): hand-built worlds and the AI states.
- 60: # variants, one scripted game per run; tested here for its own small cases.
- 163: # Window-free: a number that is not one stops kinetra_dotio with its own words.

### `labs/dotio/include/dotio/ai/pursuit_search.h`

- 39: /// every enemy pursues along its own shortest route, as the original game did.
- 111: /// captures the player when its cell center sees the player's cell center by the grid's own
- 115: /// It borrows the grid, which must outlive it and stay unchanged: matches() tells when the
- 129: /// The grid cell of `vertex`, which must be below vertex_count().
- 172: /// which must outlive it.
- 309: /// world's own stream for it (Simulation::search_random()), so a run depends only on its seed

### `labs/dotio/include/dotio/ai/state.h`

- 48: /// the force of EnemyTuning it moves with. Every state type names its own as `traits`.
- 58: /// finds nothing settles every cell it may enter, which takes milliseconds, so it is not
- 73: // The enemy passed to execute() and decide() must be the one in that state.

### `labs/dotio/include/dotio/ai/tracker.h`

- 19: /// active or not. Borrowed: it must not outlive the TrackerData that owns the slots.
- 66: /// Owns a fixed pool of `size` slots and the Tracker that views it. Slot addresses never

### `labs/dotio/include/dotio/ai/wander.h`

- 13: // Angles are radians in legacy coordinates: a heading h points along (cos h, sin h), and
- 16: /// Largest drift of the wander heading per decision tick (20 Hz), to either side, in radians.
- 22: /// Angle between the wander heading and each side feeler, in radians.
- 24: /// Turn away from a single blocked side feeler, in radians per update at the 60 Hz step.
- 29: /// preferred side first and then to the other, in radians. A half turn comes last.
- 47: /// Simulation::wander_random(). Enemy::initialize() and Enemy::reset() call it; the enemy must

### `labs/dotio/include/dotio/application.h`

- 73: /// Own the ported world at a stable address: enemies and state objects reference it.
- 128: /// How long a trail of the AIDS layer is, in simulated seconds.
- 160: /// this application, which must outlive them.
- 173: /// The wall time of the slowest decision of the enemies while timed, in seconds; zero before
- 212: /// and other parts of the old world are invalid afterwards. `balance.difficulty` must be a
- 239: /// Simulated seconds per update in a running world, the same at every UPS.
- 267: /// Applies one frame of intent, then runs the ticks that `elapsed` seconds are worth at `ups`

### `labs/dotio/include/dotio/control.h`

- 51: /// command to `log`, when given, which must outlive the run.

### `labs/dotio/include/dotio/debug/menu.h`

- 12: /// CAMERA and RESET PARAMETERS. The rows refer to `application`, which must outlive them.

### `labs/dotio/include/dotio/debug/trails.h`

- 15: /// seconds, by its pool slot and lifetime, in legacy pixels with the window's offset, so
- 19: /// Trails that keep `seconds` of simulated time.

### `labs/dotio/include/dotio/difficulty.h`

- 16: /// Session-owned balancing policy; geometry, player abilities and spawn exclusion are invariant.
- 157: /// game's pursuit, every enemy along its own shortest route; above, the pursuers near the
- 166: /// Every number must be finite. The limits follow from how Simulation and Enemy read each value:
- 173: /// - `fire_interval_multiplier` >= 0: scales the seconds between shots; zero fires at
- 183: /// `wander` must be a WanderMode enumerator and every force finite and in
- 184: /// [0, max_state_force]. A force of zero makes the state stand still. The path smoothing must be

### `labs/dotio/include/dotio/entities/enemy.h`

- 34: /// Seconds between shots before DifficultySettings::fire_interval_multiplier scales it.
- 36: /// The world this enemy belongs to; borrowed, it owns the enemy.
- 108: /// Direction this enemy wanders in under WanderMode::steering, in radians in legacy
- 181: /// state's decision may call it for its own enemy; the decision then runs to its end.

### `labs/dotio/include/dotio/entities/moving_object.h`

- 7: /// turns by `body.angular_velocity`, in radians per update. Time is counted in updates: one

### `labs/dotio/include/dotio/entities/neighbors.h`

- 21: /// cell size or on when the index was rebuilt. Borrowed: the pool it indexed must outlive it.

### `labs/dotio/include/dotio/entities/player.h`

- 10: /// Simulation owns it; the Application sets `heading` and calls shoot() from the commands.
- 13: /// The world bolts are added to; borrowed, it owns this player.

### `labs/dotio/include/dotio/entities/projectiles.h`

- 49: /// caller ends the round.
- 53: /// hit, sweeping the enemies' own movement since record_enemies(); a lethal hit rewards the

### `labs/dotio/include/dotio/entities/static_object.h`

- 9: /// pixels per update, and angles radians.

### `labs/dotio/include/dotio/entities/weapon.h`

- 15: /// Seconds until the next shot or reload step.
- 30: /// Starts a cooldown of `seconds`.
- 32: /// Counts the cooldown down by `seconds`, not below zero.

### `labs/dotio/include/dotio/frame/tick.h`

- 22: /// What the systems of one game tick work on, and what they tell the caller: made anew for
- 23: /// every tick. The references must outlive the run.
- 34: // on a TickContext and keeps no state of its own.

### `labs/dotio/include/dotio/navigation/grid.h`

- 96: /// Draws until it finds one; the window must have a free cell there.

### `labs/dotio/include/dotio/navigation/route.h`

- 82: /// in that order, the start's own cell included, the route ends at the center of the first

### `labs/dotio/include/dotio/presentation/end_screen.h`

- 22: /// Real seconds over which the run slows to a stop after the death (the user's choice, 1.0 s),
- 26: /// Seconds after the card shows during which no input continues: a player who died while
- 59: /// `m:ss` for whole seconds, rounded down; negative and non-finite read as zero, and the time is
- 99: /// seed or the card left no room for the row (the card's own figure shows the seed then).
- 120: /// the health of the last 5 seconds, the world's `seed` with seed_tip under it when given (the

### `labs/dotio/include/dotio/presentation/hud_file.h`

- 12: /// places, opacity and whether the map is minimized, kept in Dotio's own file. Read and saved
- 24: // Stepped to the ladder's own values, so the steps never drift: a saved opacity off the

### `labs/dotio/include/dotio/presentation/hud_grips.h`

- 4: // opacity button under the bars' grip fades the bars. The map's own buttons (minimize and
- 32: /// What the HUD's grips keep from frame to frame; the session owns one. A new one holds no drag.
- 45: /// How far, in logical pixels, a grip's pointer must go from its press before the release

### `labs/dotio/include/dotio/presentation/presentation.h`

- 42: /// Dotio's own actions, beyond the Lab's move.
- 62: /// player's own movement in the frame's ticks does not turn the shot. Teleport and the
- 73: /// and must outlive the object.
- 105: /// cells; the same, with the cells out of the player's view dimmed; or the walls in the maze's own
- 124: /// large map is open, and while the inspector shows, which takes a corner of its own. At its
- 196: /// The bars' scale; the statistics have their own (statistics_scale).

### `labs/dotio/include/dotio/presentation/session.h`

- 37: /// For reading between two advance() calls. The session owns the rules: a caller that
- 49: /// std::invalid_argument for an index outside difficulty_names(). The caller sets the
- 50: /// camera to dotio::initial_zoom for a fresh start. Each session owns its own world. `guide` is

### `labs/dotio/include/dotio/presentation/settings_file.h`

- 10: /// Dotio's own saved settings (SMB-M87/Kinetra-Lab#475, step 4): the difficulty last started,

### `labs/dotio/include/dotio/presentation/sound.h`

- 32: /// Frame seconds after a warning before the next can sound, so a swarm does not beep on.
- 41: /// `elapsed` frame seconds. The first call only looks. Reads, never writes.

### `labs/dotio/include/dotio/presentation/theme.h`

- 13: /// (kinetra_lab::apply_accessibility()), so Kinetra's overlays and Dotio's own panels draw in it

### `labs/dotio/include/dotio/record.h`

- 17: /// Simulated seconds from the round's start to the player's death.
- 44: /// longer time survived, or the same time with more kills. The caller decides what counts

### `labs/dotio/include/dotio/round.h`

- 32: /// How many samples health_trace holds: 5 simulated seconds at 10 a second.
- 35: /// Difficulty, simulated seconds survived, kills (enemies the player's bolts killed in the
- 44: /// The player's health as a share of its maximum over the round's last 5 simulated seconds,
- 55: /// balance throughout. The session adds its own conditions (the run's speed).

### `labs/dotio/include/dotio/simulation.h`

- 44: /// Seeds every stream from `seed` and the stream's own tag.
- 48: /// Own the streamed-world game population, projectiles and grid.
- 141: /// reset moves the player to a new spawn point, so drawing must not blend across one.
- 174: /// Simulated seconds since the start or the last reset; pauses and the dying ticks of
- 187: /// the shift in legacy pixels (zero when none), which the caller subtracts from its own
- 215: /// `elapsed` is simulated seconds, zero while paused. Throws std::invalid_argument for a
- 225: /// Seconds per decision tick: 1/20.
- 289: /// enemies' own movement since the last update; a lethal hit rewards the player and counts

### `labs/dotio/include/dotio/zoom.h`

- 5: /// Camera zoom policy of Dotio, in pixels per world unit. Kept apart from the world

### `labs/dotio/src/ai/passing.cpp`

- 24: /// must come closer to their targets, together, to count as progressing.

### `labs/dotio/src/ai/pursuit_search.cpp`

- 340: // takes it with its own rules (kinetra::PursuitGame::with_rules()).

### `labs/dotio/src/ai/wander.cpp`

- 72: // A path planned while WanderMode::path was selected must not be drawn or followed later.

### `labs/dotio/src/debug/menu.cpp`

- 89: /// color of each enemy's AI state, so they show no swatch of their own; ALL BODIES is a part

### `labs/dotio/src/entities/enemy.cpp`

- 140: // Every neighbor meets the enemy at the velocity of its own move; what the pushes

### `labs/dotio/src/entities/projectiles.cpp`

- 24: // enemy before its own update, and that displacement also belongs to the sweep.

### `labs/dotio/src/main.cpp`

- 153: // Alone, DIFFICULTY opens Dotio's own page instead of ending the program. Every start of

### `labs/dotio/src/navigation/route.cpp`

- 13: /// Which sides of the player's cell the enemy started on, per axis, with the player's own

### `labs/dotio/src/presentation/end_screen.cpp`

- 42: /// Whole seconds of `seconds`, rounded down; negative and non-finite read as zero. Capped at
- 76: /// A span of whole seconds: `39 s` under a minute, `m:ss` from one.

### `labs/dotio/src/presentation/hud_grips.cpp`

- 125: // A grip without a drag of its own draws where its element is; the session's drag is

### `labs/dotio/src/presentation/presentation.cpp`

- 79: /// Screen radius in pixels under which a body shows no glyph.
- 154: /// color; outside it an enemy shows ATTACK's, but a kamikaze, which shows its own.
- 160: // The glyph follows the color: the state's own where its color shows, the cross of
- 202: /// its own color with a white edge.
- 309: // its state's force settles at, for the player that of its own gain per update, and for a
- 310: // crate, which has no limit of its own, the player's, who pushes it.
- 327: // another enemy; the start of an enemy's own route is drawn over that enemy alone, right

### `labs/dotio/src/presentation/session.cpp`

- 42: /// The SIM CONTROLS lines of Dotio's settings panel: its own keys. The shared time keys are
- 77: /// or the tour's memory (it reads no saved settings), whose rounds must not touch a person's
- 78: /// record; those get a MemoryStore of their own.
- 163: /// Starts the slow-down at a death, runs it by `elapsed` real seconds and shows the card
- 272: /// before, the card's own figure shows the seed.
- 387: // own. Not under the large map, which takes every press.
- 561: // run that keeps its settings (GuideMemory::settings), never a test's own memory.

### `labs/dotio/src/simulation.cpp`

- 301: // whole fixed pool must not materialize hundreds of enemies near the player.

### `labs/dotio/tests/bench_adapter.cpp`

- 63: /// The place of cell (row, column) in `vertex`, which must lie in the rectangle.
- 131: /// Ticks the evader remembers an enemy it saw: two simulated seconds.
- 141: /// The scripted player (#248, D8). Every strategy is deterministic for a seed: its own
- 298: /// The evader's goal: the center of the linked cell, or its own, where it keeps the most
- 299: /// territory against the enemies seen in the last two seconds, one round of #248's game
- 354: /// The kiter's goal: the center of the linked cell, or its own, whose distance to the
- 367: // Its own cell first, then the linked cells in the game's order of vertices: a tie
- 416: /// Distance an enemy must leave its anchor point by to count as moving, in legacy pixels.
- 959: // The arena sits in a grid of walls one cell from its corner, so the grid's own sight test
- 1018: /// round's end; a group of one, each pursuer alone in a game of its own. The noise draws from a
- 1019: /// stream of the seed's own.
- 1042: // Its own game, the evader just moved: the evader to its vertex, then the pursuer.
- 1095: // The start: the evader on a cell of its own, each pursuer on a cell at least
- 1271: // Rounded up, so a run lasts at least the seconds asked; the tolerance keeps 180 s at 10,800

### `labs/dotio/tests/bench_adapter_tests.cpp`

- 526: // A mixed seed plays as its strategy alone, and each strategy plays its own game.

### `labs/dotio/tests/dotio_tests.cpp`

- 4: // Every world owns its grid. Cases that build on the plain bordered arena call open_map()
- 44: /// Streams a seeded world with enemies around its player for `duration` seconds in steps
- 140: /// radians in legacy coordinates.
- 448: /// Plays `seconds` of a Medium game from `seed` with a scripted player that walks in a
- 477: /// A seeded game at `difficulty` of `seconds` at 60 updates a second with a fixed command sequence: the
- 601: // The scripted run's own worlds restart at a death, as a new Application's do.
- 732: // The pursuit must not give up first.
- 840: // must then be searched for although both cells are the ones of the failure.
- 874: // Another state in between: the memory waits, and the pursuit's own count is its visit's.
- 888: // A later pursuit starts with none of its cycles used; a state entered by its own
- 1036: // Another GameTick counts from its own start.
- 1046: // of Simulation::AfterDeath must end and start rounds exactly as reset() did, tick for tick.
- 1079: // seeds 1 to 12 in 30 seconds, six passing events each.
- 1427: // FORCES is drawn in the colors of its parts, so its own row has none; the parts are listed
- 1926: // index. Every query must still hold each indexed enemy whose body overlaps its area
- 2527: // The random goal can be the enemy's own cell, which gives an empty path; the next
- 2806: // Three simulated seconds and more: the trail keeps the last three.

### `labs/dotio/tests/end_screen_tests.cpp`

- 108: // Each condition alone gives its own line only.
- 282: // Half the time is half the ticks, although no frame is worth a whole tick on its own.

### `labs/dotio/tests/explain_tests.cpp`

- 157: // The HUD and the world, not the end screen of a death (the end screen's own cases).
- 418: // The grips and the buttons lie apart, so each card rests on its own element.

### `labs/dotio/tests/game_over_tests.cpp`

- 2: // end must not carry into the next, the dying ticks that must change nothing, the restart mode's
- 3: // own round end and the edges of Simulation::end_round(). The cases of the change itself are in

### `labs/dotio/tests/hud_file_tests.cpp`

- 34: /// A folder of its own for one test, removed at the end.
- 66: // Each field on its own.

### `labs/dotio/tests/include/dotio/testing/bench_adapter.h`

- 4: // game played headless for the experiment's simulated seconds by a scripted player: today's,
- 61: /// simulated seconds; and enemy-ticks reaching more than 2 legacy pixels into a wall cell.
- 74: /// settles): radians of heading change per grid cell travelled; the 95th percentile of an
- 80: /// Spans of a smoothed route that failed the obstacle check and fell back to the route's own
- 89: /// one, and of the enemies' slowest decision (Application::slowest_decision()), in seconds;
- 98: /// seconds, and walks when it saw none. The kiter keeps the nearest enemy in sight at the edge
- 104: /// its own, so the walker's walks are those of the walker alone.
- 150: /// What one run gives; kinetra_bench reads its `ticks` and its wall time `seconds`.
- 165: /// the JSON object of each, parallel to `experiment.variants`. Each game run plays `seconds`
- 168: /// that is not a JSON object, an unknown property or value in it, or seconds that would give
- 179: /// Ticks a run takes to play the experiment's seconds at 60 updates per second, rounded up:
- 180: /// 180 seconds are 10,800 ticks.
- 290: /// grid's own sight test between every two cell centers.
- 301: /// own, the first cut whose largest connected part has at least 64 cells.
- 309: /// own and no reaction time; `level`, when set, instead of the strength's. With one or two

### `labs/dotio/tests/include/dotio/testing/worlds.h`

- 65: /// Counts `cycles` cooldowns spent without sight in the pursuit of `enemy`, which must be
- 74: /// The cooldowns `enemy`, which must be pursuing, spent without sight in this pursuit.
- 89: /// Whether the pursuit of `enemy`, which must be pursuing, has used all its cycles. Throws

### `labs/dotio/tests/map_tests.cpp`

- 134: // Each placement keeps to its own panels.
- 876: // Restored, it is back at its own place.

### `labs/dotio/tests/metamorphic_tests.cpp`

- 9: // so the run must give the transformed outcome (the design's pursuit statistics, here per
- 53: /// Updates within which an enemy's arrival must agree: 0.05 s at 60 updates per second.
- 55: /// Legacy pixels within which the closest approach of two enemies must agree.
- 155: // A pursuit must not give up before its enemy sees the player.
- 225: /// three seconds after it, and the first update at which it exceeds `divergence`.
- 231: /// Updates after the pursuit over which Parting::after looks: three seconds.
- 258: /// Requires of `arena` that its run transformed by `transform` gives its authored run, within

### `labs/dotio/tests/passing_tests.cpp`

- 6: // plan forms, ends as obstructed, or cannot form), then requires the outcome: every enemy
- 282: // changes a velocity, and the records must account for all of it.

### `labs/dotio/tests/presentation_tests.cpp`

- 384: // height within that, and must be the same at every zoom.
- 502: // Submitted geometry must stay independent of the offscreen resident population. The
- 605: // no path of its own.
- 746: // clear of that enemy's own vector and of the player, over which each starts; as drawn this
- 1285: // Its state's own glyph, not the cross: the two cover different pixels.
- 1304: /// The cues one observe() of `moments` queues for `world` after a frame of `elapsed` seconds
- 1860: // session's own reasons for the record, and a second death in one session.
- 1862: /// The notes of the end screen `session` shows, empty without notes; requires the screen.
- 2100: // The settings panel no longer opens over the card (#1056): its own test above.
- 2180: // Each difficulty has its own record: EASY's first round is a new record of its own.
- 2220: /// Whole seconds of `seconds`, as the card counts them.

### `labs/dotio/tests/pursuit_search_tests.cpp`

- 43: // walled_world()'s own cell, inside the search's window
- 108: // Sight between cell centers, as the grid's own test, both ways.

### `labs/dotio/tests/record_file_tests.cpp`

- 89: // LEGENDARY's record under its own name (#941).

### `labs/dotio/tests/record_tests.cpp`

- 2: // the file it is kept in has its own suite (record_file_tests.cpp), built with the runtime.

### `labs/dotio/tests/round_tests.cpp`

- 45: /// Lets `seconds` of the round pass through Simulation::stream_enemies(), then opens the arena
- 203: // The player's own shot at the capped kills: 6 + 10 * 101 / 100 legacy pixels per update.
- 222: // Six seconds of ticks, the player standing while its health falls by a quarter a tick.
- 246: // A round shorter than five seconds starts at full health before its first sample.

### `labs/dotio/tests/settings_file_tests.cpp`

- 39: // A memory without run settings, as a test's own, saves nothing.

### `labs/dotio/tests/strength_speed.cpp`

- 3: // here. It times the simulation updates alone (BehaviorRun::seconds, without the scripted
- 14: /// The share of level 0's updates per second that each level must keep.
- 16: /// Seeds and simulated seconds per seed: a few seconds of wall time in Release.
- 35: // Updates per second are ticks over seconds, and every strength ran as many ticks.

### `labs/evo/CMakeLists.txt`

- 2: # other labs' AI and then evolve in a meadow of their own.
- 56: # The cases of the random streams' text test a helper of the logic library's own.
- 60: # (--seconds) and prints its census; without the runtime only the latter. kinetra_lab_storage:
- 77: # its depleted schools before storing. Both simulate ten minutes in a few Release build seconds.
- 83: # world's seed, of a few Release build seconds. A release runs it when Demo's school changes.
- 426: # seconds in which the founder eats none.
- 451: # A meadow of the mute: after two seconds, the last column counts nobody calling.

### `labs/evo/include/evo/application.h`

- 77: /// How far a long body's tail swings at `angular_velocity` (radians a second, positive to its
- 88: /// The radius of the wheel that a creature's gait turns like (#652): its phase, in radians, is
- 171: /// "DROUGHT 42 S" with the seconds left rounded up; empty while none runs.
- 363: /// earlier pose has its own lean and swing (posed()), and the world's tick then.

### `labs/evo/include/evo/archive.h`

- 40: /// The creatures of `snapshot` as founders, each with its own brain, tribe, role, body and temperament, in

### `labs/evo/include/evo/brain.h`

- 13: /// What a creature perceives at one decision, as numbers without a unit, in its own frame:
- 21: /// | `speed` | Own speed as a share of the top speed |
- 27: /// | `heard_loud` | Its loudness: the caller's Action::call times its nearness within hearing range |
- 42: /// What a creature does until its next decision: the acceleration it wants in its own frame,
- 64: /// own frame, as sense() fills them (evo/senses.h).
- 75: /// hunter, where a teacher heads); `kin` a moving body of its own tribe, `stranger` one of
- 98: /// unit holds a state `y` that leaks toward its input with a time constant of its own,
- 209: /// must not start at zero, where their gradient is zero too.

### `labs/evo/include/evo/configuration.h`

- 68: /// so no hunter of its own and no hunter rescue. The program's `--one-founder` and the
- 83: /// (kinetra::uniform_index) from a generator of its own, seeded `seed + name_stream`, so the

### `labs/evo/include/evo/crafting.h`

- 46: /// Simulated time in seconds when a retrieved wedge can be placed again.

### `labs/evo/include/evo/crowd.h`

- 17: /// own game: `base` with its area, rocks and food (rate, limit, start and the open world's
- 21: /// of the lab's own game costs at that population. Throws std::invalid_argument unless `population` is at

### `labs/evo/include/evo/ecology.h`

- 39: /// The rules of the `flow` ecology, in world units, seconds, kelvin, units of energy and whole
- 44: /// Simulated seconds of one day of the star: light at noon times the larger of zero and the
- 68: /// Grains a unit of plants holds; quanta_per_unit must be a whole multiple of it.
- 77: /// Grains a body holds at most, and gives a child at its birth (which its parent must hold
- 80: /// The share of a caught grazer's own energy and grains its hunter takes; the rest goes
- 255: /// the tick, the plants' own random stream and the ledger. A value type.
- 262: /// missing neighbor, as the grid's own edge does.
- 273: /// `square_size` must be a whole number of cells (World::validate() checks it).
- 319: /// sown: none when no such cell is ground. The creature's own booking (book_body) gives
- 358: /// as eaten, or from (or goes to) another body, whose own booking has the opposite source.

### `labs/evo/include/evo/film/gif.h`

- 10: /// Writes an animated GIF, frame by frame, to a stream the caller owns.
- 12: /// Every frame gets a color table of its own, 255 colors, and each pixel the nearest of
- 18: /// Not copyable; the stream must outlive the writer.

### `labs/evo/include/evo/genes.h`

- 17: /// the world lets it drift, from a random stream of its own; with every drift off a world
- 28: /// 0 is the tribe's own color, 0.5 the opposite hue.
- 85: /// WorldSettings::diligence_drift from a stream of its own; it is not one of the genes a
- 97: /// to the fire, the carts and the field, and founds a camp of its own, nearer its camp than
- 118: /// mutates with the settings times its own factors, and its body and temperament drift by

### `labs/evo/include/evo/graduates.h`

- 19: /// How a habitat's school is held. The defaults are the lab's own schools.
- 23: /// Simulated seconds a class lives before its graduate is taken.
- 25: /// Simulated seconds of each duel of the exam, and of each of its foraging trials.

### `labs/evo/include/evo/hand.h`

- 78: /// Screen rectangle of the cell of `hand_tools[index]`. Requires index < hand_tools.size().

### `labs/evo/include/evo/observatory.h`

- 18: /// Simulated seconds between two observations of the tribes and camps.
- 88: /// The world's seconds at the last observation, and how many there were.

### `labs/evo/include/evo/open_world.h`

- 17: /// Its habitat, its extents, settling and tools are its own, as World::restored() says.

### `labs/evo/include/evo/overlays.h`

- 55: /// A call one creature heard at its last decision: where the listener and the caller stand.
- 58: /// The caller's tribe.
- 60: /// The ids of the listener and the caller, to find where the window draws them.
- 63: /// Every living creature whose last decision heard a living caller (Creature::heard_from), in
- 86: /// How long a mark is remembered, in simulated seconds.
- 105: /// The world's seconds when marks older than a minute were last forgotten.

### `labs/evo/include/evo/presentation/presentation.h`

- 28: /// Evo's own actions, beyond the Lab's move, which pans the free camera, and the Lab's time
- 204: /// The height in pixels of a band for `flow` when the largest of its minute is `largest`: by
- 295: /// The alpha of a feed entry `age` simulated seconds old under `motion`; always 1 when
- 299: /// One entry of the chronicle feed: when the event happened in simulated seconds, its alpha
- 401: /// of the map, so that no creature behind it is selected. `state` is the caller's, kept from
- 402: /// frame to frame for the drag. `fold` when the title row's button was pressed: the caller

### `labs/evo/include/evo/presentation/recording.h`

- 14: /// Simulated seconds to film, positive.
- 16: /// Simulated seconds per second of film, 1 to 1000: 4 shows a minute in fifteen seconds.
- 28: /// advances the meadow by `speed / frames_per_second` simulated seconds, running every tick

### `labs/evo/include/evo/presentation/session.h`

- 33: /// memory of its own.

### `labs/evo/include/evo/presentation/theme.h`

- 12: /// (kinetra_lab::apply_accessibility()), so Kinetra's overlays and Evo's own panels draw in it

### `labs/evo/include/evo/saves.h`

- 17: /// The entry of a generation of seed `seed` at `seconds` of a run started at `stamp`
- 18: /// (kinetra_lab::time_stamp): `evo/generations/<stamp>-seed<seed>-<seconds>s.evo`, the seconds

### `labs/evo/include/evo/school/boids_teacher.h`

- 14: /// Simulated seconds to watch, positive.
- 26: /// of a second, in its own frame, as a share of its largest acceleration.
- 28: /// Each flock starts bunched up in a place of its own, all its boids heading one way, both
- 32: /// second. A boid heads for no point of its own: it has no attractor; its neighbors are the
- 35: /// std::invalid_argument for nonpositive seconds or a count of flocks or boids out of range.

### `labs/evo/include/evo/school/curricula.h`

- 18: /// the lab's own scene alone, until the version's measurements show that the matrix helps.
- 42: /// The factors a variation draws from, for each of its axes: lower, the lab's own, higher.
- 44: /// The agents Demo's terrain sandbox may start with in a drawn cell; the lab's own cell
- 48: /// Simulated seconds a pupil watches of a Demo scenario, a Dotio difficulty, and an i4sim
- 49: /// showcase or floor, when it watches the lab's own scene alone; in a matrix of more cells it
- 53: /// Seconds of each of `cells` cells of a subject whose own scene alone is watched for
- 54: /// `seconds`: all of them for one cell, half of them each for more.
- 60: /// run's `seed`, each of cell_seconds(demo_seconds, cells). The first is Demo's own on `seed`; each
- 63: /// stream of their own for the lab, the seed and the place, not from the pupil's; the same

### `labs/evo/include/evo/school/demo_teacher.h`

- 19: /// Simulated seconds to watch, positive.
- 22: /// `tuning().motion`), positive; one keeps Demo's own.
- 25: /// terrain sandbox is populated this way; an authored scene keeps its own agents.
- 41: /// tenth of a second, in its own frame, as a share of Demo's largest acceleration.
- 47: /// Demo is only read: the function runs a simulation of its own through Demo's public
- 50: /// Throws std::invalid_argument for an unknown scenario or nonpositive seconds.

### `labs/evo/include/evo/school/dotio_teacher.h`

- 11: /// own out.
- 18: /// Simulated seconds to watch, positive.
- 23: /// positive; one keeps the difficulty's own. The limit is rounded to a whole number, and
- 31: /// velocity change it then made over the next tenth of a second, in its own frame, as a share
- 41: /// input does. Throws std::invalid_argument for nonpositive seconds.

### `labs/evo/include/evo/school/founders.h`

- 45: /// default one cell a subject, the labs' own scenes alone, without the matrix and without the
- 48: /// the same founders. The schools take seconds in a Release build and a minute or more in a
- 51: /// (Brain::random()): a school of minds teaches their attention too, from the teachers' own
- 58: /// for HunterSchool::random a random brain of tribe 0. It draws from a stream of its own, so

### `labs/evo/include/evo/school/habitat_school.h`

- 20: /// seeds from `first_seed` on, each founded by the pupils of the labs' schools of its own
- 24: /// the same record. Takes a few seconds a class in a Release build. Throws std::invalid_argument for fewer

### `labs/evo/include/evo/school/i4sim_teacher.h`

- 26: /// Simulated seconds to watch, positive; a run that reaches its blueprint's time cap ends
- 30: /// the blueprint's own.
- 40: /// velocity change it then made, in its own frame, as a share of i4sim's largest. A mover's
- 47: /// public headless interface. Throws std::invalid_argument for nonpositive seconds, and
- 56: /// Watches one headless shuttle showcase for `seconds` simulated seconds or until its time
- 58: /// Throws std::invalid_argument for zero seconds or an unknown showcase, and std::runtime_error

### `labs/evo/include/evo/school/school_run.h`

- 2: // The founders' schools on a thread of their own (SMB-M87/Kinetra-Lab#636), so that a window
- 3: // keeps drawing while they take seconds: a program asks how many pupils left school and takes
- 22: /// On a thread of its own, from the constructor on.
- 37: /// One school run: `job` on a thread of its own from the constructor on, or inside the first

### `labs/evo/include/evo/senses.h`

- 22: /// The caller's identity when the sensing scene has creature IDs.
- 24: /// Its velocity in world units per second, and whether it is of the sensor's own tribe:
- 30: /// The body that senses, in world units and seconds. A creature of this lab and an agent of
- 46: /// How far the senses reach: `radii` body radii beyond the sensor's own surface, and calls
- 67: /// What `sensor` perceives among `neighbors`, which must not hold the sensor itself, and the
- 73: /// it receives that neighbor's ID, or no ID when there is no audible, identified caller.

### `labs/evo/include/evo/settling.h`

- 25: /// trying at a camp, or learns it in the light of a fire of its own tribe, at a camp where
- 60: /// Seconds until the next seed ripens into a piece of food, while seeds wait.
- 68: /// Seconds of work until its next piece of metal.
- 81: /// Simulated time in seconds when another piece can be mined.
- 95: /// Seconds until a burning fire takes its next piece of wood from the stock.
- 110: /// Whether an engine stands by its field; seconds until its next sowing, and its sowings
- 151: /// verb, the thing and its article, as "raised", "hut" and "a". Every craft has its own words,

### `labs/evo/include/evo/snapshot.h`

- 16: /// 1 is the header line followed by World::store()'s text, which has its own version.

### `labs/evo/include/evo/trials.h`

- 2: // Trials: one brain measured against another, each in a world of its own without a window.
- 27: /// without rescue, so a line that dies out has lost. The caller sets the habitat and whatever
- 45: /// Fights `duel` on `seed` for `seconds` simulated seconds and counts it.
- 53: /// Pieces of food that forage_creatures exact copies of `brain` eat in `seconds` simulated
- 54: /// seconds in `habitat` on `seed`, where nothing but finding food counts: no birth, no death,

### `labs/evo/include/evo/world.h`

- 42: /// meaning under both: an acceleration in its own frame, forward and to the left, as shares of
- 44: /// - `glide`: it pushes in its own frame up to a hard top speed and faces where it travels.
- 45: /// - `body`: it thrusts along a heading of its own against drag, stronger sideways than
- 60: /// Separate approaches that must strike the rift gate before it opens.
- 91: /// The rules of a meadow, in world units, seconds and units of energy; one piece of food is
- 92: /// `food_energy`. Defaults are the lab's own game.
- 101: /// no hunters of the world's own (no `hunters`, no `hunter_rescue_below`) and food in pieces,
- 119: /// Seconds per tick, and ticks between two decisions of a creature: it holds an action
- 127: /// in seconds, in which its turn follows the asked one, and its largest turn at rest, in
- 128: /// radians per second. Its largest turn halves at its top speed.
- 190: /// Seconds after which a creature dies of age.
- 319: /// change by its own factors. Zero, the default, keeps every line's factors at its
- 355: /// A number the caller gives a line of descent, such as the school a founder went to.
- 386: /// How fast its heading turns, in radians per second, counterclockwise; always zero under
- 421: /// WorldSettings::mutation_adaptation, with which its own brain mutated and its body and
- 428: /// Its own number, unique in a world, and its parent's; a founder is its own parent.
- 441: /// The caller whose signal supplied the hearing input at the last decision, if any.
- 482: /// was touched: what is counted in it is no longer the lab's own measurement.
- 496: /// the lab's own measurement.
- 529: /// is not finite. The places come from the world's own random stream, so a touched world
- 537: /// The camp whose cold hearth light_camp_fire(point) would light, or nullptr where it
- 546: /// The camp give_stone(point) would give stone to, or nullptr where it would return false.
- 557: /// drought_ticks() in simulated seconds.
- 561: /// own random stream: each a mutated copy of `founder`, which arrives from outside the
- 586: /// the rules of the program that reads the world, except those that are the world's own
- 590: /// The world store() wrote, to live on under `rules`. The stored world's own shape
- 661: /// which day or night it is, counted from 1, and the whole seconds until the next nightfall or
- 676: /// given at a decision. If `heard_from` is given, it receives the caller's ID.
- 677: /// A deaf creature's hearing senses are zero and it has no caller. If `objects` is given, it
- 685: /// Ticks so far, and the simulated seconds they make.
- 739: /// Seconds toward the next rescue, per role.
- 901: /// which must hold the world as it stands, and among all of them otherwise.

### `labs/evo/src/application.cpp`

- 692: // A tick of a whole number of them to the second counts whole seconds; any other, its own.

### `labs/evo/src/code.cpp`

- 96: // A reflex brain is one group of genes; a mind's groups each take a scale of their own.

### `labs/evo/src/configuration.cpp`

- 78: // Night and day (#1048): hunters come only by night, none of the world's own.

### `labs/evo/src/crafting.cpp`

- 14: /// Simulated seconds to pull a wedge free after a failed placement.

### `labs/evo/src/ecology.cpp`

- 20: /// quanta or grains by the caller: no rule reassociates them, so the three compilers agree.
- 556: // The open world's blocks take their second whole, each at its own tick: a block's

### `labs/evo/src/film/gif.cpp`

- 182: // Each bin's table entry: its own when it has one, otherwise the nearest, found once.

### `labs/evo/src/graduates.cpp`

- 17: /// More graduates than any school has classes, and more seconds than any run lasts; a file

### `labs/evo/src/main.cpp`

- 99: /// Simulated seconds between two lines of the census unless --report says otherwise.
- 101: /// Simulated seconds between two stored generations unless --save-every says otherwise.
- 147: /// its time, rounded to whole seconds as tools/evo_observe/pace.py prints it, and the line's
- 298: /// the lab's own, on the `count` unseen exam seeds 101, 102 and on. The exam's curriculum is the
- 361: /// The founder the hand's HUNTERS releases copies of in a window (#694): the run's own hunter
- 436: /// Writes the creatures of `world` into `directory` as evo-seed<seed>-<seconds>s.evo.
- 714: /// Simulated seconds each row of the speed table runs before it is timed, so that the first
- 722: /// ticks per second of wall time on this thread over `seconds` simulated seconds. The
- 801: /// Stores the creatures of `world` as the generation at `seconds`.
- 829: /// Runs a meadow without a window for `seconds` simulated seconds and prints its census
- 831: /// `keep_every` simulated seconds and at the end, or in `saves` when `keep` is empty
- 846: // A census, and a stored generation, each time the simulated seconds pass the next
- 848: // Counted from where the world stands: a stored world goes on from its own seconds.
- 1230: // A world of one line has its own food and no rescue, which a stored world does not keep
- 1231: // (#999): loaded again, it would go on by the lab's own rules.
- 1359: // Under flow the plants bear the food, at their own rate and up to their own limit.
- 1388: // own, which keep their rescue, nor under flow, whose star keeps its own night.
- 1395: // Night and day (#1048): hunters come only by night, so none of the world's own.
- 1504: // Alone, HABITATS opens Evo's own page instead of ending the program, with the launcher's

### `labs/evo/src/observatory.cpp`

- 81: /// One JSON object, written field by field. Keys and text are the program's own words and
- 397: // A founder that walks in, a rescue or a graduate let in, is its own parent.

### `labs/evo/src/open_terrain.cpp`

- 33: // Keep rock surfaces on their own square, with room for a creature at every seam.

### `labs/evo/src/presentation/presentation.cpp`

- 44: /// The ring around each listener of a selected caller and its arrow, in body radii.
- 61: /// A hunter is a ring in its own color around a dark core, a grazer a full disc: the
- 64: /// A body's own color fills it within this share of its outer edge; the rim beyond is its
- 83: /// its row in the census panel share one color, and Evo keeps no palette of its own.
- 510: // Its tribe's color (a hunter's: the census's) as a rim around its own (evo::Body::hue),
- 818: /// Links the selected caller to living creatures that heard it at their last decision.
- 844: // Its senses reach in its own radii (evo::BodyScale).
- 876: // Its senses reach in its own radii, and its arrow is full at its own top speed.
- 1272: /// own, and energy from `danger` (none) to `on` (full). Territory takes its tribes' census colors.
- 1312: /// the smoke of kilns; a line from each listener to the caller it heard; and a dot on each
- 1414: // The share of the range this channel holds at `at` sixths from its own peak.
- 1615: // The logic layer may not include the runtime's settings_view.h, so HandToolbar keeps its own
- 1646: /// a card of its own that says why it is dimmed.
- 1857: /// seconds; and the ladder's chips at the top, in screen pixels.
- 1892: /// A chip's text: the rung, and once reached its simulated time, rounded to whole seconds as
- 1968: /// Where the first child's mark says FIRST CHILD, `age` from 0 to 1 through its seconds: it
- 1978: /// How far the first child's mark is through its seconds, from 0 to 1, while it shows.
- 2237: // SIM CONTROLS lists Evo's own keys; the time keys every lab shares are debug controls.
- 2343: /// The creatures draw_call_listeners() links to the selected caller.
- 2378: /// registers filled, so they go beneath everything that lies on the ground, which keeps its own card inside
- 2399: // outside the rock answers TERRAIN, also inside another circle, and the rock keeps its own card.
- 2406: /// creatures' bodies, so a body keeps its card under its own lines: TERRAIN's outlines of walls

### `labs/evo/src/presentation/session.cpp`

- 140: /// controls); `input` is the frame's own, for the overlays' legend, the map and the fingers.
- 289: // A settings modal takes the frame, and the debug menu takes its own pointer input.

### `labs/evo/src/record_lines.h`

- 56: /// The next line of `in`, which must start with the word `key`, without that word.

### `labs/evo/src/school/boids_teacher.cpp`

- 78: // Two draws in their own statements: the order of a product's operands is unspecified,

### `labs/evo/src/school/dotio_teacher.cpp`

- 35: /// Dotio's own name of `difficulty`.

### `labs/evo/src/school/founders.cpp`

- 50: // A stream of its own, so adding hunters changes no grazer founder.

### `labs/evo/src/senses.cpp`

- 100: // neighbors and the fires given, no search of their own (#651).

### `labs/evo/src/world.cpp`

- 27: /// Exploration has its own stream so learning draws do not shift placement or mutation.
- 31: /// Steps of a child's diligence: a stream of their own, so a brain mutates the same with or
- 101: /// caller tests the distance itself, so both ways visit the same matches in the same order.
- 627: // A rock keeps to its own square, so a cell's ground does not depend on its neighbors.
- 901: // Around its own policy, try a nearby move. Calls have no reward here.
- 989: // A body pushes forward and sideways by its own strength (BodyScale), up to its own top speed.
- 1148: // Sweep one axis at a time: sliding along one wall must still respect the next
- 1268: // A grazer touches the hunter within their two radii, at most its own and the largest
- 1338: // Under flow a child's body needs its grains too, which its parent must hold.
- 1361: // that its brain, body and temperament change by its own rates. At factors of 1 every
- 1382: // Its body is its parent's, its genes drifted from a stream of their own.
- 1625: // A body burns by Kleiber's law at rest and at its own top speed (BodyScale).
- 1644: // Parting can push a body onto a square no one revealed yet: its plants must be there
- 1723: // Dawn: the pack leaves, as a death of its own cause, so an observer sees it go; a hunter
- 1736: // Nightfall: each living tribe is told whether a fire of its own burns; then a pack walks

### `labs/evo/src/world_state.cpp`

- 156: /// The next word as it stands; names it for a refusal by the caller.
- 202: /// the hand adds its count here, under a key of its own.
- 361: // The listener's last caller is inspection state. It is filled again at the next decision.
- 919: // The world's own shape replaces that of the rules it lives on under.
- 1180: // The books must hold what the cells, the food and the bodies hold, and balance.

### `labs/evo/tests/application_tests.cpp`

- 292: // Two units of energy at one a second: gone within three seconds.
- 480: // Equal to the input's own read for the keys and a click.
- 645: // The countdown rounds the seconds left up, and goes once the drought ends.

### `labs/evo/tests/body_tests.cpp`

- 41: /// The energy a still creature of `body` burns in `seconds`.
- 56: /// The seconds a creature of `body` lives, with `settings` as given.
- 92: // Pushed forward for two seconds, each is at its own top speed.

### `labs/evo/tests/brain_tests.cpp`

- 217: // Sight reaches 6 units beyond the surfaces, hearing 12. A quiet caller ahead at a gap of
- 228: // Out of sight, the loud caller counts in no neighbor sector.
- 231: // Without the loud one, the quiet one ahead is heard; with no caller, nothing is.

### `labs/evo/tests/clusters_tests.cpp`

- 185: // Over three simulated seconds the groups were found again at least twice.

### `labs/evo/tests/code_tests.cpp`

- 42: // A decoded brain gives its own code again.

### `labs/evo/tests/crowd_tests.cpp`

- 112: // over all of them. Taken just before a tick that decides, the two must agree bit for bit.

### `labs/evo/tests/explain_tests.cpp`

- 5: // neither a tour nor a hint strip; a followed grazer, mind, hunter and caller, their brain panel,
- 251: /// material and, with `rocks`, its rocks, so what lies there shows its own card.
- 781: // The layers hang under the bodies: a creature keeps its card under its own lines.
- 1083: // Off every creature and camp, the card is the docs' own.
- 1564: // The camera's own follow keeps the brain panel closed; a click on the founder opens it.

### `labs/evo/tests/film_tests.cpp`

- 211: // 4096 colors: every pixel its own.

### `labs/evo/tests/graduates_tests.cpp`

- 28: /// seconds. A quarter of a minute is long enough for a walker to have children a sitter has not.

### `labs/evo/tests/ladder_tests.cpp`

- 38: /// Runs `application` a second at a time until `done` or `seconds` of world time have passed.
- 138: // Night and day (#1048): hunters come only by night, none of the world's own.
- 379: /// A rung's time as the chips and pace.py show it: whole seconds.
- 395: /// Runs until the founder `ada` dies, at most ten minutes, and requires that she did.

### `labs/evo/tests/mind_tests.cpp`

- 200: // what it teaches the reflex brain it came from: the school needs no mind of its own.
- 387: // A world keeps its shape; the rules it lives under, such as imitation, are the caller's.
- 475: // Each group within half a step of its own scale: a time constant keeps its precision
- 548: // must give the same slots, and a decision through the index of places the same as

### `labs/evo/tests/movement_tests.cpp`

- 114: // Drag 3 per second: after three seconds within e^-9 of the top speed.
- 121: // A larger body reaches its own, lower top speed.

### `labs/evo/tests/night_tests.cpp`

- 48: /// One line with a short day and night, of 4 s and 2 s, so a test sees several in a few seconds.

### `labs/evo/tests/observatory_tests.cpp`

- 26: /// A directory of its own for `name` under the system's temporary directory, empty.
- 63: /// The stored open world, observed in `directory` for `seconds` simulated seconds.
- 193: // One info record per line of events.jsonl, at the event's own tick, its kind the message.

### `labs/evo/tests/open_world_tests.cpp`

- 259: // lies that far from every creature, so none reaches it in the ten seconds below.
- 284: // The pieces that went elsewhere were the meadow's own; the meadow kept growing food.

### `labs/evo/tests/plants_tests.cpp`

- 52: /// Updates `plants` from tick `first` for `seconds`, bearing nowhere.

### `labs/evo/tests/presentation_tests.cpp`

- 682: // A day of four seconds: noon at the first second, midnight at the third.
- 1054: // Two simulated seconds at four per second of film, ten frames a second: five frames
- 1280: // A hunter's ring is its own color inside the census's hunter color (#846).
- 1465: // turns at its fastest; each in a hue of its own, so its fill is not its tribe's rim.
- 2106: // The button's fill. The preview's ring follows the window's own pointer (runtime.input()),

### `labs/evo/tests/saves_tests.cpp`

- 16: /// A small meadow of grazers of two tribes and a hunter, each a random brain, run 2 seconds.

### `labs/evo/tests/school_run_tests.cpp`

- 59: // Schools::all takes seconds; leaving it at once waits only for the pupil at its lessons.

### `labs/evo/tests/school_tests.cpp`

- 217: // the floors it was taught, it must do better than that. On the unseen hall it does about
- 284: // By default a subject is the lab's own scene alone, watched for the whole time.
- 291: // The first cell is the lab's own scene on the run's seed; in a matrix each cell takes half
- 321: // An authored scene keeps its own agents, whatever was drawn.
- 347: // Before the matrix a subject was the lab's own scene, watched longer: alone it is that,
- 492: // A boid heads for nothing of its own.
- 605: // The hunter's brain comes from a stream of its own.
- 688: // A class is the class evo::hold_class holds from the founders of its own seed.

### `labs/evo/tests/settling_tests.cpp`

- 99: /// Runs `world` until `done` holds, for `seconds` at most; whether it came to hold.
- 309: // After 36 seconds a grazer is too hungry to work, and after 100 it has starved; the
- 323: // What is left of the piece that burns, and three seconds for each piece in the pile.
- 538: // Ten and a half seconds: ten pieces had their turn, and every creature died of age.
- 779: // The fire takes a piece every two seconds, so the camp keeps asking for wood. Three
- 1173: // 332, 564 and 480 simulated seconds of the run on seeds 1 to 3.
- 1381: // What a later craft makes must fit the half of a pile it may spend, unless fire is all.
- 1387: // Tools carry stones of their own; the two do not share a creature's hands yet.

### `labs/evo/tests/test_worlds.h`

- 96: /// Restores `world` from its stored text under `rules`, runs both for `seconds` and requires

### `labs/evo/tests/world.cmake`

- 55: # A file that is no world, and options that are the stored world's own.

### `labs/evo/tests/world_state_tests.cpp`

- 213: // Other rules: another habitat and size, which are the stored world's own, and another

### `labs/evo/tests/world_tests.cpp`

- 104: // And among patches, which draw their own places and their pieces'.
- 199: // A copy looks its squares up in its own map, not in the one it was copied from.
- 568: // Two units of energy at half a unit per second last four seconds: 240 ticks.
- 733: // The mute one pays as the silent listener does, and hears the caller as it does.

### `labs/i4sim/CMakeLists.txt`

- 58: # A web page reads no directory beside it: the catalog goes into the page's own
- 94: # what its option takes, each stop kinetra_i4sim with their own words.
- 194: # variants, one run of the motion benchmark per run; tested here for its own small cases.

### `labs/i4sim/include/i4sim/blueprint/blueprint.h`

- 54: /// blueprint's own id, such as "APM4220_1".
- 83: /// Simulated seconds after which a simulation of this blueprint finishes: it ends with
- 96: /// World units per millimeter of the simulation's own lengths: every mover footprint of

### `labs/i4sim/include/i4sim/blueprint/detail/json_fields.h`

- 24: /// differ only in case. Any nesting depth: the copy keeps its own stack of values to visit,

### `labs/i4sim/include/i4sim/blueprint/scenario.h`

- 54: /// `safetyStop`), `speed` (mm/s), `force` (mm/s²) and `horizon` (seconds) as positive
- 64: /// setup, so the caller discards it.

### `labs/i4sim/include/i4sim/control.h`

- 54: /// swap records and each command to `log`, when given, which must outlive the run. Throws

### `labs/i4sim/include/i4sim/control/blueprint_session.h`

- 25: /// Owns the simulation of the loaded blueprint, with its scenario, and runs it.
- 28: /// be replayed takes it away again. Every call that reads or commands the simulation requires
- 29: /// loaded(); without a blueprint such a call is a precondition violation. load(), restart()
- 31: /// indexes its movers or producers (the view's selection) is forgotten by the caller then.
- 84: /// after four seconds of begin_frame() time.
- 91: /// Shows `message` for four seconds, as a rejected command does.
- 95: /// `elapsed` seconds. Returns whether a blueprint remains loaded.
- 112: /// Advances the simulation by `elapsed` seconds as time() holds it (Simulation::advance with
- 162: /// Seconds until the message expires; zero for a message that stays.

### `labs/i4sim/include/i4sim/control/controller_menu.h`

- 17: /// layer without one color. The drawing code owns the colors (layer_color in world_view.h).
- 23: /// The rows read and command the blueprint's simulation, so entries() requires a loaded
- 24: /// blueprint. The menu refers to the session and the view it was built with, which must

### `labs/i4sim/include/i4sim/control/view_control.h`

- 83: /// pixels per second for `elapsed` seconds, capped at 0.1 s. A pan clears LOCKED.
- 94: /// How long a trail of the AIDS layer is, in simulated seconds.

### `labs/i4sim/include/i4sim/controller.h`

- 29: /// i4sim's own actions, beyond the Lab's move, which pans the camera. Their keys are in
- 79: /// Orders a frame of the i4sim session and turns the operator's input into commands: it owns
- 87: /// that reads or commands the simulation requires loaded(); without a blueprint such a call is a precondition
- 120: /// blueprint loaded or restarted anew starts without, so call it every frame. Requires a
- 124: /// once a session wrote them. Requires a loaded blueprint.
- 147: /// How long a trail of the AIDS layer is, in simulated seconds.
- 157: /// expires after four seconds of begin_frame() time.
- 166: /// `elapsed` seconds. Returns whether a blueprint remains loaded for simulation input.
- 195: /// Applies a frame of input and then advances the simulation by `elapsed` seconds.
- 234: /// that must step the controller as the session does; the session orders its own frame

### `labs/i4sim/include/i4sim/presentation/detail/hud.h`

- 18: /// What the HUD shows besides the simulation's own state. The views are read during
- 85: /// Draws the HUD inside a frame that the caller began, in logical screen pixels, in the
- 93: /// viewport of `viewport` logical pixels: each counter of the statistics lines as its own
- 102: /// the caller began: a panel with a play mark, RUN and CLICK OR SPACE in one row centered in

### `labs/i4sim/include/i4sim/presentation/detail/world_view.h`

- 98: /// Draws the factory inside a frame that the caller began with Runtime::begin: the floor

### `labs/i4sim/include/i4sim/presentation/session.h`

- 9: /// Camera zoom before a blueprint is loaded and fitted, in pixels per millimeter.

### `labs/i4sim/include/i4sim/presentation/theme.h`

- 13: /// (kinetra_lab::apply_accessibility()), so Kinetra's overlays and i4sim's own panels draw in it

### `labs/i4sim/include/i4sim/simulation/detail/contact_resolver.h`

- 67: /// and what follows from it: how near a border's segment must be to touch the body

### `labs/i4sim/include/i4sim/simulation/detail/event_log.h`

- 8: /// no decision reads the log, and a caller that builds an event checks `recording()` first or
- 10: /// own at construction, so recording is opt-in there (`Simulation::record_events`).
- 14: /// valid until the next call that can record (a tick, a goal, a motion change); copy what must

### `labs/i4sim/include/i4sim/simulation/detail/fleet.h`

- 57: /// every other mover stands at its own parking place, as at an inner place of a parking
- 66: /// Index of `mover`, which must be an element of `movers`.

### `labs/i4sim/include/i4sim/simulation/detail/floor_plan.h`

- 70: /// The blueprint's `length_scale`: world units per millimeter of the simulation's own lengths.

### `labs/i4sim/include/i4sim/simulation/detail/goals.h`

- 18: /// no state and must not outlive the call. Every `Mover &` argument must be an element of
- 34: /// The same with `route`, a route to `destination` the caller planned from the mover's
- 39: /// A place where `mover` can wait near `destination`: its own parking place when that

### `labs/i4sim/include/i4sim/simulation/detail/make_way.h`

- 26: /// and the remaining route clear of traffic reservations. The caller checks static
- 27: /// floor clearance of the new leg. `remaining` must contain at least one point.
- 38: /// its own: neither driving nor held.
- 41: /// has stood still on its own for `PerTickSettings::stranded` steps, or driven as many without

### `labs/i4sim/include/i4sim/simulation/detail/motion_step.h`

- 30: /// (`MotionTick::routes_prepared`); otherwise each mover follows its route in its own step.
- 65: /// already, and a mover that follows its route in its own step replans it around the fleet
- 125: /// - PREPARE ROUTES: off, every mover follows its route in its own step, after coordination
- 220: /// is off, and its own state stays as it was (kinetra::Pipeline). A debug function;

### `labs/i4sim/include/i4sim/simulation/detail/motion_tick.h`

- 22: /// and is valid until that system runs again, so the context must not outlive its tick.
- 31: /// that no mover follows its route again in its own step.
- 48: /// that a neighbor query that reaches its own bounds and this much farther finds every mover
- 81: /// What the mover steers around, and what its move must keep clear of. Valid until the

### `labs/i4sim/include/i4sim/simulation/detail/mover_motion.h`

- 29: /// where it is, and a mover on its own route that is at its destination and slow snaps to it

### `labs/i4sim/include/i4sim/simulation/detail/mover_steering.h`

- 18: /// it is; a traffic control (a corridor recovery, a passing plan) gives its own target; the
- 182: /// Per mover, its own body as steering last took it, kept from tick to tick so that

### `labs/i4sim/include/i4sim/simulation/detail/neighbor_query.h`

- 44: /// followed by the mover's stop lines. Each mover has its own lists, which its next step

### `labs/i4sim/include/i4sim/simulation/detail/per_tick_settings.h`

- 41: /// of `simulation_constants.h` and of the components' own constants.

### `labs/i4sim/include/i4sim/simulation/detail/production.h`

- 53: /// `movers` is the fleet's size, which a product's mover must fit.
- 112: /// caller plans as usual: without a checked route when the setting is off or the wait

### `labs/i4sim/include/i4sim/simulation/detail/routing.h`

- 23: /// in sight are not skipped. `route` must hold a waypoint.
- 46: /// to its own parking place, or has made no progress for `obstruction_seconds`. Then the

### `labs/i4sim/include/i4sim/simulation/detail/safety_stop.h`

- 48: /// then applies its cut; the steps' surroundings (`MoverStep::around`) must still be valid.

### `labs/i4sim/include/i4sim/simulation/detail/shuttle.h`

- 23: /// Decides only: `update` returns the legs to send, and the caller gives the goals and
- 41: /// the pause restarts the wait. Returns an empty list otherwise. `movers` must hold every member.
- 48: /// `movers` is the fleet's size: a mover index the state names must be below it.

### `labs/i4sim/include/i4sim/simulation/detail/simulation_constants.h`

- 3: // speeds in millimeters per second and durations in seconds; `per_tick_settings()` converts them
- 45: /// the steering reach for the borders it steers around, beyond its own corner for the borders
- 55: /// Seconds without route progress after which a mover counts as an obstacle for others'
- 56: /// route refinement, and after which its own route may be replanned.
- 58: /// Seconds between two replanning attempts of a mover that makes no progress.
- 60: /// Seconds without route progress used by corridor recovery, route recovery and the
- 63: /// Extra seconds route recovery waits per earlier attempt, so a mover that keeps failing
- 68: /// Seconds DEPARTURE CHECK keeps a queued mover waiting for a checked route. Longer than any
- 72: /// Seconds a corridor waits after a recovery ended before it tries a new one.
- 74: /// Seconds a mover waits after its passing plan failed (obstructed, without progress, or a
- 79: /// Seconds a passing plan may go without its participants getting closer to their targets.
- 81: /// Seconds the lane ahead of a waiting passing participant must stay clear before it drives
- 84: /// Seconds between two predicted positions of another mover in the passing lane check; at
- 87: /// Seconds one producer interaction takes, as in the original factory.
- 89: /// Heatmap weights are refreshed on the first step of every period of this many seconds.
- 91: /// Seconds a pushed-back mover keeps the right of way: four stall windows, the best of the
- 94: /// Seconds a yielding mover may stand still on its own, or drive without route progress,
- 97: /// Longest make-way trip, and the wait before a blocker may be asked again, in seconds.
- 99: /// Time constant in seconds of the steering's approach to its desired velocity: of
- 103: /// Seconds a mover is taken to coast before it brakes, in the stopping distances of junction
- 104: /// and corridor traffic, and the seconds within which Reciprocal's avoidance takes an
- 112: /// Seconds between two products the workload opens: one a step before the physical time step.
- 128: /// Seconds of travel at the top speed by which the summed distance of a passing plan's
- 129: /// participants to their targets must shrink to count as progress: 0.1 mm at 400 mm/s.
- 131: /// How far ahead in seconds priority steering damps the approach speed toward a wall.

### `labs/i4sim/include/i4sim/simulation/detail/traffic.h`

- 73: /// `movers` is the fleet's size: a mover index the state names must be below it.

### `labs/i4sim/include/i4sim/simulation/event_log_entry.h`

- 16: /// The record's tick is the log's (Log::set_time), so the event's own tick is not repeated.

### `labs/i4sim/include/i4sim/simulation/flow_metrics.h`

- 16: /// Distance by which a mover must get closer to its destination to count as
- 19: /// Seconds without progress after which a mover with an active goal counts as stuck,
- 22: /// The waiting measure by displacement (#243's D7): a window of `waiting_window` seconds
- 44: /// Mover-seconds waiting by displacement: the windows of `FlowLimits::waiting_window` in

### `labs/i4sim/include/i4sim/simulation/model.h`

- 45: /// Kinetra's priority and tangent steering, 1024. In seconds it is this divided by
- 109: /// second squared, and prediction horizon in seconds: 2 mm, 0.6 mm and 32 steps at the
- 113: /// Steps per simulated second: one step lasts `1 / steps_per_second` seconds. Every
- 114: /// duration of the simulation (stalls, waits, retries, processing) is in seconds and
- 115: /// counts `round(seconds * steps_per_second)` steps, at least one. In
- 125: /// again every step, for at most 6 seconds; then it departs as without the
- 131: /// stall head-on, gets the right of way for 2.4 seconds: it keeps steering at its goal and
- 165: /// Steps that `seconds` last at the step of `settings`: `round(seconds * steps_per_second)`,
- 202: /// Parking traffic: the mover waits at a staging place because its own parking place
- 227: /// by its own counters, and starts a trip with `follow(route)` only for a route it found, so
- 249: /// Center of the mover's own parking place, from the blueprint, and of its current goal.

### `labs/i4sim/include/i4sim/simulation/motion_aids.h`

- 19: /// predicts them: under Original the mover at its step and the neighbor at its own, which

### `labs/i4sim/include/i4sim/simulation/simulation.h`

- 51: /// Seconds shuttling movers stand at their ends before they turn together. See
- 56: /// every rule are in millimeters and seconds, so a shorter step simulates the same factory
- 57: /// more finely. Elapsed wall-clock seconds select how many ticks run.
- 71: // The simulation's own state.
- 77: /// Simulated seconds run so far: each tick adds the length of its step.
- 79: /// True when the route progress counter has reached 0.6 seconds without corridor
- 105: // Views: each component, read-only, with its own queries; their contracts, an unknown
- 130: /// Seconds of the consecutive windows that counted as waiting, up to the last that
- 133: /// Seconds of every window that counted as waiting in this run.
- 211: /// Runs as many ticks as `elapsed` seconds hold at the current update rate, at most
- 337: /// Simulated seconds and ticks at the last change of the step: `time()` adds the ticks

### `labs/i4sim/include/i4sim/simulation/snapshot.h`

- 16: /// Version 1 is the header line followed by Simulation::store()'s state, which has its own

### `labs/i4sim/include/i4sim/simulation/view.h`

- 12: /// Camera zoom range in pixels per millimeter: from a whole hall to a single mover.
- 17: /// BORDERS consist of parts, which are layers of their own: a part is drawn only while it and
- 66: /// Part of AIDS: where the mover was drawn in the last seconds.

### `labs/i4sim/src/blueprint/blueprint.cpp`

- 136: /// ("APM4220_1"), which must be unique across both kinds.
- 141: /// `position` is the mover's top-left corner; its footprint must lie on the floor.
- 154: // processing areas must be accessible inside the factory.

### `labs/i4sim/src/blueprint/scenario.cpp`

- 178: // load_blueprint prefixes IDs with the model, so match the blueprint's own form.

### `labs/i4sim/src/control/blueprint_session.cpp`

- 11: /// How long a rejected command stays on screen, in seconds.

### `labs/i4sim/src/control/controller_menu.cpp`

- 230: // The step halves or doubles, and UPS with it; its own row, since the setter keeps UPS.

### `labs/i4sim/src/control/view_control.cpp`

- 7: /// Screen height the fit keeps free for the toolbar and the HUD lines, in pixels, and the
- 12: /// Longest frame time that still moves the camera its full distance, in seconds: after a

### `labs/i4sim/src/presentation/hud.cpp`

- 41: // Times show in seconds, never in ticks: the step is a numerical choice, not part of the factory.

### `labs/i4sim/src/presentation/session.cpp`

- 42: /// The settings panel's rows, with their i4sim cards. SIM CONTROLS lists i4sim's own keys;
- 67: /// The graphical i4sim session: it orders a frame and owns the panels. What a frame decides
- 149: /// without a window does, when the log takes them; each carries its own tick. The events are
- 158: // Each at its own tick, as the run without a window writes them tick by tick.
- 180: // BLUEPRINTS: i4sim's configuration page is its own blueprint screen, so the
- 215: // one while it shows is the panel's. Their own capture (`captured`, `examination`) reads
- 339: /// whole frame of its own, so the guide neither draws nor acts here; the registry still

### `labs/i4sim/src/presentation/world_view.cpp`

- 210: /// to touch, and the seconds until then beside the aided one.
- 236: // a mover; the start of a mover's own route and target arrows is drawn over that mover

### `labs/i4sim/src/simulation/contact_resolver.cpp`

- 167: // says is the same after the last pair as when its own was found.

### `labs/i4sim/src/simulation/goals.cpp`

- 32: // Each mover retains its own blueprint parking reservation. Prefer that

### `labs/i4sim/src/simulation/inspector.cpp`

- 66: // Times show in seconds, never in ticks: the step is a numerical choice, not part of the factory.

### `labs/i4sim/src/simulation/make_way.cpp`

- 119: // bypasses it, so only the yielding leg must steer clear of its reservations.
- 339: // Standing still on its own counts from the tick the mover last drove or was held.

### `labs/i4sim/src/simulation/mover_motion.cpp`

- 27: // than half the spacing of floats above 4096 mm: added on its own, such a move is lost,

### `labs/i4sim/src/simulation/mover_steering.cpp`

- 344: // of its own every step: what decides the path is how fast seek pulls that velocity back

### `labs/i4sim/src/simulation/per_tick_settings.cpp`

- 45: // A distance: the speed in millimeters per second times seconds.

### `labs/i4sim/src/simulation/predictive_passing.cpp`

- 153: // mover keeps its index, so a new goal outside a plan must not cut the wait short.

### `labs/i4sim/src/simulation/right_of_way_adapter.cpp`

- 9: /// tick: on its own route, standing, or under another control (a traffic control, a wait at a

### `labs/i4sim/src/simulation/safety_stop.cpp`

- 191: // would: a mover without a move cuts nothing of its own, so this ends, at the latest with

### `labs/i4sim/src/simulation/simulation.cpp`

- 150: // detour ends with recovery: a mover keeping one would skip its own obstruction

### `labs/i4sim/src/simulation/snapshot.cpp`

- 92: /// A text written by text_of() after `key`, on its own line.
- 152: /// Each list is at most this long: the blueprint files' own limit.

### `labs/i4sim/src/simulation/stall_detector.cpp`

- 17: /// Legs at more than about 143 degrees oppose each other.
- 22: /// A pushing neighbor lies within about 78 degrees of the mover's leg.
- 25: /// A mover on its own route, outside any coordination, is observed; one that stands still

### `labs/i4sim/src/simulation/traffic.cpp`

- 24: /// Depth in millimeters by which a mover must reach into an exit pocket to count as in it. A
- 132: // Both movers start a fresh progress measurement on their own routes.

### `labs/i4sim/tests/bench_adapter.cpp`

- 169: /// Ticks of `seconds` at `steps_per_second`, rounded up; the tolerance keeps 250 s at 200 steps
- 178: // Rounded up, so a run lasts at least the seconds asked.
- 281: // every cut); they stay a descriptive metric. It counts in seconds at the variant's step
- 324: // The counters in ticks become seconds at this variant's step.

### `labs/i4sim/tests/bench_adapter_tests.cpp`

- 31: /// An adapter on `floors` with the named `variants` (name, JSON object) for `seconds`, with the
- 207: // The numerics object holds switches; none is open since #244 turned its own on and removed
- 478: // The same simulated seconds at 200 and 1600 steps per second are eight times the ticks.
- 530: // 36 mover-seconds waiting of 720 with a goal, and one conservation violation; of the stop
- 571: // pair-ticks, which at 200 steps per second are 0.75 seconds; 720 mover-seconds with a goal
- 582: // seconds; counts, and the rates the run gave in its own time, stay.
- 587: // Tier 1 counts the same ticks, so in seconds it is a quarter.
- 624: // Two seconds of warm-up of six: the measured time is four seconds, 800 ticks.
- 637: // The run's own products per hour lie between those over the whole run and none.
- 695: // The same run against its own settings keeps every invariant.

### `labs/i4sim/tests/blueprint_fuzz.cpp`

- 42: // The entry point libFuzzer calls, under the name it requires.

### `labs/i4sim/tests/contact_tests.cpp`

- 50: /// Longest a mover stood still on its own under MAKE WAY after its trip ended, in ticks.
- 64: // the mover stands still on its own.
- 100: /// step: 10 seconds, several times the drive home from a refuge, which lies within two cells.
- 155: // As check() requires at the default step, at twice the steps per second.
- 208: // own parking place below it. With that fixed, seed 915839214 stopped at tick 184,466 while
- 210: // neighbor beside it, where SAFETY STOP held it. Products must keep completing after both.

### `labs/i4sim/tests/controller_tests.cpp`

- 715: // The scene settles and, after its pause, replays on its own: that replay fails.
- 736: // Space, T and V are every lab's time keys (kinetra_lab::bindings()); none of i4sim's own
- 889: // Dotio inspects with Shift+right-click, so the same gesture must not stop a mover here.
- 1088: // VELOCITY is a layer of its own, as in Demo and Dotio; RESULT is a part of FORCES.
- 1574: // A panel paused the simulation on the frame before: suspend(false) must resume it.
- 1708: // The controller's parts on their own: the loaded blueprint, the view and the menu, without a

### `labs/i4sim/tests/explain_tests.cpp`

- 373: // The HUD's own text stays on screen.
- 547: // A showcase scene whose movers form passing plans within seconds.

### `labs/i4sim/tests/golden_tests.cpp`

- 17: // first requires that those events occur: a line cannot pin a run in which its subject never
- 304: // motion tick prepare every route first, so it must decide from the routes of the last

### `labs/i4sim/tests/include/i4sim/testing/bench_adapter.h`

- 4: // the experiment's simulated seconds. kinetra_bench reads the experiment file, runs the matrix on
- 42: /// numerical foundation turned its own on and removed them (#244), so only an empty object
- 65: /// What one run gives; kinetra_bench reads its `ticks` and its wall time `seconds`.
- 70: /// simulated hour, mover-seconds waiting by displacement and mover-seconds with an active
- 93: /// ending in `.json`, relative to `base`. Each run simulates `seconds` at its variant's step
- 95: /// at least zero and less than `seconds`. Every run checks the invariants after every tick.
- 99: /// outside its range, or seconds that would give some variant more than 100,000,000 ticks.
- 108: /// Ticks a run of `variant` takes to simulate seconds() at its step, rounded up: at the
- 109: /// default 200 steps per second, 250 seconds are 50,000 ticks.
- 173: // cuts are zero and the contacts count. In simulated time, mover- and pair-seconds at the
- 176: // while within one step seconds are the ticks times a constant and judge alike.
- 197: // The causes of tier 1 (#245, step 2), in mover- and pair-seconds at the variant's step.
- 225: /// `ticks_per_second` and `replay`. Counters in ticks become seconds at the variant's step,
- 226: /// tier 1's among them; products per hour and waiting by displacement are the run's own, after
- 252: /// The mean over the runs of products per hour after the warm-up, and the mover-seconds
- 255: /// Simulated seconds, added up over the runs: mover-seconds in SAFETY STOP and pair-seconds
- 260: /// The runs' own times added up, in seconds.

### `labs/i4sim/tests/include/i4sim/testing/motion_run.h`

- 61: /// zero without such ticks; mover-seconds waiting by displacement
- 62: /// (`FlowMetrics::waiting_by_displacement()`); and mover-seconds with an active goal.
- 71: /// checks, in seconds.

### `labs/i4sim/tests/include/i4sim/testing/pressure.h`

- 25: /// Simulated seconds of the run, at every step.

### `labs/i4sim/tests/include/i4sim/testing/transform.h`

- 57: /// `rotate` (degrees: 0, 90, 180 or 270), `translate` (`{"x": mm, "y": mm}`) and `relabel`

### `labs/i4sim/tests/metamorphic_tests.cpp`

- 7: // floor is the same factory, so the run must give the transformed outcome: the same passing plans, each
- 51: /// Ticks within which a mover's arrival must agree: 0.05 s, the convergence checks' tolerance.
- 53: /// Millimeters within which the closest approach must agree: one default step at top speed.
- 131: /// The arrivals in seconds and the closest approach of `outcome`, for a reader.
- 174: /// Requires of `scenario` under `profile` that the run on the floor transformed by `transform`
- 391: /// and the simulation's own lengths.
- 429: /// Runs `blueprint` scaled by `factor` for `seconds` under `motion` with its speed and
- 499: /// Requires the run of `blueprint` scaled by each factor to be the base run scaled.
- 590: // floor's orientation, not on the pair's own headings alone.

### `labs/i4sim/tests/presentation_tests.cpp`

- 220: // A folder of its own per run, as the catalog-recovery case below makes.
- 433: // Each session gets its own device, which starts with the pointer at the origin and
- 537: // Speed + must apply while running.
- 798: // Showcase: the first loadscreen cards are scenes that load with their setup; R must give the
- 880: // Points (factory space) where a route crosses the middle of a mover listed before its own,
- 881: // which the old drawing order covered, clear of the crossed mover's own route start;
- 1005: // as long as the largest mover extent, so it reaches a mover next to its own.
- 1027: // listed before it, which the old drawing order covered, clear of that mover's own arrow.
- 1186: // The velocity is an arrow of its own layer: it shows without FORCES, covers its vector

### `labs/i4sim/tests/pressure_tests.cpp`

- 5: // the scenario is about really occurs, then requires the outcome (no contact, every mover
- 12: // and requires the same at every step, with the same passing plans, arrival times in seconds
- 55: /// judged. Its run still requires no contact, every mover at its goal and no stuck mover.
- 57: /// Seconds within which a mover's arrival times at the judged steps must agree: ten steps at
- 60: /// Millimeters within which the closest approach at the judged steps must agree: what two movers
- 125: /// switches `numerics` and #245's `geometry`, requires that it ends without contact, with every
- 188: /// Runs `scenario` at every step of `convergence_steps` and requires, between the steps from
- 190: /// same passing plans, each mover's arrival within `arrival_tolerance` seconds (one value
- 192: /// `approach_tolerance_mm`. The run itself requires no contact, every mover at its goal and
- 201: // Names the step in a failure of the run or of the scenario's own check.
- 445: // step and a finer one. run() requires no contact, every mover at its goal and none stuck;

### `labs/i4sim/tests/relocation_tests.cmake`

- 18: # An executable without its adjacent assets must fail rather than accidentally

### `labs/i4sim/tests/simulation_tests.cpp`

- 176: /// Reciprocal profiles. Improved and Reciprocal must reach both goals without contact.
- 212: /// Recovery must be exercised, poses must stay finite and products must complete.
- 528: // An opposing approach must stop outside the admitted mover's exit pocket,
- 559: // empty pocket must not treat that pocket as safely reservable.
- 775: // Quarter-turn roundoff must not turn exact grid edges into extra cells.
- 1222: // pair meets. Every plan that forms must keep each leg clear of it; with the parked
- 1372: // line and drives west along it, past mover 1 in its own lane and toward mover 0.
- 1528: // A kept detour would also stop the mover's own replanning, with nothing left to free it.
- 1930: // Every time the inspector shows is in seconds, the contact time among them.
- 2105: // round two convex corners where a mover sliding along a wall must not stick.
- 2275: /// for it in its own parking place in that corner, while `front` and `side` drive in and
- 3264: // One field apart from the box each: a valid body must take it, not only the motion.
- 3423: // traffic needs it. SAFETY STOP must still keep every pair apart.
- 3684: // Each mover is checked from its own arrival, so the test does not depend on which one
- 3691: // The west mover now shuttles alone, so it turns one pause after its own arrival.
- 3880: // Replace the scene's own section with the one under test.
- 4083: // one; unblocking a producer must end that at once.
- 4110: // else, must let it in.
- 4143: // must run and choose it.
- 4278: // Open floor, and a producer's own blocked cell.
- 4316: // at a place, and from the second tick on the borders it lists there. Both must find the
- 4772: // own, and it stayed under MAKE WAY for good, with the product whose turn it was: no
- 4773: // product after 710 of 1,500 seconds. MotionStep counts the steps without route progress.
- 5175: // A goal for a mover in no plan reaches the adapter as a cancel; it must not end the
- 5397: // A held mover stands, so it is no longer pushed from a route of its own.
- 5505: // After releasing the hold, MAKE WAY itself must defer the now-ready product.
- 5660: // The same trip in seconds, to within a hundredth, whatever the step.
- 5667: // is an eighth of 0.005 seconds, and all of it at 200. Before 2026-11-30 Original and RVO
- 5701: // 0.04 seconds: eight periods have started, and the ninth starts with the next one.

### `labs/shared/include/kinetra_lab/arguments.h`

- 19: /// program reports its own words for whatever was typed.

### `labs/shared/include/kinetra_lab/control.h`

- 42: /// object in the lab's own words (Demo `X,Y`, a home; Dotio `SLOT-GENERATION`; i4sim a mover's

### `labs/shared/include/kinetra_lab/debug.h`

- 28: /// own, and a label is unique only within its section, so each section names its own.
- 91: /// An id set before stays, so a row whose label changes with its state sets its own. Call it

### `labs/shared/include/kinetra_lab/guide.h`

- 43: /// memory made alone has one of its own. Never null.
- 59: /// plays in the menu's card overlay and must not sound or change the run's audio.
- 72: /// window and a `kinetra_dotio` beside it, two tabs of the web page) each write their own: the
- 78: /// own when `store` is null. Only the settings in `which` are read and written.
- 135: /// must not be null.
- 147: /// The accessibility settings in `memory`, or a value of its own for a session started
- 153: /// The sound settings in `memory`, or a default value of its own (sound on, volume 0.3) for a
- 172: /// a MemoryStore of its own, so the preview reads none of the run's data and writes nothing to
- 185: /// The store in `memory`, or a MemoryStore of its own for a session started without a memory
- 192: /// the run's settings read from `store` (a MemoryStore of its own when `store` is null).
- 228: /// (kinetra::SettingsOverlay::help_button_right), in the toolbar's own size.
- 273: // The kit's own point, a finger's where one touches (ui::explain_mode does the same).

### `labs/shared/include/kinetra_lab/input.h`

- 70: /// debug mode, is on; with it off they change nothing. Pass the input the lab's own keys see:

### `labs/shared/include/kinetra_lab/route.h`

- 12: /// or an agent, and draws the start of a body's own route, kinetra::polyline_within(), right
- 14: /// drawn later covers it again where the two bodies overlap. The same holds for a body's own
- 24: /// of the application's own space (Dotio's legacy pixels, i4sim's factory with y down) to the

### `labs/shared/include/kinetra_lab/run_log.h`

- 43: /// takes after the size: the runtime's own default.
- 63: /// The log of one run, which the program owns and passes down by reference: never global.
- 66: /// kinetra::Runtime's own log does), those that the levels let through: `--log-level error`

### `labs/shared/include/kinetra_lab/saved_settings.h`

- 23: /// Dotio's last difficulty, in Dotio's own file (dotio/presentation/settings_file.h).
- 26: /// in Dotio's own file (dotio/presentation/hud_file.h).
- 71: /// What the settings file holds. Its sound values have no defaults of their own: a reader

### `labs/shared/include/kinetra_lab/scene_file.h`

- 42: /// A reader of `value` (nullptr when absent) at `where`, adding problems to `problems`, which
- 43: /// must outlive the reader.
- 50: /// The value as the file holds it, nullptr when absent: for a check no reader covers.
- 88: /// A reader of `object` (nullptr for none) at `where`, adding problems to `problems`, which
- 89: /// must outlive the reader. Pass `where` empty for the file's top level.
- 130: /// Every problem of the envelope. The lab's own reader adds those of `data`; a scene plays

### `labs/shared/include/kinetra_lab/session.h`

- 31: /// page that leads to, an end screen's own LAUNCHER (Dotio's, #1056, which Escape takes too while
- 47: /// world object with the id of its card. A test requires that each id is among cards().
- 72: /// cost differs between runs, and with it the ticks a frame runs. A tool that must draw
- 78: /// Gives the session the run's log (kinetra_lab::RunLog), which the program owns and keeps
- 89: /// The most ticks a frame of `interval` seconds may run: what `budget` allows in

### `labs/shared/include/kinetra_lab/settings.h`

- 19: /// Help lines that every Lab application shows under DEBUG CONTROLS before its own.
- 36: /// The three flags, `accessibility` and `sound` are borrowed by the rows and must outlive the
- 39: /// the application's own controls; DEBUG CONTROLS starts with debug_menu_help,
- 108: /// Sets the Runtime's theme to `look`, the lab's own theme, under `accessibility`

### `labs/shared/include/kinetra_lab/sound.h`

- 38: /// One queued effect and its gain (0 to 1), on top of the effect's own volume and the
- 45: /// `settings` must not be null; the session shares it with its SOUND row. A `silent` queue

### `labs/shared/include/kinetra_lab/storage.h`

- 68: /// A store that keeps nothing past its own life: captures, benchmarks and tests use it, so a
- 106: /// may keep keys of their own beside a store's.
- 135: /// A store over `storage`, which must not be null.
- 236: /// with an entry it cannot read, and what a caller does whose data does not decode. False
- 266: /// `.unreadable` copies Document sets aside: those are this computer's own evidence. Throws

### `labs/shared/src/run_log.cpp`

- 111: // Reporting must not throw out of a noexcept function either.

### `labs/shared/src/storage_web.cpp`

- 64: // UTF-8 in buffers the C++ side owns: a size call (-1 for none), then a copy into the buffer.

### `labs/shared/tests/guide_graphics_tests.cpp`

- 55: // The launcher's own click reads Runtime::audio().settings().ui (SMB-M87/Kinetra#417), so the

### `labs/shared/tests/guide_tests.cpp`

- 265: // Never null: without a store, a memory keeps one of its own.

### `labs/shared/tests/include/kinetra_lab/testing/path_measure.h`

- 22: /// velocity's heading, in radians, to the turning, the displacement's length to the
- 48: /// Radians of heading change per unit travelled, over the counted ticks; zero without one.

### `labs/shared/tests/run_log_tests.cpp`

- 117: // A second run in the same second gets a file of its own.
- 220: // The three runs must start in one second; a run that crosses a second boundary tries again.
- 382: // The run's own log says where the fault went, on the errors stream too.

### `labs/shared/tests/shared_tests.cpp`

- 506: // What std::stoi and std::stoull let through or answer with their own name.

### `labs/shared/tests/storage_tests.cpp`

- 759: // The program's own command line: this test's name first.

### `labs/shared/tests/web_store_check.cpp`

- 39: /// Raw text with a NUL and characters of two, three and four bytes, which must come back byte

### `launcher/CMakeLists.txt`

- 27: # so the first button of its settings panel opens its own menu instead of ending the program.
- 56: # two seconds.

### `launcher/include/launcher/alone.h`

- 11: /// One lab started on its own, by its direct executable (`kinetra_demo`, `kinetra_dotio`,
- 13: /// the first button of its settings panel and i4sim's LAUNCHER open its own menu instead of
- 26: /// or the configurations shows the lab's own page, with the lab as the application list's

### `launcher/include/launcher/applications.h`

- 97: /// Null gives each of them a memory of its own for the run, as the launcher does, all
- 101: /// null; a given `guide` keeps its own. A MemoryStore unless the program a person started
- 122: /// person starts. Off (captures and tests), the sessions are the labs' own and their panels have
- 124: /// keeps its own rows, the flag does nothing, and the sessions are not wrapped either.
- 126: /// The run's log (kinetra_lab::RunLog), which the program owns and keeps alive for the run:
- 143: /// hunters a pupil of Demo as their founder. That takes about two seconds in a Release build,
- 146: /// immediate; the settlers, on a seed of their own, go to school once more.

### `launcher/include/launcher/png_reader.h`

- 20: /// own decoder, so the launcher needs no zlib: the Windows zip ships only SDL2.dll beside

### `launcher/include/launcher/school_wait.h`

- 3: // the schools on a thread of their own and draws how far they are, then hands over to the
- 39: /// False during the wait, where Escape goes back to the page; the world's own afterwards.
- 54: /// The longest the wait shows, in whole seconds, after `seconds` with `graduated` of
- 55: /// `pupils` out of school: before the first pupil the build's bound (seconds in a Release
- 75: /// `session` itself; null for null. For a caller that casts to the lab's session type. Like
- 80: /// and replaced by its world, any other session as it is. For a caller that owns the session
- 81: /// and needs the lab's own type, such as the capture tool and the tests.

### `launcher/src/alone.cpp`

- 15: // The launcher's own starts attach the log in applications(); the first session is the caller's.
- 36: // The only registration is index 0; the configuration is the variant's own.

### `launcher/src/applications.cpp`

- 46: /// Starts every application from the world origin at its own initial zoom.
- 60: /// schools founded on the open world's own seed, whatever the launcher's.
- 92: // Measured with `kinetra_evo --seed 1 --settle --seconds 1800` on 2026-12-11: fire at 224 s, a
- 110: /// take seconds, so the registration keeps them for its later starts.
- 116: /// An Evo session in the world of row `index` for `seed` (the settlers take their own), with
- 162: // The schools take seconds: they run on a thread while the window shows the wait, and
- 669: // Evo's worlds keep their stills: their schools take seconds (#945 redesigns Evo).
- 671: // Each start of a lab goes into the run's log, by the lab's own category, and the session

### `launcher/src/png_reader.cpp`

- 198: /// The bytes of the zlib stream `data` (RFC 1950), which must inflate to exactly `size` bytes.

### `launcher/src/school_wait.cpp`

- 16: /// The longest the schools take before the first pupil leaves, in seconds: about 2 s in a

### `launcher/tests/memory_smoke.cmake`

- 5: # data folders are checked: a graphics driver may keep its own cache under HOME.

### `launcher/tests/menu_tests.cpp`

- 681: // A person's own file already holds CORRIDOR's entry.
- 1493: // A person's own file whose name shares the slug is never replaced by a friend's.
- 1600: // A run over a store that remembers its settings, as a person's: a preview must neither become
- 1681: // Four seconds per card through the host, as a person resting the pointer on one, after the
- 1695: // `kinetra --scene FILE`: a person's own scene, as MY SCENES' are, so it does not play.
- 1719: // its settings; the menu's overlay must neither take that session nor write the difficulty.
- 1748: // The preview and the start share the blueprint files: previewing must not use them up.
- 1813: /// The lab's own session behind a registration's `session`: past MY DATA and, for Evo, the
- 1950: // SMB-M87/Kinetra#468). i4sim's panel is Lab's tallest: five lines of SIM CONTROLS, three of its own

### `launcher/tests/png_reader_tests.cpp`

- 1: // Window-free tests of the launcher's own PNG reader (launcher/png_reader.h) on PNG files built
- 4: // ancillary chunks, and the files it must refuse. Also the stills (launcher/stills.h): their

### `launcher/tests/runtime_tests.cpp`

- 3: // KINETRA_TEST_GRAPHICS; only one Runtime exists at a time, so every case owns its own.
- 79: /// must have called reader().read_back(true).
- 87: /// row; the case must have called reader().read_back(true).
- 137: /// The mirror's own input, which takes the clicks the session's panel gets.
- 479: /// The status of Evo's `session` once it lived `seconds`.
- 557: // The open world is the world of the release: its own seed, whatever the launcher's,
- 820: // LAUNCHER, which the layout's own panel draws for comparison. Antialiased text is
- 1044: // The first start returns the executable's own session; a later one a new session.
- 1054: // later start from the lab's menu must use the same one, or its CALM MODE and SOUND differ.

### `launcher/tests/web_scenes_check.cpp`

- 12: // screen over the run's store, which must show NEW RECORD and save the book; `?arg=best`, as a
- 13: // new load, plays a shorter round, whose card must compare it with the saved record, and then

### `tools/bench/CMakeLists.txt`

- 3: # runs the tool's own cases and one small experiment end to end.
- 57: # in it (kinetra::GuaranteeMutation) fails it; a few seconds each in Release. The full check, thirty

### `tools/bench/compare_with_main.sh`

- 19: # both outputs ran the same experiment. The base must have `compare`'s run.json: a commit from

### `tools/bench/history/build_page.py`

- 33: # A sparkline per variant and column, each on its own scale, which spans at least 2 % of its
- 49: """What must hold for two samples to compare: the experiment's text and the compiler."""
- 196: """One variant's one column over the drawn samples, on its own scale."""

### `tools/bench/history/record_point.py`

- 30: # no result. The experiment's wall time is kept on its own.

### `tools/bench/include/bench/comparison.h`

- 96: /// (i4sim's tier 1: 0.05 mover-seconds); zero or more, and zero under the other rules.
- 160: /// a tier after the lab's and a gate. Gated, only the gates decide, and every gate must pass:
- 241: /// (under Rule::not_worse, the bound the upper end must stay below; under Rule::at_most, the
- 242: /// limit every run must stay at or below) and its verdict. No verdict when the

### `tools/bench/include/bench/experiment_file.h`

- 3: // seconds, its scenarios, seeds and variants), read and checked here; what a scenario name and a
- 45: /// Simulated seconds per run, positive; the lab turns them into ticks at each variant's step.
- 47: /// The wall time the whole experiment should take, in seconds; reported against, never
- 50: /// Simulated seconds at the start of each run that its throughput and waiting leave out, so
- 51: /// that they measure a filled factory (D5); at least 0 and less than `seconds`. A lab
- 67: /// Reads an experiment file's JSON text: `lab`, `seconds`, `scenarios`, `seeds` and `variants`,
- 76: /// `-` and `_`, two variant names that differ only in case, a seed or range outside 0 to 4294967295, seconds
- 77: /// that are not positive, a warm-up outside 0 to less than seconds, a baseline that names no variant, gates

### `tools/bench/include/bench/run_record.h`

- 20: /// Start time in UTC, ISO 8601, and wall time of the runs in seconds.

### `tools/bench/include/bench/tables.h`

- 41: /// columns: every compared column must be equal, the times and the replay command may differ.

### `tools/bench/include/bench/tuning.h`

- 54: /// seconds, variants (the baseline among them) and gates.

### `tools/bench/src/comparison.cpp`

- 38: /// Pairs `candidate`'s runs with `baseline`'s by scenario and seed. Both must hold the same
- 606: // after the lab's own.
- 647: // asymmetry is deliberate: a real loss is caught quickly, a gain must be shown beyond the

### `tools/bench/src/experiment_file.cpp`

- 117: // Absolute (#245): a bound every run of the candidate must keep, such as zero contacts
- 143: // Toward a gain (#247): the candidate must be better beyond the margin.

### `tools/bench/src/main.cpp`

- 78: /// Simulated seconds as the experiment file may write them (250, 1.5).
- 99: /// BenchMetrics), with the experiment's gates in their order; `seconds`, the simulated seconds
- 334: // The earlier results are read before this run writes its own, and may not be the directory
- 378: // A log of the run's own, so the threads share nothing.
- 482: // What the lab finds wrong in the file names the file, as the file's own faults do.
- 507: // Dotio has no tiers of its own: it compares only under an experiment's gates (#247).
- 920: /// Each candidate is judged on its own, so that its verdict does not depend on how many
- 935: /// from a file of its own, so each run's replay command repeats it. Fills the report's
- 1002: // What the lab finds wrong in a candidate names the tuning file, as the file's own faults do.

### `tools/bench/tests/bench_tests.cpp`

- 122: // An absolute gate states the limit every run of the candidate must keep.
- 172: // The warm-up lies within a run: from 0 up to, not including, its 1.5 seconds.
- 323: // 2026-12-03): tier 1 in mover-seconds one-sided, not worse by more than max(0.05 mover-s
- 624: // The current table must have every column, an earlier one the key and only the lab's

### `tools/bench/tests/comparison_tests.cpp`

- 535: // As i4sim's tier 1 in mover-seconds: a descriptive metric becomes a gated tier 4.
- 810: // 5 % more is better on its own, but not beyond the margin: not better.

### `tools/bench/tests/end_to_end.cmake`

- 12: # Runs kinetra_bench with ARGN and requires `expected_code`; keeps its output and error.
- 105: # Under the convergence gates, tier 1 in mover-seconds one-sided among them, an A/A passes every

### `tools/bench/tests/tune_smoke.cmake`

- 10: # Runs `kinetra_bench tune` with ARGN; requires an exit code in `allowed` and keeps the output.

### `tools/bench/tests/tuning_tests.cpp`

- 121: // Held-out seeds must be fresh (D10 of #248).
- 449: // worst held-out seed may not get worse, while the scored scenario's must get better.

### `tools/capture/CMakeLists.txt`

- 76: # Slow: about 20 seconds on Linux and 40 on Windows, so pull requests leave it to main.
- 79: # About 6 seconds on Linux, so pull requests run it.
- 85: # The flash check of calm mode: each lab's first seconds with CALM MODE on, through the

### `tools/capture/capture_stills.sh`

- 3: # still of each card of a lab's pages at seed 42, without the lab's own UI, as a 480 x 270 PNG,

### `tools/capture/capture_tour.sh`

- 124: # trial render to another file gets its own thumbnail next to it (tour_thumbnail.sh).

### `tools/capture/include/capture/dotio_player.h`

- 13: /// player, the sight line the enemies' own AI uses, and no crate, because crates stop

### `tools/capture/include/capture/scenes/busy_stretch.h`

- 24: /// action: the menu changed, and the clicks in scenes.h must follow. `controller` must have

### `tools/capture/include/capture/scenes/scenes.h`

- 32: /// lists the rows) or the row has no action: the menu changed, and the clicks here must

### `tools/capture/include/capture/stage.h`

- 46: /// copyable; borrows the Runtime, which must outlive the stage, and switches on its frame
- 50: /// Time one step advances a session, in seconds: a 60 Hz display, so the rate counters
- 66: /// A stage for scene `scene`, writing into the directory `output`, which must exist.
- 105: /// Advances `seconds` of steps without input or drawing.
- 134: /// (kinetra_lab::settings_row), and closes it again. Requires that no help section is

### `tools/capture/include/capture/stills.h`

- 12: /// The size of a launcher still, in pixels: a card's picture slot at a 1080p window.
- 29: /// session at capture_seed, a few seconds in, its world without the lab's own UI, at

### `tools/capture/include/capture/tour/canvas.h`

- 15: /// Drawing functions take positions in pixels with the origin at the top-left corner, clip
- 33: /// Width in pixels of `text` drawn at `scale` in the bitmap font (kinetra::bitmap_text_width()):
- 47: /// Size of the arrow pointer in pixels.
- 53: /// Height of a keycap and the space between its edge and its label, in pixels.

### `tools/capture/include/capture/tour/narration.h`

- 42: /// at least this many chapters, and none is shorter than this many seconds.
- 46: /// Seconds kept free for a voice to speak `text`: its characters at fifteen a second, the pace
- 89: /// with `frames_per_second`, `frames`, `chapters` (each `frame`, `seconds`, `title`,
- 90: /// `audience` "everyone" or "programmers", `summary`) and `lines` (each `frame`, `seconds`,

### `tools/capture/include/capture/tour/pointer_path.h`

- 20: /// Seconds the move takes; zero when `from` equals `to`.
- 22: /// The pointer's position `time` seconds into the move: `from` before it starts, `to`
- 29: /// Shortest and longest move, in seconds.

### `tools/capture/include/capture/tour/tour.h`

- 47: /// The tour owns the launcher's session host and menu and drives them as
- 58: /// the frames it took. Not copyable; borrows the Runtime, which must outlive the tour and
- 71: /// Plays `seconds` of frames.
- 74: /// `longest` seconds, drawn from the tour's random source.
- 76: /// Plays `seconds` of frames and calls `before(frame)` ahead of each, counted from 0, so
- 79: /// Fades the picture in from black, or out to black, over `seconds` of frames.
- 100: /// clicks. After `longest` seconds it finishes with one planned move to where the target
- 108: /// Presses `keys` together, holds them for `seconds` and releases them.
- 119: /// Shows `text` large in the middle of the picture for `seconds`, while frames go on.
- 121: /// Shows `text` below the caption for `seconds`, while frames go on: a term with its
- 133: /// `title` on a card across the picture for a few seconds, while frames go on. A chapter
- 173: /// `cards` cards: the launcher's own list, a configuration page, or i4sim's blueprint screen.
- 182: /// the launcher's own page, or, while i4sim runs, its blueprint screen, whose LAUNCHER shows
- 292: /// and returns to it, so any selection of them plays on its own.
- 300: /// `seconds` from now, or nothing when `rank` returns nothing for every one of them. `rank` sees
- 301: /// the creatures as they are now. The future is that of a copy of the world run on by its own
- 305: /// for negative `seconds`.
- 317: /// of Evo sends its founders to school, which takes seconds and no frame.

### `tools/capture/releases/v0_2_0/edit.py`

- 46: # seconds a chapter card stays
- 136: # Keep the label on screen: it needs its own width beyond the leader line.
- 234: """A time in a scene: seconds, 'fire', 'L2' (the start of line 2), with an optional +offset."""

### `tools/capture/releases/v0_2_0/music.py`

- 156: """An envelope follower: rises in `attack` seconds, falls in `release`."""

### `tools/capture/releases/v0_2_0/shoot.sh`

- 30: # name seconds evo-args...
- 43: # The first fire of seed 1, at 101.3 simulated seconds.

### `tools/capture/releases/v0_2_0/story.py`

- 1: """The script of the v0.2.0 video: what is shown, what is said and what is labeled. Every scene is footage that shoot.sh recorded (`shot`), or a card drawn over a blurred still of a shot. A scene last
- 21: # The chapter list of the description; YouTube needs every chapter to last ten seconds.

### `tools/capture/releases/v0_3_0/shoot.sh`

- 30: # name seconds evo-args...

### `tools/capture/shorts/cut.py`

- 55: """Text must stay clear of the platforms' buttons: refuse a box that reaches into them."""
- 154: """A time in a scene: seconds, 'L1' (the start of line 1) or 'end', with an optional +/-offset."""
- 176: # A number among the lines is a pause of that many seconds, a beat before the next line.
- 442: # the top of the upper and of the lower panel; a script may set its own
- 515: """A lab's wide clip across the upright frame, on its own blurred copy, with the scene's overlays."""

### `tools/capture/shorts/release.py`

- 1: """Writes the shorts' section of the version's draft release "Video vX.Y.Z": the posting schedule and, per short, every text to post, each in a code block of its own so that a phone copies it with one

### `tools/capture/shorts/shoot.py`

- 1: """Films the shots of one short with the directed Evo build, and runs the short's measurement. A shot is filmed as tools/capture/releases/v0_2_0/shoot.sh films one: Evo writes PAM frames into a pipe t
- 78: """A lab's scene from kinetra_capture, its own drawing at 15 frames a second, cropped to `crop` (ffmpeg's w:h:x:y), scaled to the frame's width and played at 30 frames a second."""
- 107: # The script's own runs: the numbers its voice says, checked again by cut.py.

### `tools/capture/shorts/v0_2_0/short01.py`

- 1: """Short 01, "They learned to eat from a crowd simulation": what is filmed, said, shown and checked. One idea: a brain that learned to walk to a goal from Demo's crowd agents, which never saw food, ea
- 22: # The same meadow twice, whole, for the first 30 simulated seconds at six times real time.
- 74: # quote: the text must appear in the file, so a changed finding stops the render;
- 75: # measure: the measurement of this run must say it.
- 95: """Food eaten in SECONDS on each seed, by the same random brain before and after Demo's school."""
- 107: # The meadows on screen are the measured ones: the same food eaten at 30 simulated seconds.
- 117: # When the voice says "thirty seconds in", both meadows show the thirtieth second, and hold it.

### `tools/capture/shorts/v0_2_0/short02.py`

- 1: """Short 02, "Sixteen strangers": Demo's Circle, and how sixteen agents pass without a word. One idea: nobody coordinates the crossing. Every agent avoids its neighbors by reciprocal avoidance, taking
- 70: """Demo's own drawing: sixteen agents in the clip (its status line says AGENTS 16/16)."""

### `tools/capture/shorts/v0_2_0/short03.py`

- 1: """Short 03, "What an enemy thinks": Dotio's enemies with their AI states drawn over them. One idea: a game enemy's mind here is a small state machine, and the debug view writes its state above every 

### `tools/capture/shorts/v0_2_0/short05.py`

- 1: """Short 05, "Directed itself": how these films are made, for developers. One idea: nobody holds the camera. Evo writes a line of telemetry per frame, the director moves the camera from it, the edit d

### `tools/capture/shorts/v0_2_0/short07.py`

- 1: """Short 07, "Who backs out": two movers of i4sim meet head-on in a one-lane corridor. One idea: a fixed traffic rule, not a negotiation, decides which mover reverses: both must be stuck, at most four

### `tools/capture/shorts/v0_2_0/short08.py`

- 1: """Short 08, "Fire to mine": one tribe of Evo climbs the ladder of crafts, in time-lapse. One idea: in fifteen and a half simulated minutes a settling tribe goes from its first fire to a mine, and the

### `tools/capture/shorts/v0_2_0/short09.py`

- 31: # A few silent seconds of time-lapse, the bars moving, before the first tribe is gone.

### `tools/capture/shorts/v0_2_0/short10.py`

- 1: """Short 10, "The life of": one founder of seed 1's settling world, from its first tick to its death. A calm documentary in one take at real speed: the camera follows the creature the director picks a

### `tools/capture/shorts/v0_2_0/short11.py`

- 1: """Short 11, "I broke my own maze": Demo's Maze, and why its six agents keep meeting. One idea: the maze is made to have loops. A depth-first maze links every cell by one path; five openings add loops

### `tools/capture/shorts/v0_2_0/short12.py`

- 45: # The clip is 32 seconds; the short must not loop back to before the click under its last line.

### `tools/capture/shorts/v0_2_0/short13.py`

- 1: """Short 13, "One door, two groups": Demo's Doorway, two groups of three through one opening. One idea: no traffic light. Both groups go at once; each agent avoids its neighbours by taking half of eac

### `tools/capture/shorts/v0_2_0/short18.py`

- 1: """Short 18, "Sixteen agents, one exit": Demo's Bottleneck, a room left through one narrow exit. One idea: an exit 2.4 units wide for agents 0.9 units across lets at most two through side by side, so 

### `tools/capture/shorts/v0_2_0/short20.py`

- 1: """Short 20, "How often do they bump?": Chaos, and the touches counted over thirty seeds. One idea: a measurement. The standard experiment runs every showcase for 60 seconds on 30 seeds and counts eve

### `tools/capture/shorts/v0_2_0/short21.py`

- 1: """Short 21, "Two fleets, head-on": Demo's Fleet, two arrow formations on one oval. One idea: each agent follows a slot beside a moving lure, steering for the slot's own velocity and closing on its pl

### `tools/capture/shorts/v0_2_0/short26.py`

- 1: """Short 26, "Who waits at the crossing?": i4sim's Junction crossing. One idea: a one-cell crossing is a gate: first come, first served, and only with a free exit on the far side; the other mover wait

### `tools/capture/shorts/v0_2_0/short28.py`

- 1: """Short 28, "One lane, two directions": i4sim's Corridor passing. One idea: a one-lane corridor is one zone, held by one mover at a time; the other waits in the room outside, far enough back to leave

### `tools/capture/shorts/v0_2_0/short30.py`

- 19: # The top pair parts about three seconds in, as this beat begins.

### `tools/capture/shorts/v0_2_0/short31.py`

- 1: """Short 31, "Agreeing on sides": i4sim's Predictive passing. One idea: two movers on a head-on course across an open floor are paired early and each given a lane on its own side, checked against wall

### `tools/capture/shorts/v0_2_0/short33.py`

- 1: """Short 33, "Four robots, no map": i4sim's H crossing. One idea: four movers swap diagonal corners of the original H floor through its two-cell bar without path planning: each steers straight at its 

### `tools/capture/shorts/v0_2_0/short35.py`

- 1: """Short 35, "Make way": i4sim's Make way showcase. One idea: a parked mover that blocks a lane steps aside. The stall detector notices the mover that cannot get through, the parked one yields into th

### `tools/capture/shorts/v0_2_0/showcases.py`

- 1: """The parts that the showcase shorts (11 to 36) share: one or two per showcase of Demo and i4sim. Each showcase has an *explainer*, a *comparison*, or both. An explainer shows the lab's own clip from

### `tools/capture/src/main.cpp`

- 151: // Offscreen software rendering, unless the caller chose otherwise: no window opens, and

### `tools/capture/src/scenes/launcher_cards.cpp`

- 74: /// Demo's scenario `index` after `seconds`, scaled down by `factor`.
- 85: /// the pictures are the sessions' own frames (Evo's is a plain card: the launcher's still).

### `tools/capture/src/scenes/scenes.cpp`

- 58: /// Length of a clip in frames: four seconds at 15 frames per second.
- 69: /// Length of the Dotio debug clip and the i4sim clips: twelve seconds. Long enough for a
- 71: /// its floor at the session's own speed.
- 75: /// Seconds a session runs before it is captured, so agents and enemies are under way. Dotio's
- 82: /// Seconds of the captured i4sim floor that are searched for its busiest stretch. The floor
- 88: /// Longest a Dotio screenshot waits for an enemy in sight with a bolt on its way, in seconds.
- 91: /// seconds. A recovery needs nine shots at the player; it usually comes within twenty.
- 98: /// 10), the longest it waits for the death, and the seconds the clip shows before and after it:
- 215: // Three seconds for a whole trail, then the first moment the agent answers a neighbor.
- 288: /// every two seconds it sidesteps for half a second, in turn right, down, left and up.
- 373: // Three seconds for a whole trail; the player stands still, so the fight stays readable.
- 509: // the Reciprocal profile and plain A*, running at the session's own rate. Debug Mode is on at the start.
- 522: /// floor, on a whole second: the twelve seconds in which most movers drive. Measured in a
- 587: // Three seconds for whole trails.
- 609: // debug menu closed, at the session's own rate.
- 645: /// Seconds of Bottleneck the study runs: the group squeezes through the gap.
- 704: /// Seconds the study's Evo world lives before its frame: the tribes of the meadow with camps

### `tools/capture/src/scenes/shorts.cpp`

- 24: /// Length of a Demo pair: thirty seconds, as long as a comparison short, so the two clips
- 44: /// No layer changed: the showcase's own debug view.
- 124: // i4sim, all with the AIDS layer: the scene's traffic rule off, for 25 to 35 seconds of

### `tools/capture/src/scenes/showcase.cpp`

- 16: /// Longest cycle the measurement waits for, in seconds of steps; the showcase scenes take

### `tools/capture/src/scenes/style.cpp`

- 90: // extra gap and the gaps between them, plus the panel's own title and padding, which a
- 283: /// Clip frames the pointer rests on each thing explain mode shows in demo_explain: two seconds,
- 538: /// RUN button under the pointer and a named bar. Its own frame, so each panel has its pointer.

### `tools/capture/src/stage.cpp`

- 86: // What the launcher's Dotio entry does, but keeping the session's own type.

### `tools/capture/src/stills.cpp`

- 34: /// leaves out the lab's own UI, which sits at the window's edges.
- 41: /// Seconds the session runs before the still.

### `tools/capture/src/tour/narration.cpp`

- 36: /// `frame` in seconds with three decimals, which holds a frame of any common rate.

### `tools/capture/src/tour/pointer_path.cpp`

- 12: /// Fitts' law for a hand on a mouse: seconds before the move starts to count, seconds per
- 13: /// doubling of the distance, and the distance in pixels that counts as one unit.

### `tools/capture/src/tour/tour.cpp`

- 34: /// Seconds a keycap takes to fade after its key is released, and a caption to fade in or out.
- 37: /// and the longest step it takes then, in pixels.
- 39: /// Distance at which the pointer counts as being on a target it follows, in pixels.
- 43: /// Seconds between two clicks on a `[-]` or `[+]` button.
- 108: /// The lab's own action rows after MY DATA's, which the tour has none of.

### `tools/capture/src/tour/tour_script.cpp`

- 137: // Every part below starts on the launcher's menu and returns to it, so each plays on its own.
- 138: // A chapter starts in plain language; what is for programmers is a chapter of its own, marked.
- 366: // Commanded agents keep their goal for twenty seconds, so this comes last: the zoomed-out
- 440: /// The caption while it plays, what the voice says about it, and the seconds it plays at least.
- 531: /// Plays `seconds` of Dotio: the pointer tracks the enemy the scripted player would shoot
- 552: /// Plays Dotio as dotio_fight() does until the voice has finished its line, and `seconds` at least.
- 589: // The tour has to survive its own demonstration.
- 896: /// Seconds the brain panel is on screen in the tour, with room to spare: from the choice of a
- 906: /// Seconds the pointer follows a hunter of the maze.

### `tools/capture/tests/capture_tests.cpp`

- 285: /// path read here must be listed in `read_anyway` of tools/release/needs_build.sh, and a Kinetra
- 292: /// The directory of a gallery's README, relative to the Lab source tree: Lab's own, or Kinetra's
- 329: // record with `record_evo`, and in two rows of their own the videos' pictures and the
- 738: /// game's own zoom: one legacy pixel is one screen pixel, and the view reaches 480 legacy
- 829: // Twice as wide a view as the game's own, so the room's crate and the cell behind it fit.
- 1090: // The PNG writer's own case checks the pixels; the files are told apart by their bytes.
- 1113: // The slowest voice the tour is made for needs ten seconds for this line; a far longer wait
- 1244: /// Seconds of the long frame in the tick case: at Demo's real-time UPS of 120 and Dotio's of

### `tools/capture/tests/flash_tests.cpp`

- 2: // starts it, with CALM MODE clicked on in its settings panel, draws its first seconds without a
- 25: /// Share of a frame's mean luminance that a change must exceed to count.
- 65: /// step of its first `seconds`.

### `tools/capture/tests/smoke.cmake`

- 9: # Renders the Dotio debug clip a second time, in another process, and requires the same frames

### `tools/capture/tests/test_release_shots.py`

- 55: """The takes (name, spec, options) and the stored worlds (name: seconds, options) of a script."""

### `tools/capture/tests/test_tour_tools.py`

- 41: """A tour transcript of `seconds` at 60 frames a second; three chapters unless given."""
- 252: """A stand-in for the model's own reading: the text in brackets."""

### `tools/capture/tour_text.py`

- 24: # at least three chapters and none shorter than ten seconds, and it refuses angle brackets and
- 42: # How the project is made is a chapter of the tour, with its own paragraph; this says how the
- 82: """`seconds` as a chapter time: M:SS, or H:MM:SS from an hour on, rounded down."""

### `tools/capture/tour_thumbnail.sh`

- 12: # on its own to refresh only the thumbnail. The moments are times in the tour, so after a change
- 28: # Seconds into the tour, one per tile, left to right and top to bottom: Demo's agents heading

### `tools/capture/tour_voice.py`

- 2: """Makes the voice track of the tour video from the tour's transcript. The transcript (`kinetra_capture --tour ... --transcript FILE`) holds every spoken line with the second it starts at in the pictu
- 40: # Silence kept between the end of a line and the start of the next, in seconds.
- 46: # model's own reading is "KAIN-tra".
- 49: # Speaks `text` at `speed` (1 is the voice's own pace): 16-bit mono samples and their rate.
- 66: """The seconds each line may take: until the next line starts, or the video ends."""
- 102: """A track of `seconds` at `rate` with every placement's samples at its start; silence elsewhere. Placements do not overlap, so a line replaces the silence it lies on."""

### `tools/ci/tests/test_ci_workflow.py`

- 114: """The package list the install step computes for one matrix entry, by running the step's own case statement and packages= line in bash, so no reformatting of the case can hide an entry from the test.

### `tools/ci/tests/test_pages_publication.py`

- 161: """The deploys of Pages that one run of a workflow makes, each as `workflow/job`; a job that calls site.yml deploys when site.yml's own jobs let it, with the caller's context."""

### `tools/ci/tests/test_prune_branches_workflow.py`

- 1: """Tests of the prune-branches workflow's safety (SMB-M87/Kinetra#443): which event deletes and which only reads. The workflow's DRY_RUN expression is evaluated for each event, and its run step is run
- 138: # An empty flags array under set -u must not stop the step.
- 145: # without `shell: bash` has no pipefail of its own.

### `tools/ci/windows_watch.py`

- 72: """Each failed job with the last step that failed in it, preferring one that is not infrastructure: the one that failed the job. An earlier failed step is one with continue-on-error, such as the first
- 190: """Whether a newer run of main has a state of its own. Then this run, a rerun of an older one, decides nothing: main's head is what the issue is about."""

### `tools/cloud_setup.sh`

- 3: # the checkout lacks it, then runs Kinetra's tools/cloud_setup.sh with Lab's own package,
- 28: # The version comes from Lab's own CI, which this commit holds, not from a Kinetra page

### `tools/coverage/coverage_report.py`

- 67: """`covered` of `total` as a percentage with one decimal; `total` must be positive."""
- 97: """The gcovr command over the counters in `build`, filtered to Lab's own code, into `output`, with `title` on every page of the HTML report. CMake's compiler checks under `CMakeFiles/<version>/` are c

### `tools/evo_observe/distill.py`

- 85: """P(|T| < t) for Student's t with df degrees of freedom (Abramowitz and Stegun 26.7.3 and 26.7.4). Exact finite sums for whole df, so no incomplete beta function is needed. """

### `tools/evo_observe/night.py`

- 32: # Seconds at nightfall and at dawn.
- 58: """The nights of a run of `seconds`: (nightfall, dawn) for each night that fell in it."""
- 81: # The line as it stands once every tick before `seconds` is whole.

### `tools/evo_observe/tests/test_experiments.py`

- 86: # Seeds 1 to 3: 15, 16, 17 against 11, 12, 13; the control takes the experiment's seeds and seconds.

### `tools/progress/tests/test_build_page.py`

- 89: # The shape of this repository's own descriptions, such as pull request 874's.

### `tools/release/needs_build.sh`

- 19: # the paths because it is Lab's own CI, apart from GitHub's issue forms, which no workflow reads; Kinetra's .claude/ and .codex/config.toml hold agent
- 22: # request, uses check_docs.py). The zip's own README comes from
- 25: # sees only Lab's own paths.

### `tools/release/release_text.sh`

- 11: # Reads GH_REPO as the repository's owner/name (default SMB-M87/Kinetra-Lab). Exits 1 when the
- 34: # The release has the version as its title already, so the page's own title and the blank

### `tools/release/web/sw.js`

- 3: // screen. A new build brings a new sw.js, which fills its own cache and drops the old one.
- 24: // (SMB-M87/Kinetra-Lab#1013), so a new publication must never be hidden behind an older build
- 27: // the last build seen. Only the page's own files are answered: every other request of the site

### `tools/tidy/tidy_changed.py`

- 26: #: Directories whose C++ is Lab's own; external/ holds Kinetra, which checks its own.
- 43: """The paths of `paths` that are Lab's own C++ files, sorted and without duplicates."""
- 61: """Every tracked C++ file of Lab's own."""
- 79: """Lab's own source files with a compile command in `build`, relative to `root`."""
- 103: """The files to run: each source file of `files` itself, and for each header a source of `sources` that includes it, preferring one in the header's own module (its first two directories), then the fir
- 166: """The documentation page of `check`, such as bugprone-use-after-move; None for the compiler's own diagnostics (clang-diagnostic-*), which have none."""

### `tools/verify/verify_impact.py`

- 247: # Lab's own rows can name Kinetra paths that a Lab test reads, such as its README.

### `tools/web/web_smoke.mjs`

- 65: // How long a loop asks for no frame before it counts as ended, in milliseconds.
- 70: // Counts the page's frames and times the longest, before the page's own scripts run.
- 125: // camera stands still while its agents walk through the middle of the view. Space must pause

### `tools/web/web_store.mjs`

- 8: // (IMPORT of #475, step 5) and must find both entries. A key of another script on the page must
- 9: // stay untouched. Then the scenes check (#919) opens its own page
- 11: // MY DATA's IMPORT, and a new load must find it listed under MY SCENES and running. Last, the
- 12: // same page plays a Dotio round to a NEW RECORD (`record`), and a new load must compare a shorter
