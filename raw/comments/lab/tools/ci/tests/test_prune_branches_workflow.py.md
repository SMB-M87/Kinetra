# Comments of tools/ci/tests/test_prune_branches_workflow.py

Raw material, not published: the comments removed from `tools/ci/tests/test_prune_branches_workflow.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of the prune-branches workflow's safety (SMB-M87/Kinetra#443): which event deletes and
which only reads. The workflow's DRY_RUN expression is evaluated for each event, and its run step
is run in bash with a stand-in for python3 that records the arguments, so a test fails when an
event that must only read would delete, or the reverse."""
````

Before: `from __future__ import annotations`

## Line 18

````python
# PyYAML is on GitHub's runners; a machine without it skips, CI fails
````

Before: `yaml = None`

## Line 27

````python
# PyYAML reads the key `on` as True.
````

Before: `data = yaml.safe_load(WORKFLOW.read_text(encoding="utf-8"))`

## Line 40

````python
"""Evaluates a GitHub expression of ==, &&, || and parentheses over github.event_name and
    inputs.*, and renders it as GitHub renders an env value."""
````

Before: `body = re.fullmatch(r"\$\{\{(.*)\}\}", expression.strip(), re.S)`

## Line 53

````python
# an input of another event is empty
````

Before: `value = eval(text, {"__builtins__": {}}, names)`

## Line 54

````python
# noqa: S307: a workflow of this repository
````

Before: `if value is True:`

## Line 63

````python
"""The prune step's shell, with python3 replaced by a stand-in."""
````

Before: `def __init__(self, data: dict, dry_run: str, exit_code: int = 0) -> None:`

## Line 84

````python
# A run step without `shell:` runs as bash -e {0}, without pipefail; with `shell: bash`
````

Before: `shell = ["bash", "-e"]`

## Line 85

````python
# as bash --noprofile --norc -eo pipefail {0}.
````

Before: `shell = ["bash", "-e"]`

## Line 127

````python
# A new event (push, workflow_run) would delete without anyone asking.
````

Before: `self.assertEqual(set(self.data["on"]), {"schedule", "workflow_dispatch", "pull_request"})`

## Line 138

````python
# An empty flags array under set -u must not stop the step.
````

Before: `run = Run(self.data, "false")`

## Line 144

````python
# The log goes through tee; without pipefail the run would look green, and a run step
````

Before: `run = Run(self.data, "true", exit_code=1)`

## Line 145

````python
# without `shell: bash` has no pipefail of its own.
````

Before: `run = Run(self.data, "true", exit_code=1)`

## Line 148

````python
# The log still reaches the run's summary, on exactly the runs where it matters.
````

Before: `self.assertIn("would delete 0", run.summary)`

## Line 160

````python
# The recorded Kinetra has the script and the flags the step passes.
````

Before: `script = ROOT / "external" / "Kinetra" / "tools" / "prune_branches.py"`
