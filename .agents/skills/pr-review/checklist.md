# Review checklist

Mistakes that reviews and CI found in Kinetra and Kinetra-Lab and that can happen again, as checks. The author runs through them before pushing (`feature` skill) and the reviewer before concluding (`pr-review`, step 5). One line per check: what to do, then the mistake it prevents. The history of a check is the commit that added it (`git log -S'<words of the check>' -- .agents/skills/pr-review/checklist.md`) and its pull request; for checks up to 2026-12-01 it is also on the *Review lessons* page of each repository's wiki, which gets no new lessons ([Kinetra](https://github.com/SMB-M87/Kinetra/wiki/Review-lessons), [Lab](https://github.com/SMB-M87/Kinetra-Lab/wiki/Review-lessons)).

## Table of contents

- [Adding a check](#adding-a-check)
- [Rules, docs and links](#rules-docs-and-links)
- [Verification and plans](#verification-and-plans)
- [CI and scripts](#ci-and-scripts)
- [Kinetra and Lab](#kinetra-and-lab)
- [Code and tests](#code-and-tests)
- [Applications](#applications)
- [Media and captures](#media-and-captures)

[Skill](SKILL.md) · [Skill guide](https://github.com/SMB-M87/Kinetra/wiki/Skill-pr-review) · [Skills overview](https://github.com/SMB-M87/Kinetra/wiki/Skills) · [Agent rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide)

## Adding a check

- A check is a pattern, a kind of mistake that can recur; a one-off slip is none. The reviewer proposes it, the author adds it (`pr-feedback`): one line, under its topic, in a commit `docs(review): <check>` in the Kinetra pull request of the change, or for a Lab-only change in a docs-only Kinetra pull request of its own.
- A check that keeps coming back is proposed to the user as a rule; once agreed, it moves to the [agent guide](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide) or the page it belongs to and leaves this list.
- Replace a check that turns out wrong; do not add a correction below it.

## Rules, docs and links

- **Add an exception to a defined term the same way on every page**: a narrower definition on some pages gives two answers.
- **When a change removes a gate, recheck every exemption the gate made safe.**
- **When a set gains a member (an enum value, a request, a menu row), search for each existing member as a term**, not only for the old list: pages name members one at a time.
- **When a rule changes which files a pull request carries, recheck every procedure and CI decision that sorts pull requests by their files.**
- **Scope a new ban to the case it targets, and check it against every procedure that still performs that action.**
- **Put an exemption in every skill a calling skill hands work to**, not only in the caller.
- **State another repository's procedure by linking to it**, not by restating its conditions, which drift.
- **Before citing an older pull request's or design document's decision, check that the code still follows it**: designs are history.
- **On a stacked branch, link only to files that exist on that branch**: each step runs the docs check on its own tree.
- **After editing a pull request description, check its links on the rendered page** (`body_html`), not in the text you sent.
- **When code moves to another file, move its suites to that file's row** in Kinetra's and Lab's impact tables (`tools/verify/impact.md`); Kinetra's test names the suites a row misses.
- **When a measurement changes, search for its old figures as terms** (`0.64 s`, `64%`), not only for the words around them.
- **When a commit adds or removes test cases, update the case count and description in the module README's test table.**
- **When a decision session closes an issue, carry every question it listed into a decision or a remaining issue.**
- **Close an issue when its branch merges**, also when the branch was one step of a larger goal: give the rest its own issue.
- **When files move off `main`, search the YAML, the scripts and the workflows' `env` values for links to them**: `check_docs.py` reads only Markdown.

## Verification and plans

- **Record every result that verification promises for later before the review starts**, or list it under *Open points*.
- **When a test plan row checks a CI outcome that a green check does not show, record the run and what its log showed.**
- **Measure Git history from GitHub or a full clone**, never from a cloud session's shallow checkout.
- **Trial: when an experiment has a gate with the rule `at_most`, check that every variant it should judge is a candidate, not the baseline**: a gate judges the candidates only, and the baseline is the reference (case: SMB-M87/Kinetra-Lab#1450; look again at the v0.3.0 retro).
- **When a permission list is meant to unblock a procedure, list every tool call of that procedure, in each session that runs it.**

## CI and scripts

- **Never write a host name, URL or version into configuration from memory**: check it with a request first, or prefer a source that names no host.
- **Make a job that claims to test a distribution's packages use them**: runner images put newer tools first on the path; print each tool's path and version.
- **Gate an aggregating required job with `always()` and test the result of every job it needs**: a skipped required job counts as passed.
- **Under `shell: bash`, never pipe into `head`**: `pipefail` turns the writer's SIGPIPE into a random failure; use `sed -n 1p`.
- **Make a CI skip decision fail closed**: skip only on an explicit "nothing left" (`grep` status 1), never on any non-zero status.
- **Do not let a pull request's own copy of a skip filter decide its own CI**: take the trusted copy from the base branch's tip, not the merge base.
- **A path filter that lets CI skip work lists both sides of a rename** (`git diff --no-renames`), with a rename case in its tests.
- **A check that runs only on a skip path still fails a required status.**
- **Make a smoke run fail when the program falls back** instead of doing what its arguments ask; check the outcome it is named for.
- **Check each CMake feature, command and tool that the build or its tests start to use against the minimum version the README names**, not the presets': CI builds with the presets on a newer CMake with Ninja, so it cannot show the difference (SMB-M87/Kinetra-Lab#1367).
- **When a script reuses an option from CI, check that CI's conditions also hold where the script runs.**
- **When a CI step's claim is copied between the repositories, check it against the other repository's jobs.**
- **When a change says where a CI step runs, search for the step's command and name**, not only the words pages use for it.
- **When a workflow's trigger names a branch other than the default, check that the workflow file exists on that branch**: `push` and `pull_request` read the file from the pushed or merged commit, while `workflow_dispatch` and `schedule` read only the default branch's.

## Kinetra and Lab

- **Trial: ask whether the change adds to Lab something an engine could own, or repeats what another lab has.** What can be shared is made generic in Kinetra, and Lab stays an application of the engine. A finding becomes a Kinetra issue and does not block the pull request, unless the change itself is the duplicate (decided with the user on 2026-12-22, SMB-M87/Kinetra#669; the v0.3.0 retro counts the issues it gave).
- **When Lab `main` moves the pointer while a Lab pull request records its own, merge Kinetra `main` into the Kinetra branch, follow it, and merge Lab `main` before review.**
- **When a merge moves the pointer after measurements, record the new pointer and the engine changes its range brings, and measure again only what a decision still needs.**
- **Merge Lab `main` before review when it changed captures or text the branch changes too, and render those captures again on the merged head.**
- **When an application builds a second `ui::Frame` with a changed theme to bend a Kinetra widget, add the missing option to the widget in Kinetra**: the second frame has its own state and no longer sees what is active in the first.
- **When a Kinetra goal names a Lab test, run it in Lab with the branch in `external/Kinetra` and record it**: CI's `lab` job runs Lab's quick tests only (`dev-quick`), not those labelled `long`, `gate`, `graphics`, `soak`, `slow` or `release-shot`.

## Code and tests

- **Run every check that can throw before the first change of a function that promises to throw before changing anything.**
- **When output runs in a callback of its own (sound), ask what ends it when the frame loop stops, such as in a hidden browser tab**: the session that should stop it no longer runs.
- **When a function starts to hand out a reference into an object, call each function that changes that object with an argument taken through that reference**: it can clear the argument before it reads it.
- **Trial: when a recorder leaves out what it judges unchanged, list the state its comparison does not see (a clock's remainder, the camera) and test a run where that state moves**: a fingerprint does not cover everything that shapes the next frame (case: SMB-M87/Kinetra#580; look again at the v0.3.0 retro).
- **Trial: refuse before the action what a hook would refuse, or call the hook inside the action's error handling**: a hook that throws after the action leaves it done but not recorded (case: SMB-M87/Kinetra#580; look again at the v0.3.0 retro).
- **Trial: when a builder leaves out parts below a tolerance, test sizes just above the smallest it accepts**: something must remain, or the size is refused (case: SMB-M87/Kinetra#789; look again at the v0.3.0 retro).
- **Bound every text a shared file supplies where the file is read, before layout or drawing code loops over it**: `ui::elided` costs the square of the length, so one long field stops the screen.
- **Derive a remedy from the detector's output**, or carry every condition that ends that output into the remedy's contract.
- **When a fix splits one step into two calls, test the second call after a first call that did nothing**, with state left from an earlier frame: the early return of the first does not protect the second.
- **When a longer-lived object stores a function that a session gives it, test a frame after that session is gone.**
- **When a fix resets one piece of state a call depends on, reset its whole group** (all pack parameters, not one).
- **Trial: before a TCP socket closes after its last write, read until the other side closes, within a limit, and test it with input that is still arriving**: closing with unread input resets the connection and drops what was not yet delivered (case: SMB-M87/Kinetra#840; look again at the v0.3.0 retro).
- **Trial: when a fix after the tester's round adds state or a branch, remove each part once and record which test fails**: the tester never saw it (case: SMB-M87/Kinetra#840; look again at the v0.3.0 retro).
- **Trial: when a limit on work bounds a loop, count the turns that end in waiting too, and time the loop while something waits**: work that is done again and not counted has no limit (case: SMB-M87/Kinetra#845; look again at the v0.3.0 retro).
- **Trial: when one side waits before it answers, compare its longest wait with the other side's timeout**: with equal limits the side that asks always gives up first (case: SMB-M87/Kinetra#845; look again at the v0.3.0 retro).
- **Save and restore OpenGL state with the object it belongs to bound** (`GL_READ_BUFFER` belongs to the read framebuffer).
- **Size a spatial grid's cells from the widest query that runs on it, and test the tuning that widens that query most.**
- **Count the total cells visited when a query repeats along a route**: a sweep per waypoint can turn cubic.
- **Trial: when a constant-time check becomes a loop, find its most frequent caller and measure there** (case: SMB-M87/Kinetra#718, where every flat shape asked whether solids wait; look again at the v0.3.0 retro).
- **Trial: test a margin that is a constant step in window depth at the nearest and the farthest depth the view allows**, with low and high tops (case: SMB-M87/Kinetra#721; look again at the v0.3.0 retro).
- **Trial: when drawing branches on a value that should be constant or only rise along a shape, test a shape where it is constant (a circle) with the threshold exactly on it** (case: SMB-M87/Kinetra#735, where rounding flipped the branch; look again at the v0.3.0 retro).
- **Trial: let a benchmark count the work of each case (draw calls, bytes sent) next to its time**: a case that draws nothing only looks fast (case: SMB-M87/Kinetra#739; look again at the v0.3.0 retro).
- **Trial: when a search works something out later instead of once, count how often it works out the same thing, and time a scene with many neighbors per place and one without a route**: with few neighbors the repeated work does not show (case: SMB-M87/Kinetra#894; look again at the v0.3.0 retro).
- **When a change adds a second path (a storage, a fast path), check which path each existing test now takes, and keep a test on the old one.**
- **When a return value gains a second meaning, open every caller in both repositories and check what it does on the old one**: a caller that stops the game for an open panel also stops it for a press.
- **When a change lets a second group into a world that could hold one, check every reader of "the one" that names no id (feed, camera, end card, ladder)**: it takes the newcomer for the first (case: SMB-M87/Kinetra-Lab#1545).
- **When a policy gates a transition, gate every code path that performs it**: search every caller that sets the goal.
- **Check a grid id before indexing per-cell data with it**: `WeightedGrid::cell` returns `-1` off the grid.
- **When a pool reuses slots, end the slot's coordination state on refill, keyed by the occupant's generation.**
- **In seeded logic, draw only through Kinetra's `random.h` or raw generator bits**, never `std::shuffle`, `std::sample` or a standard distribution: they differ between standard libraries.
- **When a test demands something of every random case, draw the cases with `random.h` or raw generator bits, or run it with libc++ too**: a standard distribution gives other cases there, and a train step's light checks do not show it (case: SMB-M87/Kinetra#819).
- **Record a characterization constant only from results that round alike on every toolchain** (no C library `sinf`, `cosf`, `expf`), or name the toolchains it holds on.
- **State the floating-point flags a determinism helper needs, and check the generated code under them.**
- **Pass every input of a C-library test through a run-time value**: constant arguments test the compiler's folding.
- **Trial: when a new type joins the overloads of an existing function, compile the existing braced calls, Lab's included, with its header forced in** (`g++ -fsyntax-only -include <header>`): a type that can be made from fewer values than it has members makes them ambiguous, and CI stays green until something includes the header (case: SMB-M87/Kinetra#677; look again at the v0.3.0 retro).
- **Test a nearest-point query at each shape's own center, axis and middle line, and just beside them, at offsets below the code's tolerance and below 1e-22**: a skipped candidate or an underflowed length gives infinity or NaN there, and random points never land on it.
- **When a branch tests an eased or computed value for exactly 0, test it after the value has eased there, away from the origin**, not only right after a reset: rounding leaves it beside 0.
- **When a contact is corrected by dividing by the approach speed, test paths that only just graze**: the correction grows without bound there, and random paths almost never graze.
- **Test a tie-break on floating-point cost on a floor of the user's size, and with a cell size that is not exact in `float`**: small grids with whole numbers hide the rounding (case: SMB-M87/Kinetra#806).
- **Trial: when a search leaves something out because of the order it visits places in, test it where rounding breaks that order**, such as a goal so far away that the estimate swallows the arrival times (case: SMB-M87/Kinetra#894, where routes went through a reservation; look again at the v0.3.0 retro).
- **Test a walk or steering loop over a weighted grid also with two weights far apart (0 and 9, 0 and 30), and count the agents that never arrive**: weights drawn evenly from a range hide the places where it swings (case: SMB-M87/Kinetra#819).
- **When a change tightens a constraint, recompute every fallback and search bound that was derived from the old set** (case: SMB-M87/Kinetra#833, where the braking target no longer lay inside, so the search found nothing and stopping passed as the answer).
- **Trial: when a planner repeats a rule of the simulation, test both from the same input**, also from the agent's real position while it is behind its plan (case: SMB-M87/Kinetra-Lab#1527; look again at the v0.3.0 retro).
- **Trial: when a report names what causes a state, test a scene in which two causes hold it at once**, one of them a wall: a query for the tightest one names only that (case: SMB-M87/Kinetra-Lab#1450; look again at the v0.3.0 retro).
- **Trial: test matching or ordering code with two items that do the same job**: the result may not depend on which one comes first in the list (case: SMB-M87/Kinetra-Lab#1428, assigned work; look again at the v0.3.0 retro).
- **When a fix moves every case of a two-way check to one side, add a case for the other side** (case: SMB-M87/Kinetra#833, where a loop that also checked "slowed, so named" afterwards only checked "free, so not named").
- **When a function starts to return a result for input it refused before, run that result through the functions that consume it** (case: SMB-M87/Kinetra#806, where `route_target` could not finish a route that `path` had begun to return).
- **When a query steps along a path, prove the whole step free, not only the place it lands on**: a check at the end alone lets a shallow path jump over a thin part.
- **Trial: never take a direction from the difference of two computed points that can be nearly equal**, such as a corner and the place where a clipped leg ends: rounding decides where it points; keep the direction the points were made with (case: SMB-M87/Kinetra#844; look again at the v0.3.0 retro).
- **Test extracted geometry under translation and another scale of world units.**
- **Trial: when an exact geometric check guards a call made every frame, test it on a valid shape after turning it and moving it far from the origin**: rounding can break a property that the caller's own data has (case: SMB-M87/Kinetra#700; look again at the v0.3.0 retro).
- **Trial: when a tolerance of the widest solid is applied to every solid, test a solid only 2 to 5 of those tolerances thick beside it**: a ray passes through it (case: SMB-M87/Kinetra#944; look again at the v0.3.0 retro).
- **Trial: when a condition must hold for every solid beside a ray, test a ray that only skims one of them**, on both sides of the threshold: that one solid decides for all (case: SMB-M87/Kinetra#944; look again at the v0.3.0 retro).
- **Trial: when a search may go on from the same state again, count its turns in a scene where that state lasts for metres**, such as a ray that skims a gentle rise (case: SMB-M87/Kinetra#944; look again at the v0.3.0 retro).
- **Keep assertion operands printable** when replacing scalar checks with value types, so failures show values.
- **Give a file that a test writes a name of its own process**, with the process id in it: CTest runs each doctest case as a process, several at a time, and a shared name makes them fail at random (case: SMB-M87/Kinetra-Lab#1479).
- **Compare a text file a test reads by its content, never its bytes**: Windows writes `\r\n`.
- **After a layout change, assert the content whose position must change**, not a control that responds anyway.
- **Sample the transition between opaque and transparent texels when testing filtered images.**
- **When a drawing case checks that a color is absent at a point, first require that point in view and clear of every overlay.**
- **Change the direction of a repeated-motion fixture before it settles into its pattern.**
- **When an overlay takes the pointer from a widget below, hide it only from that widget's hit tests and highlights**, and keep movement and hover on the real pointer.
- **When new code runs before the place where a function drops stale handles, test it with a handle whose object was removed**: the new code reads what the old order never saw, and throws.

## Applications

- **When one rule applies in several applications, give each application its own test for each goal**: they reach it by different code paths.
- **When a goal names every lab, variant or executable, test each one through the path the goal names**, not one by hand: an index-mapped wrap fails for the ones not run (decided with the user on 2026-12-18, from the review of SMB-M87/Kinetra-Lab#1010).
- **A Lab pull request adds no mathematics to `labs/*/src` or `labs/*/include`, and the review judges the reason of each `exception` line in `tools/math_check/allowlist.txt`** ([rule](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agent-guide#scope)): geometry, interpolation, random draws and raster functions exist once, in Kinetra, and CI's check reads one line at a time.
- **When a new panel takes the pointer over a screen, list the controls it covers at 1280 × 800 and 1280 × 720 in the decision.**
- **Recheck how an existing coordinator restores a new temporary route**, including shortcuts and reservations.
- **Test a temporary departure while its product is still in a producer queue**, including the queue's order.
- **Turn a test scene that shows a new i4sim policy at work into a showcase scene in the same pull request.**
- **Test a UI identifier by passing it as command-line input** to the real executable.
- **Check seeded per-tick diagnostics across frame batching**, and document whether they compare across it.
- **When a lab's default world changes, keep a smoke or web run on every path the old default covered** (from the review of SMB-M87/Kinetra-Lab#1034).

## Media and captures

- **After merging `main` into a pull request that commits captures, render them again when the merge moved the pointer past engine or runtime sources.**
- **When a change moves an action out of a menu, or flips a default a script toggles, search the clip and screenshot scripts that click it and follow the change in them.**
- **Rebuild after changing an embedded image before capturing scenes that show it.**
