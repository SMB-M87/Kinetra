# Design documents

Every branch has a design document, written before the code, except a docs-only one; a change across Kinetra and Lab has one, in the repository that holds most of it ([rule](../../AGENTS.md#development-cycle)). It records the problem, the decisions taken with the user and the test plan; the verification, the review and the rest of the pull request's text live in the pull request description. Design documents are the change history *with reasons*. They are looked up, not read at the start of a task: the index below is for a search by topic.

## Table of contents

- [Lifecycle](#lifecycle)
- [Template](#template)
- [Index](#index)

[Parent guide](../README.md) · [Project overview](../../README.md) · [Documentation index](../README.md) · [Workflow](../workflow.md)

## Lifecycle

```mermaid
stateDiagram-v2
    [*] --> draft: branch created
    draft --> accepted: open decisions settled
    accepted --> implemented: verified, reviewed, documented
    draft --> abandoned: not pursued (reason recorded)
    accepted --> abandoned
    implemented --> wiki: merged
    abandoned --> wiki: merged
    wiki --> [*]
```

- File name: `YYYY-MM-DD-<topic>.md`, with the date the branch starts.
- A design document describes one change. Durable decisions also become an ADR in [decisions](../decisions/README.md), and the design document links to it.
- Once implemented or abandoned, a design document is history. After the merge that sets that status, the `wiki-history` workflow moves it with its index row to the repository's wiki, *Design documents* ([Kinetra's](https://github.com/SMB-M87/Kinetra/wiki/Design-documents)), and points every link at it there ([tool](../../tools/README.md#wiki_historypy)). Current behavior is described by READMEs, contracts and `///` comments, not by old design documents.

## Template

Three sections and the open points; a typo fix needs a few lines, a subsystem change a page. A design document has no table of contents: its sections are the outline.

```markdown
# <Title>

Status: draft | accepted | implemented | abandoned · Branch: `<branch>` · Related: <roadmap item, ADR, the other repository's pull request>

<One paragraph: what changes and why now.>

[Directory guide](README.md) · [Documentation index](../README.md)

## Problem
What is wrong or missing, with evidence (`path:line`, measurements). Then the goals, which the test plan proves, and the non-goals.

## Decisions
| Decision | Choice | Why |
The decisions settled with the user, then the design: how it works, with a diagram when structure or interaction changes. For a stack, the steps with their branches.

## Test plan
| Goal or scenario | Check | Level |
Each goal and affected scenario, and the existing or new check that proves it. Mark the new critical cases; their failing and passing results go in the pull request's *Verification*.

## Open points
Gaps and follow-ups the change leaves; unrelated bugs found on the way.
```

## Index

| Date | Document | Status |
| --- | --- | --- |
| 2026-12-01 | [Finished history to the wiki](2026-12-01-wiki-history.md): after each merge, the `wiki-history` workflow moves implemented and abandoned design documents and the `docs/wiki/` outbox to the repository's wiki and opens an auto-merge pull request that removes them and points every link at the wiki; `lab_pointer.sh` relinks Lab in the pointer move | implemented |
| 2026-11-30 | [Refactor program, base step 1: the math sweep](2026-11-30-math-sweep.md): the wrapped angle, a heading's unit vector, polyline and loop length, a box's center, half extents and margin, the Y mirror and `inner_radius` in Kinetra's public API, every lab and Kinetra itself on them with the same bits | implemented |
| 2026-11-30 | [Windows in the required CI](2026-11-30-windows-ci.md): Kinetra and Kinetra-Lab require Windows with GCC (UCRT64) and Clang (CLANG64), Kinetra's own suites run there, and graphics cases run on Mesa's software OpenGL | implemented |
| 2026-11-29 | [i4sim hotspot 18: stall progress, and the movers only at an onset](2026-11-29-stall-progress.md): `StallDetector::observe()` takes a `StallProgress` per mover and asks for the movers in full only in a step in which an episode starts; 4.4–5.0% fewer i4sim instructions, every result unchanged | implemented |
| 2026-11-28 | [i4sim hotspot 16: valid bodies for the stall detector](2026-11-28-stall-valid-bodies.md): `StallMover` holds a `ValidBody`, and `ValidBody::move_to()` moves one checking only its motion, so the detector no longer validates every mover every step; 2.0–2.6% fewer i4sim instructions, every result unchanged | implemented |
| 2026-11-28 | [i4sim hotspot 14: valid bodies and steering diagnostics on demand](2026-11-28-valid-bodies.md): `ValidBody`, which steering takes without validating it again, and `overlap_recovery()`; i4sim validates each steering body once a tick and computes priority steering's diagnostic forces only for a view; 11–13% fewer i4sim instructions, every result unchanged | implemented |
| 2026-11-28 | [i4sim hotspot 12: body validation and small grids](2026-11-28-i4sim-hotspot-12.md): `validate(Body)` tests a body's fields together, `SpatialGrid` floors by truncation and rebuilds a grid of few boxes without its cells, and Lab's stall observation is assigned in place; 6–12% fewer i4sim instructions, every result unchanged | implemented |
| 2026-11-28 | [Engine hotspots of a long i4sim run](2026-11-28-i4sim-engine-hotspots.md): stall legs on demand, `SpatialGrid` cells without a division and small grids tested box by box, steering inputs validated once; a million i4sim ticks 23–35% faster, every result unchanged | implemented |
| 2026-11-26 | [CI image measured: a shorter mirror budget instead](2026-11-26-ci-image-measurement.md): a prebuilt CI image would save seconds; the Azure mirror's budget goes from five minutes to 90 seconds, here and in Kinetra-Lab | implemented |
| 2026-11-26 | [Frame read-back on Runtime](2026-11-26-frame-read-back.md): `read_back(true)` makes `end()` copy each frame before the swap, and `frame()` returns it; Kinetra's and Kinetra-Lab's graphics tests and Lab's capture tool use it | implemented |
| 2026-11-26 | [Headless timing outside `runtime/`](2026-11-26-headless-timing.md): `FixedClock` moves to `simulation/clock.h`, the frame helpers to `view/timing.h` | implemented |
| 2026-11-26 | [Shared predictive passing](2026-11-26-shared-passing.md) | implemented |
| 2026-11-24 | [Raster route target](2026-11-24-raster-route-target.md) | implemented |
| 2026-11-24 | [Vec2 equality in place of component comparisons](2026-11-24-vec2-component-comparisons.md) | implemented |
| 2026-11-24 | [Codex session settings](2026-11-24-codex-session-settings.md) | implemented |
| 2026-11-24 | [Review access and merges by the author](2026-11-24-review-access-and-agent-merges.md): a review session attaches every repository it reviews without a prompt; the author merges every change, rules, CI and releases included, and the user checks afterwards | implemented |
| 2026-11-24 | [Engine hotspots](2026-11-24-engine-hotspots.md): the four engine hotspots of Lab's performance baseline, one pull request each, every simulated value unchanged | implemented |
| 2026-11-24 | [Lab previews in the launcher](2026-11-24-launcher-images.md) | implemented |
| 2026-11-23 | [CI mirror time budget and the remaining time limits](2026-11-23-ci-mirror-time-budget.md): the Azure mirror's index update and downloads get five minutes, so a mirror that does not answer still reaches the fallback; Kinetra-Lab's MSYS2 install and release workflow get time limits | implemented |
| 2026-11-23 | [CI fails fast on a stalled install](2026-11-23-ci-stalled-install.md): Ubuntu's packages come from the Azure mirror with a fallback, and every CI job and install step has a time limit | implemented |
| 2026-11-23 | [Automatic Lab pointer pull request](2026-11-23-automatic-lab-pointer.md): a workflow opens Kinetra-Lab's pointer-only pull request after each merge and turns on auto-merge | implemented |
| 2026-11-23 | [Copies check](2026-11-23-copies-check.md): `tools/check_copies.py` lists the names a change removes that a page still names; `verify` runs it | implemented |
| 2026-11-23 | [CI Linux matrix](2026-11-23-ci-linux-matrix.md): one `linux` job with an Arch and an Ubuntu container, and `checks` requires both | implemented |
| 2026-11-23 | [Roadmap: the shared UI in GIFs, images in the launcher menu and a leaner cycle](2026-11-23-roadmap-media-labs-cycle.md): Kinetra's part of the user's wishes of 2026-11-23 | implemented |
| 2026-11-23 | [Docs-only pull requests, one design document, and less to read](2026-11-23-docs-only-pull-requests.md): a pull request with only Markdown, `docs/` or `.agents/` gets no review, design document or build; one design document per change across both repositories; design documents read only when linked | implemented |
| 2026-11-22 | [Linux beyond Arch](2026-11-22-linux-beyond-arch.md): `kinetra::atan2` and `kinetra::asin` round the same on every C library; an Ubuntu LTS job in CI and dependency commands per distribution | implemented |
| 2026-11-22 | [Agent inspector overlay](2026-11-22-agent-inspector-overlay.md) | implemented |
| 2026-11-22 | [Graphics tests in CI](2026-11-22-graphics-tests-in-ci.md): the `ci` preset runs the graphics cases with software OpenGL, and CI becomes the whole Full level | implemented |
| 2026-11-22 | [Every copy of a changed rule](2026-11-22-copies-rule.md): a recurring review lesson becomes a rule and a review step | implemented |
| 2026-11-22 | [Pointer-only pull requests](2026-11-22-pointer-only-prs.md): no review, merged by the agent, always separate, CI only for engine changes | implemented |
| 2026-11-22 | [Skill READMEs](2026-11-22-skill-readmes.md) for the seven skills that lacked a user guide | implemented |
| 2026-11-22 | [Review depth by the kind of change](2026-11-22-pr-review-levels.md): reviewer session at effort `high` or `xhigh`, code review at `low`, `medium` or `high` | implemented |
| 2026-11-22 | [Review loop and merges by agents](2026-11-22-pr-review-loop.md): every pull request waits for an agent review; the author merges when nothing is open, except rules, CI, releases and the user's checks | implemented |
| 2026-11-22 | [Pull request review skill](2026-11-22-pr-review-skill.md): `pr-review` on request, comments the author's session processes, and a review lessons page | implemented |
| 2026-11-22 | [Roadmap decisions](2026-11-22-roadmap-decisions.md): the user settles the order and the design of the pull request review skill | implemented |
| 2026-11-21 | [Roadmap priorities](2026-11-21-roadmap-priorities.md): the roadmap ordered by priority, with the engine half of the user's new wishes | implemented |
| 2026-11-21 | [Stacked pull requests](2026-11-21-stacked-pull-requests.md): agents deliver a goal as small pull requests stacked on each other | implemented |
| 2026-11-21 | [CI falls back to current Arch packages](2026-11-21-ci-mirror-fallback.md): when `archive.archlinux.org` is down, a run uses the current packages and says it is not pinned | implemented |
| 2026-11-21 | [Contact response tests](2026-11-21-contact-response-tests.md): the Demo's engine-only contact cases move from Kinetra-Lab | implemented |
| 2026-11-21 | [Roadmap as a backlog](2026-11-21-roadmap-backlog.md): `docs/roadmap.md`, its format and the `roadmap` skill | implemented |
| 2026-11-21 | [Weighted grid search](2026-11-21-weighted-grid-search.md): `WeightedGrid::search`, the cheapest route to the nearest cell a predicate accepts | implemented |
| 2026-11-20 | [Navigation rebuild validates first](2026-11-20-navigation-rebuild-validation.md): a rejected `Navigation::rebuild` keeps the previous snapshot | implemented |
| 2026-11-20 | [Include layout](2026-11-20-include-layout.md): headers grouped as `simulation/`, `view/` and `runtime/`, one directory rule for Kinetra and Lab | implemented |
| 2026-11-20 | [Local verification runs only graphics](2026-11-20-verify-locally-graphics.md): `ci`, `headless` and Windows from the pull request's CI | implemented |
| 2026-11-19 | [Debug workbench](2026-11-19-debug-workbench.md): `DebugEntry` tree menu, restyled overlays, Shift+Ctrl, frame pacing without VSync | implemented |
| 2026-11-19 | [README icon](2026-11-19-readme-icon.md): the Kinetra icon at the top of the README | implemented |
| 2026-11-19 | [Border corner slide](2026-11-19-border-corner-slide.md): `constrain_borders` lets a box sliding along a wall pass a convex corner | implemented |
| 2026-11-19 | [Debug menu steppers](2026-11-19-debug-menu-steppers.md): `[-]` and `[+]` buttons on a `DebugMenu` row | implemented |
| 2026-11-19 | [Frame times and interpolation helpers](2026-11-19-frame-times.md): `Runtime::frame_times()`, a frame-time graph, `lerp_angle` | implemented |
| 2026-11-19 | [Window icon](2026-11-19-window-icon.md): a generated Kinetra icon on every window and in Windows executables | implemented |
| 2026-11-19 | [Static window titles](2026-11-19-static-window-titles.md): "Launcher" in the menu, the application name in a session | implemented |
| 2026-11-19 | [Documentation cleanup](2026-11-19-docs-cleanup.md): header contracts, module READMEs, ADR index | implemented |
| 2026-11-18 | [Skill documentation](2026-11-18-skill-documentation.md): a README with use cases for every skill | implemented |
| 2026-11-18 | [Tooling and CI](2026-11-18-tooling-and-ci.md) | implemented |
| 2026-11-18 | [Development process and agent rules](2026-11-18-development-process.md) | implemented |
| 2026-11-18 | [Settings overlay, glyphs and session navigation](2026-11-18-overlay-glyphs-navigation.md): Lab roadmap phase 3, engine side | implemented |
