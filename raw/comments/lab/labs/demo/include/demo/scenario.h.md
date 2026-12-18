# Comments of labs/demo/include/demo/scenario.h

Raw material, not published: the comments removed from `labs/demo/include/demo/scenario.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Initial agents of a Demo started without an --agents option.
````

Before: `inline constexpr int default_agent_count = 48;`

## Line 11

````cpp
/// Demo environments in launcher order. Terrain runs the streamed sandbox; from Maze on, every
````

Before: `enum class Scenario {`

## Line 12

````cpp
/// scenario is a showcase whose agents repeat their motion on their own.
````

Before: `enum class Scenario {`

## Line 28

````cpp
/// Scenario labels in launcher order.
````

Before: `std::vector<std::string> scenario_labels();`

## Line 30

````cpp
/// The display label, or std::out_of_range for an invalid scenario.
````

Before: `std::string_view scenario_label(Scenario scenario);`

## Line 32

````cpp
/// One line on what the scenario shows, for the launcher's preview card; std::out_of_range for
````

Before: `std::string_view scenario_summary(Scenario scenario);`

## Line 33

````cpp
/// an invalid scenario.
````

Before: `std::string_view scenario_summary(Scenario scenario);`

## Line 35

````cpp
/// Resolves a menu index; throws std::out_of_range if no scenario has that index.
````

Before: `Scenario scenario_at(std::size_t index);`

## Line 37

````cpp
/// Resolves a lowercase CLI name; throws std::invalid_argument for unknown names.
````

Before: `Scenario parse_scenario(std::string_view name);`

## Line 39

````cpp
// namespace demo
````
