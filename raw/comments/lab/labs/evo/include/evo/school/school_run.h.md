# Comments of labs/evo/include/evo/school/school_run.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/school_run.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The founders' schools on a thread of their own (SMB-M87/Kinetra-Lab#636), so that a window
````

Before: `#include "evo/school/founders.h"`

## Line 3

````cpp
// keeps drawing while they take seconds: a program asks how many pupils left school and takes
````

Before: `#include "evo/school/founders.h"`

## Line 4

````cpp
// the founders once all did. The founders follow from the job alone, never from the thread's
````

Before: `#include "evo/school/founders.h"`

## Line 5

````cpp
// timing, so a run gives what the job gives when called directly. A web page without threads
````

Before: `#include "evo/school/founders.h"`

## Line 6

````cpp
// (the `web` preset) runs the job inside wait() instead (SMB-M87/Kinetra-Lab#483).
````

Before: `#include "evo/school/founders.h"`

## Line 20

````cpp
/// When a school run does its job.
````

Before: `enum class Start {`

## Line 22

````cpp
/// On a thread of its own, from the constructor on.
````

Before: `thread,`

## Line 24

````cpp
/// On the calling thread, inside the first wait(): for a build that cannot start a
````

Before: `on_wait,`

## Line 25

````cpp
/// thread, WebAssembly without pthreads.
````

Before: `on_wait,`

## Line 29

````cpp
/// How this build runs a school: Start::on_wait on WebAssembly without threads, else
````

Before: `#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)`

## Line 30

````cpp
/// Start::thread.
````

Before: `#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)`

## Line 37

````cpp
/// One school run: `job` on a thread of its own from the constructor on, or inside the first
````

Before: `class SchoolRun {`

## Line 38

````cpp
/// wait() (Start::on_wait).
````

Before: `class SchoolRun {`

## Line 41

````cpp
/// What the run does: the founders, reporting each pupil that leaves school to the
````

Before: `using Job = std::function<std::vector<Founder>(const Graduated &)>;`

## Line 42

````cpp
/// Graduated it is given, as grazer_founders() and hunter_founder() do.
````

Before: `using Job = std::function<std::vector<Founder>(const Graduated &)>;`

## Line 45

````cpp
/// Starts `job` on a new thread, or keeps it for wait() with Start::on_wait; `pupils` is
````

Before: `SchoolRun(Job job, std::size_t pupils, Start start = platform_start);`

## Line 46

````cpp
/// how many graduations it reports, for graduated(). Throws std::invalid_argument without
````

Before: `SchoolRun(Job job, std::size_t pupils, Start start = platform_start);`

## Line 47

````cpp
/// a job or without pupils.
````

Before: `SchoolRun(Job job, std::size_t pupils, Start start = platform_start);`

## Line 49

````cpp
/// Stops the run at its next graduation when it is still at school, and waits for the
````

Before: `~SchoolRun();`

## Line 50

````cpp
/// thread: a pupil in the middle of its lessons finishes them first.
````

Before: `~SchoolRun();`

## Line 55

````cpp
/// Pupils that left school so far, at most pupils().
````

Before: `std::size_t graduated() const { return std::min(graduated_.load(), pupils_); }`

## Line 57

````cpp
/// Pupils the run reports in all.
````

Before: `std::size_t pupils() const { return pupils_; }`

## Line 59

````cpp
/// Blocks the calling thread until the job ended, running it there with Start::on_wait;
````

Before: `void wait();`

## Line 60

````cpp
/// done() holds after it.
````

Before: `void wait();`

## Line 62

````cpp
/// When this run does its job.
````

Before: `Start start() const { return start_; }`

## Line 64

````cpp
/// Whether the job ended, with founders or with an error.
````

Before: `bool done() const { return done_.load(); }`

## Line 66

````cpp
/// The founders, once done(); rethrows what the job threw. Throws std::logic_error before
````

Before: `std::vector<Founder> take();`

## Line 67

````cpp
/// done() and on a second call.
````

Before: `std::vector<Founder> take();`

## Line 71

````cpp
/// Does `job`, counting its graduations, and keeps its founders or its error.
````

Before: `void run(const Job &job);`

## Line 76

````cpp
/// The job, until wait() runs it (Start::on_wait).
````

Before: `Job pending_;`

## Line 87

````cpp
// namespace evo::school
````
