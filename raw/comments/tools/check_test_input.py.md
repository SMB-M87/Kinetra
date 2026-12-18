# Comments of tools/check_test_input.py

Raw material, not published: the comments removed from `tools/check_test_input.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````python
"""Find tests that make or fill a ``kinetra::Input`` themselves.

Usage: python3 tools/check_test_input.py [PATH ...]

A test gets the ``Input`` of each frame from a ``kinetra::SyntheticInput``
(``include/kinetra/view/synthetic_input.h``), which reports every edge once. An ``Input``
filled by hand and reused reports its edge twice, or holds a key that was never pressed
(rule: https://github.com/SMB-M87/Kinetra/wiki/Tools-testing#rules-for-tests).

Searches every ``*.cpp`` and ``*.h`` file under each PATH (default: the ``tests`` directory
of the repository this script is in) and prints one ``path:line: reason`` per finding:

- an assignment to a field of an ``Input`` through an object: ``pressed``, ``held``,
  ``clicked``, ``mouse_down``, ``right_clicked``, ``right_mouse_down``, ``wheel``, ``text``,
  ``mouse`` and ``focus_lost``, or ``pressed.fill(...)`` and ``held.fill(...)``;
- an ``Input`` a test constructs: ``Input name;``, ``Input name{...}`` or ``Input{}``.

An ``Input`` initialized from a call (``Input frame = device.next_frame();``), a parameter
(``const Input &``) and a comparison (``==``) are fine. Comments are not searched.

What it cannot see: an empty ``{}`` passed where a function takes an ``Input``, and a field
of another type with one of these names; give such a field another name.

Exit status: 0 without findings, 1 with findings, 2 when a PATH does not exist.
"""
````

Before: `from __future__ import annotations`

## Line 35

````python
# A member reached through an object (`input.clicked`, `frame().held[i]`, `it->wheel`), then
````

Before: `ASSIGNED = re.compile(`

## Line 36

````python
# an assignment; `==` is a comparison. A designated initializer (`{.text = ...}`) has no object.
````

Before: `ASSIGNED = re.compile(`

## Line 54

````python
"""The findings in one file's text, as (line number, reason), in line order."""
````

Before: `found = []`
