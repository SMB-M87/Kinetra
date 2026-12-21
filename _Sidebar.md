**[Home](Home)** · [Repository](https://github.com/SMB-M87/Kinetra) · [Issues](https://github.com/SMB-M87/Kinetra/issues)

<details>
<summary><b>Engine</b> (63)</summary>

- [Overview](Engine)
- [Architecture](Engine-architecture)
  - [The five libraries](Engine-architecture-libraries)
  - [Who owns what](Engine-architecture-ownership)

<details>
<summary>Simulation (19)</summary>

- [Overview](Engine-simulation)
- [Where to find a mechanism](Engine-simulation-map)
- [Routing a box around boxes](Engine-simulation-box-routes)
- [Planning in space and time](Engine-simulation-reservations)
- [Dividing work and finding deadlocks](Engine-simulation-fleet)
- [Searching a game](Engine-simulation-game-search)
- [Monte Carlo tree search](Engine-simulation-monte-carlo)
- [The pursuit game](Engine-simulation-pursuit)
- [Solving a game backwards](Engine-simulation-retrograde)
- [A body that must turn](Engine-simulation-heading)
- [Points near each other](Engine-simulation-neighbors)
- [Cells and chunks](Engine-simulation-cells)
- [Building a tick](Engine-simulation-tick)
- [Looking at a paused simulation](Engine-simulation-diagnostics)
- [Same seed, same run](Engine-simulation-determinism)
- [Scaling a scene](Engine-simulation-scaling)
- [Tolerances and exact signs](Engine-simulation-tolerances)
- [Rules and open points](Engine-simulation-rules)
- [Simulation tests](Engine-simulation-tests)

</details>

<details>
<summary>Overview (6)</summary>

- [Overview](Engine-control)
- [Commands and answers](Engine-control-commands)
- [Connecting a run](Engine-control-connecting)
- [Run records and replay](Engine-control-records)
- [Playing many runs](Engine-control-episodes)
- [Changing and testing Control](Engine-control-tests)

</details>

- [Experiment](Engine-experiment)
  - [Is the candidate better?](Engine-experiment-statistics)
  - [Searching for good settings](Engine-experiment-search)

<details>
<summary>Math and physics (10)</summary>

- [Overview](Engine-math-physics)
- [Vectors, angles and aiming](Engine-math-physics-vectors)
- [Bodies](Engine-math-physics-bodies)
- [Bodies in a world](Engine-math-physics-world)
- [What happens in a step](Engine-math-physics-step)
- [Moving with time](Engine-math-physics-integration)
- [Contacts and sweeps](Engine-math-physics-contacts)
- [Moving boxes yourself](Engine-math-physics-box-moves)
- [Distance and time of impact](Engine-math-physics-shapes)
- [Finding what may touch](Engine-math-physics-broad-phase)

</details>

<details>
<summary>Overview (16)</summary>

- [Overview](Engine-navigation)
- [Finding a route](Engine-navigation-planning)
- [Following a route](Engine-navigation-following)
- [Smoothing a route](Engine-navigation-smoothing)
- [Planning on a weighted grid](Engine-navigation-grids)
- [Steering to a target](Engine-navigation-steering)
- [The bounded escape](Engine-navigation-escape)
- [Why the escape has these rules](Engine-navigation-escape-faults)
- [Priority and tangent steering](Engine-navigation-priority)
- [Reciprocal avoidance](Engine-navigation-avoidance)
- [Guaranteed avoidance](Engine-navigation-guarantee)
- [Passing head-on](Engine-navigation-passing)
- [Noticing a stuck mover](Engine-navigation-stalls)
- [Who goes first](Engine-navigation-traffic)
- [Crowds, formations and flocks](Engine-navigation-crowds)
- [Moving the origin and saving](Engine-navigation-state)

</details>

- [Runtime and rendering: guide](Engine-runtime)
  - [Runtime and launcher: module](Engine-runtime-module)
- [Launcher, sessions and overlays](Engine-launcher-overlays)
- [UI kit and view helpers](Engine-ui)
- [Shared UI in GIFs](Engine-media)

</details>

<details>
<summary><b>Way of working</b> (15)</summary>

- [Overview](Work)
- [Contributing](Work-contributing)
- [One change](Work-workflow)
- [Roles](Work-roles)
- [Agent guide](Work-agent-guide)
- [How agents work here](Work-agents)
- [C++ and CMake conventions](Work-conventions)
- [Development and verification](Work-development)
- [Documentation guide](Work-documentation)
- [Where what lives](Work-github)
- [The gate](Work-gate)
- [The automation](Work-automation)
- [Tokens, effort and limits](Work-usage)
- [Previews and releases](Work-releases)
- [Troubleshooting as an agent](Work-workbench)

</details>

<details>
<summary><b>Tools</b> (3)</summary>

- [Tools](Tools)
- [Testing and verification](Tools-testing)
- [Core tests](Tools-tests)

</details>

<details>
<summary><b>Skills</b> (13)</summary>

- [All skills](Skills)
- [doc-module](Skill-doc-module)
- [feature](Skill-feature)
- [grilling](Skill-grilling)
- [orchestrate](Skill-orchestrate)
- [pr-feedback](Skill-pr-feedback)
- [pr-review](Skill-pr-review)
- [refactor](Skill-refactor)
- [release-review](Skill-release-review)
- [roadmap](Skill-roadmap)
- [tester](Skill-tester)
- [verify](Skill-verify)
- [worker](Skill-worker)
- [writer](Skill-writer)

</details>
