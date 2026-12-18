# Comments of labs/demo/include/demo/debug/layers.h

Raw material, not published: the comments removed from `labs/demo/include/demo/debug/layers.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The Demo's debug layers: which exist, which is a part of which, what a session starts with,
````

Before: `#include <kinetra/view/input.h>`

## Line 3

````cpp
// and their colors. The debug menu's rows switch them (demo/debug/menu.h); the renderer and
````

Before: `#include <kinetra/view/input.h>`

## Line 4

````cpp
// the status line read them.
````

Before: `#include <kinetra/view/input.h>`

## Line 13

````cpp
/// The colors of the Demo's debug layers: what the renderer draws them in and what their
````

Before: `namespace layer_color {`

## Line 14

````cpp
/// menu rows show as swatches.
````

Before: `namespace layer_color {`

## Line 18

````cpp
/// The parts of FORCES, as i4sim draws its seek and collision forces: seek green, avoidance
````

Before: `inline constexpr kinetra::Color seek_force{0, 1, 0}, avoidance_force{1, 0.15f, 0.15f},`

## Line 19

````cpp
/// red; separation violet; the result of them white, as in every lab.
````

Before: `inline constexpr kinetra::Color seek_force{0, 1, 0}, avoidance_force{1, 0.15f, 0.15f},`

## Line 22

````cpp
/// The parts of AIDS: the predicted encounter pink, the wanted velocity teal, the trail
````

Before: `inline constexpr kinetra::Color encounter{1, 0.25f, 0.6f}, wanted{0.2f, 0.95f, 0.8f}, trail{0.8f, 0.8f, 0.8f},`

## Line 23

````cpp
/// light gray and the sensing range pale amber, apart from every other layer's color.
````

Before: `inline constexpr kinetra::Color encounter{1, 0.25f, 0.6f}, wanted{0.2f, 0.95f, 0.8f}, trail{0.8f, 0.8f, 0.8f},`

## Line 26

````cpp
/// SHOWCASE: the default theme's first category color, so it follows a new pick of the
````

Before: `inline constexpr kinetra::Color showcase = kinetra::ui::default_theme().colors.categories[0];`

## Line 27

````cpp
/// default theme (#255).
````

Before: `inline constexpr kinetra::Color showcase = kinetra::ui::default_theme().colors.categories[0];`

## Line 29

````cpp
// namespace layer_color
````

Before: `enum class Layer {`

## Line 31

````cpp
/// The Demo's debug layers and their parts, in the order of the LAYERS rows.
````

Before: `enum class Layer {`

## Line 33

````cpp
/// VELOCITY: the velocity arrow of every mover, as long as its share of MAX SPEED.
````

Before: `velocity,`

## Line 35

````cpp
/// FORCES: the steering forces of every steered body, in the parts that are shown, each
````

Before: `forces,`

## Line 36

````cpp
/// as long as its share of ACCELERATION.
````

Before: `forces,`

## Line 38

````cpp
/// The parts of FORCES: seek toward the target, avoidance of neighbors and obstacles,
````

Before: `seek,`

## Line 39

````cpp
/// separation (legacy steering only), and the result, the acceleration that is applied
````

Before: `seek,`

## Line 40

````cpp
/// after all of them and the limit.
````

Before: `seek,`

## Line 45

````cpp
/// AIDS: the motion aids of the selected agent, or with ALL BODIES of every steered body.
````

Before: `aids,`

## Line 47

````cpp
/// The parts of AIDS: the neighbor behind a predicted encounter, the velocity the body
````

Before: `encounter,`

## Line 48

````cpp
/// wants as long as its share of MAX SPEED, its trail, its sensing range with the
````

Before: `encounter,`

## Line 49

````cpp
/// neighbors it took, and ALL BODIES, which aids every steered body instead of the
````

Before: `encounter,`

## Line 50

````cpp
/// selected agent.
````

Before: `encounter,`

## Line 56

````cpp
/// PATHS: the planned routes of the player and of agents that follow one.
````

Before: `paths,`

## Line 58

````cpp
/// COLLISION SHAPES: outlines of the collision shapes.
````

Before: `collision_shapes,`

## Line 60

````cpp
/// ACTIVE AGENTS: a dot on every agent that is awake.
````

Before: `active_agents,`

## Line 62

````cpp
/// HOME RANGE: a line from every awake agent to its home, and the home range of the
````

Before: `home_range,`

## Line 63

````cpp
/// selected agent.
````

Before: `home_range,`

## Line 65

````cpp
/// SHOWCASE: what the scenario's showcase script steers by: a shuttle's stops, a follow
````

Before: `showcase,`

## Line 66

````cpp
/// script's lures with their loops, and its formation slots.
````

Before: `showcase,`

## Line 69

````cpp
/// The number of values of Layer.
````

Before: `inline constexpr std::size_t layer_count = 17;`

## Line 72

````cpp
/// The layer `layer` is a part of: FORCES for its four parts, AIDS for its five, and the
````

Before: `constexpr Layer parent_layer(Layer layer) {`

## Line 73

````cpp
/// layer itself for every other.
````

Before: `constexpr Layer parent_layer(Layer layer) {`

## Line 92

````cpp
/// Which debug layers the Demo draws: the debug menu's one store of them. A part shows only
````

Before: `using Layers = kinetra::LayerSet<Layer, layer_count, parent_layer>;`

## Line 93

````cpp
/// while it and its layer are selected (`shows`).
````

Before: `using Layers = kinetra::LayerSet<Layer, layer_count, parent_layer>;`

## Line 96

````cpp
/// What a session starts with: VELOCITY and PATHS, so a scenario opens on motion and routes
````

Before: `inline constexpr Layers starting_layers{`

## Line 97

````cpp
/// without the clutter of the other layers, and every part of FORCES and AIDS except ALL
````

Before: `inline constexpr Layers starting_layers{`

## Line 98

````cpp
/// BODIES, so a layer switched on shows all of its parts.
````

Before: `inline constexpr Layers starting_layers{`

## Line 102

````cpp
// namespace demo
````
