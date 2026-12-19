# Comments of labs/i4sim/src/blueprint/scenario.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/blueprint/scenario.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Profile names as written in a scenario, in SteeringProfile order.
````

Before: `constexpr std::array<std::string_view, 4> profile_names{"improved", "original", "experimentalrvo",`

## Line 21

````cpp
/// Repeat modes as written in a scenario, in ScenarioRepeat order.
````

Before: `constexpr std::array<std::string_view, 3> repeat_names{"none", "shuttle", "restart"};`

## Line 24

````cpp
/// Rejects keys of `object` that are not in `allowed` (lower case), naming `where`.
````

Before: `void only_keys(const Json &object, std::initializer_list<std::string_view> allowed, std::string_view where) {`

## Line 43

````cpp
/// The motion parameter `key` of `object`, or `fallback` when it is absent. Checked here, with
````

Before: `double parameter(const Json &object, const char *key, double fallback) {`

## Line 44

````cpp
/// the limits `Simulation::configure_motion` enforces, so the error names the file.
````

Before: `double parameter(const Json &object, const char *key, double fallback) {`

## Line 54

````cpp
/// The step of `object`'s `stepsPerSecond`, or `fallback` when it is absent.
````

Before: `unsigned steps_per_second(const Json &object, unsigned fallback) {`

## Line 69

````cpp
// "experimentalRvo" and "experimental_rvo" both name the RVO profile.
````

Before: `std::string name;`

## Line 128

````cpp
// namespace
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where) {`

## Line 178

````cpp
// load_blueprint prefixes IDs with the model, so match the blueprint's own form.
````

Before: `std::optional<std::size_t> index;`

## Line 209

````cpp
// namespace i4sim
````
