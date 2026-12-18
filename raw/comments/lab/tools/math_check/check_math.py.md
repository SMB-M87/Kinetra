# Comments of tools/math_check/check_math.py

Raw material, not published: the comments removed from `tools/math_check/check_math.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 35

````python
# A call of a C or std function: not a member, not one of another namespace such as kinetra::.
````

Before: `_CALL = r"(?<![\w.>:])(?:std\s*::\s*)?(?:{names})[fl]?\s*\("`

## Line 81

````python
"""`text` with comments and string and character literals blanked, every newline kept."""
````

Before: `out: list[str] = []`

## Line 106

````python
# 1'000'000: a digit separator, not a character literal.
````

Before: `if i > 0 and text[i - 1].isalnum() and i + 1 < n and text[i + 1].isalnum():`

## Line 169

````python
"""The entries of an allowlist and the errors in its form.

    A line is `current <path> <rule> <count>` or `exception <path> <rule> <count> <reason>`;
    `#` starts a comment.
    """
````

Before: `entries: list[Entry] = []`

## Line 207

````python
"""One message per file and rule whose count differs from the allowlist's."""
````

Before: `hints = {rule.name: rule.hint for rule in RULES}`

## Line 236

````python
"""One message per rule whose `current` total is larger than at `base`."""
````

Before: `now, before = current_totals(entries), current_totals(base_entries)`

## Line 247

````python
"""The allowlist's text at `ref`, or None when that commit has none."""
````

Before: `if subprocess.run(["git", "-C", str(root), "cat-file", "-e", f"{ref}^{{commit}}"],`
