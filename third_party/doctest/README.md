# doctest

Vendored copy of [doctest](https://github.com/doctest/doctest) **v2.5.3**, a single-header C++ test framework (MIT, see [LICENSE.txt](LICENSE.txt)). It is checked in so that builds and CI need no network access or system package.

## Table of contents

- [Contents](#contents)
- [Updating](#updating)
- [Code scanning](#code-scanning)

[Parent guide](../../README.md) · [Documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home) · [Testing](https://github.com/SMB-M87/Kinetra/wiki/Tools-testing)

## Contents

| Path | Origin | Purpose |
| --- | --- | --- |
| `doctest/doctest.h` | upstream `doctest/doctest.h` (sha256 `cfd518a3…1421`) | The framework |
| `cmake/doctest.cmake`, `cmake/doctestAddTests.cmake` | upstream `scripts/cmake/` | One CTest entry per `TEST_CASE` |
| `LICENSE.txt` | upstream | MIT license |
| `CMakeLists.txt`, `doctest_main.cpp` | Kinetra | `kinetra_doctest` (system include) and `kinetra_doctest_main` (shared `main()`, which fails a run in which no case passes the filters) |

Upstream files are unchanged; do not edit them. Tests are registered with `kinetra_add_doctest` from [KinetraTesting.cmake](../../cmake/KinetraTesting.cmake).

## Updating

Download the same four upstream files from the new release tag, update the version and checksum above, run the full verification level, and note the update in the pull request.

## Code scanning

CodeQL scans this header with the rest of the tree. Known alerts in it, with the verdict; dismiss them in the Security tab with that reason, and check them again after an update.

| Rule | Place | Verdict | Why |
| --- | --- | --- | --- |
| `cpp/use-after-free` | `doctest.h`, `String::operator+=`, the `memcpy` after `delete[] data.ptr` (8264 in v2.5.3) | False positive (SMB-M87/Kinetra#345) | `data.ptr` is set to the new block `temp` before the `memcpy`, which writes to `data.ptr + my_old_size` and reads `other.c_str()`. Even when `other` is `*this`, `c_str()` then returns `temp`, so the freed block is never read. Appends that grow a heap string run clean under AddressSanitizer. |

A self-append (`s += s` on a heap string that must grow) does trip AddressSanitizer in that `memcpy`, as `memcpy-param-overlap` inside the new block: an upstream defect, not a use after free. Kinetra never appends a `doctest::String` to itself: its `StringMaker` texts are built in `std::string`.
