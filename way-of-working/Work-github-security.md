# Code scanning and Dependabot

Two kinds of robots look after the safety of both repositories. One reads our code and reports what looks dangerous. The other keeps the building blocks of our workflows up to date. This page tells what they do, and what you do when one of them has found something.

## Table of contents

- [Code scanning](#code-scanning)
- [When you get an alert](#when-you-get-an-alert)
- [Dependabot](#dependabot)
- [Reporting a vulnerability](#reporting-a-vulnerability)
- [Open points](#open-points)

[Where what lives](Work-github) · [Documentation index](Home)

## Code scanning

GitHub's own scanner, CodeQL, reads the C++, the Python and the workflows. It runs on every pull request, on every push to `main` and once a week. What it finds appears as a note in the pull request and in the tab *Security and quality*.

Kinetra-Lab adds a second one. [clang-tidy](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-tidy) looks at the C++ files that a change touches, and its findings go to the same tab. The step in CI that fails is still what stops a merge; the tab keeps the history. A finding closes by itself when the next push no longer has it. A pull request from a fork may not write there and skips it. Kinetra's own CI sends no findings of clang-tidy.

A session cannot open that tab. So every open alert on `main` also becomes an **issue**, in the repository it belongs to:

```mermaid
flowchart LR
    Scan["CodeQL and clang-tidy<br/>read the code"] --> Alert["an alert on main"]
    Alert -->|"after each CodeQL scan, daily"| Issue["one issue per alert"]
    Issue --> Fix["a pull request fixes it"]
    Issue --> False["a false alarm:<br/>argue it, the user dismisses"]
    Fix --> Closed["the issue closes itself"]
    False --> Closed
```

*Takeaway:* you work with the issue, and it follows the alert until the alert is gone.

## When you get an alert

The issue is called `Code scanning: <rule> in <path>`. It names the rule, the file and line, the message, how serious it is, and links the alert. It starts with the labels `area:ci` and `next`, in the sprint's milestone. From then on it is an issue like any other, and you may change its label and its milestone.

- **It is right:** fix it in a pull request. After the merge the next scan sees that the alert is gone and closes the issue.
- **It is a false alarm:** say why, in the issue or in your pull request. Only the user dismisses an alert, and the next run then closes the issue. An issue that is closed while its alert still exists opens again.
- **Put notes in a comment.** The text of the issue is written again when the alert moves to another line.

Code that is not ours is left out: `third_party/`, and in Lab `external/Kinetra/`, whose alerts belong to Kinetra. How the copying works is with [the script](Tools-github#alerts-become-issues).

## Dependabot

Our workflows use ready-made steps from others, called *actions*. Dependabot looks once a week whether there are newer versions and proposes them all in **one** pull request per repository, labelled `area:ci`. CI tests it like any other.

**The orchestrator merges it** when CI is green, with the [merge tool](Tools-merge) and without a session, and looks for open ones after each merge. Nobody wrote it, so it gets no review and no effort line, and the check of the description skips it.

Two things are left out on purpose:

- Lab's copy of Kinetra, because [another workflow](Tools-lab) moves that.
- The versions of clang-format and gcovr. They are not in a file that Dependabot reads, so somebody changes them by hand.

Alerts and automatic updates for unsafe dependencies are a setting that only the user can switch on.

## Reporting a vulnerability

Found something dangerous yourself? Never put it in a public issue. The [security policy](SECURITY) says how to report it in private.

## Open points

**Should a serious alert block a merge?** The rules of `main` can require that a change brings no new alert of severity high or above. The advice is to only report while the first alerts are being worked through as issues, and then to block from *high* up. The user has not decided yet.
