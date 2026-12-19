# Comments of tools/progress/tests/test_main_page.py

Raw material, not published: the comments removed from `tools/progress/tests/test_main_page.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of main_page.py: offline, on a site made from the real head.html and Kinetra's shell.

Run: python3 -B -m unittest discover -s tools/progress/tests
"""
````

Before: `from __future__ import annotations`

## Line 27

````python
"""A page as package_web.sh writes it: a shell with head.html at the end of its head."""
````

Before: `return f"<!doctype html><html><head><title>{title}</title>{HEAD}</head><body><canvas></canvas></body></html>"`

## Line 32

````python
"""index.html as tools/release/package_web.sh makes it from a built shell."""
````

Before: `shell = re.sub(r"<title>[^<]*</title>", "<title>Kinetra-Lab</title>", shell, count=1)`

## Line 38

````python
"""The value of the first single-quoted JavaScript literal assigned to holder.innerHTML."""
````

Before: `start = script.index("holder.innerHTML = '") + len("holder.innerHTML = '")`

## Line 74

````python
# The badge's markup is a string in a script, so no </ ends the script early.
````

Before: `script = stamped[stamped.rindex("<script>"):stamped.rindex("</script>")]`

## Line 107

````python
"""Tests from the tester session (SMB-M87/Kinetra-Lab#1019), moved to the root when the user
    made the root show main (2026-12-18): what the issue and the README promise, on pages as the
    release's tools make them."""
````

Before: `def setUp(self) -> None:`

## Line 123

````python
# Emscripten replaces {{{ SCRIPT }}} with a <script src> tag, which adds no </body>.
````

Before: `shell = SHELL.read_text(encoding="utf-8").replace(`

## Line 142

````python
# The service worker's registration and "What is new" stay: the root keeps its worker.
````

Before: `before = self.read()`

## Line 159

````python
# The docstring promises PageError for a value it refuses; main() only catches that, so
````

Before: `for built in ("2026-02-30T12:00:00Z", "2026-12-18T25:00:00Z", "2026-13-01T00:00:00Z"):`

## Line 160

````python
# anything else is a traceback in the Site run instead of the one-line refusal.
````

Before: `for built in ("2026-02-30T12:00:00Z", "2026-12-18T25:00:00Z", "2026-13-01T00:00:00Z"):`
