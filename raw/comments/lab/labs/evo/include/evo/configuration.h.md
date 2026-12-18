# Comments of labs/evo/include/evo/configuration.h

Raw material, not published: the comments removed from `labs/evo/include/evo/configuration.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
// Which of Evo's configurations a world is, as the launcher offers them and the window names
````

Before: `#include "evo/world.h"`

## Line 4

````cpp
// them, with the explain card that says what the world tests (SMB-M87/Kinetra-Lab#643).
````

Before: `#include "evo/world.h"`

## Line 17

````cpp
/// The worlds the launcher starts, by its index (launcher::EvoHabitat): the four habitats,
````

Before: `enum class Configuration {`

## Line 18

````cpp
/// the meadow and the maze with hunters, the rift with tools, the meadow with camps, the open
````

Before: `enum class Configuration {`

## Line 19

````cpp
/// world of the release, the settlers, a meadow with camps and no hunters, and one line, the
````

Before: `enum class Configuration {`

## Line 20

````cpp
/// settlers' meadow founded by one grazer whose name the seed draws (line_name()) (direction D, #945).
````

Before: `enum class Configuration {`

## Line 33

````cpp
/// Every configuration, in the order of the enumeration.
````

Before: `inline constexpr std::array<Configuration, 10> configurations{Configuration::meadow,`

## Line 45

````cpp
/// The configuration that `settings` runs, or the nearest one for a mix the launcher does not
````

Before: `Configuration configuration_of(const WorldSettings &settings);`

## Line 46

````cpp
/// offer (the program's options combine freely): the open habitat is the open world; the rift
````

Before: `Configuration configuration_of(const WorldSettings &settings);`

## Line 47

````cpp
/// is the rift with tools when it has tools; a settling meadow is the meadow with camps with
````

Before: `Configuration configuration_of(const WorldSettings &settings);`

## Line 48

````cpp
/// hunters and the settlers without, unless one founder started it with no rescue and no
````

Before: `Configuration configuration_of(const WorldSettings &settings);`

## Line 49

````cpp
/// hunters, which is one line; a meadow or maze with hunters is its hunters' configuration;
````

Before: `Configuration configuration_of(const WorldSettings &settings);`

## Line 50

````cpp
/// else the bare habitat.
````

Before: `Configuration configuration_of(const WorldSettings &settings);`

## Line 52

````cpp
/// The name the window shows for `configuration`, in capitals, as the launcher's row spells
````

Before: `std::string_view configuration_label(Configuration configuration);`

## Line 53

````cpp
/// it: `MEADOW WITH HUNTERS`, `OPEN WORLD`.
````

Before: `std::string_view configuration_label(Configuration configuration);`

## Line 55

````cpp
/// The id of the explain card of `configuration`, `evo.habitat.<name>`, such as
````

Before: `std::string_view configuration_card(Configuration configuration);`

## Line 56

````cpp
/// `evo.habitat.maze_with_hunters`: what the world is, what it tests and what to watch for
````

Before: `std::string_view configuration_card(Configuration configuration);`

## Line 57

````cpp
/// (labs/evo/docs/cards.md, "The worlds").
````

Before: `std::string_view configuration_card(Configuration configuration);`

## Line 59

````cpp
/// The explain card of `configuration` (configuration_card()), as the launcher shows it on the
````

Before: `kinetra::ui::ExplainCard configuration_explain_card(Configuration configuration);`

## Line 60

````cpp
/// row that starts the world. Throws std::logic_error when the docs lack it.
````

Before: `kinetra::ui::ExplainCard configuration_explain_card(Configuration configuration);`

## Line 63

````cpp
/// Makes `settings` a world of one line (#945, #1032): one grazer founder, no grazer walks in
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 64

````cpp
/// when the line thins, so it may die out, and a sparse meadow that grows back slowly, which
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 65

````cpp
/// keeps the line a family of about ten by the first night with FIRE and HUT on time (#999,
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 66

````cpp
/// findings.md#a-sparse-meadow-for-one-line); and night and day with the hunters that come by
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 67

````cpp
/// night, kept off by a fire's light (NightSettings, #1048, findings.md#night-and-day-for-one-line),
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 68

````cpp
/// so no hunter of its own and no hunter rescue. The program's `--one-founder` and the
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 69

````cpp
/// launcher's ONE LINE both found their world with it. Leaves everything else alone.
````

Before: `void found_one_line(WorldSettings &settings);`

## Line 71

````cpp
/// The settings of ONE LINE as the launcher founds it: the settling meadow without hunters by day,
````

Before: `WorldSettings one_line_settings();`

## Line 72

````cpp
/// moving as founded worlds do (default_movement), made one line by found_one_line(). The same
````

Before: `WorldSettings one_line_settings();`

## Line 73

````cpp
/// world as `kinetra_evo --graduates --settle --one-founder` founds, given the same founders.
````

Before: `WorldSettings one_line_settings();`

## Line 75

````cpp
/// The food of a world of one line (found_one_line()).
````

Before: `inline constexpr float one_line_food_per_second = 2;`

## Line 79

````cpp
/// The names a seed can give the founder of one line (#1050): short, in capitals, none of the
````

Before: `extern const std::array<std::string_view, 48> line_names;`

## Line 80

````cpp
/// names the camera gives at a hand-over (TOLA, KAI, ...) nor the first child's BO.
````

Before: `extern const std::array<std::string_view, 48> line_names;`

## Line 82

````cpp
/// The name of the founder of one line in a world of `seed` (#1050): one draw
````

Before: `std::string_view line_name(std::uint32_t seed);`

## Line 83

````cpp
/// (kinetra::uniform_index) from a generator of its own, seeded `seed + name_stream`, so the
````

Before: `std::string_view line_name(std::uint32_t seed);`

## Line 84

````cpp
/// world's streams do not move and a seed keeps its run. The same seed gives the same name on
````

Before: `std::string_view line_name(std::uint32_t seed);`

## Line 85

````cpp
/// every platform; seed 1 gives the name the tests record.
````

Before: `std::string_view line_name(std::uint32_t seed);`

## Line 87

````cpp
/// `name` (in capitals, as line_name() gives it) as a sentence writes it: "Yara".
````

Before: `std::string written_name(std::string_view name);`

## Line 89

````cpp
// namespace evo
````
