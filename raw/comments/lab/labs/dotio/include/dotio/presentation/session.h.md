# Comments of labs/dotio/include/dotio/presentation/session.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/session.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Difficulty names in menu order (EASY, MEDIUM, HARD, LEGENDARY). Sessions take an index into it,
````

Before: `std::vector<std::string> difficulty_names();`

## Line 15

````cpp
/// so callers such as the launcher need not know Dotio's difficulty type.
````

Before: `std::vector<std::string> difficulty_names();`

## Line 17

````cpp
/// One line per difficulty, in the order of difficulty_names(), saying what it leads to: how
````

Before: `std::vector<std::string> difficulty_summaries();`

## Line 18

````cpp
/// many enemies at once, how many hits each takes and how they move and fire.
````

Before: `std::vector<std::string> difficulty_summaries();`

## Line 20

````cpp
/// Index of a difficulty given as easy, medium, hard or legendary. Throws std::invalid_argument
````

Before: `std::size_t difficulty_index(std::string_view name);`

## Line 21

````cpp
/// for any other name.
````

Before: `std::size_t difficulty_index(std::string_view name);`

## Line 23

````cpp
/// The action rows Dotio's settings panel adds after MY DATA's, before the help sections:
````

Before: `inline constexpr std::size_t settings_action_rows = 1;`

## Line 24

````cpp
/// RESET HUD (SMB-M87/Kinetra-Lab#943). A tool that finds a help section's row by its label
````

Before: `inline constexpr std::size_t settings_action_rows = 1;`

## Line 25

````cpp
/// passes it to kinetra_lab::settings_row().
````

Before: `inline constexpr std::size_t settings_action_rows = 1;`

## Line 29

````cpp
/// A Dotio session that also shows the application it runs.
````

Before: `class Session : public kinetra_lab::Session {`

## Line 30

````cpp
///
````

Before: `class Session : public kinetra_lab::Session {`

## Line 31

````cpp
/// Input alone cannot tell a tool where the enemies are, and a script cannot follow every
````

Before: `class Session : public kinetra_lab::Session {`

## Line 32

````cpp
/// decision of the AI in advance. A tool that plays the game, such as the capture tool's
````

Before: `class Session : public kinetra_lab::Session {`

## Line 33

````cpp
/// scripted player, reads the world here and answers with ordinary input.
````

Before: `class Session : public kinetra_lab::Session {`

## Line 36

````cpp
/// The application this session advances and draws; it lives as long as the session.
````

Before: `virtual Application &application() = 0;`

## Line 37

````cpp
/// For reading between two advance() calls. The session owns the rules: a caller that
````

Before: `virtual Application &application() = 0;`

## Line 38

````cpp
/// changes the application bypasses them.
````

Before: `virtual Application &application() = 0;`

## Line 40

````cpp
/// The end screen while it shows after a death, or null while a round runs or the world
````

Before: `virtual const kinetra::ui::EndScreen *end_screen() const = 0;`

## Line 41

````cpp
/// slows to a stop (#476): what a tool or a test reads of it between two advance() calls.
````

Before: `virtual const kinetra::ui::EndScreen *end_screen() const = 0;`

## Line 43

````cpp
/// The seed of the world that runs: the one the session was created with, until the end
````

Before: `virtual std::uint32_t seed() const = 0;`

## Line 44

````cpp
/// screen starts another (#477). The end screen shows it.
````

Before: `virtual std::uint32_t seed() const = 0;`

## Line 48

````cpp
/// Creates a Dotio session at the difficulty with index `difficulty`; throws
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::size_t difficulty,`

## Line 49

````cpp
/// std::invalid_argument for an index outside difficulty_names(). The caller sets the
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::size_t difficulty,`

## Line 50

````cpp
/// camera to dotio::initial_zoom for a fresh start. Each session owns its own world. `guide` is
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::size_t difficulty,`

## Line 51

````cpp
/// what the guide remembers across the run's Dotio sessions (the launcher's), or a fresh one
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::size_t difficulty,`

## Line 52

````cpp
/// when null.
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::size_t difficulty,`

## Line 55

````cpp
// namespace dotio
````
