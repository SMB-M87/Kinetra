# Comments of labs/demo/include/demo/presentation/session.h

Raw material, not published: the comments removed from `labs/demo/include/demo/presentation/session.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// A Demo session that also shows the application it runs.
````

Before: `class Session : public kinetra_lab::Session {`

## Line 14

````cpp
///
````

Before: `class Session : public kinetra_lab::Session {`

## Line 15

````cpp
/// Input alone cannot tell a tool where an agent is. A tool that clicks on one, such as the
````

Before: `class Session : public kinetra_lab::Session {`

## Line 16

````cpp
/// capture tool's tour, reads the simulation here and answers with ordinary input.
````

Before: `class Session : public kinetra_lab::Session {`

## Line 19

````cpp
/// The application this session advances and draws; it lives as long as the session.
````

Before: `virtual const Application &application() const = 0;`

## Line 20

````cpp
/// For reading between two advance() calls.
````

Before: `virtual const Application &application() const = 0;`

## Line 24

````cpp
/// What the guide remembers across the sessions of one run (the run's CALM MODE, SOUND and
````

Before: `using GuideMemory = kinetra_lab::GuideMemory;`

## Line 25

````cpp
/// store): each scene starts a new session, so the launcher keeps this and hands it to every
````

Before: `using GuideMemory = kinetra_lab::GuideMemory;`

## Line 26

````cpp
/// session.
````

Before: `using GuideMemory = kinetra_lab::GuideMemory;`

## Line 29

````cpp
/// Creates a Demo session for `scenario`. The streamed terrain starts with `count` agents
````

Before: `std::unique_ptr<Session> create_session(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 30

````cpp
/// and uses `seed` for terrain and population. The caller sets the camera's initial zoom.
````

Before: `std::unique_ptr<Session> create_session(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 31

````cpp
/// The session reads and updates `guide`, a fresh one when none is given.
````

Before: `std::unique_ptr<Session> create_session(int count, std::uint32_t seed, Scenario scenario = Scenario::terrain,`

## Line 34

````cpp
/// Creates a Demo session for a scene file's `layout` (demo::read_scene()), shown as `name`
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, const SceneLayout &layout, std::string name,`

## Line 35

````cpp
/// in the title and the HUD; a roam script draws its points from `seed`. Throws what
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, const SceneLayout &layout, std::string name,`

## Line 36

````cpp
/// Simulation's constructor of a layout throws.
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, const SceneLayout &layout, std::string name,`

## Line 39

````cpp
// namespace demo
````
