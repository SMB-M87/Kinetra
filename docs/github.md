# GitHub in the process

How Kinetra and Kinetra-Lab use GitHub so that every change can be traced from the question that started it to the release that ships it, including the work of agents. The [workflow](workflow.md) gives the steps of one change; this page says where each step leaves its trace, how the two repositories link, and what agents can and cannot reach.

## Table of contents

- [The trail of a change](#the-trail-of-a-change)
- [What each part holds](#what-each-part-holds)
- [Linking across the two repositories](#linking-across-the-two-repositories)
- [Tracing the work of agents](#tracing-the-work-of-agents)
- [Templates and the security policy](#templates-and-community-files)
- [Open points](#open-points)

[Workflow](workflow.md) · [Project overview](../README.md) · [Documentation index](README.md) · [Agent rules](../.agents/README.md)

## The trail of a change

```mermaid
flowchart LR
    Q["Question or idea:<br/>user, issue, discussion"] --> I["Issue<br/>labels idea → later → next → now"]
    I --> PR["Pull request<br/>plan, commits with session trailers"]
    PR --> C["Checks: CI gate,<br/>secret scanning"]
    C --> RV["Review threads<br/>all resolved"]
    RV --> M["Merge commit on main"]
    M --> W["Wiki: the description<br/>becomes a design page"]
    M --> LP["Lab pointer moves<br/>(Kinetra merges)"]
    M --> R["Release: Lab's<br/>Windows zip"]
```

*Takeaway:* each step writes to a place that stays: the issue holds why the work exists, the pull request and its design page hold what was decided and checked, and the commits name who made them.

Decisions are made in a conversation, with the user or in a review, but they are only kept when they are written down: in the issue as *Decided with the user on \<date\>*, or in the pull request's *Decisions*. A chat is never the only place a decision lives.

## What each part holds

| Part | Holds | Written by | How agents reach it | State |
| --- | --- | --- | --- | --- |
| Issues | The backlog: labels `idea`, `later`, `next`, `now`, `area:<name>`, `with-kinetra`, `with-lab`; the order between them in SMB-M87/Kinetra-Lab#505 | The user, agents through `roadmap` | REST `repos/<owner>/<repo>/issues` and `search/issues` (the query needs `is:issue` or `is:pull-request`) | In use |
| Discussions | Questions, design conversations before there is a plan, announcements, ideas from others | Everyone | REST `repos/<owner>/<repo>/discussions`, in each repository; whether agents can write there is checked in SMB-M87/Kinetra#233 | Switched on by the user (SMB-M87/Kinetra#226) |
| Projects board | One view of the issues and pull requests of both repositories by status, area and repository | A workflow only, from the labels | Not reachable from agent sessions; agents read the labels and SMB-M87/Kinetra-Lab#505 instead | Planned (SMB-M87/Kinetra#229) |
| Pull requests | The record of a change: plan, verification, review notes, review threads | The author; reviewers | REST `repos/<owner>/<repo>/pulls`; review threads through the routes the agent's tool provides | In use |
| Actions | CI's gate, the `lab-pointer` and `wiki-history` workflows, Lab's release | Workflows | REST runs, jobs and logs | In use |
| Security and quality | Secret scanning with push protection; code scanning, Dependabot and private reports to come | GitHub and the workflows | REST alerts, where the session's token may read them | Secret scanning in use; CodeQL (SMB-M87/Kinetra#227), clang-tidy (SMB-M87/Kinetra-Lab#528) and Dependabot (SMB-M87/Kinetra#228) planned |
| Releases | Lab's versions: a `v*` release with its text, its video and its Windows zip; nothing is released between two versions | Lab's `release` and `tour` workflows | REST releases | In use; provenance and notes planned (SMB-M87/Kinetra-Lab#529) |
| Wiki | Every maintained page, and a design page per merged pull request | The `wiki-history` workflow only ([wiki](documentation.md#the-wiki)) | Read the repository instead: it is the source | In use |
| Pages | A site for Lab: progress, coverage, experiment results and later the web build | Workflows | The site is public | Planned (SMB-M87/Kinetra-Lab#503, SMB-M87/Kinetra-Lab#530, SMB-M87/Kinetra-Lab#531, SMB-M87/Kinetra-Lab#483) |

- **Labels are the source of state.** The board, once it exists, only shows them, because agents cannot read a user's board from their sessions and a state they cannot see would break the trail.
- **Ideas stay issues** with `idea` until SMB-M87/Kinetra#233 shows that agents can read, create and answer discussions; then the user decides whether new ideas move there.
- **What agents cannot do from cloud sessions:** change repository settings, read or write a Projects board, or use GraphQL. The user does those (SMB-M87/Kinetra#226), and no skill depends on them.

## Linking across the two repositories

Both repositories have issues and discussions. An agent finds what belongs together by these rules:

- **One thread per topic**, in the repository that holds most of its work, by the [rule for issues](../.agents/README.md#development-cycle). The other repository gets no copy, only a link: an issue with `with-kinetra` or `with-lab`, and a section *Kinetra's part* or *Lab's part*.
- **Full references** across repositories: `SMB-M87/Kinetra#226`, `SMB-M87/Kinetra-Lab#503`. Link a discussion by its URL, so a reader can tell it from an issue.
- **Links both ways.** An issue that grew from a discussion links it, and the discussion gets a reply that links the issue. A pull request closes its issue (`Closes #<n>`, or `Closes SMB-M87/Kinetra#<n>` from Lab). A follow-up issue links the pull request that found it. A Lab pull request that records a Kinetra branch links the Kinetra pull request.
- **Search both.** `search/issues` covers issues and pull requests of both repositories in one query (`repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <words>`). Discussions are listed per repository, so read both.

## Tracing the work of agents

Most commits are made by agents. For each of them a reader can find the session that made it, what it was asked and what it decided.

- **Commits.** An agent commit keeps the trailers its tool adds: the agent as `Co-Authored-By:` and a link to the session (in Claude Code `Claude-Session: <url>`). Never remove them. An agent whose tool adds no session link names its session in the pull request instead.
- **Pull requests.** *Review notes* end with a line *Sessions*: a link to each agent session that wrote the change, reviewed it (`pr-review`) or handled its feedback (`pr-feedback`). The wiki's design page keeps them after the merge.
- **Posts.** Everything an agent writes on GitHub (an issue, a comment, a review, a description) ends with its tool's marker, such as *Generated by Claude Code*, so text from an agent can be told from the user's.
- **Decisions.** What the user decided in a session goes into the issue or the pull request with its date; the `grilling` skill records it in *Decisions*.
- **Checked by CI**, planned: SMB-M87/Kinetra#230 fails a pull request whose description lacks its sections and warns about agent commits without a session trailer.

## Templates and community files

- **Issue forms** in `.github/ISSUE_TEMPLATE/`: *Idea*, *Bug* and *Work item*, each with the labels `roadmap` would give. They are for people in the browser; agents open issues through the API by the `roadmap` skill.
- **Pull request template** in `.github/pull_request_template.md`: the [description's template](workflow.md#the-pull-request-description) for a pull request opened in the browser. When the template there changes, change this file with it.
- **Security policy** in [SECURITY.md](../SECURITY.md): how to report a vulnerability without making it public.
- **Contributing** in [CONTRIBUTING.md](../CONTRIBUTING.md): the links a newcomer needs, which GitHub shows next to the forms.

Kinetra-Lab has its own copy of each; change them together.

## Open points

- The parts marked planned above: SMB-M87/Kinetra#226 (the user's settings, which the rest needs), SMB-M87/Kinetra#227, SMB-M87/Kinetra#228, SMB-M87/Kinetra#229, SMB-M87/Kinetra#230, SMB-M87/Kinetra#231 and SMB-M87/Kinetra#233, and in Lab SMB-M87/Kinetra-Lab#528, SMB-M87/Kinetra-Lab#529, SMB-M87/Kinetra-Lab#530 and SMB-M87/Kinetra-Lab#531; their order is block 2 of SMB-M87/Kinetra-Lab#505.
- The issue forms get a link to the discussions' *Q&A* once Discussions is on.
