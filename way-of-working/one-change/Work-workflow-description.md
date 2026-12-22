# Writing the pull request description

After a merge the branch is gone and the session has forgotten everything. What remains is the text you wrote with the pull request. A workflow copies it into the wiki, where someone may read it a year later without having seen the change. So it has to make sense on its own. This page has the template and says what goes into each part.

## Table of contents

- [The template](#the-template)
- [The sections](#the-sections)
- [Before you open it](#before-you-open-it)
- [Something to film](#something-to-film)

[One change](Work-workflow) · [Documentation index](Home)

## The template

```markdown
<!-- Only for a change with a design choice: -->
## Problem
What is wrong or missing, with evidence (`path:line`, measurements). The goals, which the test
plan proves, and the non-goals.

## Decisions
| Decision | Choice | Why |
The decisions settled with the user, then how it works, with a diagram when structure or
interaction changes. For a stack: the steps with their pull requests.

## Test plan
| Goal or scenario | Check | Level |

<!-- Every pull request: -->
## What and why
What changed and why, in a few lines; `Closes #<n>`.

<!-- Only for a change a viewer can see; leave the section out otherwise: -->
## Release video
- **Title card** A few words.
- **Plain narration** One spoken line in plain language: what a viewer sees.
- **Programmer narration** One spoken line that names the mechanism or the choice.

## Verification
Commands and results, failure evidence for new critical tests, checks still pending.

## Review notes
The author's findings and how they were resolved; remaining limits, merge order.
### For the next worker
A worker's pull request only: what cost time, or what the next step must know.
Sessions: a link to each agent session that wrote, reviewed or answered feedback on it.
```

A pull request that you open in the browser starts from `.github/pull_request_template.md`. That is a copy of this template, and the two change together.

## The sections

**Always there:** *What and why*, *Verification* and *Review notes*. A check fails when one of them is missing or empty.

- ***What and why*** also names what a reader of the wiki must now learn. The [writer](Skill-writer) who updates the pages after the merge starts from that.
- ***Verification*** holds the exact commands and their results. Never call a check passed that did not run; list it as pending.
- ***Review notes*** ends with the links to the [sessions](Work-usage-tracing#the-trail) and, below them, the [effort line](Work-usage-tracing#the-effort-line).

**Only with a [design choice](Work-workflow#the-cycle):** *Problem*, *Decisions* and *Test plan*, at the top and before the code. The three belong together, so the check wants all of them once *Problem* is there. When a change spans both repositories, the plan is in the pull request with most of the work and the other links it.

**In a stack:** the plan is on the first step. Every step begins with its place in the stack and "merge after" the one below it.

## Before you open it

Write the text in a scratch file, not in the repository. Check it with the same script that runs on GitHub:

```sh
python3 tools/check_record.py --body <file> --range origin/main..HEAD
```

On GitHub it runs again after every edit of the description ([the check](Tools-checks#the-description-of-a-pull-request)).

When a review makes you change something, change the description with it, and the other repository's pull request when it says the same.

## Something to film

Every version of Lab gets a video, and its script is written from these descriptions. If your change can be *seen* in Lab, fill in *Release video*: a few words for the title, one line for everyone and one for programmers. How a video is made is with [Lab's releases](https://github.com/SMB-M87/Kinetra-Lab/wiki/Releases#making-a-version).

If there is nothing to see, leave the whole section out, heading included. Do not write "none". Documentation, tests, tools and refactoring never have it.
