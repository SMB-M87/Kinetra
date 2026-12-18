# Comments of tests/failure_artifacts_tests.cpp

Raw material, not published: the comments removed from `tests/failure_artifacts_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
// A fresh, empty folder under the system's temporary folder, removed again at the end.
````

Before: `struct TempFolder {`

## Line 51

````cpp
// namespace
````

Before: `TEST_CASE("a folder name keeps the file's stem and the case, with plain characters only") {`

## Line 165

````cpp
// The case must fail to show that a failed check is seen: expected_failures(1) passes it with
````

Before: `TEST_CASE("a failed check is counted once and makes the evidence be written" *`

## Line 166

````cpp
// exactly that failure, so any check after the scope that fails turns it red.
````

Before: `TEST_CASE("a failed check is counted once and makes the evidence be written" *`

## Line 194

````cpp
// Cases from the tester session (SMB-M87/Kinetra#455). A case that must fail to show that a
````

Before: `namespace {`

## Line 195

````cpp
// failure is seen uses expected_failures(1) rather than should_fail: with exactly one failed
````

Before: `namespace {`

## Line 196

````cpp
// check it passes, so every check after the deliberate one still counts.
````

Before: `namespace {`

## Line 200

````cpp
// Sets an environment variable for the length of a scope and puts the old value back after it.
````

Before: `class ScopedVariable {`

## Line 227

````cpp
// Creates and destroys a FailureArtifacts while another exception unwinds the stack.
````

Before: `struct WritesWhileUnwinding {`

## Line 236

````cpp
// namespace
````

Before: `TEST_CASE("a failed check writes the ring, seed and last trace as they are at the end of the scope" *`

## Line 260

````cpp
// Changed after the review of #455: a later subcase that passes must not overwrite the
````

Before: `TEST_CASE("a subcase that passes after one that failed keeps the failed one's evidence" *`

## Line 261

````cpp
// evidence of the one that failed, so an object writes only for failures while it lived.
````

Before: `TEST_CASE("a subcase that passes after one that failed keeps the failed one's evidence" *`

## Line 264

````cpp
// Not a TempFolder: doctest runs the case once per subcase, and the folder must outlive
````

Before: `const fs::path root = fs::temp_directory_path() / "kinetra_failure_artifacts_tester_subcase";`

## Line 265

````cpp
// the first run.
````

Before: `const fs::path root = fs::temp_directory_path() / "kinetra_failure_artifacts_tester_subcase";`

## Line 392

````cpp
// Longer than 120 bytes: the first 111 and a hash of the whole name, so that two names
````

Before: `const std::string longer = artifact_folder_name("s.cpp", exactly + "z");`

## Line 393

````cpp
// which share their first 120 bytes get different folders (review of #455).
````

Before: `const std::string longer = artifact_folder_name("s.cpp", exactly + "z");`

## Line 402

````cpp
// From the review of #455: a folder name that is not one plain component would make a failing
````

Before: `TEST_CASE("a folder that is not one plain component leaves the object inactive and the root untouched" *`

## Line 403

````cpp
// test clear the evidence root or its parent.
````

Before: `TEST_CASE("a folder that is not one plain component leaves the object inactive and the root untouched" *`
