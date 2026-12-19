# Comments of tools/bench/CMakeLists.txt

Raw material, not published: the comments removed from `tools/bench/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# kinetra_bench: the harness of the optimization track, a composition root over the labs'
````

Before: `find_package(nlohmann_json 3.11 REQUIRED)`

## Line 2

````cmake
# adapters, which live in their test helpers. Experiments are too slow for every CTest run; CTest
````

Before: `find_package(nlohmann_json 3.11 REQUIRED)`

## Line 3

````cmake
# runs the tool's own cases and one small experiment end to end.
````

Before: `find_package(nlohmann_json 3.11 REQUIRED)`

## Line 6

````cmake
# The lab-neutral part: the experiment file and the tables.
````

Before: `add_library(kinetra_bench_core STATIC src/comparison.cpp src/experiment_file.cpp src/run_record.cpp src/tables.cpp`

## Line 12

````cmake
# The commits the tool is built from, for run.json: written at every build, and rewritten only when
````

Before: `set(bench_build_info "${CMAKE_CURRENT_BINARY_DIR}/generated/bench_build_info.h")`

## Line 13

````cmake
# one changed, so that only main.cpp recompiles then.
````

Before: `set(bench_build_info "${CMAKE_CURRENT_BINARY_DIR}/generated/bench_build_info.h")`

## Line 34

````cmake
# The experiment files and the standard recording, read from the source tree.
````

Before: `target_compile_definitions(kinetra_bench_tests PRIVATE`

## Line 47

````cmake
# The smoke of `tune` (#248): one Dotio force over two generations, twice; never a full tuning.
````

Before: `add_test(NAME kinetra_bench_tune_smoke COMMAND ${CMAKE_COMMAND}`

## Line 55

````cmake
# The mutation check of the guarantee gates (#245, step 9): per lab, the smoke of its
````

Before: `foreach(check IN ITEMS "i4sim|steering_contact_s" "demo|agent_contact_episodes")`

## Line 56

````cmake
# guarantee-mutation.json, in which the guarantee passes the contact gate and each deliberate fault
````

Before: `foreach(check IN ITEMS "i4sim|steering_contact_s" "demo|agent_contact_episodes")`

## Line 57

````cmake
# in it (kinetra::GuaranteeMutation) fails it; a few seconds each in Release. The full check, thirty
````

Before: `foreach(check IN ITEMS "i4sim|steering_contact_s" "demo|agent_contact_episodes")`

## Line 58

````cmake
# seeds, runs by hand. On a runner i4sim's takes 23 s in CI's build, 165 s under the sanitizers
````

Before: `foreach(check IN ITEMS "i4sim|steering_contact_s" "demo|agent_contact_episodes")`

## Line 59

````cmake
# and some 300 s with coverage counters, hence the limit of 900 s.
````

Before: `foreach(check IN ITEMS "i4sim|steering_contact_s" "demo|agent_contact_episodes")`

## Line 74

````cmake
# One cheap slice of each lab's standard experiment against its committed recording, so that
````

Before: `foreach(slice IN ITEMS "demo|--seed;1" "dotio|--seed;1" "i4sim|--seed;1;--scenario;3840x2400")`

## Line 75

````cmake
# every pull request keeps the recordings bit for bit: seed 1 of Demo's and Dotio's, and seed 1
````

Before: `foreach(slice IN ITEMS "demo|--seed;1" "dotio|--seed;1" "i4sim|--seed;1;--scenario;3840x2400")`

## Line 76

````cmake
# on the 3840x2400 floor of i4sim's, about a second each in Release. The whole experiments run
````

Before: `foreach(slice IN ITEMS "demo|--seed;1" "dotio|--seed;1" "i4sim|--seed;1;--scenario;3840x2400")`

## Line 77

````cmake
# by hand ("Every run equals the recording"), and Dotio's also as a soak test on main.
````

Before: `foreach(slice IN ITEMS "demo|--seed;1" "dotio|--seed;1" "i4sim|--seed;1;--scenario;3840x2400")`

## Line 89

````cmake
# The experiment history of /bench/ (tools/bench/history, #531): the unit tests of its three
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 90

````cmake
# scripts, and their run on each lab's smoke.json, which also checks that every column
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 91

````cmake
# charts.json charts is in its lab's runs.csv. They need Python 3 and git and run on Linux, where
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 92

````cmake
# CI records the history; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`
