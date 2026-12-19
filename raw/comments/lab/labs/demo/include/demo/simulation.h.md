# Comments of labs/demo/include/demo/simulation.h

Raw material, not published: the comments removed from `labs/demo/include/demo/simulation.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 39

````cpp
/// Application-owned population, routes and terrain, on a world whose bodies are named by
````

Before: `class Simulation {`

## Line 40

````cpp
/// stable handles.
````

Before: `class Simulation {`

## Line 41

````cpp
///
````

Before: `class Simulation {`

## Line 42

````cpp
/// Distances are world units, times simulated seconds. The world (a BodyStore) holds the
````

Before: `class Simulation {`

## Line 43

````cpp
/// movers (agents, the player and six passive props) and the loaded terrain (a
````

Before: `class Simulation {`

## Line 44

````cpp
/// TerrainStreamer's), each named by its kinetra::BodyHandle; every agent's body is a mover
````

Before: `class Simulation {`

## Line 45

````cpp
/// other than the player. Streaming removes evicted movers and terrain from the world and
````

Before: `class Simulation {`

## Line 46

````cpp
/// inserts new ones, so no handle but a removed body's changes. The agents are a Population,
````

Before: `class Simulation {`

## Line 47

````cpp
/// the player's walk a PlayerWalker, the selected agent a Selection; the simulation orders
````

Before: `class Simulation {`

## Line 48

````cpp
/// them with passing and the showcase.
````

Before: `class Simulation {`

## Line 49

````cpp
/// A tick's showcase, steering, passing and physics run as systems on a kinetra::Pipeline
````

Before: `class Simulation {`

## Line 50

````cpp
/// (tick.h), which record what the steering did in a SteeringRecord; refill_record() fills it
````

Before: `class Simulation {`

## Line 51

````cpp
/// again from the kept inputs when the choice changes between ticks. Its first system, a
````

Before: `class Simulation {`

## Line 52

````cpp
/// ShowcaseRunner, holds the showcase; its passing system, a PassingAdapter, holds the
````

Before: `class Simulation {`

## Line 53

````cpp
/// passing plans, which name movers by mover index and which the simulation ends before
````

Before: `class Simulation {`

## Line 54

````cpp
/// eviction changes those.
````

Before: `class Simulation {`

## Line 55

````cpp
/// stream() keeps the terrain, the population and the navigation around the player in
````

Before: `class Simulation {`

## Line 56

````cpp
/// Terrain. Authored layouts hold a fixed obstacle and agent set. update() runs one fixed
````

Before: `class Simulation {`

## Line 57

````cpp
/// tick. Callers read the parts through const views (bodies(), population(), ...) and change
````

Before: `class Simulation {`

## Line 58

````cpp
/// them only through the commands, which keep their order. A value type: a copy is an
````

Before: `class Simulation {`

## Line 59

````cpp
/// independent simulation.
````

Before: `class Simulation {`

## Line 62

````cpp
/// One fixed tick as a kinetra::Pipeline: the showcase, the snapshot, the agents'
````

Before: `using TickPipeline = kinetra::Pipeline<TickContext, ShowcaseRunner, PrepareTick, NavigateAgents,`

## Line 63

````cpp
/// navigation, passing, the agents' and the player's steering, and physics. Every system
````

Before: `using TickPipeline = kinetra::Pipeline<TickContext, ShowcaseRunner, PrepareTick, NavigateAgents,`

## Line 64

````cpp
/// is on unless the debug menu's SYSTEMS rows switch one off (tick_systems): every
````

Before: `using TickPipeline = kinetra::Pipeline<TickContext, ShowcaseRunner, PrepareTick, NavigateAgents,`

## Line 65

````cpp
/// recorded result is a run of all of them.
````

Before: `using TickPipeline = kinetra::Pipeline<TickContext, ShowcaseRunner, PrepareTick, NavigateAgents,`

## Line 69

````cpp
/// Terrain starts with `count` agents (0 to 300) around the player at (0, -18), plus
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 70

````cpp
/// passive props. Its seeded terrain loads with the first stream(). Authored layouts
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 71

````cpp
/// start with their own bodies. Throws std::invalid_argument for a count outside the
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 72

````cpp
/// range or an unknown scenario, and std::runtime_error when an agent cannot spawn.
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 73

````cpp
///
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 74

````cpp
/// `length_scale` is world units per unit of the simulation's own lengths: the world's
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 75

````cpp
/// broad-phase cell and contact tolerances, the navigation's resolution and radius, the
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 76

````cpp
/// arrival distances, the route lookahead and passing geometry, the steering's slow and
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 77

````cpp
/// stop radii, neighbor range and avoidance tolerances, and the speeds among them. Bodies,
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 78

````cpp
/// goals, areas, gravity and `tuning()` are the caller's to scale; the authored layouts
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 79

````cpp
/// and the generated terrain are not scaled. An arranged scene (arrange()) scaled by a
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 80

````cpp
/// power of two, with this scale and the tuning scaled alike, runs bit for bit scaled
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 81

````cpp
/// (#243). Throws std::invalid_argument unless it is finite and positive.
````

Before: `explicit Simulation(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 84

````cpp
/// A scene file's world (#502): the authored field, as the built-in scenes have it, with
````

Before: `Simulation(const SceneLayout &layout, std::uint32_t seed, std::string name, float length_scale = 1);`

## Line 85

````cpp
/// `layout` inside it, shown as `name`; a roam script draws its points from `seed`.
````

Before: `Simulation(const SceneLayout &layout, std::uint32_t seed, std::string name, float length_scale = 1);`

## Line 86

````cpp
/// scenario() is none. `length_scale` as above. Throws std::invalid_argument, before
````

Before: `Simulation(const SceneLayout &layout, std::uint32_t seed, std::string name, float length_scale = 1);`

## Line 87

````cpp
/// anything is built, when the script's stops or slots are not one per agent and for what
````

Before: `Simulation(const SceneLayout &layout, std::uint32_t seed, std::string name, float length_scale = 1);`

## Line 88

````cpp
/// the Showcase's factory throws for the script; a layout that demo::read_scene() reads
````

Before: `Simulation(const SceneLayout &layout, std::uint32_t seed, std::string name, float length_scale = 1);`

## Line 89

````cpp
/// without problems never throws.
````

Before: `Simulation(const SceneLayout &layout, std::uint32_t seed, std::string name, float length_scale = 1);`

## Line 92

````cpp
// Views of the parts, each with the part's own queries. A reference stays valid as long
````

Before: `const BodyStore &bodies() const { return bodies_; }`

## Line 93

````cpp
// as the simulation, what it returns until the next stream(), arrange() or update().
````

Before: `const BodyStore &bodies() const { return bodies_; }`

## Line 95

````cpp
/// The world: the movers (agents, the player and the props) and the loaded terrain; the
````

Before: `const BodyStore &bodies() const { return bodies_; }`

## Line 96

````cpp
/// movers in mover order and the player's handle.
````

Before: `const BodyStore &bodies() const { return bodies_; }`

## Line 98

````cpp
/// The terrain chunks that physics uses around the player, the terrain sampled around a
````

Before: `const TerrainStreamer &streamer() const { return streamer_; }`

## Line 99

````cpp
/// ghost camera for drawing, and the route planner over the area around the player's
````

Before: `const TerrainStreamer &streamer() const { return streamer_; }`

## Line 100

````cpp
/// active view.
````

Before: `const TerrainStreamer &streamer() const { return streamer_; }`

## Line 102

````cpp
/// The agents, at most Population::maximum_agents, and the chunks they spawned in.
````

Before: `const Population &population() const { return population_; }`

## Line 104

````cpp
/// The player's walk: its route and its goal.
````

Before: `const PlayerWalker &walker() const { return walker_; }`

## Line 106

````cpp
/// The selected agent, by its home.
````

Before: `const Selection &selection() const { return selection_; }`

## Line 108

````cpp
/// What the steering recorded in the last tick: the forces while record_forces() is on,
````

Before: `const SteeringRecord &record() const { return record_; }`

## Line 109

````cpp
/// and the motion aids of the bodies record_aids() chose, of the selected agent under
````

Before: `const SteeringRecord &record() const { return record_; }`

## Line 110

````cpp
/// kinetra::AidedBodies::selected.
````

Before: `const SteeringRecord &record() const { return record_; }`

## Line 112

````cpp
/// Awake agents whose avoidance could not meet every constraint in the last tick.
````

Before: `std::size_t avoidance_limited() const { return avoidance_limited_; }`

## Line 114

````cpp
/// Spans of every route planned since the simulation began that path smoothing sent back
````

Before: `std::uint64_t smoothing_fallbacks() const { return smoothing_fallbacks_; }`

## Line 115

````cpp
/// to the unsmoothed path (#247, kinetra::SmoothedPath::fallbacks); zero with smoothing off.
````

Before: `std::uint64_t smoothing_fallbacks() const { return smoothing_fallbacks_; }`

## Line 117

````cpp
/// Routes planned since the simulation began, by the agents and the player's walk
````

Before: `std::uint64_t route_plans() const { return route_plans_; }`

## Line 118

````cpp
/// (Navigation::path()), and flow fields built (#247, step 11).
````

Before: `std::uint64_t route_plans() const { return route_plans_; }`

## Line 121

````cpp
/// The flow fields kept while the tuning's paths turn them on.
````

Before: `const FlowFields &flow_fields() const { return flow_fields_; }`

## Line 123

````cpp
/// Passing: whether it is on (off by default), the active plans and the events of the
````

Before: `const PassingAdapter &passing() const { return passing_adapter(); }`

## Line 124

````cpp
/// last tick; mover indices are indices into bodies().movers().
````

Before: `const PassingAdapter &passing() const { return passing_adapter(); }`

## Line 126

````cpp
/// The script that moves the agents of a showcase scenario; none in Terrain and Gravity.
````

Before: `const ShowcaseRunner &showcase() const { return showcase_runner(); }`

## Line 128

````cpp
/// The systems of a tick, for the debug menu's SYSTEMS rows and tests. Switching one off
````

Before: `TickPipeline &tick_pipeline() { return tick_; }`

## Line 129

````cpp
/// is a debug function (kinetra::Pipeline): every system is on in a new simulation, and a
````

Before: `TickPipeline &tick_pipeline() { return tick_; }`

## Line 130

````cpp
/// result recorded with one off is not a result of the Demo.
````

Before: `TickPipeline &tick_pipeline() { return tick_; }`

## Line 134

````cpp
/// The built-in scene selected at construction; none for a scene file's layout. Authored
````

Before: `std::optional<Scenario> scenario() const { return scenario_; }`

## Line 135

````cpp
/// layouts keep their original bodies.
````

Before: `std::optional<Scenario> scenario() const { return scenario_; }`

## Line 137

````cpp
/// The scene's name as the screen shows it: the built-in's label (scenario_label()) or the
````

Before: `const std::string &name() const { return name_; }`

## Line 138

````cpp
/// scene file's name.
````

Before: `const std::string &name() const { return name_; }`

## Line 140

````cpp
/// The field of every authored scene and scene file, in world units: their navigation and
````

Before: `static constexpr kinetra::Aabb scenario_area{{-22, -14}, {22, 14}};`

## Line 141

````cpp
/// teleport limits, inside the frame walls.
````

Before: `static constexpr kinetra::Aabb scenario_area{{-22, -14}, {22, 14}};`

## Line 143

````cpp
/// Where the simulation's origin lies in the world: the corner of a terrain chunk. Every
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 144

````cpp
/// position the simulation holds, takes and gives (bodies, goals, routes, homes, areas,
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 145

````cpp
/// the camera's view) is relative to it, a world position minus origin(); only the
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 146

````cpp
/// terrain's chunks (streamer().terrain(), streamer().preview()) are in world
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 147

````cpp
/// coordinates. It starts at the world's origin, zero; arrange() moves it to its layout,
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 148

````cpp
/// and stream() in Terrain when the player is more than rebase_chunks chunks from it on an
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 149

````cpp
/// axis (#244, D8).
````

Before: `kinetra::Vec2 origin() const { return streamer_.origin(); }`

## Line 151

````cpp
/// Handle of the selected agent's body, if one is selected.
````

Before: `std::optional<kinetra::BodyHandle> selected_body() const;`

## Line 153

````cpp
/// Whether the camera follows the player: false for a ghost camera and for a camera locked
````

Before: `bool following() const { return following_; }`

## Line 154

````cpp
/// on an agent, while terrain beyond the player's is sampled for drawing.
````

Before: `bool following() const { return following_; }`

## Line 156

````cpp
/// The world area the camera saw at the last stream().
````

Before: `kinetra::Aabb view() const { return view_; }`

## Line 158

````cpp
/// Whether agents use reciprocal avoidance (the default) rather than legacy steering.
````

Before: `bool reciprocal_avoidance() const { return reciprocal_avoidance_; }`

## Line 160

````cpp
/// Motion and wander values that update() reads on every tick; a debug menu may change
````

Before: `Tuning &tuning() { return tuning_; }`

## Line 161

````cpp
/// them between ticks. update() throws for values that validate() rejects.
````

Before: `Tuning &tuning() { return tuning_; }`

## Line 163

````cpp
/// Read-only access to the motion and wander values.
````

Before: `const Tuning &tuning() const { return tuning_; }`

## Line 166

````cpp
/// Makes the camera follow the player, or leaves it free for a ghost camera.
````

Before: `void set_following(bool following) { following_ = following; }`

## Line 168

````cpp
/// Records the steering forces from the next tick on, for a view that draws them; off, a
````

Before: `void record_forces(bool record) { record_.record_forces(record); }`

## Line 169

````cpp
/// tick computes none and record().forces() returns null.
````

Before: `void record_forces(bool record) { record_.record_forces(record); }`

## Line 171

````cpp
/// Records the motion aids of `bodies` from the next tick on, for a view that draws them;
````

Before: `void record_aids(kinetra::AidedBodies bodies) { record_.record_aids(bodies); }`

## Line 172

````cpp
/// kinetra::AidedBodies::none computes none and record().aids() returns null. Recording
````

Before: `void record_aids(kinetra::AidedBodies bodies) { record_.record_aids(bodies); }`

## Line 173

````cpp
/// changes no motion.
````

Before: `void record_aids(kinetra::AidedBodies bodies) { record_.record_aids(bodies); }`

## Line 175

````cpp
/// The refill step of a frame, after its ticks, also in a frame without one: selects the
````

Before: `void refill_record();`

## Line 176

````cpp
/// selected agent in record() and runs kinetra::RefillDiagnostics with ReplaySteering on
````

Before: `void refill_record();`

## Line 177

````cpp
/// what the steering of the last tick read. When the forces, the aided bodies or the
````

Before: `void refill_record();`

## Line 178

````cpp
/// selected agent chosen now differ from those record() was filled for, it fills it again:
````

Before: `void refill_record();`

## Line 179

````cpp
/// the same values that tick would have recorded under this choice. So a paused
````

Before: `void refill_record();`

## Line 180

````cpp
/// simulation, which runs no tick, shows the aids of a newly selected agent and the
````

Before: `void refill_record();`

## Line 181

````cpp
/// layers turned on. Changes no motion. After streaming changed the movers, until the next
````

Before: `void refill_record();`

## Line 182

````cpp
/// tick, nothing is recorded.
````

Before: `void refill_record();`

## Line 184

````cpp
/// Chooses reciprocal avoidance or legacy steering for the next ticks.
````

Before: `void set_reciprocal_avoidance(bool reciprocal) { reciprocal_avoidance_ = reciprocal; }`

## Line 186

````cpp
/// Turns passing on or off for the next ticks. Turning it off ends every plan, and its
````

Before: `void set_passing(bool passing);`

## Line 187

````cpp
/// participants plan their routes again.
````

Before: `void set_passing(bool passing);`

## Line 189

````cpp
/// Sets the world's gravity in world units per second squared; streaming keeps it.
````

Before: `void set_gravity(kinetra::Vec2 gravity) { bodies_.set_gravity(gravity); }`

## Line 191

````cpp
/// Forgets the selected agent.
````

Before: `void clear_selection() { selection_.clear(); }`

## Line 194

````cpp
/// A moving body, to place it: the player, a prop or an agent's body. A handle that names
````

Before: `kinetra::Body &moving_body(kinetra::BodyHandle body) { return bodies_.moving_body(body); }`

## Line 195

````cpp
/// terrain or no body throws std::out_of_range. The reference is valid until the next
````

Before: `kinetra::Body &moving_body(kinetra::BodyHandle body) { return bodies_.moving_body(body); }`

## Line 196

````cpp
/// stream() or arrange().
````

Before: `kinetra::Body &moving_body(kinetra::BodyHandle body) { return bodies_.moving_body(body); }`

## Line 199

````cpp
/// Replaces the world with a hand-built layout, for tests and tools that need exact
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 200

````cpp
/// geometry: `movers` become the movers in this order (bodies().movers() holds their new
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 201

````cpp
/// handles), the one at index `player` the player, and `obstacles` follow them in the
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 202

````cpp
/// world as the loaded terrain, which the navigation over `navigation_area` plans around
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 203

````cpp
/// and agents without a route avoid. Every earlier handle names no body from then on; each
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 204

````cpp
/// agent drives the new mover at its old body's mover index. Gravity, agents and tuning
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 205

````cpp
/// stay; the player's goal and route are dropped and agent routes replanned.
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 206

````cpp
///
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 207

````cpp
/// The layout is in world coordinates. origin() becomes the corner of the chunk that holds
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 208

````cpp
/// the center of `navigation_area`, and the layout is simulated relative to it: a layout
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 209

````cpp
/// moved by whole chunks runs bit for bit as the unmoved one, in the simulation's own
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 210

````cpp
/// coordinates. When the origin moves, the points the kept agents and the selection hold
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 211

````cpp
/// move with it, so they stay where they were in the world, each rounded once as the
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 212

````cpp
/// float it becomes, and a running showcase, whose points do not, is removed.
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 213

````cpp
///
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 214

````cpp
/// Throws std::invalid_argument, before changing anything, when `player` is not an
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 215

````cpp
/// index into `movers`, or an agent's mover index is not an index into `movers` or is the
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 216

````cpp
/// player's. Throws what Navigation::rebuild throws for an invalid `navigation_area`. A
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 217

````cpp
/// later stream() that loads terrain replaces the layout with streamed terrain.
````

Before: `void arrange(std::vector<kinetra::Body> movers, std::size_t player, std::vector<kinetra::Body> obstacles,`

## Line 220

````cpp
/// Replaces the agents with new awake ones on the movers `bodies`, each with its home at
````

Before: `void place_agents(std::span<const kinetra::BodyHandle> bodies, std::uint32_t seed);`

## Line 221

````cpp
/// its body's position and its random sequence from `seed`, for tests and tools after
````

Before: `void place_agents(std::span<const kinetra::BodyHandle> bodies, std::uint32_t seed);`

## Line 222

````cpp
/// arrange(). Removes the showcase. Throws std::invalid_argument, before changing
````

Before: `void place_agents(std::span<const kinetra::BodyHandle> bodies, std::uint32_t seed);`

## Line 223

````cpp
/// anything, when a handle names no mover, names the player or repeats.
````

Before: `void place_agents(std::span<const kinetra::BodyHandle> bodies, std::uint32_t seed);`

## Line 225

````cpp
/// Commands agent `index` (an index into population().agents()) to `destination`, as a click with the
````

Before: `void command_agent(std::size_t index, kinetra::Vec2 destination);`

## Line 226

````cpp
/// agent selected does. A showcase leaves an awake agent to the command until it holds
````

Before: `void command_agent(std::size_t index, kinetra::Vec2 destination);`

## Line 227

````cpp
/// there. Throws std::out_of_range for an index beyond population().agents().
````

Before: `void command_agent(std::size_t index, kinetra::Vec2 destination);`

## Line 229

````cpp
/// Lets `showcase` move the agents from the next tick on, for tests and tools after
````

Before: `void set_showcase(Showcase showcase);`

## Line 230

````cpp
/// place_agents(); every agent then holds on arrival, and the first legs start at once.
````

Before: `void set_showcase(Showcase showcase);`

## Line 231

````cpp
/// place_agents() removes the showcase. Throws std::invalid_argument, before changing
````

Before: `void set_showcase(Showcase showcase);`

## Line 232

````cpp
/// anything, in Terrain, whose streaming adds and removes agents, and when the showcase
````

Before: `void set_showcase(Showcase showcase);`

## Line 233

````cpp
/// expects another number of agents.
````

Before: `void set_showcase(Showcase showcase);`

## Line 236

````cpp
/// Chunks the player may be from the origin, on either axis, before stream() moves the
````

Before: `static constexpr int rebase_chunks = 16;`

## Line 237

````cpp
/// origin to the player's chunk: 512 units, where a
````

Before: `static constexpr int rebase_chunks = 16;`

## Line 238

````cpp
/// float steps by 1/32,768 of a unit, far below the contact slop.
````

Before: `static constexpr int rebase_chunks = 16;`

## Line 241

````cpp
/// Update the camera view in every scenario. Terrain retains player-centered terrain
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 242

````cpp
/// and populates newly active chunks once. The population
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 243

````cpp
/// is capped; distant agents are evicted and revisits can repopulate chunks.
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 244

````cpp
///
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 245

````cpp
/// The areas scale with the camera's viewport, not with its zoom or position: physics
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 246

````cpp
/// terrain and the agents it keeps lie within 1.25 times the view at the widest debug
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 247

````cpp
/// zoom (5 pixels per unit), agents wake within 1.75 times the view at the widest
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 248

````cpp
/// normal zoom (17), and navigation covers that waking area plus 24 units. The view
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 249

````cpp
/// itself only decides what the ghost preview samples. Throws what
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 250

````cpp
/// Camera2D::validate() or Terrain::update() throws.
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 251

````cpp
///
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 252

````cpp
/// In Terrain it first moves the origin to the
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 253

````cpp
/// player's chunk when the player is more than rebase_chunks chunks from it on an axis
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 254

````cpp
/// (a floating origin, #381): every position the simulation holds moves by the difference
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 255

````cpp
/// of the two corners, the terrain becomes its chunks' bodies in the new frame, the
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 256

````cpp
/// passing plans, routes and walks go on, and the terrain loads again, which plans every
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 257

````cpp
/// route again as a load does. The camera's view moves with it; the caller moves its
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 258

````cpp
/// camera by the same difference (origin() before and after).
````

Before: `void stream(const kinetra::Camera2D &camera);`

## Line 261

````cpp
/// Teleport only into free loaded space and discard previous navigation/momentum.
````

Before: `bool teleport(kinetra::Vec2 destination);`

## Line 262

````cpp
/// Returns false, changing nothing, when `destination` is not finite, lies outside the
````

Before: `bool teleport(kinetra::Vec2 destination);`

## Line 263

````cpp
/// view, or the player would overlap terrain or another body there.
````

Before: `bool teleport(kinetra::Vec2 destination);`

## Line 266

````cpp
/// Plans a route for the player to `destination`, or to the nearest reachable point
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 267

````cpp
/// when it is occupied. Returns false, leaving the player without a goal, when no route
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 268

````cpp
/// exists or `destination` is not finite. Player input and a teleport cancel the walk.
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 269

````cpp
///
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 270

````cpp
/// The walk is a PlayerWalker: its goal is the end of this first route and stays there,
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 271

````cpp
/// the route is planned again every two seconds and after streaming, a plan that finds
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 272

````cpp
/// none drops the route, and the player arrives within 0.4 units of the goal after it
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 273

````cpp
/// steered in that tick.
````

Before: `bool walk_to(kinetra::Vec2 destination);`

## Line 276

````cpp
/// A click at `destination`: on an awake agent (within one unit) it selects it, or
````

Before: `bool select_or_target(kinetra::Vec2 destination);`

## Line 277

````cpp
/// keeps it selected when clicked again; elsewhere it commands the selected agent there.
````

Before: `bool select_or_target(kinetra::Vec2 destination);`

## Line 278

````cpp
/// Returns false when the click did neither, so the caller can walk the player.
````

Before: `bool select_or_target(kinetra::Vec2 destination);`

## Line 281

````cpp
/// Commands every awake agent to `destination`, as command_agent() does; the selection
````

Before: `void target_agents(kinetra::Vec2 destination);`

## Line 282

````cpp
/// stays available.
````

Before: `void target_agents(kinetra::Vec2 destination);`

## Line 285

````cpp
/// Place the active camera on the player in Terrain and at the center in authored scenarios.
````

Before: `void follow(kinetra::Camera2D &camera) const;`

## Line 288

````cpp
/// Run the tick pipeline: advance the showcase, then apply active-agent steering and
````

Before: `void update(float dt, const PlayerControl &control);`

## Line 289

````cpp
/// player intent for one fixed tick; sleeping agents remain collision obstacles and
````

Before: `void update(float dt, const PlayerControl &control);`

## Line 290

````cpp
/// regain their exact state after physics.
````

Before: `void update(float dt, const PlayerControl &control);`

## Line 291

````cpp
///
````

Before: `void update(float dt, const PlayerControl &control);`

## Line 292

````cpp
/// Reads `tuning` and throws std::invalid_argument, before anything moves, when
````

Before: `void update(float dt, const PlayerControl &control);`

## Line 293

````cpp
/// validate() rejects it.
````

Before: `void update(float dt, const PlayerControl &control);`

## Line 297

````cpp
/// World units per unit of the simulation's own lengths; before the parts built with it.
````

Before: `float length_scale_;`

## Line 299

````cpp
/// The world: the movers and the loaded terrain.
````

Before: `BodyStore bodies_;`

## Line 301

````cpp
/// The built-in scene; none for a scene file.
````

Before: `std::optional<Scenario> scenario_;`

## Line 304

````cpp
/// The terrain, the terrain bodies loaded into the world and the navigation over them.
````

Before: `TerrainStreamer streamer_;`

## Line 308

````cpp
/// The forces and aids that the steering recorded in the last tick, which keeps that
````

Before: `SteeringRecord record_;`

## Line 309

````cpp
/// tick's movers for a refill: Demo keeps its inputs always, since it moves the tick's
````

Before: `SteeringRecord record_;`

## Line 310

````cpp
/// snapshot instead of copying it.
````

Before: `SteeringRecord record_;`

## Line 312

````cpp
/// Awake agents whose avoidance met its limit in the last tick.
````

Before: `std::size_t avoidance_limited_{};`

## Line 317

````cpp
/// What the steering of the last tick read, for refill_record(); empty after streaming or
````

Before: `SteeringInputs steering_inputs_;`

## Line 318

````cpp
/// an arrangement changed the movers.
````

Before: `SteeringInputs steering_inputs_;`

## Line 320

````cpp
/// The step that fills record_ again from steering_inputs_ (refill_record()).
````

Before: `kinetra::RefillDiagnostics<ReplaySteering> refill_;`

## Line 322

````cpp
/// The player's walk to a clicked point.
````

Before: `PlayerWalker walker_;`

## Line 324

````cpp
/// The selected agent, by its home.
````

Before: `Selection selection_;`

## Line 328

````cpp
/// The agents and the chunks they spawned in.
````

Before: `Population population_;`

## Line 331

````cpp
/// Indices of the ShowcaseRunner and the PassingAdapter in TickPipeline.
````

Before: `static constexpr std::size_t showcase_system = 0, passing_system = 3;`

## Line 333

````cpp
/// The systems of a tick. Only the ShowcaseRunner and the PassingAdapter keep state
````

Before: `TickPipeline tick_;`

## Line 334

````cpp
/// between ticks: the showcase, and the passing plans and the events of the last tick.
````

Before: `TickPipeline tick_;`

## Line 337

````cpp
/// The first system of the tick pipeline, which holds the showcase.
````

Before: `ShowcaseRunner &showcase_runner() { return tick_.system<showcase_system>(); }`

## Line 340

````cpp
/// The passing system of the tick pipeline, which holds the passing plans.
````

Before: `PassingAdapter &passing_adapter() { return tick_.system<passing_system>(); }`

## Line 344

````cpp
/// A tick's context of `dt` on the simulation's parts, with the player's input `control`
````

Before: `TickContext tick_context(float dt, const PlayerControl &control, bool reciprocal_avoidance);`

## Line 345

````cpp
/// and the avoidance model `reciprocal_avoidance`.
````

Before: `TickContext tick_context(float dt, const PlayerControl &control, bool reciprocal_avoidance);`

## Line 347

````cpp
/// Builds the frame of the authored field and `layout` inside it: its walls, the player at
````

Before: `void arrange_layout(const SceneLayout &layout, std::uint32_t seed);`

## Line 348

````cpp
/// its start, an agent at each home and the showcase of its script, whose roam points come
````

Before: `void arrange_layout(const SceneLayout &layout, std::uint32_t seed);`

## Line 349

````cpp
/// from `seed`.
````

Before: `void arrange_layout(const SceneLayout &layout, std::uint32_t seed);`

## Line 351

````cpp
/// Adds the player and the six passive props after the initial agents.
````

Before: `void add_player_and_props();`

## Line 353

````cpp
/// Removes the movers outside `retained`, except the player, and their agents, after
````

Before: `bool evict_distant(kinetra::Aabb retained);`

## Line 354

````cpp
/// ending every passing plan. Returns whether any was removed.
````

Before: `bool evict_distant(kinetra::Aabb retained);`

## Line 356

````cpp
/// Brings the terrain in the world to the chunks' bodies within `retained`, rebuilds the
````

Before: `void load_terrain(kinetra::Aabb retained, kinetra::Aabb active_view);`

## Line 357

````cpp
/// navigation around `active_view`, and invalidates routes.
````

Before: `void load_terrain(kinetra::Aabb retained, kinetra::Aabb active_view);`

## Line 359

````cpp
/// Moves every point the simulation keeps besides the world's bodies and the terrain by
````

Before: `void translate_kept(kinetra::Vec2 offset);`

## Line 360

````cpp
/// `offset`, the old origin minus the new: the agents, the walk, the selection, the
````

Before: `void translate_kept(kinetra::Vec2 offset);`

## Line 361

````cpp
/// passing plans and the camera's view; forgets the last tick's record.
````

Before: `void translate_kept(kinetra::Vec2 offset);`

## Line 363

````cpp
/// Moves the origin to the corner of chunk `origin` (stream()).
````

Before: `void rebase(Terrain::Coordinate origin);`

## Line 367

````cpp
/// Every system of Simulation::TickPipeline, in tick order, with the label the debug menu's
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 368

````cpp
/// SYSTEMS section and the `systems off` line give it. A system has a row when no later
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 369

````cpp
/// system reads its output without a guard:
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 370

````cpp
/// - SHOWCASE RUNNER: off, the script pauses and the agents keep their goals; it also clears
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 371

````cpp
///   the last tick's passing events, which PassingAdapter clears itself while passing is off.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 372

````cpp
/// - PREPARE TICK has no row: passing and both steering systems index its snapshot by mover.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 373

````cpp
/// - NAVIGATE AGENTS has no row: passing and SteerAgents index the targets it fills per
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 374

````cpp
///   agent, and it puts the dormant agents' bodies to sleep, which StepWorld must keep still.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 375

````cpp
/// - PASSING ADAPTER has no row: the PASSING setting (AGENTS) is its switch.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 376

````cpp
/// - STEER AGENTS, STEER PLAYER: off, their bodies coast; PrepareTick takes the last tick's
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 377

````cpp
///   acceleration and turn off them, so StepWorld integrates none of a skipped steering.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 378

````cpp
/// - STEP WORLD: off, nothing moves.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, Simulation::TickPipeline::size> tick_systems{{`

## Line 388

````cpp
// namespace demo
````
