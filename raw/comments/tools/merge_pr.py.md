# Comments of tools/merge_pr.py

Raw material, not published: the comments removed from `tools/merge_pr.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 50

````python
# The titles of the issue that the watch of main opens in Kinetra-Lab (tools/ci/windows_watch.py);
````

Before: `WATCH_TITLES = ("CI red on main", "Windows red on main")`

## Line 51

````python
# the older one stays until no open issue carries it.
````

Before: `WATCH_TITLES = ("CI red on main", "Windows red on main")`

## Line 53

````python
# The bot that GITHUB_TOKEN writes as, URL-encoded for the query.
````

Before: `BOT = "github-actions%5Bbot%5D"`

## Line 55

````python
# The engine's pointer in Kinetra-Lab: a pull request that changes only it builds nothing new.
````

Before: `POINTER = "external/Kinetra"`

## Line 57

````python
# The build jobs that CI's changes job skips for a docs-only pull request.
````

Before: `BUILDS = ("linux", "windows")`

## Line 64

````python
"""One REST call through gh; the JSON answer, or None for an empty one."""
````

Before: `cmd = ["gh", "api", "-X", method, path]`

## Line 76

````python
"""The effort line of https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-effort-line, without "this post"."""
````

Before: `return (f"Effort: {written / 1000:.1f}k tokens written (≈ {round(written / 650)} pages) · "`

## Line 89

````python
"""The body with its last placeholder replaced by line and block; None without a placeholder."""
````

Before: `at = body.rfind(PLACEHOLDER)`

## Line 97

````python
"""Sorts runs of one name by when they finished; the id, which grows, breaks a tie."""
````

Before: `return run.get("completed_at") or "", run.get("id") or 0`

## Line 102

````python
"""A cancelled run that a run of the same name finished well after (SMB-M87/Kinetra#380).

    Two events close together each start a record run, and the workflow's concurrency group
    cancels the older one; the head then lists both, so the cancelled twin does not count."""
````

Before: `if run.get("status") != "completed" or run.get("conclusion") != "cancelled":`

## Line 114

````python
"""Check runs that are not finished well, as "name: state"; one entry when there are none.

    A cancelled run does not count when a run of the same name finished well after it."""
````

Before: `if not runs:`

## Line 143

````python
"""The open issues of the watch of a red main, by number."""
````

Before: `issues = api("GET", f"repos/{repo}/issues?state=open&creator={BOT}&per_page=100")`

## Line 151

````python
"""Whether the description closes the issue with a closing keyword, as GitHub reads it: by
    ``#N``, ``OWNER/NAME#N`` or the issue's URL."""
````

Before: `name = re.escape(repo)`

## Line 163

````python
"""CI's changes job passed and skipped every build job: the pull request changes no code."""
````

Before: `builds = [run for run in runs if is_build(str(run.get("name", "")))]`

## Line 182

````python
"""Why main's red state blocks this merge; None when it does not."""
````

Before: `open_ = watch_issues(api, repo)`

## Line 200

````python
"""The check runs once the record run started by our own edit has finished.

    GitHub lists the latest run per name, so that run is a record run whose id was not there
    before the edit. Polls every POLL seconds for at most wait seconds. When no new run shows up,
    the edit started none and the current runs stand."""
````

Before: `waited = 0.0`

## Line 220

````python
"""Checks and merges; (merged, the one line to print)."""
````

Before: `name = f"{args.repo}#{args.pr}"`
