# Comments of labs/evo/include/evo/presentation/session.h

Raw material, not published: the comments removed from `labs/evo/include/evo/presentation/session.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// An Evo session that also shows the application it runs, for tools and tests that read
````

Before: `class Session : public kinetra_lab::Session {`

## Line 16

````cpp
/// the meadow between two frames.
````

Before: `class Session : public kinetra_lab::Session {`

## Line 19

````cpp
/// The application this session advances and draws; it lives as long as the session.
````

Before: `virtual Application &application() = 0;`

## Line 21

````cpp
/// The card explain mode showed in the last frame, with the live values of a creature or a
````

Before: `virtual const std::optional<kinetra::ui::ExplainCard> &shown_card() const = 0;`

## Line 22

````cpp
/// camp under the pointer (#629); nothing when it showed none.
````

Before: `virtual const std::optional<kinetra::ui::ExplainCard> &shown_card() const = 0;`

## Line 26

````cpp
/// Creates a session that runs a meadow of `settings` for `seed` from `founders` and draws it: creatures
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 27

````cpp
/// in their tribe's color, food, rocks, the statistics, a graph of the population, and the
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 28

````cpp
/// brain of a creature that was clicked. The first frame fits the camera to the meadow.
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 29

````cpp
/// Throws as evo::World does.
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 30

````cpp
///
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 31

````cpp
/// `guide` is what the explain guide remembers across the launcher's run (kinetra_lab::GuideMemory):
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 32

````cpp
/// the run's CALM MODE, SOUND and store; without it, as in tools and tests, the session keeps a
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 33

````cpp
/// memory of its own.
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 34

````cpp
///
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 35

````cpp
/// `hunter` is the founder the hand's HUNTERS releases copies of (Application::give_hunter_founder()):
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 36

````cpp
/// with none, the tool is not offered.
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 41

````cpp
/// Creates the same session for `world` as it stands, such as World::restored() gave: it goes
````

Before: `std::unique_ptr<Session> create_session(World world,`

## Line 42

````cpp
/// on from the world's tick.
````

Before: `std::unique_ptr<Session> create_session(World world,`

## Line 47

````cpp
// namespace evo
````
