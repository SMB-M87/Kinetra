# Comments of labs/dotio/include/dotio/debug/layers.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/debug/layers.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// The colors of the debug layers that are drawn in one color, for their menu rows.
````

Before: `namespace layer_color {`

## Line 13

````cpp
/// The parts of FORCES: what the AI state applied pink, which is no state's color; the
````

Before: `inline constexpr kinetra::Color state_force{1, 0.4f, 0.9f}, passing_force{0.2f, 0.9f, 1},`

## Line 14

````cpp
/// approach to a passing target cyan; the push out of neighbors violet; the result of them
````

Before: `inline constexpr kinetra::Color state_force{1, 0.4f, 0.9f}, passing_force{0.2f, 0.9f, 1},`

## Line 15

````cpp
/// white, as in every lab.
````

Before: `inline constexpr kinetra::Color state_force{1, 0.4f, 0.9f}, passing_force{0.2f, 0.9f, 1},`

## Line 18

````cpp
/// The parts of AIDS, as in Demo where the colors allow: the passing partner orange, since
````

Before: `inline constexpr kinetra::Color encounter{1, 0.55f, 0.1f}, wanted{0.2f, 0.95f, 0.8f}, trail{0.8f, 0.8f, 0.8f},`

## Line 19

````cpp
/// pink is STATE's; the wanted velocity teal, the trail light gray and the searched cells
````

Before: `inline constexpr kinetra::Color encounter{1, 0.55f, 0.1f}, wanted{0.2f, 0.95f, 0.8f}, trail{0.8f, 0.8f, 0.8f},`

## Line 20

````cpp
/// pale amber.
````

Before: `inline constexpr kinetra::Color encounter{1, 0.55f, 0.1f}, wanted{0.2f, 0.95f, 0.8f}, trail{0.8f, 0.8f, 0.8f},`

## Line 23

````cpp
// namespace layer_color
````

Before: `enum class Layer {`

## Line 25

````cpp
/// Dotio's debug layers, in the order of their menu rows. FORCES, AIDS and PATHS have parts,
````

Before: `enum class Layer {`

## Line 26

````cpp
/// which follow them (parent_layer); a part is drawn only while it and its layer are on. The
````

Before: `enum class Layer {`

## Line 27

````cpp
/// presentation draws what is on, in Debug Mode only.
````

Before: `enum class Layer {`

## Line 29

````cpp
/// VELOCITY: the velocity arrow of every body.
````

Before: `velocity,`

## Line 31

````cpp
/// FORCES, and its parts, each drawn as its share of the enemy's steering limit: what the
````

Before: `forces,`

## Line 32

````cpp
/// AI state applied in the last update; the approach to a passing target, which replaces
````

Before: `forces,`

## Line 33

````cpp
/// the state's part; the push out of the neighbors the enemy touches; and the result,
````

Before: `forces,`

## Line 34

````cpp
/// their sum.
````

Before: `forces,`

## Line 40

````cpp
/// AIDS, and its parts: for the selected enemy, or with `all_bodies` for every one, the
````

Before: `aids,`

## Line 41

````cpp
/// partner of its planned pass, the velocity it wants as its share of the speed it can
````

Before: `aids,`

## Line 42

````cpp
/// reach, its trail and the neighbor cells it searched for enemies to push out of.
````

Before: `aids,`

## Line 49

````cpp
/// PATHS, and its parts: the routes of the enemies in the wander, pursue, kamikaze and
````

Before: `paths,`

## Line 50

````cpp
/// recover state (RECOVERY in the menu).
````

Before: `paths,`

## Line 56

````cpp
/// COLLISION SHAPES.
````

Before: `collision_shapes,`

## Line 58

````cpp
/// ACTIVE AGENTS: a dot on every enemy that is not frozen.
````

Before: `active_agents,`

## Line 60

````cpp
/// AI STATES: the label of every enemy's state.
````

Before: `ai_states,`

## Line 62

````cpp
/// HIDING HITS: for a recovering enemy, where the line to the player meets a wall.
````

Before: `hiding_hits,`

## Line 65

````cpp
/// The number of layers, parts included.
````

Before: `inline constexpr std::size_t layer_count = 21;`

## Line 68

````cpp
/// The layer `layer` is a part of, or `layer` itself when it is no part.
````

Before: `constexpr Layer parent_layer(Layer layer) {`

## Line 92

````cpp
/// Which of Dotio's debug layers and parts the debug menu has on, as one set: the menu's rows
````

Before: `using Layers = kinetra::LayerSet<Layer, layer_count, parent_layer>;`

## Line 93

````cpp
/// change it (debug_menu) and the presentation reads it. STATISTICS and FRAME TIMES are rows
````

Before: `using Layers = kinetra::LayerSet<Layer, layer_count, parent_layer>;`

## Line 94

````cpp
/// of the settings panel, not layers (Application::statistics, Application::frame_times).
````

Before: `using Layers = kinetra::LayerSet<Layer, layer_count, parent_layer>;`

## Line 97

````cpp
/// The set a new game starts with: no layer on, and the parts of FORCES and AIDS selected
````

Before: `inline constexpr Layers starting_layers{Layer::state_force,  Layer::passing_force, Layer::separation_force,`

## Line 98

````cpp
/// except ALL BODIES, so a layer shows them all when it is switched on.
````

Before: `inline constexpr Layers starting_layers{Layer::state_force,  Layer::passing_force, Layer::separation_force,`

## Line 102

````cpp
// namespace dotio
````
