# GitHub in the process

How Kinetra and Kinetra-Lab use GitHub so that every change can be traced from the question that started it to the release that ships it, including the work of agents. The [workflow](workflow.md) gives the steps of one change; this page says where each step leaves its trace, how the work is planned by version, how the two repositories link, and what agents can and cannot reach.

**Every part of GitHub that helps to develop, plan, design or record is put to use**, each for what the [table](#what-each-part-holds) says (the user's rule of 2026-12-06). When a change alters how a part is used, this page and the skills change in the same pull request, so that the next agent session finds it.

## Table of contents

- [The trail of a change](#the-trail-of-a-change)
- [What each part holds](#what-each-part-holds)
- [Planning by version](#planning-by-version)
- [What a cloud session reaches](#what-a-cloud-session-reaches)
- [Code scanning](#code-scanning)
- [Dependabot](#dependabot)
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
| Issues | The backlog: labels `idea`, `later`, `next`, `now`, `area:<name>`, `with-kinetra`, `with-lab`; a first line that names the version; the user as assignee when it waits on the user | The user, agents through `roadmap` | REST `repos/<owner>/<repo>/issues` and `search/issues` (the query needs `is:issue` or `is:pull-request`) | In use |
| Milestones | The version in the making and the one after it, without a date, with their issues; a description holds the version's sentence, its tracks and, for the version in the making, the order. A closed milestone is a released version ([planning](#planning-by-version)) | Agents through `roadmap` | REST `repos/<owner>/<repo>/milestones`, and the `milestone` of an issue | In use |
| Sub-issues and dependencies | The bundle of a large item: its issue is the parent of its steps. What waits on what | Agents through `roadmap` | REST `repos/<owner>/<repo>/issues/<n>/sub_issues` and `.../parent`; `.../dependencies/blocked_by` to read | In use: Evo (SMB-M87/Kinetra-Lab#263), the GitHub foundation (SMB-M87/Kinetra#240), Lab on the web (SMB-M87/Kinetra-Lab#483) and Android (SMB-M87/Kinetra-Lab#261) |
| Discussions | The cycle's place for design and for feedback: a version's announcement and the reactions to it, a design conversation before there is a plan, questions, ideas from others | Everyone; agents through the `discussion` workflow | REST `repos/<owner>/<repo>/discussions` to read, in each repository; to write, a session starts `discussion.yml` ([tool](../tools/README.md#discussionpy)) | On; a discussion per version from Kinetra-Lab's release (SMB-M87/Kinetra-Lab#585) |
| Projects board | The plan and the overview of both repositories: [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8), with the sprint, the backlog and the release log, by state and by bundle | The `project-sync` workflow only, from the issues' own fields ([tool](../tools/README.md#project_syncpy)) | Not reachable from agent sessions. Agents change it by changing an issue's label, milestone, parent or assignee, and read it in the last run of [`project-sync`](https://github.com/SMB-M87/Kinetra/actions/workflows/project-sync.yml) ([the board](#the-board)) | In use since 2026-12-06 |
| Pull requests | The record of a change: plan, verification, review notes, review threads; in Lab also its `area:` labels, `with-kinetra` for a moved pointer and `bug`, `enhancement` or `documentation` from the branch's type | The author; reviewers; in Lab the `labeler` workflow, which only adds labels ([Lab's release notes](https://github.com/SMB-M87/Kinetra-Lab/blob/main/tools/release/README.md#release-notes)) | REST `repos/<owner>/<repo>/pulls`; review threads through the routes the agent's tool provides | In use; Lab's labeler from SMB-M87/Kinetra-Lab#870 |
| Actions | CI's gate, the `lab-pointer`, `wiki-history`, `project-sync` and `prune-branches` workflows, Lab's release and labeler; and the way in to what a session cannot reach | Workflows | REST runs, jobs, logs and artifacts; a session can start a workflow that has `workflow_dispatch` | In use |
| Security and quality | Secret scanning with push protection; code scanning with CodeQL, and in Lab with clang-tidy's findings; Dependabot version updates of the Actions; private reports to come | GitHub and the workflows | Not the alerts themselves (a session gets 403 on `code-scanning/alerts`): the `alert-mirror` workflow keeps one issue per open alert ([code scanning](#code-scanning)); Dependabot's pull requests like any other ([Dependabot](#dependabot)) | Secret scanning and CodeQL (default setup, both repositories) in use; the alert mirror from SMB-M87/Kinetra#227; Dependabot version updates from SMB-M87/Kinetra#228; Lab's clang-tidy findings uploaded by its CI from SMB-M87/Kinetra-Lab#872 |
| Releases | Lab's versions: a `v*` release with its text, its video and its Windows zip; the list of its pull requests generated by GitHub and grouped by their labels; a build provenance attestation of every zip, which a visitor checks with `gh attestation verify <zip> --repo SMB-M87/Kinetra-Lab` ([check a download](https://github.com/SMB-M87/Kinetra-Lab/blob/main/tools/release/README.md#check-a-download)); nothing is released between two versions | Lab's `release` and `tour` workflows, on the user's tag | REST releases, to read; a session cannot create, edit or delete one | In use; attestations and generated release notes from SMB-M87/Kinetra-Lab#870 |
| Insights | Views, clones and referrers of the last fourteen days, and who starred when: how far a version reached | GitHub | REST `repos/<owner>/<repo>/traffic/views`, `.../traffic/clones`, `.../traffic/popular/referrers` and `.../stargazers` | Readable; no skill or page uses them yet (SMB-M87/Kinetra-Lab#503) |
| Wiki | Every maintained page, and a design page per merged pull request | The `wiki-history` workflow only ([wiki](documentation.md#the-wiki)) | Read the repository instead: it is the source | In use |
| Pages | A site for Lab: progress, coverage, experiment results and later the web build | Workflows | The site is public | Planned (SMB-M87/Kinetra-Lab#503, SMB-M87/Kinetra-Lab#530, SMB-M87/Kinetra-Lab#531, SMB-M87/Kinetra-Lab#483); the user switches it on once the web build exists |

- **An issue's own fields are the source.** The label is its state, the milestone its version, the parent issue its bundle, and the assignee the one it waits on. The board only shows them, because agents cannot open a user's board from their sessions and what they cannot see would break the trail.
- **Discussions are part of the cycle**, for design and for feedback (decided with the user on 2026-12-06). Agents read what was written there when a version is shaped, and write there through the `discussion` workflow: each version's release opens a discussion, an agent posts its review of the release there (SMB-M87/Kinetra-Lab#594), and an agent replies where it links an issue. Whether an agent also answers others on its own is not settled (SMB-M87/Kinetra#237).
- **Ideas stay issues** with `idea`; whether new ideas move to Discussions is the user's choice (SMB-M87/Kinetra#233).

## Planning by version

Lab is released in versions, each with a text and a video ([Lab's release guide](https://github.com/SMB-M87/Kinetra-Lab/blob/main/tools/release/README.md#versions)), about a week apart. Since 2026-12-06 the backlog of both repositories is planned by those versions; since 2026-12-07 only two versions ahead, in three layers (decided with the user on 2026-12-07):

| Layer | Holds | Milestone | On the board |
| --- | --- | --- | --- |
| **Sprint** | The version in the making: shaped work only (`next`, `now`) and what it already delivered | The lowest open version, such as `v0.3.0` | *Horizon* Sprint |
| **Next version** | What the version after it is meant to hold: a look ahead, not yet firm | The version after it | *Horizon* Next version |
| **Backlog** | Every other open issue: ideas, wishes, work for later | None | *Horizon* Backlog |
| **Released** | What the released versions delivered | A closed milestone | *Horizon* Released |

*Takeaway:* a version further ahead than the next one is not planned. With a version a week, a plan of ten versions only looked firm; the backlog keeps that work without a promise of when.

- **The plan** is the board [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8). The decisions behind what makes a version are in SMB-M87/Kinetra-Lab#573. Until 2026-12-06 the plan was a page of its own, SMB-M87/Kinetra-Lab#505; the user chose the board because a page has to be found first. Until 2026-12-07 every issue had a version up to `v0.11.0` and *after v0.11.0*.
- **Two milestones per repository at most**, without a date: `v0.3.0`, with the same name in Lab and in Kinetra for Kinetra's part of that version, so that the board groups them as one version. A description holds the version's sentence and its tracks, and for the version in the making the order of its issues.
- **The sprint holds shaped work.** An issue gets the sprint's milestone when it is `next` or `now`: its goal and first step are clear and nothing blocks it. An `idea` never has a milestone; a `later` issue is shaped first.
- **A version keeps its size** (agreed by the user on 2026-12-18, SMB-M87/Kinetra#449): its size, a number of epics and a share of the weekly limit, is the user's, set when it is shaped. Only the user moves an issue into the sprint; the sprint log says what each one pushes out, or by how much the version grows. An agent files what it finds without a milestone, or with the next version's, and names it in the hand-over. *Why:* a version grows while it is made, and the larger it is, the later the user judges it.
- **When a version is released**, its milestone closes, in both repositories, and the next version becomes the sprint by itself. Its version issue's last step opens the milestone after it, with the issues the user picks from the backlog with the agent (`roadmap` skill), and the order of the new sprint.
- **An issue's first line** says where it stands: `**Release estimate (<date>):** [v0.3.0](<milestone>), *<sentence>*. In its video: …` for a version, or `**Backlog (<date>):** no version yet. In a video: …` for the backlog. Work with nothing to show rides along with a version and says so.
- **An issue per version** holds the steps of making it: its text, its video, its tag and its discussion (SMB-M87/Kinetra-Lab#578 is the first). It is the last issue of its milestone.
- **A large item is a bundle**: its issue is the parent, and its steps are sub-issues, also across the two repositories. The parent has no milestone and no state label: its steps carry both, and *Sub-issues progress* shows how far it is. A track gets a parent when one issue is its goal or when its order needs a home; the other tracks are found by their `area:` label.
- **An issue that waits on the user has the user as its assignee**, and says in its text what it waits for. GitHub lists it for the user under *Assigned to you*. The agent takes the assignee off once the user has answered. An agent's own work has no assignee: its state is the label.
- **Change them together.** Whoever moves an issue to another version or to the backlog changes its milestone and its first line in one go, and the order in the milestone's description when the version is in the making (`roadmap` skill).

### The board

[Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) is a board of the user's account, public and linked to both repositories, where the tab *Projects* leads to it. The [`project-sync`](../.github/workflows/project-sync.yml) workflow in Kinetra keeps it in step: when an issue of Kinetra is opened, closed, reopened, moved or deleted, after a change to a milestone, every hour, and when someone starts it. A label or milestone change on an issue starts no run, because those come in bursts (#435): the session that makes them starts the sync once, at the end.

| On the board | Comes from | An agent changes it by |
| --- | --- | --- |
| An item | Every open issue, and every closed one with a milestone; pull requests get none | Opening an issue |
| *Status*: Idea, Later, Next, Now, Done | The label; a closed issue is Done. The workflow writes it, and the board's own rule for a closed item sets Done at once | Changing the label, or closing the issue |
| *Horizon*: Sprint, Next version, Backlog, Released | The milestone ([the layers](#planning-by-version)): the lowest unreleased version is the Sprint, the one after it the Next version, any other open issue Backlog, and an issue completed in a version with a closed milestone Released. The workflow writes it and makes the field when the board lacks it | Changing the milestone, or closing it |
| *Order*: 1, 2, 3, … | The sprint's order ([`project_sync.py`](../tools/README.md#project_syncpy)): the issues the list items in the description of the sprint's milestone name, in their order, then the sprint's other issues, oldest first. One number per sprint issue, open or closed, unique over the sprint: Done from 1, then Now, then Next (then any other state), so that the *Sprint* view's one ascending sort serves every column; open issues get new numbers whenever a sprint issue closes or moves between Next and Now, since the column leads (SMB-M87/Kinetra#302). Now and Next run in the order above, so a lower number is a higher priority. Done runs by closing time, newest first, whether the list names an issue or not, so the latest finished work tops its column; an issue that closes takes 1 and the rest of Done moves down one (SMB-M87/Kinetra#476). The list lives in Kinetra-Lab's milestone, which names Kinetra's issues in their place; Kinetra's milestone keeps no numbered list, since its list is read first and would put Kinetra's issues ahead of the plan. The workflow writes it and makes the field when the board lacks it; a change to a milestone starts it | Changing the list in the milestone's description |
| *Release*: v0.2.1 (preview), v0.2.0, … | Kinetra-Lab's [releases](https://github.com/SMB-M87/Kinetra-Lab/releases): an issue closed as completed gets its milestone's version when that is published (a version's own issues often close after its tag, SMB-M87/Kinetra#272), otherwise the first release published after it closed, a preview marked "(preview)"; one closed as not planned, or not yet released, gets none. One option per release, newest first, so that grouping by it keeps that order (a text field would group v0.10.0 before v0.2.0). The workflow writes it and makes the field when the board lacks it | Closing the issue; publishing a release |
| *Milestone*, *Labels*, *Parent issue*, *Sub-issues progress*, *Assignees* | The issue itself: the board shows these fields without help | Changing the issue |

- **Reading it.** Every run of the workflow ends with the board as tables in its log and on its summary page: which versions are the sprint and the next, the count per version and state, who is waited on, and a row per item that is not yet released, with status, horizon, order, version, bundle and area. A session reads the last run: `gh api 'repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/runs?branch=main&status=success&per_page=1'`, then the log of its job (`actions/runs/<id>/jobs`, `actions/jobs/<id>/logs`). For one issue or one version, the REST API of the issues is shorter.
- **Bringing it in step now.** After changing labels or milestones, in either repository, start the workflow once, when the round of changes is done: `gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'`. The modes `dry-run` and `check` write nothing.
- **Nobody sets a status, a horizon or an order on the board by hand**: the next run puts them back to what the label, the milestone and its description say. A milestone, a label, a parent or an assignee that the user changes on the board changes the issue itself, and that counts.
- **Its views** are made by hand on the board, since no API makes them. They hold no facts of their own, and because they filter on *Horizon*, none changes when a version is released:

  | View | Layout | Filter | Shows |
  | --- | --- | --- | --- |
  | *Sprint* | Board, columns by *Status*, sorted by *Order*; the columns Idea and Later hidden, since a sprint issue is shaped (`next` or `now`) | `horizon:Sprint` | The version in the making: what is next, now and done; Now and Next in the order in which an agent picks them up, Done newest closed first |
  | *Backlog* | Table, grouped by *Horizon*, sorted by *Status* | `horizon:"Next version",Backlog` | Everything after the sprint: the next version's issues first, then the backlog |
  | *Release log* | Table, grouped by *Release*, newest first | `has:release` | What each release delivered, previews included |
  | *Waits on the user* | Table | `is:open assignee:SMB-M87` | What waits on the user's answer |
- **Why the release log has its own field.** A milestone is a version, but previews come out before it closes: the milestone v0.3.0 stays open while v0.2.1, v0.2.2, … are released ([versions](https://github.com/SMB-M87/Kinetra-Lab/blob/main/tools/release/README.md#versions) in Lab). Only the release itself knows when a change reached users, so *Release* reads the releases, and *Horizon* Released keeps meaning "in a version whose milestone is closed".
- **It needs** the repository secret `PROJECT_TOKEN`, a token of the user that expires. A run that fails for it shows red in Actions; the board then stands still, and the issues stay right.

### Claiming an issue

The label `now` is how sessions tell each other what is taken: several agents work on the same sprint, and none of them sees another's branch before it is pushed.

1. **Before you start**, read the issue's labels. `now` means another session has it, unless the issue's branch or pull request is your own: take the next one in the sprint's order, or ask the user.
2. **When you start**, before the first commit: label it `now`, take `next` or `later` off, and start the sync, so the board shows it in *Now* within about two minutes instead of at the next hourly run:
   ```sh
   gh api -X POST repos/<owner>/<repo>/issues/<n>/labels -f 'labels[]=now'
   gh api -X DELETE repos/<owner>/<repo>/issues/<n>/labels/next
   gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'
   ```
3. **While you work**, it stays `now`: it has a branch or an open pull request. An issue done in steps over several pull requests stays `now` only while one of them is open; between steps it goes back to `next`, and the sync is started.
4. **When you stop** without a pull request, put the label back to `next` and start the sync. The merge that closes the issue ends `now` by itself: the board shows it as Done.

The board itself cannot be set from a session ([what a session reaches](#what-a-cloud-session-reaches)); the label is the only way, and it is also what the next session reads.

## What a cloud session reaches

An agent in a cloud session reaches GitHub through the REST API of the repositories its session was given, and through nothing else. Measured on 2026-12-06; a refusal can change, so measure again before building on a line of this table.

| A session | What |
| --- | --- |
| Reads and writes | Issues, comments, labels, milestones and sub-issues; pull requests, reviews and review threads; its own branch |
| Starts | A workflow that has `workflow_dispatch` (`actions/workflows/<file>/dispatches`), with its inputs; the run starts within seconds |
| Reads | Discussions; releases and tags; the runs, logs and artifacts of Actions; rulesets, Dependabot alerts and security advisories; traffic and stargazers; an issue's dependencies. Writing is refused for releases and has no route for discussions; for the others it was not tried |
| Is refused | GraphQL. Everything outside its repositories, which includes a Projects board: a board belongs to the account. Creating, editing or deleting a release. Repository settings: the description, topics, Pages, secrets, variables, environments, webhooks and collaborators. Code scanning alerts |
| Finds no route | Opening a discussion, or reading its categories: the REST API answers 404, and GraphQL, which has them, is refused. The `discussion` workflow does both for a session ([tool](../tools/README.md#discussionpy)) |

What a session cannot do reaches GitHub in one of two ways:

- **The user**, for settings and for the tag of a version (SMB-M87/Kinetra#226 lists the settings).
- **A workflow in the repository**, which has GraphQL and a token of its own, and runs on an event or when a session starts it: `project-sync`, which keeps the board, `discussion`, which writes in Discussions ([tool](../tools/README.md#discussionpy)), and Kinetra-Lab's release workflows, which open a version's discussion (SMB-M87/Kinetra-Lab#585). Such a workflow does one named thing, takes its input as text and never as code, and writes to its log who started it and what it posted.

A branch that holds no commits of its own and has no open pull request, which a session cannot delete, is pruned weekly by the `prune-branches` workflow once its head commit is older than 7 days ([tool](../tools/README.md#prune_branchespy)).

A workflow is not a general way around a refusal. Releases, settings and other repositories stay the user's.

## Code scanning

Both repositories run CodeQL through GitHub's **default setup** (`actions`, `c-cpp` and `python`, on every pull request, on pushes to `main` and weekly): its findings show in the *Security and quality* tab and as annotations on pull requests. Kinetra-Lab's analysis covers its own code; alerts under `external/Kinetra` are Kinetra's to handle, because Kinetra scans that code itself.

Kinetra-Lab also sends **clang-tidy's findings** there, as SARIF under the category `clang-tidy`, next to CodeQL's (SMB-M87/Kinetra-Lab#872). CI's `clang-tidy` entry writes them with `tools/tidy/tidy_changed.py --sarif` and uploads them with `github/codeql-action/upload-sarif`:

- The upload runs on every pull request and push to `main`, also when a finding failed the step: the failed step stays the gate, the tab keeps the history and lets the user dismiss a finding with a reason. The `linux` job has `security-events: write` for it; a fork's pull request gets a read-only token and skips the upload.
- It covers only the files the push or pull request changes. Each upload replaces the previous one of its branch, so a finding fixed in the next push closes; on `main` the alerts are those of the last push's files.
- Kinetra's own CI uploads no clang-tidy findings.

A session gets 403 on `code-scanning/alerts`, so the alerts reach it as issues. The **alert mirror** (`.github/workflows/alert-mirror.yml`, [tool](../tools/README.md#alert_mirrorpy)), in each repository, keeps one issue per open alert on `main` (SMB-M87/Kinetra#227):

- It runs after each CodeQL analysis on `main` (`workflow_run` of default setup's `CodeQL` workflow), daily, and by hand; each run syncs all alerts of `main`, of every tool, so the daily run also closes what an analysis that did not start it left open. Lab's clang-tidy alerts on `main` reach it that way: their upload in CI starts no run of the mirror. A pull request that changes the mirror runs it as a dry run.
- A new alert gets an issue titled `Code scanning: <rule id> in <path>`, with the rule, file, line, message, severity and the alert's link, the labels `area:ci` and `next`, and the milestone of the version in the making. After that the issue is the sessions': the mirror never moves its label or milestone, and only rewrites the body when the alert moves (a fingerprint in the marker says so), so notes go in comments.
- A hidden marker `<!-- code-scanning-alert: <number> <fingerprint> -->` ties issue and alert, so no alert gets two issues; a closed issue whose alert is still open reopens.
- When the alert is fixed or dismissed, the issue gets a comment saying which and closes.
- **Dismissing stays with the user.** A session that finds a false positive or a finding not worth fixing argues it on the issue or in its pull request; the user dismisses the alert in the tab, and the next run closes the issue. The mirror never dismisses.
- **Vendored code is left out:** alerts under `third_party/` get no issue in either repository (not ours to fix; the user dismisses them in the tab), and Kinetra-Lab's mirror, which runs Kinetra's tool at the commit Lab records, also leaves out `external/Kinetra/`. The run's log names each alert it leaves out.

Whether a high alert blocks a merge through the ruleset is still open ([open points](#open-points)).

## Dependabot

Dependabot keeps the GitHub Actions of both repositories' workflows current (`actions/checkout`, `actions/cache` and the like), from `.github/dependabot.yml` in each repository (SMB-M87/Kinetra#228):

- **One pull request a week** for the `github-actions` ecosystem, with every update grouped into it, labelled `area:ci`, with commits titled `ci(deps): …`. CI checks it like any other pull request.
- **Left out on purpose:** Kinetra-Lab's file has no `gitsubmodule` ecosystem, because the `lab-pointer` workflow moves `external/Kinetra`. The pinned clang-format (`CLANG_FORMAT_VERSION` in both `ci.yml` files and `tools/cloud_setup.sh`) and gcovr are in no manifest Dependabot reads, so they stay manual.
- Dependabot alerts and security updates are switched on by the user in the settings (SMB-M87/Kinetra#226).

**The orchestrator merges Dependabot's pull requests** once CI is green on their head, with [merge_pr.py](../tools/README.md#merge_prpy) and without `--session`: no review and no effort line, because no session wrote them; the `Record` check skips them ([tracing the work of agents](#tracing-the-work-of-agents)). It looks for open ones after each merge (decided with the user on 2026-12-11, SMB-M87/Kinetra-Lab#699).

## Linking across the two repositories

Both repositories have issues and discussions. An agent finds what belongs together by these rules:

- **One thread per topic**, in the repository that holds most of its work, by the [rule for issues](../.agents/README.md#development-cycle). The other repository gets no copy, only a link: an issue with `with-kinetra` or `with-lab`, and a section *Kinetra's part* or *Lab's part*.
- **Full references** across repositories: `SMB-M87/Kinetra#226`, `SMB-M87/Kinetra-Lab#503`. Link a discussion by its URL, so a reader can tell it from an issue.
- **Links both ways.** An issue that grew from a discussion links it, and the discussion gets a reply that links the issue; that reply is the user's to post until agents can write there. A pull request closes its issue (`Closes #<n>`, or `Closes SMB-M87/Kinetra#<n>` from Lab). A follow-up issue links the pull request that found it. A Lab pull request that records a Kinetra branch links the Kinetra pull request.
- **Search both.** `search/issues` covers issues and pull requests of both repositories in one query (`repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <words>`). Discussions are listed per repository, so read both.

## Tracing the work of agents

Most commits are made by agents. For each of them a reader can find the session that made it, what it was asked and what it decided.

- **Commits.** An agent commit keeps the trailers its tool adds: the agent as `Co-Authored-By:` and a link to the session (in Claude Code `Claude-Session: <url>`). Never remove them. An agent whose tool adds no session link names its session in the pull request instead.
- **Pull requests.** *Review notes* end with a line `Sessions:`, a Markdown link to each agent session that wrote the change, tested it (`tester`), reviewed it (`pr-review`) or handled its feedback (`pr-feedback`), named by its role: `Sessions: [worker](https://claude.ai/code/session_…) · [orchestrator](https://claude.ai/code/session_…)`. No bare session ids. A tester is named only at *Full*; a *Targeted* check has no session to link, so the line says `check: subagent of the worker` in its place (SMB-M87/Kinetra#431). The [effort line](#the-effort-line) follows it. The wiki's design page keeps them after the merge.
- **Posts.** Everything an agent writes on GitHub (an issue, a comment, a review, a description, a discussion post) ends with its tool's marker, so text from an agent can be told from the user's. The posting tool appends that marker itself: Claude Code's GitHub tools add `---` and *Generated by Claude Code* to a comment, an issue or a review, and its pull request creation adds *🤖 Generated with Claude Code* to a description. **An agent never writes a `---` rule or a *Generated by* footer itself**: it would stand twice. The agent's own text ends with the [effort line](#the-effort-line) and its hidden block.
- **Decisions.** What the user decided in a session goes into the issue or the pull request with its date; the `grilling` skill records it in *Decisions*.
- **Checked by CI:** the `Record` workflow ([check_record.py](../tools/README.md#check_recordpy), SMB-M87/Kinetra#230) fails a pull request whose description lacks its required sections or leaves one empty (*What and why*, *Verification*, *Review notes*; with *Problem* also *Decisions* and *Test plan*; *Release video* is optional), and warns about agent commits without a session trailer. It skips Dependabot and the automation's branches, and is not a required check: `merge_pr.py` refuses a merge while it is red. Kinetra-Lab runs the same job (its `record.yml`), calling the script through `external/Kinetra` at the commit Lab records.

### The effort line

Every post an agent makes on GitHub shows how much work went into it, in units that still mean something later. Decided with the user on 2026-12-09 (SMB-M87/Kinetra-Lab#699).

```text
<the post>

Sessions: [worker](https://claude.ai/code/session_…) · [orchestrator](https://claude.ai/code/session_…)
Effort: 10.1k tokens written (≈ 15 pages), this post +9k · 3.2M read · $1.26 at 2026-12 prices, 23:00 UTC
<!-- kinetra-usage {…} -->

🤖 Generated with Claude Code   ← added by the posting tool, not by the agent
```

```mermaid
flowchart LR
    G["get_session without a session id,<br/>just before posting"] --> W["written = output_tokens"]
    G --> R["read = input + cache_read<br/>+ cache_write tokens"]
    G --> D["dollars = cost_usd,<br/>with the month of the prices"]
    W --> L[The effort line]
    R --> L
    D --> L
    P["The session's previous post"] -->|difference| L
    G -->|"no usage in the<br/>session's own output"| F["Effort: counted by<br/>the orchestrator at the merge"]
    F -->|"before the merge, the orchestrator<br/>replaces it in the PR description"| L
```

*Takeaway:* two lines of facts, every number copied from one tool call made just before the post, with the time of that call; the tool adds the only footer.

- **The tool** is `get_session` of `claude-code-remote`, called without a session id. Copy the numbers from its output, never from memory.
- **The form:** `Effort: <written>k tokens written (≈ <written/650> pages)[, this post +<k>] · <read>M read · $<cost_usd> at <YYYY-MM> prices, <HH:MM> UTC`. The numbers are the session's totals so far.
- **"this post +9k"** is the tokens written since the session's previous post; leave it out when there was none or when it is 0.
- **"HH:MM UTC"** is the time of the call, since the usage can lag behind (see the known limit).
- **The units:** a token is about ¾ of a word, and a page about 650 tokens written. This page explains them once; a post does not repeat it.
- **Tokens written** is the measure that lasts. **Read** includes the context that is read again on every turn, so it is much larger.
- **The layout:** the `Sessions:` line (in a pull request description), the effort line and its hidden block end the agent's text. The agent writes no `---` and no footer: the posting tool adds its own (see *Posts* above). Before 2026-12-09 the rule was a `---` and footer typed by the agent, which earned posts a second footer; old posts are not rewritten.
- **Whose session:** a worker's posts show its own session, the orchestrator's posts the orchestrator session.
- **When the session's own `get_session` shows no usage**, as in a worker session, the post says `Effort: counted by the orchestrator at the merge`. The orchestrator's `get_session` with the worker's id does show it: at the merge, [merge_pr.py](../tools/README.md#merge_prpy) replaces that placeholder in the pull request description with the worker's effort line and block. The cost reaches the wiki with the merge. The sprint log adds those numbers up.
- **Known limit:** the usage in `get_session` is not live. On 2026-12-09 it stood still for about twenty minutes and many turns (at 474k written, until a worker restart), so several posts in a row showed a difference of 0. Hence the time of the measurement, and no "this post" at 0. The next difference catches up, so the totals stay right.
- **Under the line** stands a hidden [usage block](#the-usage-ledger) with the same numbers.

### The usage ledger

The usage ledger shows what posts, pull requests and sprints cost, next to the share of the user's limits that work used. From it comes the figure a sprint is budgeted with: "1% of the weekly limit ≈ $X ≈ Y pages written". Decided with the user on 2026-12-09 (SMB-M87/Kinetra#262): a GitHub Action collects it, so nothing is lost and nobody has to remember.

```mermaid
flowchart LR
    P["Every agent post:<br/>effort line + hidden block"] --> A["usage.yml, every 6 hours<br/>and by hand"]
    L["The user's limit %, posted by the<br/>orchestrator after each form"] --> A
    A --> D["usage/ledger.jsonl<br/>in the wiki's Git repository"]
    A --> W["The wiki page Usage:<br/>chart, ratio, totals"]
```

*Takeaway:* agents only write one HTML comment per post; the workflow does all the counting and publishes it in the wiki.

**The block.** Under every effort line stands an HTML comment, which GitHub does not show. A `post` block carries the session's totals at that moment, the same numbers as the effort line (the full token and dollar counts, not rounded). A `limit` block carries the percentages the user gave in a form.

```text
<!-- kinetra-usage {"kind":"post","session":"session_…","role":"orchestrator","written":447131,"read":196935943,"usd":58.86,"at":"2026-12-09T21:03:29Z"} -->
<!-- kinetra-usage {"kind":"limit","week_pct":93,"at":"2026-12-09T20:55:00Z"} -->
```

- `role` is `orchestrator`, `worker`, `tester`, `reviewer` or `writer` (a session that writes a wiki page or a docs change for another); any other role is filed as `unknown`. `at` is the time of the `get_session` call (for a limit, of the form's answer), in UTC.
- A post block may add three keys (SMB-M87/Kinetra#430, SMB-M87/Kinetra#447):
  - `"model":"opus"`: the family of the session's model (`configured_model` of `get_session`); the page splits the spend by it, for the trial of a cheaper model.
  - `"found":3`: the new findings of a tester or a reviewer in this post, the count in the line it reports to its worker. Unlike the totals it counts this post only, and only points no earlier round counted: a point raised again in a later round counts once, so the per-post counts add up.
  - `"with":["tester"]`: the roles of subagents whose cost this session's totals include. A subagent's cost cannot be read on its own: the agent tool returns only its total tokens (no split into written and read, no dollars), and a worker's `get_session` shows no usage at all (measured on 2026-12-18). So a tester or reviewer run as a subagent is counted in the session that ran it, and named here; so is the check subagent of a *Targeted* pull request, which tests and then reviews, as `"with":["tester","reviewer"]` (SMB-M87/Kinetra#431). `merge_pr.py` does not write `with` yet, so until it does the worker's *Review notes* carry the check's line `Check: Targeted, <k> tokens (Agent total), <n> findings`. A manager's step subagents are counted the same way, in the manager's totals: its steps merge without usage numbers, and the cost per merged pull request of its task is its last totals, plus its testers' and reviewers', divided by the steps merged (SMB-M87/Kinetra#432).
- A limit block leaves out `five_hour_pct`: since 2026-12-18 only the weekly limit is asked (SMB-M87/Kinetra#433), and the page shows a dash. Older blocks keep it, and `five_hour_reset`. The ledger reads only the keys it knows, so an added key does no harm.
- **A worker** cannot see its own usage, so its posts carry no block. Before the merge the orchestrator writes the worker's block into the pull request description, with `role: worker`, the worker's session id and its model (`merge_pr.py --model`). A tester's or a reviewer's session that shows no usage writes no block either; its worker or the orchestrator posts one for it with its role.
- **A limit point** is posted by the orchestrator in the sprint log right after the user answers the limit form ([orchestrate](../.agents/skills/orchestrate/SKILL.md#9-usage-limits-the-most-important-rule)).
- **Only a bare comment counts.** A block inside code, like the example above, is ignored. So is a block by anyone but the owner, a member, a collaborator or `github-actions[bot]`.

**The collector.** [usage.yml](../.github/workflows/usage.yml) runs [usage_ledger.py](../tools/README.md#usage_ledgerpy) every 6 hours, and by hand with the option to rebuild from scratch.
- **What it reads:** issue and pull request texts, comments, review comments, reviews and discussions in both repositories, since its last run. A pull request's dry run reads the last 7 days on top of the published ledger; a full rebuild is only by hand ([API budget](#api-budget)).
- **What it derives:**
  - a post's own cost, which is the difference from the same session's previous block;
  - totals per session, per role and sprint (with a median per session and the findings), per model family, per pull request or issue (with each role's share), and per sprint (the issue's milestone, or that of the issue a pull request closes);
  - the spend between two limit points.
- **When it shows the ratio:** "% of the week per $" and "per 100 pages written" appear on the page once 5 limit points exist. Until then the page says there are too few points.
- **Caveat:** the user's percentage covers all their Claude use, also outside these repositories, so the ratio is an upper bound.

**Where it lives.** The report is the wiki page [Usage](https://github.com/SMB-M87/Kinetra/wiki/Usage). The data is `usage/ledger.jsonl` in the wiki's own Git repository, `SMB-M87/Kinetra.wiki`, which is part of the project like the code. Clone it to read the data or work with it:

```sh
git clone https://github.com/SMB-M87/Kinetra.wiki.git
head -n 3 Kinetra.wiki/usage/ledger.jsonl   # line 1: the last run and each issue's milestone; then one row per block
```

The workflow pushes the wiki with its own token, as wiki-history does, so storing the data needs no pull request, no CI run and no secret. Each ledger row is keyed by its post's URL and its place in the post. When a post is edited, the next run replaces that post's rows.

### API budget

GitHub allows each token a number of API calls per hour, and counts REST and GraphQL apart. The workflow token `GITHUB_TOKEN` has one budget **per repository**, shared by every workflow of that repository: GitHub documents 1000 REST calls per hour, and the usage dry run of 2026-12-09 saw `5000` in the headers. So one greedy workflow can make the others fail. The user's rule of 2026-12-09 (SMB-M87/Kinetra#273): the hourly limit must never become a bottleneck.

```mermaid
flowchart LR
    T["GITHUB_TOKEN of Kinetra:<br/>one REST budget / hour"] --- U["usage"]
    T --- S["project-sync (reads)"]
    T --- H["wiki-history"]
    T --- L["lab-pointer (Kinetra side)"]
    T --- C["ci: lab job"]
    P["PROJECT_TOKEN:<br/>the user's own GraphQL budget"] --- S2["project-sync (board)"]
```

*Takeaway:* the workflows share one REST budget, so each one must stay cheap per run.

**The usage ledger is guarded.** Reviews have no repository-wide REST list, so they were one call per pull request: a full read cost 814 calls on 2026-12-09. Now they come through GraphQL, 50 pull requests per query. Before each call the script checks what GitHub's last answer said remains. At 150 or below it stops without failing: it saves what it read but keeps the old `collected_at`, so the next run reads the same window again. Every run prints its calls and the remaining budgets in its log, on the line `API budget:`.

| Workflow | Token and budget | Cost per run | Runs |
|---|---|---|---|
| `usage` | `GITHUB_TOKEN`: REST and GraphQL | a full rebuild about 25 REST and 35 GraphQL calls (estimate; it was 814 REST); every 6 hours only the new posts, a few calls; the pull request dry run reads 7 days: 11 REST and 10 GraphQL calls (measured) | every 6 hours, by hand, on a pull request that changes it |
| `project-sync` | REST on `GITHUB_TOKEN`; GraphQL on `PROJECT_TOKEN`, the user's own | about 15 REST (issue lists per milestone, plus one per issue with sub-issues) and 15 GraphQL, plus one per board field it changes (estimate) | an issue opened, closed, reopened, moved or deleted, a milestone event, a dispatch, and hourly |
| `wiki-history` | `GITHUB_TOKEN`: REST | 2 to 4 calls (estimate) | every push to `main`, and hourly |
| `lab-pointer` | `GITHUB_TOKEN` for Kinetra, `LAB_POINTER_TOKEN` for Lab | 2 calls on Kinetra, about 10 on Lab (estimate) | every push to `main`, and hourly |
| `ci`, job `lab` | `GITHUB_TOKEN`: REST, reading the public Kinetra-Lab | 1 call, plus 1 per Lab pull request that links the change, plus 1 on `main` ([lab_ref.py](../tools/README.md#lab_refpy)) | every code pull request update and push to `main` |
| `discussion` | `GITHUB_TOKEN`: GraphQL | 2 or 3 calls | by hand |

*Estimate* means read from the script, not measured: only `usage` prints its calls. The busiest hour was a sprint's, when every label change started `project-sync`; since #435 a round of changes ends in one dispatched run.

## Templates and community files

- **Issue forms** in `.github/ISSUE_TEMPLATE/`: *Idea*, *Bug*, *Work item* and *Worker task*, each with the labels `roadmap` would give. They are for people in the browser; agents open issues through the API by the `roadmap` skill. *Worker task* is the shape of an issue that a worker takes up from a one-line brief: the orchestrator writes its issue in these headings, or shapes an existing issue into them ([the brief](../.agents/skills/orchestrate/brief-template.md#the-brief)).
- **Pull request template** in `.github/pull_request_template.md`: the [description's template](workflow.md#the-pull-request-description) for a pull request opened in the browser. When the template there changes, change this file with it.
- **Security policy** in [SECURITY.md](../SECURITY.md): how to report a vulnerability without making it public.
- **Contributing** in [CONTRIBUTING.md](../CONTRIBUTING.md): the links a newcomer needs, which GitHub shows next to the forms.

Kinetra-Lab has its own copy of each; change them together.

## Open points

- The parts marked planned above: SMB-M87/Kinetra#226 (the user's settings, which the rest needs), SMB-M87/Kinetra#229, SMB-M87/Kinetra#231 and SMB-M87/Kinetra#233, and in Lab SMB-M87/Kinetra-Lab#530 and SMB-M87/Kinetra-Lab#531; they are one bundle, SMB-M87/Kinetra#240, which holds their order.
- Whether code scanning blocks a merge: the ruleset's code-scanning rule can require no new alerts of severity high or above. Advised: report only while the first alerts are triaged through the mirror, then block on high (SMB-M87/Kinetra#227).
- How far agents answer others in Discussions on their own is not settled: the user decided only the review of a release (SMB-M87/Kinetra-Lab#594).
- The issue forms do not link the discussions' *Q&A* yet.
- Lab has no copy of `project-sync`, so a change to an issue of Lab reaches the board within the hour or when a session starts the workflow (SMB-M87/Kinetra#229).
