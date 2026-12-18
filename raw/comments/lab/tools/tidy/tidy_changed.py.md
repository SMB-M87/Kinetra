# Comments of tools/tidy/tidy_changed.py

Raw material, not published: the comments removed from `tools/tidy/tidy_changed.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````python
#: Directories whose C++ is Lab's own; external/ holds Kinetra, which checks its own.
````

Before: `FIRST_PARTY = ("labs/", "launcher/", "tools/")`

## Line 29

````python
#: The outputs of a build statement of build.ninja: what comes before its rule's colon.
````

Before: `BUILD_OUTPUTS = re.compile(r"^build (.*?)(?<!\$): ", re.MULTILINE)`

## Line 31

````python
#: A quoted or angled include.
````

Before: `INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.MULTILINE)`

## Line 33

````python
#: A diagnostic line of clang-tidy: `file:line:col: warning: message [check,...]`. With
````

Before: `FINDING = re.compile(`

## Line 34

````python
#: --warnings-as-errors its level reads `error` and the checks end with `-warnings-as-errors`.
````

Before: `FINDING = re.compile(`

## Line 43

````python
"""The paths of `paths` that are Lab's own C++ files, sorted and without duplicates."""
````

Before: `return sorted({p for p in paths if p.startswith(FIRST_PARTY) and p.endswith(SUFFIXES)})`

## Line 52

````python
"""Lab's C++ files that differ between the merge base of `base` and HEAD and the
    working tree, and still exist."""
````

Before: `merge_base = git(root, "merge-base", base, "HEAD").strip()`

## Line 61

````python
"""Every tracked C++ file of Lab's own."""
````

Before: `return first_party_cpp(git(root, "ls-files", *FIRST_PARTY).splitlines())`

## Line 66

````python
"""The headers that `build_ninja`, the text of a build.ninja, writes: outputs and
    byproducts (implicit outputs, after `|`) such as launcher/preview_pixels.h and
    tools/bench/generated/bench_build_info.h, relative to the build directory."""
````

Before: `headers = set()`

## Line 79

````python
"""Lab's own source files with a compile command in `build`, relative to `root`."""
````

Before: `entries = json.loads((build / "compile_commands.json").read_text())`

## Line 92

````python
"""Whether `source_text`, the text of `source`, includes `header` (a path from the root):
    by a path that ends the header's, or by its name from the same directory."""
````

Before: `for name in INCLUDE.findall(source_text):`

## Line 103

````python
"""The files to run: each source file of `files` itself, and for each header a source of
    `sources` that includes it, preferring one in the header's own module (its first two
    directories), then the first by name. A header that no source includes runs on its own."""
````

Before: `texts: dict[str, str] = {}`

## Line 126

````python
"""clang-tidy's exit status and output for one file; a finding makes the status nonzero."""
````

Before: `result = subprocess.run(`

## Line 137

````python
"""The findings in `output`, clang-tidy's text, in Lab's files: each with its path from
    `root`, line, column, check and message. Notes, and lines in files outside `root`, are left
    out; a finding with several checks keeps the first."""
````

Before: `found = []`

## Line 157

````python
# A compile error stays an error; a warning stays one, also when
````

Before: `"level": "error" if match["level"] == "error" and "-warnings-as-errors" not in checks else "warning",`

## Line 158

````python
# --warnings-as-errors makes it fail the run.
````

Before: `"level": "error" if match["level"] == "error" and "-warnings-as-errors" not in checks else "warning",`

## Line 166

````python
"""The documentation page of `check`, such as bugprone-use-after-move; None for the
    compiler's own diagnostics (clang-diagnostic-*), which have none."""
````

Before: `if check.startswith("clang-diagnostic-") or "-" not in check:`

## Line 171

````python
# clang-analyzer-core.NullDereference
````

Before: `group, name = "clang-analyzer", check.removeprefix("clang-analyzer-")`

## Line 177

````python
"""A SARIF 2.1.0 log of `found`, one run of the tool clang-tidy, with each finding once
    (a header's finding repeats in every source that includes it) and paths from the root."""
````

Before: `unique = sorted({tuple(sorted(f.items())): f for f in found}.values(),`

## Line 222

````python
"""Writes the SARIF log of `found` to `path`, creating its directory."""
````

Before: `path.parent.mkdir(parents=True, exist_ok=True)`

## Line 229

````python
"""Runs every file and prints the files with findings; returns their number. The findings
    are added to `found` when it is given."""
````

Before: `failed = 0`

## Line 284

````python
# Generated headers exist only after a build, and the files that include them cannot be
````

Before: `if (build / "build.ninja").is_file():`

## Line 285

````python
# parsed without them.
````

Before: `if (build / "build.ninja").is_file():`
