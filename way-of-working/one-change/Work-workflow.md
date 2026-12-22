# One change, from idea to merge

You have an idea, or found a bug. This page follows that one change until it is part of the project. The way is the same for a person and for an agent, and for a one-line fix and a new mechanism; only some steps fall away when the change is small.

## Table of contents

- [From issue to merge](#from-issue-to-merge)
- [The life of an issue](#the-life-of-an-issue)
- [The cycle](#the-cycle)
- [The pull request description](#the-pull-request-description)
- [Review](#review)
- [Branches and commits](#branches-and-commits)
- [Stacked pull requests](#stacked-pull-requests)
- [Changes across Kinetra and Lab](#changes-across-kinetra-and-lab)

[Documentation index](Home) · [Way of working](Work) · [Roles](Work-roles) · [Agent rules](Work-agent-guide) · [Where what lives](Work-github)

Subpages: [The pull request description](Work-workflow-description) · [Stacks and changes in both repositories](Work-workflow-lab)

## From issue to merge

```mermaid
flowchart TD
    I["Issue, labelled next"] -->|"claim: label now"| U["Understand: issue, code, checklist"]
    U --> D{"A design choice?"}
    D -->|yes| P["Plan in a draft pull request,<br/>decisions settled with the user"]
    D -->|no| T["Test plan, or a failing test"]
    P --> T
    T --> B[Implement in small commits]
    B --> V[Verify by impact]
    V -->|"fails, or own review finds"| B
    V --> O["Pull request: description complete"]
    O --> K{"CI green on the head,<br/>check by risk level passed?"}
    K -->|"no: fix in new commits"| B
    K -->|yes| M["Merge commit on main:<br/>wiki-history, lab-pointer, writer"]
```

*Takeaway:* one issue becomes one pull request, and its description is what remains of the change afterwards.

**Why this shape?** Agents share no memory with each other. So a change is cut to a size that one session can carry and one reviewer can take in. And whatever must outlive the session is written down where the next one looks: a decision goes into the issue as *Decided with the user on \<date\>*, or into *Decisions* of the pull request. A chat is never the only place.

## The life of an issue

```mermaid
stateDiagram-v2
    state "idea" as Idea
    state "later" as Later
    state "next" as Next
    state "now" as Now
    state "now, pull request open" as Open
    state "closed" as Closed
    [*] --> Idea: a wish of the user
    Idea --> Later: the user agrees, not yet shaped
    Idea --> Next: the user agrees, shaped
    Later --> Next: shaped and unblocked
    Next --> Now: claimed before the first commit
    Now --> Next: stopped without a pull request
    Now --> Open: pull request opened
    Open --> Closed: the merge, by Closes
    Closed --> [*]
```

*Takeaway:* the label says who may take an issue. `next` is free; `now` is in someone's hands until the merge that closes it.

Which version an issue belongs to is a matter of its milestone, and only the user adds one to the sprint ([planning by version](Work-github-planning)).

## The cycle

1. **Understand.** Work starts from an issue, a discussion or a request from the user, and the pull request links it. Read the issue, the code and tests around it and the [review checklist](Skill-pr-review-checklist), and search both repositories for the topic. What you can look up is your job; decisions are the user's. **Claim the issue at once** with the label `now` and a sync of the board ([how](Work-github-planning#claiming-an-issue)). In a sprint the orchestrator has done that already.
2. **Plan, when there is a design choice:** a new mechanism or public function, a border between modules or repositories, a data format, or a choice between real alternatives. Write the plan at the top of the description and open the pull request early, as a draft. Settle the decisions that carry the rest with the user first ([grilling](Skill-grilling) when there are several). A bug fix, a small refactor or a tuning change needs no plan.
3. **Decide how to test it.** List the situations each goal touches, and the check that proves each one. A bug fix starts with a test that fails. A refactor starts with tests that hold on to what the code does now.
4. **Build it** in small steps that each compile and pass their tests. Restructuring and new behavior go in separate commits. Write no comments: names carry the code, and its page carries the reasons ([why](Work-documentation#code-comments)). A bug you meet on the way that has nothing to do with it becomes an issue.
5. **Verify** at the [level](Tools-testing#verification-levels) your change needs. Each goal needs a check as wide as its words.
6. **Review your own change** ([below](#review)) and fix what you find.
7. **Say what a reader must learn,** in *What and why*. You do not change the explaining pages: after the merge a [writer](Skill-writer) does, on the `wiki` branch of each repository. Things left to do become issues.
8. **Push, open the pull request, and merge.** It goes against `main`, or against the branch below it in a stack. Fix what fails on the branch. If the user asked you directly, you merge under the [merge rule](Work-agent-guide#git) and report in Dutch. In a sprint a worker merges a change to the documentation itself, and the orchestrator merges the rest after its [check by risk level](Work-roles#who-tests-a-pull-request).

After the merge three things happen. The description becomes a page in the wiki. Lab moves to the new engine, when the change was in Kinetra. And whoever merged starts the writer.

## The pull request description

The description is the record of the change. Every pull request says what changed and why, how it was checked, and what a review found. One with a design choice also has the problem, the decisions and the test plan. [The pull request description](Work-workflow-description) has the template.

## Review

Before you push, read your whole change against the branch it goes to (`git diff <base>...HEAD`, and what is not committed yet) and try to prove yourself wrong:

- **Is it right?** Odd values, invalid input, who owns what, the same result for the same seed. Is it in the right place: engine or game, with a window or without, public or private?
- **Would the tests notice?** Every situation has a check, and that check would fail if the rule were dropped.
- **Can someone read it?** Names, the size of functions, flags as arguments, numbers without a name, repetition.
- **Do the documents still fit?** The module's page and its diagrams match the code, and the code has no comments. Pictures are made again only [when the user asks](Work-agent-guide#repository-documentation).
- **Did every copy change?** Search for the old wording with [check_copies.py](Tools-checks#old-names-left-behind), and for each name with `git grep --recurse-submodules -n -i '<word>'`. Read every hit.
- **Is a known mistake in it?** Go through the [review checklist](Skill-pr-review-checklist).

Write what you found, and how you solved it, in *Review notes*.

The user can ask for an independent review ([pr-review](Skill-pr-review)). Feedback is answered with new commits on the same branch ([pr-feedback](Skill-pr-feedback)), never by a force-push. Author and reviewer discuss a point for two rounds at most. Then the author's last answer stands, and the reviewer puts the point on a list for the user. A check that a review suggests goes to the [checklist](Skill-pr-review-checklist#adding-a-check).

Every review also asks one question about sharing: does the change add something to Lab that an engine could own, or repeat what another lab already has? Otherwise each lab slowly grows its own copy of the same mechanism, while [mechanisms belong in Kinetra](Work-agent-guide#architecture-boundaries). What the reviewer finds becomes an issue in Kinetra and does not hold up the merge, unless the change itself is the duplicate. The question is on trial: the retro of `v0.3.0` counts the issues it gave. The whole codebase gets the same care once per version, in a [scrub round](Work-releases#a-version).

A session that reviews needs the right to post. Both repositories' settings already allow that in Claude Code, and `.codex/config.toml` does in Codex. A review across both starts in one and attaches the other; only when that fails does the author ask the user for access, once. An agent's review uses the action `COMMENT`.

## Branches and commits

- **A branch** is called `<type>/<topic>`, such as `refactor/i4sim-mover-state`. It starts from an up-to-date `main`, or from the branch below in a stack. In a sprint the brief names it.
- **A commit** has the title `type(scope): summary`, in English, at most about 72 characters, such as `refactor(i4sim): replace mover flags with MoverState`. A text below it is optional: why, and what you notice of it. The types are `feat`, `fix`, `refactor`, `test`, `docs`, `build`, `chore` and `perf`.
- **Commit early and small,** name the files you add, and keep the lines about the session.

## Stacked pull requests

One issue is one pull request. Sometimes that is too much for a reviewer, and then a change is cut into steps that lie on top of each other: a [stack](Work-workflow-lab#stacked-pull-requests).

## Changes across Kinetra and Lab

A change that touches the engine and a game is one issue with two pull requests, Kinetra's first: [changes in both repositories](Work-workflow-lab#changes-across-kinetra-and-lab).

### The Lab check

CI builds Lab against every change to Kinetra and runs its quick tests. When that job is red, [the Lab check](Work-workflow-lab#the-lab-check) tells what to do.
