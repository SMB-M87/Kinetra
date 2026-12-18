# Comments of tools/agent_map.py

Raw material, not published: the comments removed from `tools/agent_map.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 46

````python
# The map's navigation: a file of the mapped repository, else, in this script's own repository,
````

Before: `NAVIGATION = (("Documentation index", "docs/README.md", "Home"), ("Agent guide", ".agents/README.md", "Work-agent-guide"))`

## Line 47

````python
# whose explaining pages live in its wiki, that wiki's page.
````

Before: `NAVIGATION = (("Documentation index", "docs/README.md", "Home"), ("Agent guide", ".agents/README.md", "Work-agent-guide"))`

## Line 50

````python
# Third-party code and other repositories: not ours to map.
````

Before: `EXCLUDED_DIRS = ("external/", "third_party/", "include/glad/", "include/KHR/", ".github/", "docs/wiki/")`

## Line 66

````python
"""Tracked files below root, as sorted POSIX paths.

    Only tracked files, so a scratch file never reaches the map and fails CI's ``--check``; a new
    file shows once it is added (``git add``). ``-z`` keeps non-ASCII paths unquoted.
    """
````

Before: `output = subprocess.run(`

## Line 85

````python
"""One line of plain text: links unwrapped, the first sentence, at most SUMMARY_LIMIT."""
````

Before: `text = MARKDOWN_LINK.sub(r"\1", " ".join(text.split()))`

## Line 94

````python
"""Whether a line holds nothing but links (a navigation line or a directory-guide line)."""
````

Before: `rest = MARKDOWN_LINK.sub("", line)`

## Line 100

````python
"""The first sentence of the first paragraph below the ``# `` title, or an empty string."""
````

Before: `lines = text.splitlines()`

## Line 102

````python
# front matter
````

Before: `end = next((i for i, line in enumerate(lines[1:], 1) if line.strip() == "---"), 0)`

## Line 125

````python
"""The index just past the bracket that closes the one at ``start``, or len(text)."""
````

Before: `depth = 0`

## Line 138

````python
"""The declaration without its leading ``template <...>`` heads and ``requires`` clauses."""
````

Before: `while True:`

## Line 145

````python
# one constraint after another, joined by && or ||
````

Before: `if text.startswith("("):`

## Line 161

````python
"""The text without template argument lists, so ``std::array<T, n.size()> x`` reads as ``x``.

    Only a ``<`` right after a name opens a list; innermost lists go first, so nested ones go too.
    """
````

Before: `while True:`

## Line 173

````python
"""(name, whether it is a type) of a C++ declaration, or None for an operator or none.

    ``declaration`` runs from its first line up to the first ``{`` or ``;``, template heads
    and ``requires`` clauses included.
    """
````

Before: `line = strip_heads(re.sub(r"\[\[[^\]]*\]\]", "", " ".join(declaration.split())))`

## Line 189

````python
# a constant: the name before `=`, not a call after it
````

Before: `if match := FUNCTION.search(line):`

## Line 193

````python
# a variable cut at its `{` initializer or its `;`
````

Before: `return None`

## Line 198

````python
"""(name, is a type) of each column-0 declaration, in order (SMB-M87/Kinetra#438).

    A declaration may span lines (a template head, a ``requires`` clause, a return type on its
    own line): its lines are joined up to the first ``{`` or ``;``.
    """
````

Before: `found: list[tuple[str, bool]] = []`

## Line 222

````python
"""The map line of a header: its declared names, or None when it declares none."""
````

Before: `names: list[str] = []`

## Line 234

````python
"""The first sentence of the module docstring's first paragraph."""
````

Before: `try:`

## Line 243

````python
"""The first sentence of the first comment block below the shebang."""
````

Before: `paragraph: list[str] = []`

## Line 264

````python
"""The map's lines by section title, each section sorted by path."""
````

Before: `found: dict[str, list[str]] = {"Documents": [], "Modules": [], "Headers": [], "Tools": [], "Skills": []}`

## Line 274

````python
# a skill's own pages: its SKILL.md and README stand for them
````

Before: `elif name == "README.md" and len(parts) > 1 and not path.startswith(("docs/", ".agents/")):`

## Line 277

````python
# a top-level, docs/ or .agents/ page, or a module's own page
````

Before: `if name not in ("CHANGELOG.md", "LICENSE.md"):`

## Line 291

````python
"""The wiki branch's name, from wiki_publish.py beside this script."""
````

Before: `sys.path.insert(0, str(Path(__file__).resolve().parent))`

## Line 300

````python
"""One line per page of ``origin/<wiki branch>``; none when that ref is absent."""
````

Before: `ref = f"origin/{docs_branch()}"`

## Line 328

````python
"""This script's path from root: ``tools/agent_map.py``, or in Lab ``external/Kinetra/...``."""
````

Before: `relative = Path(os.path.relpath(Path(__file__).resolve(), root)).as_posix()`

## Line 334

````python
"""The whole map as Markdown."""
````

Before: `found = sections(root, output)`
