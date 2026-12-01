# 0020: Windows is supported, and required CI builds it with GCC and Clang

Status: accepted. Amends the platform line of [0001](2026-11-15-decision-0001-independent-2d-foundation.md): which platforms and compilers Kinetra and Kinetra-Lab support, and what proves it.

## Table of contents

- [Context](#context)
- [Decision](#decision)
- [Consequences](#consequences)

[Directory guide](2026-12-01-decision-index.md) · [Project overview](../../README.md) · [Documentation index](../README.md)

## Context

[ADR 0001](2026-11-15-decision-0001-independent-2d-foundation.md) named Linux the supported platform and claimed no Windows support. Kinetra-Lab has since shipped a Windows zip and run a native Windows job in CI, but that job did not count for the required status `checks`, and Kinetra's own suites never ran on Windows. Measured on 2026-11-30 over Kinetra-Lab's last 300 CI runs, the Windows job failed three times, each for a real fault Linux did not show, and once a merge went ahead with it red ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-windows-ci#problem)). The development guide promised "GCC or Clang", but no CI job compiled with Clang.

When the Windows jobs first ran as required, they found more: Clang rejected three test checks that GCC accepted, Clang's `-Wconversion` reported 79 sign conversions in the engine and 69 in Kinetra-Lab that GCC's does not, and sdl2-compat on Windows crashed on a pushed text event.

## Decision

- **Windows is a supported platform** of Kinetra and Kinetra-Lab, built natively in MSYS2.
- **Required CI builds and tests it twice:** with GCC and libstdc++ (UCRT64) and with Clang and libc++ (CLANG64). The required status `checks` fails when either fails. The graphics cases and Lab's smoke runs run there on Mesa's software OpenGL, as on Linux.
- **One warning set for both compilers:** `-Wsign-conversion` joins `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`, because Clang's `-Wconversion` includes it and GCC's does not for C++. A Linux build with GCC then reports what the Clang entry would fail on.

Rejected: Linux only, with Lab's Windows job informative (a fault there merged unblocked, and Kinetra's faults reached Windows only after their merge); GCC only on Windows (Clang was promised but never built); `-Wno-sign-conversion` for Clang (the same set on both compilers, but signed-to-unsigned index conversions stay unchecked).

## Consequences

- A pull request is verified when Linux and both Windows entries pass. A Windows-only fault blocks the merge in the pull request that causes it, not in the pointer-only pull request after it.
- Engine and Lab code index with explicit conversions; `slot()` helpers in a few files turn an `int` id into a vector index in one place.
- A test that pushes synthetic SDL events must work through sdl2-compat on Windows. The one known exception, a pushed `SDL_TEXTINPUT`, is skipped there and still runs on Linux's SDL2 ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-windows-ci#open-points)).
- MSVC, macOS and Clang on Linux remain unsupported until a decision adds them.
