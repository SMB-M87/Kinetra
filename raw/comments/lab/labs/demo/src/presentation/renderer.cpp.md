# Comments of labs/demo/src/presentation/renderer.cpp

Raw material, not published: the comments removed from `labs/demo/src/presentation/renderer.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 30

````cpp
/// The bodies render() draws in one pass: the fixed terrain, or whatever moves.
````

Before: `enum class Bodies { fixed, moving };`

## Line 33

````cpp
/// The ring around the selected agent that shows where an arrow at its limit ends.
````

Before: `constexpr Color limit_ring_color{1, 1, 1, 0.35f};`

## Line 36

````cpp
/// Width of a trail and of the line to an encounter's neighbor, in screen pixels.
````

Before: `constexpr float aid_line_pixels = 2;`

## Line 39

````cpp
/// The player's route; agents' routes have the PATHS layer color.
````

Before: `constexpr Color player_route_color{0.6f, 1, 0.3f};`

## Line 47

````cpp
/// A closed loop through `points`, `width` world units wide: back and forth for two points.
````

Before: `void draw_loop(Runtime &runtime, std::span<const Vec2> points, float width, Color color) {`

## Line 55

````cpp
/// The SHOWCASE layer: what the script steers by. A shuttle: each agent's stops in the order
````

Before: `void draw_showcase(Runtime &runtime, const Application &application, const Showcase &showcase) {`

## Line 56

````cpp
/// it visits them, with a dot at each and a ring at the one it heads for or holds at. A follow
````

Before: `void draw_showcase(Runtime &runtime, const Application &application, const Showcase &showcase) {`

## Line 57

````cpp
/// script: each lure's loop with the lure on it, and each agent's slot where it is now, tied
````

Before: `void draw_showcase(Runtime &runtime, const Application &application, const Showcase &showcase) {`

## Line 58

````cpp
/// to the agent as drawn, so the formation shows and how loosely it is held.
````

Before: `void draw_showcase(Runtime &runtime, const Application &application, const Showcase &showcase) {`

## Line 102

````cpp
/// The outline of `body`: a circle, a polygon or a box, at a two-pixel width.
````

Before: `void draw_outline(Runtime &runtime, const Body &body, Color color) {`

## Line 116

````cpp
/// Draws `body` in the color of its motion, the player's own, with its heading over a body
````

Before: `void draw_scene_body(Runtime &runtime, const Body &body, bool is_player) {`

## Line 117

````cpp
/// that moves.
````

Before: `void draw_scene_body(Runtime &runtime, const Body &body, bool is_player) {`

## Line 147

````cpp
/// The statistics line of `overlays` for `application`.
````

Before: `std::string statistics_text(const Application &application, const FrameOverlays &overlays) {`

## Line 161

````cpp
// What the time controls and the UPS row did to time is not visible in the simulation itself.
````

Before: `if (application.paused())`

## Line 172

````cpp
/// The bodies in the order they are drawn: the movers in mover order, then the terrain in
````

Before: `std::vector<BodyHandle> drawing_order(const Simulation &simulation) {`

## Line 173

````cpp
/// loaded order. Not the world's order, which removals shuffle, so that bodies that overlap on
````

Before: `std::vector<BodyHandle> drawing_order(const Simulation &simulation) {`

## Line 174

````cpp
/// screen stack the same way whatever streaming did.
````

Before: `std::vector<BodyHandle> drawing_order(const Simulation &simulation) {`

## Line 181

````cpp
// namespace
````

Before: `void render(Runtime &runtime, const Application &application, const Layers &layers,`

## Line 189

````cpp
// A moving body as drawn: its interpolated pose; fixed terrain never moves.
````

Before: `const auto presented = [&](BodyHandle handle, const Body &body) {`

## Line 200

````cpp
// The camera follows the drawn player, or the drawn agent it is locked on, not the
````

Before: `const bool streamed = simulation.scenario() == Scenario::terrain;`

## Line 201

````cpp
// simulated one, or that body would jitter on screen. Only for this frame's drawing: the
````

Before: `const bool streamed = simulation.scenario() == Scenario::terrain;`

## Line 202

````cpp
// session keeps its camera.
````

Before: `const bool streamed = simulation.scenario() == Scenario::terrain;`

## Line 206

````cpp
// Distant Ghost terrain is sampled for presentation only; it owns no physics or agents.
````

Before: `if (streamed && !simulation.following()) {`

## Line 213

````cpp
// The preview's chunks are in world coordinates; the view in the simulation's.
````

Before: `for (const auto &[coordinate, bodies] : simulation.streamer().preview().chunks())`

## Line 222

````cpp
// Each route the PATHS layer shows, by the mover index of the body that follows it, which
````

Before: `std::vector<std::span<const Vec2>> routes;`

## Line 223

````cpp
// is its index in `drawn`.
````

Before: `std::vector<std::span<const Vec2>> routes;`

## Line 236

````cpp
// A body's velocity as its share of MAX SPEED.
````

Before: `const auto velocity_arrow_of = [&](Vec2 velocity) {`

## Line 240

````cpp
// One arrow of FORCES: a force as its share of ACCELERATION, its color and its style.
````

Before: `struct ForceArrow {`

## Line 246

````cpp
// The parts of FORCES that are on, for body `body`; none for a body that was not steered
````

Before: `const auto forces_of = [&](BodyHandle body) {`

## Line 247

````cpp
// in the last tick. RESULT comes first and is the widest, so the parts are drawn inside it
````

Before: `const auto forces_of = [&](BodyHandle body) {`

## Line 248

````cpp
// and a part that decides the result alone shows in its own color with a white edge.
````

Before: `const auto forces_of = [&](BodyHandle body) {`

## Line 268

````cpp
// The bodies whose motion aids show: what the simulation recorded in the last tick, or for a
````

Before: `const auto aided = [&](BodyHandle body) {`

## Line 269

````cpp
// trail what the application kept.
````

Before: `const auto aided = [&](BodyHandle body) {`

## Line 286

````cpp
// The start of the body's own route, over this body only, up to its inner radius so
````

Before: `if (id < routes.size() && !routes[id].empty())`

## Line 287

````cpp
// it never reaches a neighbor: the bodies drawn after it cover it again where they
````

Before: `if (id < routes.size() && !routes[id].empty())`

## Line 288

````cpp
// overlap.
````

Before: `if (id < routes.size() && !routes[id].empty())`

## Line 298

````cpp
// Terrain first, then every route, then whatever moves, so no route hides a player or an
````

Before: `draw_bodies(Bodies::fixed);`

## Line 299

````cpp
// agent: a route is long, and a piece of it under a body is no loss. The velocity vectors
````

Before: `draw_bodies(Bodies::fixed);`

## Line 300

````cpp
// and the steering forces follow over the bodies: they are short, and one that ends under a
````

Before: `draw_bodies(Bodies::fixed);`

## Line 301

````cpp
// neighbor would not say how it ends.
````

Before: `draw_bodies(Bodies::fixed);`

## Line 306

````cpp
// The aids under the bodies: what steering sensed, where the body was and the line to the
````

Before: `const float aid_width = runtime.camera.world_length(aid_line_pixels);`

## Line 307

````cpp
// neighbor it answers.
````

Before: `const float aid_width = runtime.camera.world_length(aid_line_pixels);`

## Line 330

````cpp
// Over the bodies: each moving body's velocity, the parts of its steering and the velocity
````

Before: `for (const auto handle : drawn) {`

## Line 331

````cpp
// its steering wants.
````

Before: `for (const auto handle : drawn) {`

## Line 346

````cpp
// Over the bodies: where the body and its neighbor are predicted to touch, and when.
````

Before: `for (std::size_t id = 0; layers.shows(Layer::encounter) && id < drawn.size(); ++id)`

## Line 354

````cpp
// Beside the agent's outline, above and to the right of it, clear of the neighbor's.
````

Before: `const float radius = runtime.camera.pixels_per_unit * bounding_radius(agent);`

## Line 361

````cpp
// Every awake agent is tied to its home; the range itself would clutter the view for
````

Before: `const float width = runtime.camera.world_length(1);`

## Line 362

````cpp
// a whole crowd, so only the selected agent shows it.
````

Before: `const float width = runtime.camera.world_length(1);`

## Line 381

````cpp
// Where an arrow of the selected agent ends at its limit, while one shows.
````

Before: `if (layers.shows(Layer::velocity) || layers.shows(Layer::forces) ||`

## Line 428

````cpp
// Between the inner edges of the left corner's controls and the right corner's.
````

Before: `float left = 0, right = viewport.x;`

## Line 440

````cpp
// The glyphs are 7 pixels high at scale 1, centered in the band.
````

Before: `return {band, {band.corner.x + hud::margin, band.center().y - 3.5f * scale}, scale};`

## Line 465

````cpp
// As render() draws them: the terrain, then whatever moves, so a mover lies on top.
````

Before: `for (const bool moving : {false, true})`

## Line 490

````cpp
// The touch controls, over the statistics and under the menu, as render() draws them: the
````

Before: `if (overlays.controls && overlays.controls->shown()) {`

## Line 491

````cpp
// move stick, then the turn buttons (touch_controls()).
````

Before: `if (overlays.controls && overlays.controls->shown()) {`

## Line 503

````cpp
// Where draw_inspector() puts the inspector and the frame-time graph.
````

Before: `const float scale = kinetra::inspector_graph_scale(*overlays.menu, viewport);`

## Line 536

````cpp
/// The speed part of the summary, with its separator: empty at the base rate, else the
````

Before: `std::string speed_text(const Application &application) {`

## Line 537

````cpp
/// factor, such as ` 1/4x`.
````

Before: `std::string speed_text(const Application &application) {`

## Line 542

````cpp
/// The `systems off` part of the summary, with its separator; empty while every system runs.
````

Before: `std::string systems_off_text(const Application &application) {`

## Line 547

````cpp
// namespace
````

Before: `std::string status_text(const Application &application, const Layers &layers) {`

## Line 563

````cpp
// namespace demo
````
