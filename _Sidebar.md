**[Home](Home)** · [Repository](https://github.com/SMB-M87/Kinetra) · [Issues](https://github.com/SMB-M87/Kinetra/issues)

<details>
<summary><b>Engine</b></summary>

- [The parts of the Kinetra engine](Engine)

<details>
<summary>Architecture</summary>

- [The architecture of the Kinetra engine](Engine-architecture)
- [Kinetra's seven libraries and what they link to](Engine-architecture-libraries)
- [Who owns which object in Kinetra](Engine-architecture-ownership)

</details>

<details>
<summary>Simulation library</summary>

- [The simulation library: the half that computes](Engine-simulation)
- [Finding a mechanism in the simulation library](Engine-simulation-map)
- [Building a simulation tick](Engine-simulation-tick)
- [Why the same seed gives the same run](Engine-simulation-determinism)
- [The same behavior in millimeters and in meters](Engine-simulation-scaling)
- [Rounding errors, tolerances and exact signs](Engine-simulation-tolerances)
- [Finding points near each other](Engine-simulation-neighbors)
- [Dividing a world into cells and chunks](Engine-simulation-cells)
- [Finding smooth lines in the squares of a grid](Engine-simulation-ridge-lines)
- [Looking inside a paused simulation](Engine-simulation-diagnostics)
- [The simulation library's rules and open points](Engine-simulation-rules)
- [How the simulation library is tested](Engine-simulation-tests)

</details>

<details>
<summary>Math and physics</summary>

- [Math and physics: how bodies move and collide](Engine-math-physics)
- [Calculating with vectors, angles and aim](Engine-math-physics-vectors)
- [What a physics body holds](Engine-math-physics-bodies)
- [Keeping many bodies in one physics world](Engine-math-physics-world)
- [What happens in one physics step](Engine-math-physics-step)
- [Moving a body forward in time](Engine-math-physics-integration)
- [Do two shapes touch, and what is hit first?](Engine-math-physics-contacts)
- [Moving boxes that stop instead of bounce](Engine-math-physics-box-moves)
- [Distance between shapes and time of impact](Engine-math-physics-shapes)
- [Finding quickly which bodies may touch](Engine-math-physics-broad-phase)
- [Solid shapes in 3D and the way to their surface](Engine-math-physics-solids)
- [Many solids in one scene: what is near, what is hit](Engine-math-physics-solid-scene)
- [How a ray meets the seam between two solids](Engine-math-physics-solid-scene-seams)
- [A body on four wheels that rolls, jumps and slides in 3D](Engine-math-physics-rolling-body)
- [Helping a body on four wheels keep its balance](Engine-math-physics-rolling-body-help)
- [How the board of a rolling body meets the ground](Engine-math-physics-rolling-body-board)
- [Turning in 3D: rotations, poses and a bending arm](Engine-math-physics-turning)

</details>

<details>
<summary>Finding and following a route</summary>

- [Navigation: how a mover gets from here to there](Engine-navigation)
- [Finding a route around walls](Engine-navigation-planning)
- [Planning a route on a weighted grid](Engine-navigation-grids)
- [Which parts of a grid are connected](Engine-navigation-grids-areas)
- [Following a route and asking for a new one](Engine-navigation-following)
- [Smoothing the corners of a route](Engine-navigation-smoothing)
- [Noticing that a mover is stuck](Engine-navigation-stalls)
- [Moving the origin and saving navigation state](Engine-navigation-state)

</details>

<details>
<summary>Steering and avoiding others</summary>

- [Steering a mover to its target](Engine-navigation-steering)
- [Steering a body that must turn first](Engine-simulation-heading)
- [Priority steering for boxes in narrow lanes](Engine-navigation-priority)
- [Reciprocal avoidance: each mover does half](Engine-navigation-avoidance)
- [Guaranteed avoidance: always able to stop in time](Engine-navigation-guarantee)
- [Agreeing on a side when two movers meet](Engine-navigation-passing)
- [The bounded escape: getting movers moving again](Engine-navigation-escape)
- [Why the bounded escape has its rules](Engine-navigation-escape-faults)
- [Moving crowds, formations and flocks](Engine-navigation-crowds)

</details>

<details>
<summary>Fleets on one floor</summary>

- [Deciding which mover goes first](Engine-navigation-traffic)
- [Routing a box around other boxes](Engine-simulation-box-routes)
- [Planning routes in space and time](Engine-simulation-reservations)
- [Dividing work in a fleet and finding deadlocks](Engine-simulation-fleet)

</details>

<details>
<summary>Searching a game</summary>

- [Searching a game for the best move](Engine-simulation-game-search)
- [Spreading a game search over several frames](Engine-simulation-game-search-slices)
- [Choosing a move with Monte Carlo tree search](Engine-simulation-monte-carlo)
- [Solving a small game backwards](Engine-simulation-retrograde)
- [The pursuit game: hunters chase a fugitive](Engine-simulation-pursuit)

</details>

<details>
<summary>Control</summary>

- [Control: driving a game with lines of text](Engine-control)
- [Control's commands and their answers](Engine-control-commands)
- [Connecting a running game to Control](Engine-control-connecting)
- [Recording a run and replaying it](Engine-control-records)
- [Playing many rounds to compare players](Engine-control-episodes)
- [Changing and testing the Control library](Engine-control-tests)

</details>

<details>
<summary>Network</summary>

- [Network: sending a game's state to other programs](Engine-network)
- [Hosting a message broker inside a program](Engine-network-broker)
- [Reading and writing MQTT packets and topics](Engine-network-packets)

</details>

<details>
<summary>Experiment</summary>

- [Experiment: measuring whether a game got better](Engine-experiment)
- [Is the new version better, or just lucky?](Engine-experiment-statistics)
- [Letting the computer search for good settings](Engine-experiment-search)

</details>

<details>
<summary>Window, drawing and sound</summary>

- [The runtime: window, input, drawing and sound](Engine-runtime)
- [Opening and closing the window](Engine-runtime-lifecycle)
- [Drawing shapes and reading frames back](Engine-runtime-drawing)
- [Keeping the last seconds of frames](Engine-runtime-history)
- [Making sounds without sound files](Engine-runtime-sound)
- [Letting the player open a file](Engine-runtime-file-dialog)
- [OpenGL ES and the web build](Engine-runtime-web)
- [Changing the runtime and launcher](Engine-runtime-module)
- [Testing the runtime, UI kit and launcher](Engine-runtime-module-tests)

</details>

<details>
<summary>Keys, mouse and touch</summary>

- [Reading the keyboard, mouse and controller](Engine-runtime-input)
- [Binding keys and buttons to a game's actions](Engine-runtime-actions)
- [Telling a finger's gestures apart](Engine-runtime-touch)
- [On-screen sticks and buttons for touch](Engine-runtime-touch-controls)
- [Testing with scripted input](Engine-runtime-scripted-input)

</details>

<details>
<summary>Time and pacing</summary>

- [From frame time to simulation ticks](Engine-runtime-clocks)
- [Pause, step and slow motion](Engine-runtime-time-control)
- [Frame pacing: why a game looks smooth or jerky](Engine-runtime-pacing)

</details>

<details>
<summary>Launcher and settings</summary>

- [The launcher and the panels every game shares](Engine-launcher-overlays)
- [Game sessions and their host](Engine-launcher-overlays-sessions)
- [The launcher's menu](Engine-launcher-overlays-menu)
- [The launcher's loop](Engine-launcher-overlays-loop)
- [The settings panel every game shares](Engine-launcher-overlays-settings)
- [The toolbar, its shortcuts and the panel layout](Engine-launcher-overlays-toolbar)
- [Filming the shared menu and panels](Engine-media)

</details>

<details>
<summary>Debug tools in a game</summary>

- [Changing a running simulation in the debug menu](Engine-launcher-overlays-debug-menu)
- [Changing debug menu rows from a program](Engine-launcher-overlays-steering)
- [Debug layers: drawing what a simulation thinks](Engine-launcher-overlays-layers)
- [Inspecting one agent in a crowd](Engine-launcher-overlays-inspector)

</details>

<details>
<summary>UI kit</summary>

- [The UI kit: shared buttons, panels and text](Engine-ui)
- [How a widget works within one frame](Engine-ui-frame)
- [The widgets: buttons, sliders, lists and more](Engine-ui-widgets)
- [Theme, calm mode and colors of the interface](Engine-ui-theme)
- [Drawing panels and text](Engine-ui-drawing)
- [Layout for small windows, fingers and dense screens](Engine-ui-sizing)
- [Panels a player can move and fold](Engine-ui-moving)
- [Showing statistics, messages and errors](Engine-ui-messages)
- [The end screen after a round](Engine-ui-end-screen)
- [Explain mode: cards that tell what you see](Engine-ui-explain)
- [Motion helpers: slide, shake, flash and pulse](Engine-ui-motion)
- [Particles for explosions and other effects](Engine-ui-particles)

</details>

<details>
<summary>Camera</summary>

- [The camera, and debug drawing over the world](Engine-ui-camera)
- [Looking at the world at an angle](Engine-ui-camera-views)
- [Drawing the world at an angle](Engine-ui-camera-views-drawing)
- [Solids: shapes with a height](Engine-ui-camera-views-solids)
- [Making a mesh: solid shapes, outlines and sky light](Engine-ui-camera-views-meshes)
- [Drawing a lit world with a sky](Engine-ui-camera-views-lit)
- [Materials and murals in a lit world](Engine-ui-camera-views-lit-materials)
- [Shadows in a lit world](Engine-ui-camera-views-lit-shadows)
- [Shadows of moving pieces far apart](Engine-ui-camera-views-lit-shadows-moving)
- [Drawing a lit world with fewer pixels](Engine-ui-camera-views-lit-resolution)
- [Switching between 2D, 2.5D and 3D](Engine-ui-camera-views-switch)
- [A free camera that follows, orbits and flies](Engine-ui-camera-views-free)

</details>

</details>

<details>
<summary><b>Way of working</b></summary>

- [How people and agents work on Kinetra](Work)

<details>
<summary>From idea to release</summary>

- [One change, from idea to merge](Work-workflow)
- [Writing the pull request description](Work-workflow-description)
- [Stacked changes and changes in both repositories](Work-workflow-lab)
- [The gate that guards the main branch](Work-gate)
- [From merged changes to a release](Work-releases)

</details>

<details>
<summary>Building and writing code</summary>

- [Building Kinetra and running its tests](Work-development)
- [C++ conventions](Work-conventions)
- [Where a new file goes: folders, layers and CMake](Work-conventions-layout)

</details>

<details>
<summary>Agents and what they cost</summary>

- [How agents build Kinetra: one day of work](Work-agents)
- [Roles: who plans, builds, tests and reviews](Work-roles)
- [Agent guide: the rules and their reasons](Work-agent-guide)
- [What agents cost: tokens, effort and limits](Work-usage)
- [Tracing the work of agents](Work-usage-tracing)
- [Reading the usage ledger](Work-usage-ledger)

</details>

<details>
<summary>Writing documentation</summary>

- [Documentation guide: what to write where](Work-documentation)
- [Writing a page that teaches](Work-documentation-writing)
- [Changing a wiki page](Work-documentation-wiki)
- [Templates for documentation pages](Work-documentation-templates)
- [Writing the cards of explain mode](Work-documentation-cards)

</details>

<details>
<summary>Planning and GitHub</summary>

- [Where what lives on GitHub](Work-github)
- [Planning the work by version](Work-github-planning)
- [The roadmap board](Work-github-board)
- [Linking issues across repositories, and templates](Work-github-linking)
- [What a cloud session reaches on GitHub](Work-github-sessions)
- [Code scanning and Dependabot](Work-github-security)

</details>

<details>
<summary>Automation</summary>

- [What GitHub's workflows do by themselves](Work-automation)
- [Workflow triggers, tokens and the API budget](Work-automation-tokens)

</details>

<details>
<summary>When a run goes wrong</summary>

- [Finding out what a run did](Work-workbench)
- [Kinetra's run log and its channels](Work-workbench-log)
- [Comparing runs: fingerprints, snapshots and records](Work-workbench-records)

</details>

</details>

<details>
<summary><b>Tools</b></summary>

- [The tools that take over repeated work](Tools)

<details>
<summary>Testing and checks</summary>

- [Choosing what to test after a change](Tools-testing)
- [Writing a test that earns its place](Tools-testing-writing)
- [The core test suites](Tools-tests)
- [What CI checks on a pull request](Tools-testing-ci)
- [How CI's machines are set up](Tools-testing-runners)
- [The browser smoke test](Tools-web-smoke)
- [Small checks for mistakes reviewers kept finding](Tools-checks)

</details>

<details>
<summary>Wiki and documentation</summary>

- [How the wiki is published](Tools-wiki)
- [How a file becomes a wiki page](Tools-wiki-pages)
- [Checking the documentation for broken links](Tools-check-docs)

</details>

<details>
<summary>Setting up and building</summary>

- [Preparing a cloud session for an agent](Tools-session)
- [CMake helpers for programs and tests](Tools-cmake)
- [The generated icon, font and cards](Tools-generated)

</details>

<details>
<summary>Merging and GitHub</summary>

- [Merging a pull request, and a red main](Tools-merge)
- [Keeping Kinetra-Lab in step with the engine](Tools-lab)
- [How the roadmap board is filled](Tools-board)
- [Collecting the usage ledger](Tools-ledger)
- [Scripts for alerts, branches and discussions](Tools-github)

</details>

</details>

<details>
<summary><b>Skills</b></summary>

- [Agent skills](Skills)
- [The doc-module skill](Skill-doc-module)
- [The feature skill](Skill-feature)
- [The grilling skill](Skill-grilling)
- [The orchestrate skill](Skill-orchestrate)
- [The pr-feedback skill](Skill-pr-feedback)
- [The pr-review skill](Skill-pr-review)
- [The refactor skill](Skill-refactor)
- [The release-review skill](Skill-release-review)
- [The roadmap skill](Skill-roadmap)
- [The tester skill](Skill-tester)
- [The verify skill](Skill-verify)
- [The worker skill](Skill-worker)
- [The writer skill](Skill-writer)

</details>
