# Comments of labs/demo/include/demo/world/scene_layout.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/scene_layout.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// A fixed wall of a scene besides its frame: a box with `half_size`, or a circle with
````

Before: `struct Wall {`

## Line 18

````cpp
/// `radius`, around `center`, in world units.
````

Before: `struct Wall {`

## Line 20

````cpp
/// The two shapes a wall takes.
````

Before: `enum class Shape : std::uint8_t { box, circle };`

## Line 25

````cpp
/// Half the width and the height of a box; unused for a circle.
````

Before: `kinetra::Vec2 half_size{};`

## Line 27

````cpp
/// Radius of a circle; unused for a box.
````

Before: `float radius{};`

## Line 30

````cpp
/// A box of half size `half` around `at`.
````

Before: `static Wall box(kinetra::Vec2 at, kinetra::Vec2 half) { return {Shape::box, at, half, 0}; }`

## Line 32

````cpp
/// A circle of radius `size` around `at`.
````

Before: `static Wall circle(kinetra::Vec2 at, float size) { return {Shape::circle, at, {}, size}; }`

## Line 38

````cpp
/// The arguments of Showcase::shuttle(), as data: agent i cycles through `stops[i]`.
````

Before: `struct ShuttlePlan {`

## Line 42

````cpp
/// Seconds each agent waits at a stop.
````

Before: `float pause{};`

## Line 46

````cpp
/// The arguments of Showcase::roam(), as data, without the seed and the number of agents: the
````

Before: `struct RoamPlan {`

## Line 47

````cpp
/// points come from the run's seed, and every agent of the scene roams.
````

Before: `struct RoamPlan {`

## Line 50

````cpp
/// Seconds each agent holds at a point.
````

Before: `float pause{};`

## Line 54

````cpp
/// The arguments of Showcase::follow(), as data: agent i follows `slots[i]` of `lures`.
````

Before: `struct FollowPlan {`

## Line 58

````cpp
/// Whether the slots turn with their lure's heading, as in a formation.
````

Before: `bool rotate{};`

## Line 62

````cpp
/// The script that moves the agents of a scene: one of the three a Showcase runs.
````

Before: `using ScriptPlan = std::variant<ShuttlePlan, RoamPlan, FollowPlan>;`

## Line 65

````cpp
/// What an authored scene places inside its frame, as data: the walls, the player's start, the
````

Before: `struct SceneLayout {`

## Line 66

````cpp
/// agents' homes and size, and the script that moves them. A built-in scene is one value of it
````

Before: `struct SceneLayout {`

## Line 67

````cpp
/// (builtin_layout()); a scene file is another (#502). Agent i starts at `homes[i]` and is agent
````

Before: `struct SceneLayout {`

## Line 68

````cpp
/// i of the script. Positions are world units inside the scene's field, Simulation's
````

Before: `struct SceneLayout {`

## Line 69

````cpp
/// scenario_area.
````

Before: `struct SceneLayout {`

## Line 74

````cpp
/// Radius of every agent.
````

Before: `float radius{0.55f};`

## Line 76

````cpp
/// Whether the scene holds GRAVITY's slanted platforms and falling shapes.
````

Before: `bool props{};`

## Line 78

````cpp
/// The script; none leaves the agents to the player.
````

Before: `std::optional<ScriptPlan> script;`

## Line 82

````cpp
/// The Showcase that runs `plan` for `agents` agents; a roam script draws its points from
````

Before: `Showcase build_showcase(const ScriptPlan &plan, std::size_t agents, std::uint32_t seed);`

## Line 83

````cpp
/// `seed`. Throws std::invalid_argument when a shuttle's stops or a follow script's slots are
````

Before: `Showcase build_showcase(const ScriptPlan &plan, std::size_t agents, std::uint32_t seed);`

## Line 84

````cpp
/// not one per agent, and what the Showcase's factory throws for the plan.
````

Before: `Showcase build_showcase(const ScriptPlan &plan, std::size_t agents, std::uint32_t seed);`

## Line 87

````cpp
/// The layout of built-in scene `scenario`, the same for every seed: the maze, the sampled
````

Before: `SceneLayout builtin_layout(Scenario scenario);`

## Line 88

````cpp
/// loops and the follow scenes' homes at their first slots are computed here, so the layout
````

Before: `SceneLayout builtin_layout(Scenario scenario);`

## Line 89

````cpp
/// holds explicit points. Throws std::invalid_argument for Scenario::terrain, which has no
````

Before: `SceneLayout builtin_layout(Scenario scenario);`

## Line 90

````cpp
/// fixed layout.
````

Before: `SceneLayout builtin_layout(Scenario scenario);`

## Line 93

````cpp
// namespace demo
````
