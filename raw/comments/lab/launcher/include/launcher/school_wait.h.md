# Comments of launcher/include/launcher/school_wait.h

Raw material, not published: the comments removed from `launcher/include/launcher/school_wait.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The wait while Evo's founders are at school (SMB-M87/Kinetra-Lab#636): a session that runs
````

Before: `#include "evo/school/school_run.h"`

## Line 3

````cpp
// the schools on a thread of their own and draws how far they are, then hands over to the
````

Before: `#include "evo/school/school_run.h"`

## Line 4

````cpp
// world they found. The window keeps drawing instead of standing still on the clicked page.
````

Before: `#include "evo/school/school_run.h"`

## Line 5

````cpp
// A web page without threads (evo::school::Start::on_wait) draws "PREPARING EVO" for a few
````

Before: `#include "evo/school/school_run.h"`

## Line 6

````cpp
// frames, then holds on it while the schools run (SMB-M87/Kinetra-Lab#483).
````

Before: `#include "evo/school/school_run.h"`

## Line 21

````cpp
/// The schools' wait, and from the frame they end on the world's session itself.
````

Before: `class SchoolWait : public kinetra::Session {`

## Line 24

````cpp
/// Builds the world's session from the founders the schools gave, on the window's thread.
````

Before: `using Found = std::function<std::unique_ptr<kinetra::Session>(std::vector<evo::Founder>)>;`

## Line 27

````cpp
/// Starts `job` with `pupils` graduations on a thread (evo::school::SchoolRun); `schools`
````

Before: `SchoolWait(evo::school::SchoolRun::Job job, std::size_t pupils, std::string schools, Found found);`

## Line 28

````cpp
/// names who teaches, for the line under the title; `found` builds the world once they
````

Before: `SchoolWait(evo::school::SchoolRun::Job job, std::size_t pupils, std::string schools, Found found);`

## Line 29

````cpp
/// all left school. Throws as SchoolRun does, and std::invalid_argument without `found`.
````

Before: `SchoolWait(evo::school::SchoolRun::Job job, std::size_t pupils, std::string schools, Found found);`

## Line 32

````cpp
/// Counts the wait; once the schools ended, builds the world (rethrowing what the schools
````

Before: `void advance(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera) override;`

## Line 33

````cpp
/// threw) and advances it from then on. Escape during the wait asks for the configurations.
````

Before: `void advance(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera) override;`

## Line 35

````cpp
/// Draws the wait in the runtime's theme, or the world.
````

Before: `void render(kinetra::Runtime &runtime) override;`

## Line 39

````cpp
/// False during the wait, where Escape goes back to the page; the world's own afterwards.
````

Before: `bool close_on_escape() const override;`

## Line 42

````cpp
/// Waits on the calling thread until the founders left school, then builds their world
````

Before: `void finish(kinetra::Camera2D &camera);`

## Line 43

````cpp
/// as the next frame would; nothing once the world is there. For a program that films
````

Before: `void finish(kinetra::Camera2D &camera);`

## Line 44

````cpp
/// frames (the capture tool), so that they never depend on the thread's pace. Throws what
````

Before: `void finish(kinetra::Camera2D &camera);`

## Line 45

````cpp
/// the schools threw.
````

Before: `void finish(kinetra::Camera2D &camera);`

## Line 47

````cpp
/// The world's session, moved out, once finish() or a frame built it; null before.
````

Before: `std::unique_ptr<kinetra::Session> release_world() { return std::move(world_); }`

## Line 49

````cpp
/// Gives the world's session the run's log (launcher::attach_log()) once the schools built it,
````

Before: `void attach_log(kinetra::Log *log);`

## Line 50

````cpp
/// or at once when it stands; null, the default, logs nothing.
````

Before: `void attach_log(kinetra::Log *log);`

## Line 52

````cpp
/// The world's session once the schools ended; null during the wait.
````

Before: `kinetra::Session *world() const { return world_.get(); }`

## Line 54

````cpp
/// The longest the wait shows, in whole seconds, after `seconds` with `graduated` of
````

Before: `static int seconds_left(double seconds, std::size_t graduated, std::size_t pupils);`

## Line 55

````cpp
/// `pupils` out of school: before the first pupil the build's bound (seconds in a Release
````

Before: `static int seconds_left(double seconds, std::size_t graduated, std::size_t pupils);`

## Line 56

````cpp
/// build, a minute in a Debug build); then the pace of the pupils so far, for those left.
````

Before: `static int seconds_left(double seconds, std::size_t graduated, std::size_t pupils);`

## Line 60

````cpp
/// Builds the world from the run's founders and gives it its first frame of `input`.
````

Before: `void found(const kinetra::Input &input, kinetra::Camera2D &camera);`

## Line 69

````cpp
/// Frames drawn during the wait.
````

Before: `int frames_{0};`

## Line 74

````cpp
/// The session `session` shows: the world inside a SchoolWait once it is there, otherwise
````

Before: `kinetra::Session *shown(kinetra::Session *session);`

## Line 75

````cpp
/// `session` itself; null for null. For a caller that casts to the lab's session type. Like
````

Before: `kinetra::Session *shown(kinetra::Session *session);`

## Line 76

````cpp
/// schooled(), it does not look inside a WithMyData (my_data.h): its callers, the capture tool and
````

Before: `kinetra::Session *shown(kinetra::Session *session);`

## Line 77

````cpp
/// the tests, run without Options::my_data.
````

Before: `kinetra::Session *shown(kinetra::Session *session);`

## Line 79

````cpp
/// `session` with its founders out of school: a SchoolWait finished (SchoolWait::finish())
````

Before: `std::unique_ptr<kinetra::Session> schooled(std::unique_ptr<kinetra::Session> session,`

## Line 80

````cpp
/// and replaced by its world, any other session as it is. For a caller that owns the session
````

Before: `std::unique_ptr<kinetra::Session> schooled(std::unique_ptr<kinetra::Session> session,`

## Line 81

````cpp
/// and needs the lab's own type, such as the capture tool and the tests.
````

Before: `std::unique_ptr<kinetra::Session> schooled(std::unique_ptr<kinetra::Session> session,`

## Line 85

````cpp
// namespace launcher
````
