# The pr-review skill

An author does not see their own blind spots. This skill gives a pull request to a reader who did not write it, who goes through the changed code, checks whether the tests prove what they claim, and posts findings and a conclusion. You can ask for it yourself. In a sprint the worker starts it for a change with a high risk, and for a smaller one its helper reviews after testing ([reviewer mode](Skill-pr-review-steps#reviewer-mode)). The author handles the findings with [pr-feedback](Skill-pr-feedback).

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-pr-review-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| You want a second opinion on a pull request | “review deze PR” | An independent check of goals, correctness and the evidence, with findings for the author. |
| A stack of pull requests waits | "review de stack met pr-review, vanaf de bovenste PR" | Each pull request of the stack reviewed bottom-up, each finding on the pull request it belongs to |
| You want a deeper look than the levels give | "pr-review op Kinetra#\<n>, diepte high" | The same, with the code review at `high` even if the diff would get `low` or `medium` |
| A worker in a sprint opened a code pull request | "You are a reviewer session started by worker session <worker id> for the user's sprint. Your task: run the `pr-review` skill in reviewer mode on SMB-M87/Kinetra#\<n>. Reporting back with `send_message` to session <worker id> is part of the task." (the worker starts it, [worker skill](Skill-worker-steps#how-you-work)) | A review on the pull request built on the diff and the worker's local results, and one line to the worker: `approve` or `changes: …` ([reviewer mode](Skill-pr-review-steps#reviewer-mode)) |

## When not to use it

- During ordinary feature delivery, use the author review in [`feature`](Skill-feature).
- To process the comments: that is `pr-feedback`, in the session that opened the pull request.
- On a branch that is not a pull request yet: `feature` reviews its own diff with the agent's code review in its review step.

## How it works

```mermaid
flowchart LR
    A0[User requests a review of an open PR] --> R[pr-review]
    R -->|goals, code review, checklist| F[findings + conclusion]
    F --> PR[Pull request]
    PR --> A[Author: pr-feedback]
    A -->|fix or argument| R
    R -->|accepts: resolves thread| PR
    R -->|two rounds, no agreement: author's answer stands| U[Listed for you]
    PR -->|nothing open, merge rule allows| M[Author merges]
    A -->|new check| L[checklist.md]
```

*Takeaway:* the reviewer reviews and accepts; the author changes, argues and merges, rules, CI and releases included; what they cannot settle in two rounds goes the author's way and is listed for you to check after the merge.

- It needs write access to the repository of every pull request it reviews, both repositories for a change across Kinetra and Lab: posting a review writes through the GitHub API. In a Claude Code cloud session it attaches the other repository itself, because both repositories' `.claude/settings.json` allow that and the review tools without a prompt ([review access](Work-workflow#review)); when you start it yourself for such a change, you can also select both repositories. Without write access it stops before reviewing and tells you, so that no pull request merges while its review sits unposted in a session.
- It reads the rules, the [review checklist](Skill-pr-review-checklist) and the description with its plan, and checks every goal of the issue and the description against the diff, with a test or recorded run as wide as the goal's wording.
- It runs the agent's code review (Claude Code's `/code-review`, or a global `code-review` skill) for correctness and checks every finding itself. Then it walks a checklist from the rules: tests, verification level, docs, every copy of a changed rule or procedure, issues, conventions, description (including the links to the agent sessions) and merge order.
- Its depth follows the change: the reviewer's session runs on the most capable model at the reasoning effort of the session that wrote the code, one level higher for a large pull request with much logic, and a reviewer started lower asks to be started again higher instead of reviewing; and the code review at `low` for docs, `medium` for code in one module, `high` for public headers, simulation behavior, CMake, CI and releases ([levels](Skill-pr-review-steps#levels)). It names no model or product, so it works with any agent.
- In reviewer mode it reads only the diff and the contracts it touches, starts without waiting for CI, takes the worker's local run in *Verification* as the build and test evidence, asks the worker for a run it misses, sends its worker one verdict line and writes no chat hand-over ([reviewer mode](Skill-pr-review-steps#reviewer-mode)).
- It builds, tests and runs nothing: the pull request's gate runs the tests on each push, graphics included, and a review you ask for waits until it is green; on a [train step](Work-workflow-lab#merge-trains) the author runs them locally, and a missing local run blocks. Missing screenshots or captures are no finding: they come only when you ask for them.
- Everything it posts on GitHub, the conclusion included, is in English and starts with **Agent review**. It reports to you in the chat in Dutch.
- Round 1 reviews the whole diff; a later round reviews only the commits since the last conclusion, at the depth they need, so it does not find new nits on lines an earlier round passed. Nits go only into the summary, and fixing them in Markdown-only commits that leave the agent rules alone keeps a *Ready to merge*. From round 3 on, a pull request gets only blocking findings; the rest is listed for you to check after the merge ([levels and rounds](Skill-pr-review-steps#6-classify)).
- It resolves the threads it accepts and those that reached two rounds, and never approves, requests changes, pushes or merges.
- A finding that shows a kind of mistake that can recur becomes a proposed check for the [review checklist](Skill-pr-review-checklist). A check that keeps coming back is proposed to you as a rule.

## Related skills

- `pr-feedback` answers the findings in the author's session, adds the proposed checks, and leads to the merge under the merge rule.
- `feature` tests and reviews the change in the implementing session.
- The agent's code review (Claude Code's `/code-review`, or a global `code-review` skill, as in Codex) does the correctness pass.
