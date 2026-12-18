# Comments of tools/tests/test_alert_mirror.py

Raw material, not published: the comments removed from `tools/tests/test_alert_mirror.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/alert_mirror.py against a GitHub held in memory; no network.

The alerts come from fixtures/code_scanning_alerts.json, in the form of the REST answer of
``code-scanning/alerts`` (sessions get 403 on it, so the real answer is only seen on main).

Run: python3 -m unittest discover -s tools/tests
"""
````

Before: `from __future__ import annotations`

## Line 36

````python
"""Alerts, issues and milestones of one repository, and every write made."""
````

Before: `def __init__(self, alerts: list[dict], issues: list[dict] | None = None, page: int | None = None) -> None:`
