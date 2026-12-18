# Comments of labs/demo/include/demo/presentation/scene_file.h

Raw material, not published: the comments removed from `labs/demo/include/demo/presentation/scene_file.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Demo's scene as a file a person edits (#502): a SceneLayout in the shared scene envelope
````

Before: `namespace demo {`

## Line 14

````cpp
/// (kinetra_lab/scene_file.h), format `demo.scene`. Its JSON mapping is presentation; the
````

Before: `namespace demo {`

## Line 15

````cpp
/// layout it reads is logic's data, which Simulation's constructor of a layout builds a world
````

Before: `namespace demo {`

## Line 16

````cpp
/// from. The format and its limits are in labs/demo/README.md, "Scene files".
````

Before: `namespace demo {`

## Line 19

````cpp
/// The lab name of Demo's scene entries: a person's scenes are `demo/scenes/<slug>.json`.
````

Before: `inline constexpr std::string_view scene_lab = "demo";`

## Line 21

````cpp
/// The envelope's format of a Demo scene file, and its current version.
````

Before: `inline constexpr std::string_view scene_format = "demo.scene";`

## Line 25

````cpp
/// The most agents and walls a scene file holds: the engine's comfortable range, so a friend's
````

Before: `inline constexpr std::size_t scene_most_agents = 200;`

## Line 26

````cpp
/// file cannot stall the program.
````

Before: `inline constexpr std::size_t scene_most_agents = 200;`

## Line 29

````cpp
/// The range of an agent's radius in a scene file, in world units.
````

Before: `inline constexpr double scene_smallest_radius = 0.2;`

## Line 33

````cpp
/// What read_scene() found in a scene file.
````

Before: `struct SceneFile {`

## Line 35

````cpp
/// The envelope's name and summary.
````

Before: `std::string name, summary;`

## Line 37

````cpp
/// The layout the file holds; only meaningful when `problems` is empty.
````

Before: `SceneLayout layout;`

## Line 39

````cpp
/// Every problem of the envelope and the data, each with its JSON pointer.
````

Before: `std::vector<kinetra_lab::SceneProblem> problems;`

## Line 42

````cpp
/// Whether the scene plays: the file has no problem.
````

Before: `[[nodiscard]] bool playable() const { return problems.empty(); }`

## Line 46

````cpp
/// The text of a scene file holding `layout`, named `name` with `summary`: the envelope of
````

Before: `[[nodiscard]] std::string scene_json(const SceneLayout &layout, std::string_view name,`

## Line 47

````cpp
/// kinetra_lab::encode_scene(), every number the shortest decimal that reads back to the same
````

Before: `[[nodiscard]] std::string scene_json(const SceneLayout &layout, std::string_view name,`

## Line 48

````cpp
/// float, so that read_scene() gives an equal layout and the same world.
````

Before: `[[nodiscard]] std::string scene_json(const SceneLayout &layout, std::string_view name,`

## Line 52

````cpp
/// Reads a scene file's text: the envelope (kinetra_lab::decode_scene()) and its data
````

Before: `[[nodiscard]] SceneFile read_scene(std::string_view text);`

## Line 53

````cpp
/// (read_scene_data()). Never throws for what the text holds.
````

Before: `[[nodiscard]] SceneFile read_scene(std::string_view text);`

## Line 56

````cpp
/// Reads the `data` of a Demo scene file into a layout, adding every problem to `problems`:
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 57

````cpp
/// an unknown or misspelt field, a wrong type, a value out of range, more than
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 58

````cpp
/// scene_most_agents agents or scene_most_walls walls, a point outside the field
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 59

````cpp
/// (Simulation::scenario_area), a radius outside scene_smallest_radius to
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 60

````cpp
/// scene_largest_radius, a pause or speed that is not positive where it must be, and stops or
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 61

````cpp
/// slots that are not one per agent. A layout read without problems builds a world without
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 62

````cpp
/// throwing. As a kinetra_lab::SceneCheck it lists a person's scenes (user_scenes()).
````

Before: `SceneLayout read_scene_data(const nlohmann::json &data, std::vector<kinetra_lab::SceneProblem> &problems);`

## Line 65

````cpp
// namespace demo
````
