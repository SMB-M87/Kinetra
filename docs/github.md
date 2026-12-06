# GitHub in the process

How Kinetra and Kinetra-Lab use GitHub so that every change can be traced from the question that started it to the release that ships it, including the work of agents. The [workflow](workflow.md) gives the steps of one change; this page says where each step leaves its trace, how the work is planned by version, how the two repositories link, and what agents can and cannot reach.

**Every part of GitHub that helps to develop, plan, design or record is put to use**, each for what the [table](#what-each-part-holds) says (the user's rule of 2026-12-06). When a change alters how a part is used, this page and the skills change in the same pull request, so that the next agent session finds it.

## Table of contents

- [The trail of a change](#the-trail-of-a-change)
- [What each part holds](#what-each-part-holds)
- [Planning by version](#planning-by-version)
- [What a cloud session reaches](#what-a-cloud-session-reaches)
- [Linking across the two repositories](#linking-across-the-two-repositories)
- [Tracing the work of agents](#tracing-the-work-of-agents)
- [Templates and the security policy](#templates-and-community-files)
- [Open points](#open-points)

[Workflow](workflow.md) · [Project overview](../README.md) · [Documentation index](README.md) · [Agent rules](../.agents/README.md)

## The trail of a change

```mermaid
flowchart LR
    Q["Question or idea:<br/>user, issue, discussion"] --> I["Issue<br/>labels idea → later → next → now,<br/>milestone of its version"]
    I --> PR["Pull request<br/>plan, commits with session trailers"]
    PR --> C["Checks: CI gate,<br/>secret scanning"]
    C --> RV["Review threads<br/>all resolved"]
    RV --> M["Merge commit on main"]
    M --> W["Wiki: the description<br/>becomes a design page"]
    M --> LP["Lab pointer moves<br/>(Kinetra merges)"]
    M --> R["Release: a version of Lab<br/>with its text, video and zip"]
```

*Takeaway:* each step writes to a place that stays: the issue holds why the work exists, the pull request and its design page hold what was decided and checked, and the commits name who made them.

Decisions are made in a conversation, with the user or in a review, but they are only kept when they are written down: in the issue as *Decided with the user on \<date\>*, or in the pull request's *Decisions*. A chat is never the only place a decision lives.

## What each part holds

| Part | Holds | Written by | How agents reach it | State |
| --- | --- | --- | --- | --- |
| Issues | The backlog: labels `idea`, `later`, `next`, `now`, `area:<name>`, `with-kinetra`, `with-lab`; a first line that names the version | The user, agents through `roadmap` | REST `repos/<owner>/<repo>/issues` and `search/issues` (the query needs `is:issue` or `is:pull-request`) | In use |
| Milestones | One per version of Lab, without a date, with the version's issues ([planning](#planning-by-version)) | Agents through `roadmap` | REST `repos/<owner>/<repo>/milestones`, and the `milestone` of an issue | In use |
| Sub-issues and dependencies | The bundle of a large item: its issue is the parent of its steps. What waits on what | Agents through `roadmap` | REST `repos/<owner>/<repo>/issues/<n>/sub_issues` and `.../parent`; `.../dependencies/blocked_by` to read | In use for Evo (SMB-M87/Kinetra-Lab#263); a parent for each other track comes with the board |
| Discussions | The cycle's place for design and for feedback: a version's announcement and the reactions to it, a design conversation before there is a plan, questions, ideas from others | Everyone; agents only through a workflow | REST `repos/<owner>/<repo>/discussions` to read, in each repository; no writing from a session ([reach](#what-a-cloud-session-reaches)) | On; a discussion per version (SMB-M87/Kinetra-Lab#585) and the workflow for agents (SMB-M87/Kinetra#237) planned |
| Projects board | The overview of both repositories: the plan by version, the state of every issue and the bundles | The `project-sync` workflow only, from the issues' own fields ([tool](../tools/README.md#project_syncpy)) | Not reachable from agent sessions; agents read and write what it shows (the label, the milestone and the parent), and read the board itself in the log of a `project-sync` run | Being filled (SMB-M87/Kinetra#229); until it is checked, SMB-M87/Kinetra-Lab#505 is the overview |
| Pull requests | The record of a change: plan, verification, review notes, review threads | The author; reviewers | REST `repos/<owner>/<repo>/pulls`; review threads through the routes the agent's tool provides | In use |
| Actions | CI's gate, the `lab-pointer`, `wiki-history` and `project-sync` workflows, Lab's release; and the way in to what a session cannot reach | Workflows | REST runs, jobs, logs and artifacts; a session can start a workflow that has `workflow_dispatch` | In use |
| Security and quality | Secret scanning with push protection; code scanning, Dependabot and private reports to come | GitHub and the workflows | REST alerts, where the session's token may read them | Secret scanning in use; CodeQL (SMB-M87/Kinetra#227), clang-tidy (SMB-M87/Kinetra-Lab#528) and Dependabot (SMB-M87/Kinetra#228) planned |
| Releases | Lab's versions: a `v*` release with its text, its video and its Windows zip; nothing is released between two versions | Lab's `release` and `tour` workflows, on the user's tag | REST releases, to read; a session cannot create, edit or delete one | In use; provenance and notes planned (SMB-M87/Kinetra-Lab#529) |
| Insights | Views, clones and referrers of the last fourteen days, and who starred when: how far a version reached | GitHub | REST `repos/<owner>/<repo>/traffic/views`, `.../traffic/clones`, `.../traffic/popular/referrers` and `.../stargazers` | Readable; no skill or page uses them yet (SMB-M87/Kinetra-Lab#503) |
| Wiki | Every maintained page, and a design page per merged pull request | The `wiki-history` workflow only ([wiki](documentation.md#the-wiki)) | Read the repository instead: it is the source | In use |
| Pages | A site for Lab: progress, coverage, experiment results and later the web build | Workflows | The site is public | Planned (SMB-M87/Kinetra-Lab#503, SMB-M87/Kinetra-Lab#530, SMB-M87/Kinetra-Lab#531, SMB-M87/Kinetra-Lab#483); the user switches it on once the web build exists |

- **An issue's own fields are the source.** The label is its state, the milestone its version, the parent issue its bundle. The board, once it exists, only shows them, because agents cannot read a user's board from their sessions and what they cannot see would break the trail.
- **Discussions are part of the cycle**, for design and for feedback (decided with the user on 2026-12-06). Agents read what was written there when a version is shaped. Until agents can write there, answers and announcements are the user's ([agent guide](../.agents/README.md#git)).
- **Ideas stay issues** with `idea`; whether new ideas move to Discussions is the user's choice once agents can write there (SMB-M87/Kinetra#233).

## Planning by version

Lab is released in versions, each with a text and a video ([Lab's release guide](https://github.com/SMB-M87/Kinetra-Lab/blob/main/tools/release/README.md#versions)). Since 2026-12-06 the backlog of both repositories is planned by those versions.

- **The plan** is SMB-M87/Kinetra-Lab#505: the versions in order, each with one sentence that says what it brings, and what makes a version. It is an estimate, firm for the version in the making and rougher after it.
- **A milestone per version**, without a date: `v0.2.0` in Lab, and `Kinetra-Lab v0.2.0` in Kinetra for Kinetra's part of that version. An issue outside every planned version has no milestone.
- **An issue's first line** repeats it, with what the version's video would show of the issue: `**Release estimate (<date>):** …`. Work with nothing to show rides along with a version and says so.
- **An issue per version** holds the order inside the version and the steps of making it (SMB-M87/Kinetra-Lab#578 is the first).
- **A large item is a bundle**: its issue is the parent, and its steps are sub-issues.
- **Change them together.** Whoever moves an issue to another version changes its milestone, its first line and the plan in one go (`roadmap` skill).

## What a cloud session reaches

An agent in a cloud session reaches GitHub through the REST API of the repositories its session was given, and through nothing else. Measured on 2026-12-06; a refusal can change, so measure again before building on a line of this table.

| A session | What |
| --- | --- |
| Reads and writes | Issues, comments, labels, milestones and sub-issues; pull requests, reviews and review threads; its own branch |
| Starts | A workflow that has `workflow_dispatch` (`actions/workflows/<file>/dispatches`). The request is accepted; a real start from a session has not been tried yet |
| Reads | Discussions; releases and tags; the runs, logs and artifacts of Actions; rulesets, Dependabot alerts and security advisories; traffic and stargazers; an issue's dependencies. Writing is refused for releases and has no route for discussions; for the others it was not tried |
| Is refused | GraphQL. Everything outside its repositories, which includes a Projects board: a board belongs to the account. Creating, editing or deleting a release. Repository settings: the description, topics, Pages, secrets, variables, environments, webhooks and collaborators. Code scanning alerts |
| Finds no route | Opening a discussion, or reading its categories: the REST API answers 404, and GraphQL, which has them, is refused |

What a session cannot do reaches GitHub in one of two ways:

- **The user**, for settings and for the tag of a version (SMB-M87/Kinetra#226 lists the settings).
- **A workflow in the repository**, which has GraphQL and a token of its own, and runs on an event or when a session starts it: `project-sync`, which keeps the board, and, both planned, the release that opens its discussion (SMB-M87/Kinetra-Lab#585) and the workflow that writes in Discussions (SMB-M87/Kinetra#237). Such a workflow does one named thing, takes its input as text and never as code, and writes to its log who started it and what it posted.

A workflow is not a general way around a refusal. Releases, settings and other repositories stay the user's.

## Linking across the two repositories

Both repositories have issues and discussions. An agent finds what belongs together by these rules:

- **One thread per topic**, in the repository that holds most of its work, by the [rule for issues](../.agents/README.md#development-cycle). The other repository gets no copy, only a link: an issue with `with-kinetra` or `with-lab`, and a section *Kinetra's part* or *Lab's part*.
- **Full references** across repositories: `SMB-M87/Kinetra#226`, `SMB-M87/Kinetra-Lab#503`. Link a discussion by its URL, so a reader can tell it from an issue.
- **Links both ways.** An issue that grew from a discussion links it, and the discussion gets a reply that links the issue; that reply is the user's to post until agents can write there. A pull request closes its issue (`Closes #<n>`, or `Closes SMB-M87/Kinetra#<n>` from Lab). A follow-up issue links the pull request that found it. A Lab pull request that records a Kinetra branch links the Kinetra pull request.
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

- The parts marked planned above: SMB-M87/Kinetra#226 (the user's settings, which the rest needs), SMB-M87/Kinetra#227, SMB-M87/Kinetra#228, SMB-M87/Kinetra#229, SMB-M87/Kinetra#230, SMB-M87/Kinetra#231, SMB-M87/Kinetra#233 and SMB-M87/Kinetra#237, and in Lab SMB-M87/Kinetra-Lab#528, SMB-M87/Kinetra-Lab#529, SMB-M87/Kinetra-Lab#530, SMB-M87/Kinetra-Lab#531 and SMB-M87/Kinetra-Lab#585; their order is the section *The GitHub foundation* of SMB-M87/Kinetra-Lab#505.
- How far agents answer in Discussions on their own is not settled (SMB-M87/Kinetra#237).
- The issue forms do not link the discussions' *Q&A* yet.
- The plan's criteria for a version and the rhythm of about a week are in SMB-M87/Kinetra-Lab#505 and not yet in Lab's release guide (SMB-M87/Kinetra-Lab#573).
