# Comments of labs/demo/src/main.cpp

Raw material, not published: the comments removed from `labs/demo/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
// Without the runtime (the `headless` preset), Demo runs only without a window: `--inspect`
````

Before: `#ifdef DEMO_RUNTIME`

## Line 11

````cpp
// and `--control-port`.
````

Before: `#ifdef DEMO_RUNTIME`

## Line 46

````cpp
// Whether the agent is there at the first tick, then its coming and going, once each time.
````

Before: `if (present != snapshot.has_value()) {`

## Line 55

````cpp
/// A run of `scenario` without a window that the agent channel drives on `port` until `quit`.
````

Before: `void control_run(demo::Scenario scenario, std::uint32_t seed, std::uint16_t port, kinetra::Log &log) {`

## Line 64

````cpp
/// The exit code of a scene file that cannot be read or has problems.
````

Before: `constexpr int broken_scene = 2;`

## Line 67

````cpp
/// Reads the scene file at `path`, or prints why it cannot play and returns none.
````

Before: `std::optional<demo::SceneFile> scene_from(const std::string &path) {`

## Line 87

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 91

````cpp
// UTF-8 on every platform: the narrow argv holds the code page on Windows (#925).
````

Before: `const auto arguments = kinetra_lab::utf8_arguments(argc, argv);`

## Line 171

````cpp
// A scene file is read before anything opens, so a broken one stops here with every problem.
````

Before: `std::optional<demo::SceneFile> file;`

## Line 178

````cpp
// The run's store, made before the window opens, so a refused `--data` opens none.
````

Before: `const auto store = kinetra_lab::run_store(data);`

## Line 181

````cpp
// The run's log, before the window, so the runtime's warnings land in it.
````

Before: `kinetra_lab::RunLog run_log(log_options, "demo", chosen, std::cerr);`

## Line 192

````cpp
// Alone, SCENARIOS opens Demo's own page instead of ending the program. Every start of
````

Before: `const launcher::Options options{.agents = demo::default_agent_count,`

## Line 193

````cpp
// the run shares one helper memory, as in the launcher, with the run's store and settings.
````

Before: `const launcher::Options options{.agents = demo::default_agent_count,`
