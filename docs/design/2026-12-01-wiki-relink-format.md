# Relinked code comments follow the formatter

Status: implemented · Branch: `ccr-b073bd11-llfvei` · Related: [roadmap item](../roadmap.md#now), [wiki workflow](https://github.com/SMB-M87/Kinetra/wiki/2026-12-01-wiki-history)

The wiki workflow's first run in Lab failed CI's format check: a wiki URL in place of a design's path made three comment lines longer than the column limit. After a relink, the scripts now format the changed C and C++ files with the clang-format version CI checks with.

[Directory guide](README.md) · [Documentation index](../README.md)

## Problem

- Kinetra-Lab#232, opened by `wiki-history`, failed `linux`: `clang-format --dry-run --Werror` reported `labs/dotio/tests/dotio_tests.cpp:701` and `labs/i4sim/tests/pressure_tests.cpp:405`, comment lines over the 110 columns after `docs/design/<name>.md` became `https://github.com/SMB-M87/Kinetra-Lab/wiki/<name>`.
- While that pull request stays red it stays open, and `lab-pointer` waits for it, so Lab's pointer cannot bring a fixed script.

Goals: a relink never leaves a C or C++ file that CI's format check rejects, in `wiki_history.sh` and in `lab_pointer.sh`. Non-goal: other text files, which no formatter checks.

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| Where to fix | Format after the relink, with `tools/format_changes.sh`, instead of a shorter link | The URL cannot be shorter; the formatter decides line breaks in this repository, so its output always passes its check |
| Which clang-format | `clang_format_version` from `tools/cloud_setup.sh`, from PyPI into a temporary virtual environment when `PATH` lacks it | The version CI pins; the runner has none |
| Lab#232 | One formatting commit on its branch `chore/wiki-history`, with the user's leave | The pointer waits for it, so only a commit there unblocks Lab |

## Test plan

| Goal or scenario | Check | Level |
| --- | --- | --- |
| The three comments pass the format check after a relink | A fresh clone of Lab `main`, `wiki_history.py move` with the real wikis, `format_changes.sh`, then `clang-format --dry-run --Werror` on the files: failed before, passes after | Targeted |
| The version comes from PyPI when `PATH` has another | The same run with Ubuntu's `clang-format` first on `PATH` | Targeted |
| The scripts and workflows | `shellcheck`, `actionlint`; the pull request's dry runs | Full |

## Open points

None.
