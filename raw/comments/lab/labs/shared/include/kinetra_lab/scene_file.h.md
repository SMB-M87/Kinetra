# Comments of labs/shared/include/kinetra_lab/scene_file.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/scene_file.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Scene files: a lab's scene or balance as a JSON file a person edits, in one envelope for
````

Before: `namespace kinetra_lab {`

## Line 17

````cpp
/// every lab (`{"format", "version", "name", "summary", "data"}`), read by strict field readers
````

Before: `namespace kinetra_lab {`

## Line 18

````cpp
/// that list every problem with its place in the file. Presentation and composition roots use
````

Before: `namespace kinetra_lab {`

## Line 19

````cpp
/// it; logic never does, it only holds the values a file decodes to.
````

Before: `namespace kinetra_lab {`

## Line 22

````cpp
/// One thing wrong in a scene file: where, as a JSON pointer (`/data/agents/3/radius`, empty
````

Before: `struct SceneProblem {`

## Line 23

````cpp
/// for the whole file), and what, in words a person can act on (`0.05 is below 0.2`).
````

Before: `struct SceneProblem {`

## Line 27

````cpp
/// Whether place and message match.
````

Before: `friend bool operator==(const SceneProblem &, const SceneProblem &) = default;`

## Line 31

````cpp
/// `where: message`, or the message alone when `where` is empty: one problem as a line of text.
````

Before: `[[nodiscard]] std::string describe(const SceneProblem &problem);`

## Line 36

````cpp
/// One value of a scene file, possibly absent, at the JSON pointer `where`. Each reader returns
````

Before: `class SceneValue {`

## Line 37

````cpp
/// the value when it is present and valid; otherwise it adds one problem to the shared list and
````

Before: `class SceneValue {`

## Line 38

````cpp
/// returns the fallback. An absent value is no problem: it takes the fallback. Never throws for
````

Before: `class SceneValue {`

## Line 39

````cpp
/// what the file holds.
````

Before: `class SceneValue {`

## Line 42

````cpp
/// A reader of `value` (nullptr when absent) at `where`, adding problems to `problems`, which
````

Before: `SceneValue(const nlohmann::json *value, std::string where, std::vector<SceneProblem> &problems);`

## Line 43

````cpp
/// must outlive the reader.
````

Before: `SceneValue(const nlohmann::json *value, std::string where, std::vector<SceneProblem> &problems);`

## Line 46

````cpp
/// Whether the file holds this value.
````

Before: `[[nodiscard]] bool present() const { return value_ != nullptr; }`

## Line 48

````cpp
/// The JSON pointer of this value.
````

Before: `[[nodiscard]] const std::string &where() const { return where_; }`

## Line 50

````cpp
/// The value as the file holds it, nullptr when absent: for a check no reader covers.
````

Before: `[[nodiscard]] const nlohmann::json *raw() const { return value_; }`

## Line 52

````cpp
/// Adds a problem at this value's place, for a check no reader covers.
````

Before: `void problem(std::string message) const;`

## Line 55

````cpp
/// A finite number in `[low, high]`.
````

Before: `[[nodiscard]] double number(double low, double high, double fallback) const;`

## Line 57

````cpp
/// A whole number in `[low, high]`; a number with a fraction is a problem, `3.0` reads as 3.
````

Before: `[[nodiscard]] int integer(int low, int high, int fallback) const;`

## Line 59

````cpp
/// `true` or `false`.
````

Before: `[[nodiscard]] bool boolean(bool fallback) const;`

## Line 61

````cpp
/// A string of at most `longest` bytes.
````

Before: `[[nodiscard]] std::string text(std::size_t longest, std::string fallback) const;`

## Line 63

````cpp
/// One of `names`, returned as its index in `names`.
````

Before: `[[nodiscard]] std::size_t choice(std::initializer_list<std::string_view> names,`

## Line 66

````cpp
/// A point `[x, y]` of two finite numbers inside `area`, edges included.
````

Before: `[[nodiscard]] kinetra::Vec2 vec2(kinetra::Aabb area, kinetra::Vec2 fallback) const;`

## Line 68

````cpp
/// The fields of a JSON object; a reader of no fields when absent or not an object.
````

Before: `[[nodiscard]] SceneFields object() const;`

## Line 70

````cpp
/// The elements of a JSON array of `fewest` to `most` elements; none when it is not an
````

Before: `[[nodiscard]] std::vector<SceneValue> array(std::size_t fewest, std::size_t most) const;`

## Line 71

````cpp
/// array or has too many. An absent array is a problem when `fewest` is above zero, and so
````

Before: `[[nodiscard]] std::vector<SceneValue> array(std::size_t fewest, std::size_t most) const;`

## Line 72

````cpp
/// is one with too few elements, whose elements are still returned.
````

Before: `[[nodiscard]] std::vector<SceneValue> array(std::size_t fewest, std::size_t most) const;`

## Line 81

````cpp
/// A strict reader of one JSON object of a scene file. Each field is asked for by name, with its
````

Before: `class SceneFields {`

## Line 82

````cpp
/// range and the fallback that an absent field takes; `finish` then reports every name that was
````

Before: `class SceneFields {`

## Line 83

````cpp
/// not asked for, so a misspelt field is a problem rather than silently its default. A problem's
````

Before: `class SceneFields {`

## Line 84

````cpp
/// `where` is the object's pointer, a `/` and the field's name (`~` and `/` escaped as `~0` and
````

Before: `class SceneFields {`

## Line 85

````cpp
/// `~1`); an array's element adds `/<index>`.
````

Before: `class SceneFields {`

## Line 88

````cpp
/// A reader of `object` (nullptr for none) at `where`, adding problems to `problems`, which
````

Before: `SceneFields(const nlohmann::json *object, std::string where, std::vector<SceneProblem> &problems);`

## Line 89

````cpp
/// must outlive the reader. Pass `where` empty for the file's top level.
````

Before: `SceneFields(const nlohmann::json *object, std::string where, std::vector<SceneProblem> &problems);`

## Line 92

````cpp
/// Field `name`, marked as asked for; absent when the object has no such field.
````

Before: `[[nodiscard]] SceneValue field(std::string_view name);`

## Line 94

````cpp
/// Whether the object holds field `name` (does not mark it as asked for).
````

Before: `[[nodiscard]] bool has(std::string_view name) const;`

## Line 97

````cpp
/// `field(name).number(…)`, and likewise for the readers below.
````

Before: `[[nodiscard]] double number(std::string_view name, double low, double high, double fallback);`

## Line 108

````cpp
/// Adds the problem `is not a known field` at every field not asked for, sorted by name.
````

Before: `void finish();`

## Line 109

````cpp
/// Call it once, after the last field.
````

Before: `void finish();`

## Line 119

````cpp
/// What `decode_scene` found in a scene file's text.
````

Before: `struct DecodedScene {`

## Line 121

````cpp
/// The envelope's name and summary; empty when absent or invalid.
````

Before: `std::string name, summary;`

## Line 123

````cpp
/// The data in the current version (migrated when older); null unless `status` is `read` or
````

Before: `nlohmann::json data;`

## Line 124

````cpp
/// `migrated`.
````

Before: `nlohmann::json data;`

## Line 126

````cpp
/// `read`, `migrated`, `newer` (a newer build's file: no data) or `unreadable` (no JSON, not
````

Before: `Document::Read status{Document::Read::unreadable};`

## Line 127

````cpp
/// this format, no data object, or a failed migration or one that leaves no object); never
````

Before: `Document::Read status{Document::Read::unreadable};`

## Line 128

````cpp
/// `fresh`.
````

Before: `Document::Read status{Document::Read::unreadable};`

## Line 130

````cpp
/// Every problem of the envelope. The lab's own reader adds those of `data`; a scene plays
````

Before: `std::vector<SceneProblem> problems;`

## Line 131

````cpp
/// only when the list ends up empty.
````

Before: `std::vector<SceneProblem> problems;`

## Line 135

````cpp
/// The longest name and summary a scene file holds, in bytes.
````

Before: `inline constexpr std::size_t scene_name_longest = 60;`

## Line 139

````cpp
/// Reads the envelope of a scene file of format `format`, whose current version is one more than
````

Before: `[[nodiscard]] DecodedScene decode_scene(std::string_view text, std::string_view format,`

## Line 140

````cpp
/// the number of `migrations` (as a `Document`'s). Pure: it never touches a store, so a broken or
````

Before: `[[nodiscard]] DecodedScene decode_scene(std::string_view text, std::string_view format,`

## Line 141

````cpp
/// newer file stays where the person keeps it. Broken JSON is one problem naming its line and
````

Before: `[[nodiscard]] DecodedScene decode_scene(std::string_view text, std::string_view format,`

## Line 142

````cpp
/// column; a missing or overlong name, a summary that is not text and any field besides the
````

Before: `[[nodiscard]] DecodedScene decode_scene(std::string_view text, std::string_view format,`

## Line 143

````cpp
/// five (except in a newer build's file) are problems too, but leave the data readable.
````

Before: `[[nodiscard]] DecodedScene decode_scene(std::string_view text, std::string_view format,`

## Line 147

````cpp
/// The text of a scene file: the envelope with `data` as given, two-space indented, the
````

Before: `[[nodiscard]] std::string encode_scene(std::string_view format, int version, std::string_view name,`

## Line 148

````cpp
/// envelope's keys in the order format, version, name, summary, data and those of `data`
````

Before: `[[nodiscard]] std::string encode_scene(std::string_view format, int version, std::string_view name,`

## Line 149

````cpp
/// sorted, ending in a newline. The same value always gives the same text, so a file diffs well.
````

Before: `[[nodiscard]] std::string encode_scene(std::string_view format, int version, std::string_view name,`

## Line 153

````cpp
/// The longest slug `scene_slug` makes.
````

Before: `inline constexpr std::size_t scene_slug_longest = 40;`

## Line 156

````cpp
/// A scene's name as part of an entry name: ASCII letters lowercased, digits kept, every run of
````

Before: `[[nodiscard]] std::string scene_slug(std::string_view name);`

## Line 157

````cpp
/// other characters one `-`, no `-` at either end, at most `scene_slug_longest` characters;
````

Before: `[[nodiscard]] std::string scene_slug(std::string_view name);`

## Line 158

````cpp
/// `scene` when nothing remains. `Big Maze #2` gives `big-maze-2`.
````

Before: `[[nodiscard]] std::string scene_slug(std::string_view name);`

## Line 161

````cpp
/// The store entry of the scene `name` of lab `lab`: `<lab>/scenes/<slug>.json`. Throws
````

Before: `[[nodiscard]] std::string scene_entry(std::string_view lab, std::string_view name);`

## Line 162

````cpp
/// std::invalid_argument when `lab` is not a valid entry segment.
````

Before: `[[nodiscard]] std::string scene_entry(std::string_view lab, std::string_view name);`

## Line 165

````cpp
/// One of a person's scene files in a store, as a list shows it.
````

Before: `struct UserScene {`

## Line 167

````cpp
/// Its entry name, `<lab>/scenes/<file>.json`.
````

Before: `std::string entry;`

## Line 169

````cpp
/// The envelope's name, or the file's name without `.json` when it has none; its summary.
````

Before: `std::string name, summary;`

## Line 171

````cpp
/// Every problem found; the scene plays only when there are none.
````

Before: `std::vector<SceneProblem> problems;`

## Line 175

````cpp
/// Checks a decoded scene's data and adds its problems, such as a lab's reader built on
````

Before: `using SceneCheck = std::function<void(const nlohmann::json &data, std::vector<SceneProblem> &problems)>;`

## Line 176

````cpp
/// `SceneFields(&data, "/data", problems)`.
````

Before: `using SceneCheck = std::function<void(const nlohmann::json &data, std::vector<SceneProblem> &problems)>;`

## Line 179

````cpp
/// A person's scenes of lab `lab` in `store`: every entry `<lab>/scenes/<file>.json` (not in a
````

Before: `[[nodiscard]] std::vector<UserScene> user_scenes(const Store &store, std::string_view lab,`

## Line 180

````cpp
/// folder below it; set-aside `.unreadable` entries do not end in `.json`), decoded as format
````

Before: `[[nodiscard]] std::vector<UserScene> user_scenes(const Store &store, std::string_view lab,`

## Line 181

````cpp
/// `format` with `migrations`, and the data of each readable one checked by `check` when given.
````

Before: `[[nodiscard]] std::vector<UserScene> user_scenes(const Store &store, std::string_view lab,`

## Line 182

````cpp
/// Sorted by name, then entry. An entry the store cannot read is listed with that problem, and a
````

Before: `[[nodiscard]] std::vector<UserScene> user_scenes(const Store &store, std::string_view lab,`

## Line 183

````cpp
/// `check` that throws is a problem at `/data`. Only reads the store.
````

Before: `[[nodiscard]] std::vector<UserScene> user_scenes(const Store &store, std::string_view lab,`

## Line 189

````cpp
// namespace kinetra_lab
````
