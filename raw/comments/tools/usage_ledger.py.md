# Comments of tools/usage_ledger.py

Raw material, not published: the comments removed from `tools/usage_ledger.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 62

````python
# Code shows a block as an example (in the docs, in an issue); only a bare comment counts.
````

Before: `CODE = re.compile(r"^ {0,3}('{3,}|~{3,}).*?(?:^ {0,3}\1['~]*[ \t]*$|\Z)|('+)(?!').+?(?<!')\2(?!')", re.S | re.M)`

## Line 68

````python
# Below this many limit points the page gives no ratio: two points fit any line.
````

Before: `MIN_POINTS = 5`

## Line 71

````python
# Calls left in the hour below which collecting stops, so other workflows on the same token keep room.
````

Before: `RESERVE = 150`

## Line 73

````python
# The roles a post block may name; any other is filed as "unknown".
````

Before: `ROLES = ("orchestrator", "worker", "tester", "reviewer", "writer")`

## Line 75

````python
# The roles whose posts report findings.
````

Before: `FINDERS = ("tester", "reviewer")`

## Line 80

````python
"""GitHub refused a call."""
````

Before: `class Exhausted(Exception):`

## Line 84

````python
"""The hourly budget of a call's kind is down to the reserve."""
````

Before: `def number(value: object) -> float | None:`

## Line 87

````python
# --- Parsing -----------------------------------------------------------------------------
````

Before: `def number(value: object) -> float | None:`

## Line 97

````python
"""A model's family from its name or id: "claude-opus-5-5", "opus[1m]" and a provider's
    "us.anthropic.claude-opus-5-5-v1:0" give "opus"; a name with no family word gives None."""
````

Before: `if not isinstance(value, str):`

## Line 107

````python
"""The optional keys of a post block that are valid; an invalid one is left out."""
````

Before: `out: dict = {}`

## Line 124

````python
"""The valid usage blocks in a post's text, in order; an invalid block is skipped."""
````

Before: `blocks = []`

## Line 154

````python
"""The ledger rows of one post: {url, repo, number, body, association, login}."""
````

Before: `if not trusted(post.get("association"), post.get("login")):`

## Line 164

````python
"""The issues a pull request's text closes, as OWNER/NAME#N."""
````

Before: `return [f"{other or repo}#{n}" for other, n in CLOSES.findall(text or "")]`

## Line 168

````python
# --- The ledger file ---------------------------------------------------------------------
````

Before: `class Ledger:`

## Line 198

````python
"""Replaces the rows of one post with what it holds now; returns how many it holds."""
````

Before: `for key in [k for k, r in self.rows.items() if r["url"] == post["url"]]:`

## Line 207

````python
"""The milestone of an issue, or of the issue a pull request closes."""
````

Before: `ref = f"{repo}#{num}"`

## Line 218

````python
# --- Collecting --------------------------------------------------------------------------
````

Before: `class GitHub:`

## Line 226

````python
# Per kind ("core" for REST, "graphql"), what the last answer's headers said.
````

Before: `self.budget: dict[str, dict] = {}`

## Line 262

````python
"""The calls this run made and what remains of each budget."""
````

Before: `left = "; ".join(f"{k} {b['remaining']}/{b['limit']} left until {b['reset']}" for k, b in sorted(self.budget.items()))`

## Line 267

````python
"""Every item of a paginated REST list, following the Link header."""
````

Before: `url = f"{API}/{path}"`

## Line 294

````python
"""Issue and pull request bodies, comments and review comments."""
````

Before: `query = "&since=" + since if since else ""`

## Line 356

````python
"""Pull request reviews, newest pull request update first, down to `since`.

    A review has no time filter of its own; its pull request's update time covers it.
    """
````

Before: `owner, name = repo.split("/", 1)`

## Line 382

````python
"""Discussions with their comments and replies, newest update first, down to `since`."""
````

Before: `owner, name = repo.split("/", 1)`

## Line 406

````python
"""Reads the posts since `since` (default: the ledger's last run) into the ledger.

    Only a complete run from the ledger's own mark moves `collected_at`. A stop at the budget's
    reserve or a refused query keeps what was read but not the new time (see the module doc), and
    a run with `since` leaves the mark alone, so it never skips the gap before `since`.
    """
````

Before: `ledger = Ledger() if rebuild else Ledger.load(ledger_path)`

## Line 432

````python
# The newest-first lists leave an unread gap inside the window on a stop: keep the old mark.
````

Before: `ledger.meta["collected_at"] = started if since == mark and not stopped and not refused else mark`

## Line 444

````python
# --- Deriving ----------------------------------------------------------------------------
````

Before: `def post_costs(rows: list[dict]) -> list[dict]:`

## Line 448

````python
"""Each post row with its own cost: the difference from the same session's previous block.

    A session's totals only grow, so its blocks are ordered by their totals, not by `at`; the
    first block counts from zero. A block repeated in a second post (a worker's block quoted at
    the merge) costs nothing the second time, and its `found` does not count again.
    """
````

Before: `out, last = [], {}`

## Line 478

````python
"""Per session: its role, its last totals, where its blocks were posted, its model (the last
    one named), the findings of its posts and the roles of the subagents it ran."""
````

Before: `out: dict[str, dict] = {}`

## Line 494

````python
"""The issue or pull request a row was posted on, as OWNER/NAME#N."""
````

Before: `return f"{row['repo']}#{row['number']}"`

## Line 507

````python
"""Per role: its sessions, the places they posted on, how many of those are pull requests (all
    of them when `pulls` is None), the spend, the median per session, the findings, and how many
    sessions of other roles ran it as a subagent (counted in their cost).

    A session's spend is the sum of its posts' own costs, so `costs` may be one sprint's rows.
    """
````

Before: `found: dict[str, dict] = {}`

## Line 541

````python
"""Per model family (or "not named"): its sessions, spend and median per session."""
````

Before: `out: dict[str, dict] = {}`

## Line 554

````python
"""Per pair of consecutive limit points: the change in week % and the spend between them.

    A window whose week % fell is a weekly reset and does not count.
    """
````

Before: `points = sorted((r for r in rows if r["kind"] == "limit"), key=lambda r: r["at"])`

## Line 570

````python
"""% of the week per dollar and per 100 pages written, or None below MIN_POINTS."""
````

Before: `valid = [w for w in spans if not w["reset"]]`

## Line 580

````python
# --- Rendering ---------------------------------------------------------------------------
````

Before: `def money(usd: float) -> str:`

## Line 593

````python
# GitHub redirects an issue link to its pull request.
````

Before: `return f"[{repo.split('/')[1]}#{num}](https://github.com/{repo}/issues/{num})"`

## Line 664

````python
# Every pull request read has an entry in `closes`, also when it closes nothing.
````

Before: `pulls = set(ledger.meta["closes"])`

## Line 711

````python
# --- Command line ------------------------------------------------------------------------
````

Before: `def main(argv: list[str] | None = None) -> int:`
