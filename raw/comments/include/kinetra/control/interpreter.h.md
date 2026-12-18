# Comments of include/kinetra/control/interpreter.h

Raw material, not published: the comments removed from `include/kinetra/control/interpreter.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The agent channel's commands: a program drives a run without pixels through the rows of its
````

Before: `#include <kinetra/simulation/log.h>`

## Line 3

````cpp
// debug menu, its TimeControl, its inspector and a SyntheticInput. One command per line in,
````

Before: `#include <kinetra/simulation/log.h>`

## Line 4

````cpp
// one JSON line per answer out. Headless; kinetra/control/socket.h carries the same lines over
````

Before: `#include <kinetra/simulation/log.h>`

## Line 5

````cpp
// a local TCP socket.
````

Before: `#include <kinetra/simulation/log.h>`

## Line 36

````cpp
/// What a ControlInterpreter steers, borrowed from the application that runs. Each part is
````

Before: `struct ControlTarget {`

## Line 37

````cpp
/// optional: a command whose part is missing answers with an error, so a run offers what it
````

Before: `struct ControlTarget {`

## Line 38

````cpp
/// has. The functions and pointers must stay valid while the interpreter lives.
````

Before: `struct ControlTarget {`

## Line 40

````cpp
/// The rows a program may address by id (DebugEntry::id), built anew for every command,
````

Before: `std::function<std::vector<DebugEntry>()> rows{};`

## Line 41

````cpp
/// as a menu builds its rows for every update; rows without an id are not listed.
````

Before: `std::function<std::vector<DebugEntry>()> rows{};`

## Line 43

````cpp
/// The run's time: `pause`, `resume`, `step` and `run-to` go through it.
````

Before: `TimeControl *time{};`

## Line 45

````cpp
/// The run's current tick, which every answer carries.
````

Before: `std::function<std::uint64_t()> tick{};`

## Line 47

````cpp
/// The inspector's details of the object that `inspect` names, in the application's own
````

Before: `std::function<std::optional<InspectorSnapshot>(std::string_view)> inspect{};`

## Line 48

````cpp
/// syntax for an object (the same as its `--inspect` flag), or std::nullopt for no such
````

Before: `std::function<std::optional<InspectorSnapshot>(std::string_view)> inspect{};`

## Line 49

````cpp
/// object at this tick. May throw std::invalid_argument for a name it cannot read.
````

Before: `std::function<std::optional<InspectorSnapshot>(std::string_view)> inspect{};`

## Line 51

````cpp
/// The device whose events `input` scripts; the application reads its next_frame().
````

Before: `SyntheticInput *input{};`

## Line 53

````cpp
/// The run's log: `log-level` sets its levels, and every command is written to it as a
````

Before: `Log *log{};`

## Line 54

````cpp
/// `command` record of category `control`.
````

Before: `Log *log{};`

## Line 56

````cpp
/// Ends the run, for `quit`.
````

Before: `std::function<void()> quit{};`

## Line 60

````cpp
/// The category of a command's log record.
````

Before: `inline constexpr std::string_view control_category = "control";`

## Line 63

````cpp
/// Reads command lines and answers each with one JSON line (no line break), the contract of
````

Before: `// clang-format off`

## Line 64

````cpp
/// the agent channel:
````

Before: `// clang-format off`

## Line 65

````cpp
///
````

Before: `// clang-format off`

## Line 67

````cpp
/// | Command | Does | Answer's own keys |
````

Before: `// clang-format on`

## Line 68

````cpp
/// | --- | --- | --- |
````

Before: `// clang-format on`

## Line 69

````cpp
/// | `list` | Lists the rows that have an id | `rows`: one row object each |
````

Before: `// clang-format on`

## Line 70

````cpp
/// | `get <id>` | Reads one row | the row object's keys |
````

Before: `// clang-format on`

## Line 71

````cpp
/// | `set <id> <value>` | A check row: `on` or `off` (runs its action when it differs); a row that takes a number: a whole number | `old`, then the row object's keys after the change |
````

Before: `// clang-format on`

## Line 72

````cpp
/// | `do <id>` | Runs the row's action, as a click | `id` |
````

Before: `// clang-format on`

## Line 73

````cpp
/// | `pause`, `resume` | TimeControl::set_paused | `paused` |
````

Before: `// clang-format on`

## Line 74

````cpp
/// | `step <n>` | Queues n single ticks (TimeControl::request_steps); answered once they ran | `ticks` |
````

Before: `// clang-format on`

## Line 75

````cpp
/// | `run-to <tick>` | Runs to that tick at the rate and pauses (TimeControl::run_to); answered once there | |
````

Before: `// clang-format on`

## Line 76

````cpp
/// | `inspect <object>` | The inspector's details of an object | `object`, `title`, `groups` |
````

Before: `// clang-format on`

## Line 77

````cpp
/// | `input <event>` | One SyntheticInput event: `press`, `release` or `tap` a key (Key's names, such as `space`, `up`, `one`); `button-down`, `button-up` or `click` `left` or `right`; `move <x> <y>`; `scroll <notches>`; `type <text>`; `lose-focus` | `event` |
````

Before: `// clang-format on`

## Line 78

````cpp
/// | `log-level <level>`, `log-level <category> <level>` | Log::set_level | `level` |
````

Before: `// clang-format on`

## Line 79

````cpp
/// | `quit` | ControlTarget::quit | |
````

Before: `// clang-format on`

## Line 81

````cpp
///
````

Before: `class ControlInterpreter {`

## Line 82

````cpp
/// Every answer starts `{"ok":true,"tick":<tick>,"command":"<command>"` (`tick` 0 without
````

Before: `class ControlInterpreter {`

## Line 83

````cpp
/// ControlTarget::tick); a failed command answers `{"ok":false,"tick":...,"command":...,
````

Before: `class ControlInterpreter {`

## Line 84

````cpp
/// "error":"<why>"}` and changes nothing. A row object is `{"id","label","kind"` (`button`,
````

Before: `class ControlInterpreter {`

## Line 85

````cpp
/// `check`, `choice` or `group`), `"active"` (not for a button), `"value"` (when the row
````

Before: `class ControlInterpreter {`

## Line 86

````cpp
/// shows one) and `"ops"`: which of `do` and `set` it takes`}`. An inspector group is
````

Before: `class ControlInterpreter {`

## Line 87

````cpp
/// `{"heading","rows":[{"label","text","value"}]}`, where `value` is the row's typed value as
````

Before: `class ControlInterpreter {`

## Line 88

````cpp
/// JSON: a number, true or false, `[x,y]`, a string, or null when it has only its text. A blank
````

Before: `class ControlInterpreter {`

## Line 89

````cpp
/// line, or one starting with `#`, is no command and gets no answer.
````

Before: `class ControlInterpreter {`

## Line 90

````cpp
///
````

Before: `class ControlInterpreter {`

## Line 91

````cpp
/// A command runs at once, between two ticks; only `step` and `run-to` wait for ticks, and
````

Before: `class ControlInterpreter {`

## Line 92

````cpp
/// while one waits the commands behind it wait too (submit() and drain()), so a `get` after a
````

Before: `class ControlInterpreter {`

## Line 93

````cpp
/// `step` reads the state after the step. Deterministic: a command reads no clock.
````

Before: `class ControlInterpreter {`

## Line 98

````cpp
/// Runs `line` now and returns its answer, or std::nullopt for a blank or `#` line, and for
````

Before: `std::optional<std::string> execute(std::string_view line) {`

## Line 99

````cpp
/// a `step` or `run-to` whose ticks have still to run: waiting() is then true and drain()
````

Before: `std::optional<std::string> execute(std::string_view line) {`

## Line 100

````cpp
/// gives the answer once they ran. While waiting() a new command is refused with an error.
````

Before: `std::optional<std::string> execute(std::string_view line) {`

## Line 122

````cpp
/// Whether a `step` or `run-to` waits for its ticks.
````

Before: `bool waiting() const { return waiting_; }`

## Line 125

````cpp
/// Queues `line` for drain().
````

Before: `void submit(std::string line) { queue_.push_back(std::move(line)); }`

## Line 128

````cpp
/// Forgets what an earlier caller left: drops the queued lines, and a waiting command still
````

Before: `void forget() {`

## Line 129

````cpp
/// waits for its ticks but gives no answer. A socket calls it when a new client connects,
````

Before: `void forget() {`

## Line 130

````cpp
/// so the answers of a client that left never reach the next one.
````

Before: `void forget() {`

## Line 136

````cpp
/// The answers that are ready, in order: that of a waiting command once its ticks ran, then
````

Before: `std::vector<std::string> drain() {`

## Line 137

````cpp
/// those of the queued commands, run one after another until one waits. Call it once per
````

Before: `std::vector<std::string> drain() {`

## Line 138

````cpp
/// frame, after the frame's ticks.
````

Before: `std::vector<std::string> drain() {`

## Line 156

````cpp
/// The names of the keys that `input` takes, in Key's order: `names[k]` is Key `k`'s.
````

Before: `static constexpr std::array<std::string_view, static_cast<std::size_t>(Key::count)> key_names{`

## Line 182

````cpp
/// The text after the first `skip` words of `line`, trimmed.
````

Before: `static std::string_view rest(std::string_view line, std::size_t skip) {`

## Line 204

````cpp
/// `text` as a finite float, in the C locale's decimal form.
````

Before: `static float coordinate(std::string_view text) {`

## Line 246

````cpp
/// The keys of a row object, each after a comma.
````

Before: `static void row_keys(std::string &out, const DebugEntry &row) {`

## Line 409

````cpp
/// The answer of a command that waits for ticks, now when none are queued, else from
````

Before: `std::optional<std::string> wait(std::string_view command, std::string keys) {`

## Line 410

````cpp
/// drain() once they ran, with the tick of that moment.
````

Before: `std::optional<std::string> wait(std::string_view command, std::string keys) {`

## Line 533

````cpp
// namespace kinetra
````
