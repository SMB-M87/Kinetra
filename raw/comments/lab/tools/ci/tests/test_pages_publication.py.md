# Comments of tools/ci/tests/test_pages_publication.py

Raw material, not published: the comments removed from `tools/ci/tests/test_pages_publication.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of how often a merge publishes the Pages site (SMB-M87/Kinetra-Lab#1001): every workflow
of the repository is read, each job's `if` is evaluated for the events one merge, one version tag
and one CI run of a pull request start, and the jobs that would deploy Pages are counted. A test
fails when a merge would deploy twice or never, or when a deploy could run outside the concurrency
group `pages`."""
````

Before: `from __future__ import annotations`

## Line 15

````python
# PyYAML is on GitHub's runners; a machine without it skips, CI fails
````

Before: `yaml = None`

## Line 22

````python
# site.yml deploys only when its job switch found Pages publishing from Actions: assume it does.
````

Before: `PAGES_ON = {"switch": {"on": "true"}}`

## Line 27

````python
# PyYAML reads the key `on` as True.
````

Before: `data = yaml.safe_load(path.read_text(encoding="utf-8"))`

## Line 47

````python
"""The values of github.*, inputs.* and needs.* that a job's `if` reads."""
````

Before: `def __init__(self, github: dict, inputs: dict | None = None) -> None:`

## Line 61

````python
# GitHub compares null as equal to '': an input of another event is empty.
````

Before: `return "" if value is None else value`

## Line 69

````python
"""Evaluates a job's `if` as GitHub does for the operators the workflows use: ==, !=, !, &&,
    ||, parentheses, startsWith and the status functions. Without a status function, success()
    is implied."""
````

Before: `text = expression.strip()`

## Line 79

````python
# Rewrite only outside the string literals, so that 'true' stays a string.
````

Before: `parts = re.split(r"('[^']*')", text)`

## Line 91

````python
# a workflow of this repository
````

Before: `return value and (needs_ok if implied else True)`

## Line 97

````python
"""The jobs of one run that start, in the order of their needs; a job that runs ends with the
    result `results` gives it, success by default, and the outputs `outputs` gives it, none by
    default."""
````

Before: `results = results or {}`

## Line 119

````python
# A need that names no job, or a cycle, would otherwise loop forever.
````

Before: `assert len(ended) > before, f"jobs wait on needs that never end: {set(jobs) - set(ended)}"`

## Line 161

````python
"""The deploys of Pages that one run of a workflow makes, each as `workflow/job`; a job that
    calls site.yml deploys when site.yml's own jobs let it, with the caller's context."""
````

Before: `found = []`

## Line 183

````python
"""Every deploy one merge makes: the runs its push to main starts, and After CI's run
        when CI's run of that push completes."""
````

Before: `found = []`

## Line 202

````python
# workflow_run `completed` fires for any conclusion; the site keeps the last merge's page.
````

Before: `self.assertEqual(self.merge_deploys(ci_conclusion="failure"),`

## Line 217

````python
# After CI publishes only when CI ran on the push: a path or branch filter on CI's push
````

Before: `ci = self.all["ci.yml"]`

## Line 218

````python
# would leave such a merge unpublished.
````

Before: `ci = self.all["ci.yml"]`
