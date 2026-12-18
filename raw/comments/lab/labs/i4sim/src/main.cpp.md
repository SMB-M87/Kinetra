# Comments of labs/i4sim/src/main.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````cpp
/// A whole number of at most `maximum`: one error for a text that is no number, another for
````

Before: `std::uint64_t argument(const std::string &text, std::uint64_t maximum) {`

## Line 24

````cpp
/// a number the option does not take.
````

Before: `std::uint64_t argument(const std::string &text, std::uint64_t maximum) {`

## Line 31

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 34

````cpp
// UTF-8 on every platform: the narrow argv holds the code page on Windows (#925).
````

Before: `const auto arguments = kinetra_lab::utf8_arguments(argc, argv);`

## Line 41

````cpp
// Only the windowed session reads --frames, --run and --data; a headless build still accepts
````

Before: `[[maybe_unused]] int frames = 0;`

## Line 42

````cpp
// them, so one command line works with either build.
````

Before: `[[maybe_unused]] int frames = 0;`

## Line 49

````cpp
// Whether an option of the windowed session was given, which --control-port refuses.
````

Before: `bool windowed_option = false;`

## Line 132

````cpp
// The events go to the log only when it takes them: recording only observes.
````

Before: `const bool log_events = log.enabled(i4sim::events_category, kinetra::LogLevel::info);`

## Line 138

````cpp
// Times the tick loop alone, not loading or --output, so the rate is the
````

Before: `const auto started = std::chrono::steady_clock::now();`

## Line 139

````cpp
// simulation's.
````

Before: `const auto started = std::chrono::steady_clock::now();`

## Line 143

````cpp
// A tick that throws leaves the log's last records and the simulation's snapshot.
````

Before: `kinetra_lab::guarded_tick(`

## Line 147

````cpp
// The tick just run, which its events carry too (SimulationEvent::tick).
````

Before: `log.set_time({simulation.ticks(), 0});`

## Line 157

````cpp
// The command line cannot switch a system off, so the records name none;
````

Before: `kinetra_lab::write_inspector_tick(std::cout, simulation.ticks(),`

## Line 158

````cpp
// the argument keeps the trace's contract (kinetra::systems_off).
````

Before: `kinetra_lab::write_inspector_tick(std::cout, simulation.ticks(),`

## Line 179

````cpp
// The run's store, made before the window opens, so a refused `--data` opens none.
````

Before: `const auto store = kinetra_lab::run_store(data);`

## Line 181

````cpp
// The run's log, before the window, so the runtime's warnings land in it.
````

Before: `kinetra_lab::RunLog run_log(log_options, "i4sim", seed, std::cerr);`

## Line 193

````cpp
// Alone, the blueprint screen's LAUNCHER, Escape and M show a menu with i4sim as its only
````

Before: `const launcher::Options options{.seed = seed,`

## Line 194

````cpp
// entry instead of ending the program; the settings panel's BLUEPRINTS stays in i4sim. A
````

Before: `const launcher::Options options{.seed = seed,`

## Line 195

````cpp
// start from that menu opens the bundled blueprints, as the launcher's does. Every start of
````

Before: `const launcher::Options options{.seed = seed,`

## Line 196

````cpp
// the run shares one helper memory, as in the launcher. Its store and settings are the
````

Before: `const launcher::Options options{.seed = seed,`

## Line 197

````cpp
// run's.
````

Before: `const launcher::Options options{.seed = seed,`
