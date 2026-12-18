# Comments of labs/demo/src/presentation/scene_file.cpp

Raw material, not published: the comments removed from `labs/demo/src/presentation/scene_file.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````cpp
/// Where every point of a scene lies: the field inside the frame walls.
````

Before: `constexpr Aabb field = Simulation::scenario_area;`

## Line 28

````cpp
/// A wall's half size, a slot's offset: at most the field's own size.
````

Before: `constexpr Aabb sizes{{0.01f, 0.01f}, {44, 28}};`

## Line 31

````cpp
/// The longest pause at a stop or point, in seconds; the fastest lure, in units per second;
````

Before: `constexpr double longest_pause = 60;`

## Line 32

````cpp
/// the farthest a lure starts along its loop, in world units.
````

Before: `constexpr double longest_pause = 60;`

## Line 36

````cpp
/// The most points of a shuttle's stops or a lure's loop, and the most lures.
````

Before: `constexpr std::size_t most_points = 256;`

## Line 41

````cpp
/// `value` as the shortest decimal that reads back to the same float: 0.55f is written 0.55,
````

Before: `json number(float value) {`

## Line 42

````cpp
/// not as the double it widens to.
````

Before: `json number(float value) {`

## Line 99

````cpp
/// The points of `value`, an array of `fewest` to `most` points inside the field.
````

Before: `std::vector<Vec2> read_points(const SceneValue &value, std::size_t fewest, std::size_t most = most_points) {`

## Line 113

````cpp
// One list of stops per agent, each of two or more: what Showcase::shuttle() takes.
````

Before: `for (const auto &stops : fields.array("stops", agents, agents))`

## Line 180

````cpp
// A second script besides the first is a field not asked for.
````

Before: `fields.finish();`

## Line 200

````cpp
// namespace
````

Before: `std::string scene_json(const SceneLayout &layout, std::string_view name, std::string_view summary) {`

## Line 245

````cpp
// namespace demo
````
