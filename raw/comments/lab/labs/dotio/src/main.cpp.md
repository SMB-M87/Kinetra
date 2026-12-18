# Comments of labs/dotio/src/main.cpp

Raw material, not published: the comments removed from `labs/dotio/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
// Without the runtime (the `headless` preset), Dotio runs only without a window: `--inspect`
````

Before: `#ifdef DOTIO_RUNTIME`

## Line 10

````cpp
// and `--control-port`.
````

Before: `#ifdef DOTIO_RUNTIME`

## Line 40

````cpp
// Whether the enemy is there at the first tick, then its coming and going, once each time.
````

Before: `if (present != snapshot.has_value()) {`

## Line 49

````cpp
/// A run without a window that the agent channel drives on `port` until `quit`.
````

Before: `void control_run(std::uint32_t seed, dotio::Difficulty difficulty, std::uint16_t port, kinetra::Log &log) {`

## Line 56

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 60

````cpp
// UTF-8 on every platform: the narrow argv holds the code page on Windows (#925).
````

Before: `const auto arguments = kinetra_lab::utf8_arguments(argc, argv);`

## Line 136

````cpp
// The run's store, made before the window opens, so a refused `--data` opens none.
````

Before: `const auto store = kinetra_lab::run_store(data);`

## Line 138

````cpp
// Without `--difficulty`, the difficulty last started (dotio/presentation/settings_file.h).
````

Before: `if (!difficulty_given)`

## Line 141

````cpp
// The same seed replays the same world and enemies; print it so a run can be repeated.
````

Before: `const auto chosen = seed ? *seed : std::random_device{}();`

## Line 143

````cpp
// The run's log, before the window, so the runtime's warnings land in it.
````

Before: `kinetra_lab::RunLog run_log(log_options, "dotio", chosen, std::cerr);`

## Line 153

````cpp
// Alone, DIFFICULTY opens Dotio's own page instead of ending the program. Every start of
````

Before: `const launcher::Options options{.seed = chosen,`

## Line 154

````cpp
// the run shares one helper memory, as in the launcher, with the run's store and settings.
````

Before: `const launcher::Options options{.seed = chosen,`
