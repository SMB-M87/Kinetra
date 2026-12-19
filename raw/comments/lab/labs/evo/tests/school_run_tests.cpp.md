# Comments of labs/evo/tests/school_run_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/school_run_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// i4sim's grazer and hunter founders of `seed`, the shortest school, as start_evo() asks for
````

Before: `std::vector<evo::Founder> i4sim_founders(std::uint32_t seed, const evo::school::Graduated &graduated) {`

## Line 13

````cpp
/// a meadow with hunters.
````

Before: `std::vector<evo::Founder> i4sim_founders(std::uint32_t seed, const evo::school::Graduated &graduated) {`

## Line 20

````cpp
/// Waits for `run` to end, as a window does between its frames.
````

Before: `std::vector<evo::Founder> wait_for(evo::school::SchoolRun &run) {`

## Line 26

````cpp
// namespace
````

Before: `TEST_CASE("founders at school on threads are the founders of the seed, however the threads run") {`

## Line 31

````cpp
// Two runs of the same seed at once, so their threads interleave as the machine pleases.
````

Before: `evo::school::SchoolRun first([&](const auto &graduated) { return i4sim_founders(seed, graduated); }, 2);`

## Line 59

````cpp
// Schools::all takes seconds; leaving it at once waits only for the pupil at its lessons.
````

Before: `evo::school::SchoolRun run(`

## Line 74

````cpp
// Nothing runs before wait(): the web page draws its wait first.
````

Before: `CHECK_FALSE(run.done());`

## Line 84

````cpp
// A run left before its wait() never does its job.
````

Before: `const evo::school::SchoolRun left(`
