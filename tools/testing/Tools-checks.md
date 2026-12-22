# Small checks for mistakes reviewers kept finding

Reviewers kept finding the same kinds of mistakes: an old name left in one page, a comment in the code, a test that fakes a key press in a way no keyboard does. A mistake that a program can see should not cost a person's attention. Each check on this page looks for one such mistake.

## Table of contents

- [Old names left behind](#old-names-left-behind)
- [No comments in the code](#no-comments-in-the-code)
- [Input in tests](#input-in-tests)
- [The description of a pull request](#the-description-of-a-pull-request)
- [The table of targeted tests](#the-table-of-targeted-tests)

[Tools](Tools) · [Documentation index](Home)

## Old names left behind

Say you rename the CI job `ubuntu` to `linux`. The workflow is right, and three pages still tell the reader to look at `ubuntu`. The rule is that every copy changes with the original ([agent guide](Work-agent-guide#repository-documentation)); [check_copies.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/check_copies.py) does the searching.

It compares your change with the branch it goes to and collects the names that disappeared: CI jobs, CMake options, presets, `-D` flags, and code names in Markdown. Then it lists every place in Markdown and YAML, submodules included, that still uses one. With `--term` you add an old wording of your own, searched without looking at capitals.

```sh
python3 tools/check_copies.py --term 'warnings reported'           # in Kinetra
python3 external/Kinetra/tools/check_copies.py --base origin/main  # in Kinetra-Lab
```

A hit is a candidate, not a fault, so look at each one. The script exits 0 even with hits, or 1 with `--strict`. It has two blind spots. It does not read code: `git grep --recurse-submodules -n -i '<word>'` covers that. And it does not recognise a rule that was retold in other words; only a reader does.

## No comments in the code

The project's own code holds no comments; what they used to say is on these pages ([why](Work-documentation#code-comments)). [check_comments.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/check_comments.py) fails on any comment in C++, CMake, Python, shell, JavaScript or a workflow, and names the file and line. CI runs it on the whole tree. With `--base <ref>` it looks only at the lines your change adds.

Some comments are instructions to a tool, and those stay: `NOLINT`, `clang-format off`, a shebang, `noqa` and the like, without a reason behind them. A license line stays, as does the version behind an action that is pinned to a commit, and the text a Python program prints as its `--help`. Third-party and generated files are skipped.

[strip_comments.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/strip_comments.py) removes what the check reports. It takes out the line, or the end of the line, and gives an emptied Python body a `pass`. Run clang-format on the C++ files afterwards. Two options help you do it safely: `--raw DIR` first saves the removed comments with the code they stood before, and `--verify REF` proves that nothing but comments changed, by comparing the code of both versions with comments left out.

## Input in tests

In a real frame a key is *pressed* once and then *held*. A test that fills in the engine's `Input` by hand and uses it for two frames reports the press twice, which no keyboard does. So a test never makes an `Input` itself: it asks a [`SyntheticInput`](Engine-runtime-scripted-input), a pretend keyboard and mouse that reports every press once.

[check_test_input.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/check_test_input.py) reports a test that assigns a field of an `Input` (`pressed`, `mouse`, `wheel` and so on) or constructs one. An `Input` that comes from a call, or is passed along as a parameter, is fine.

```sh
python3 tools/check_test_input.py              # Kinetra's tests/
python3 tools/check_test_input.py <path> ...   # other directories or files
```

It reads lines and does not know types. An empty `{}` passed where a function takes an `Input` goes unseen, and a field of another type that has one of these names is reported by mistake; give such a field another name. CI runs it in Kinetra, and in Lab on the tests and the capture tool.

## The description of a pull request

The description of a pull request is what remains of a change: after the merge it becomes a page in the wiki. An empty one is a hole in the record. [check_record.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/check_record.py) reads it on every pull request, also when someone edits it, and shows up as the check `Record / record`.

It **fails** when a [required section](Work-workflow-description#the-sections) is missing or empty. Headings inside comments and code do not count, so the untouched template fails too. It **warns** when a commit by an agent does not name its session, or when the review notes of such a change have no `Sessions:` line. The effort line is not checked, because the orchestrator fills it in at the merge.

```sh
python3 tools/check_record.py --body <file> --range origin/main..HEAD   # before opening
python3 tools/check_record.py --event "$GITHUB_EVENT_PATH"              # in CI
```

It exits 0 when the description is complete, 1 when it is not, and 2 on wrong arguments. Dependabot's pull requests and those of the automation (`chore/kinetra-pointer`, `chore/wiki-history`) are skipped.

It is a workflow of its own, so that editing a sentence does not start the whole build again. And it is not among the *required* checks, because the merge tool edits the description right before it merges, which starts a new run. The [merge tool](Tools-merge) waits for that run and refuses while it is red, so an agent's merge cannot get past it.

## The table of targeted tests

You changed one file; which tests do you run? [impact.md](Tools-verify-impact) answers that for Kinetra: for each path its area, its level, and the build targets and test names that go with it. The `verify` skill reads it, and so does Lab's [verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify) when Lab moves to a newer Kinetra. That is why the format is fixed: the same columns, one regular expression per row, and paths in code spans where `*` stays within a folder, `**` crosses folders and `?` is one character.

A table like this goes stale the day someone adds a header. So the test `test_impact_table.py` compares it with `CMakeLists.txt` and with which file includes which: every suite, every source, every header and every file in `tests/` must have a row, each expression must select exactly the suites of its row, and a row must name every suite that exercises one of its files.
