# Where what lives

Which part of GitHub holds which record of Kinetra and Kinetra-Lab, who writes it, and how an agent session reaches it. [One change](Work-workflow) follows a change from issue to merge; this page shows where each of its traces lands, how the work is planned by version, and how the two repositories link.

## Table of contents

- [The map](#the-map)
- [What each part holds](#what-each-part-holds)
- [Where to find what](#where-to-find-what)
- [Planning by version](#planning-by-version)
- [What a cloud session reaches](#what-a-cloud-session-reaches)
- [Code scanning](#code-scanning)
- [Dependabot](#dependabot)
- [Linking across the two repositories](#linking-across-the-two-repositories)
- [Tracing the work of agents](#tracing-the-work-of-agents)
- [Templates and the security policy](#templates-and-community-files)
- [Open points](#open-points)

[Documentation index](Home) · [Way of working](Work) · [One change](Work-workflow) · [Roles](Work-roles) · [Agent rules](Work-agent-guide)

## The map

```mermaid
flowchart LR
    DI["Discussions:<br/>design and feedback"] -->|an idea becomes| IS["Issues of both<br/>repositories: the backlog"]
    MS["Milestones:<br/>the versions"] -->|group| IS
    IS -->|"project-sync copies<br/>label and milestone"| BO["Board:<br/>Kinetra roadmap"]
    IS -->|closed by| PR["Pull requests:<br/>the record of a change"]
    PR -->|merge| MA["Kinetra main:<br/>code, skills, AGENTS.md"]
    PR -->|merge| WB["wiki branch:<br/>the explaining pages"]
    WB -->|"wiki-history publishes"| WI[The wiki]
    MA -->|"wiki-history adds<br/>a design page"| WI
    MA -->|"lab-pointer moves<br/>external/Kinetra"| LAB[Kinetra-Lab main]
    LAB -->|"the user's tag"| RE["Lab's releases"]
    RE -->|opens one per version| DI
```

*Takeaway:* work flows one way, from a conversation to an issue, a pull request, a branch and a release; the board and the wiki only show what the issues and the branches hold, so nobody edits them by hand.

**Each record has one home.** A fact written in two places drifts, and an agent that finds two versions cannot tell which is right. So the issue holds the task, the pull request the plan and its decisions, the branch the code and the pages, and the views on top (the board, the wiki) are written by workflows. **Every part of GitHub that helps to develop, plan, design or record is put to use** for the one thing this page gives it (the user's rule of 2026-12-06). When a change alters how a part is used, this page and the skills change in the same pull request, so that the next session finds it.

## What each part holds

Each part below says what it holds, who writes it, and how a session reaches it ([what a session reaches](#what-a-cloud-session-reaches) has the measured limits).

**The work:**

- **Issues** are the backlog. An issue's own fields are its source: the label its state (`idea`, `later`, `next`, `now`; [the life of an issue](Work-workflow#the-life-of-an-issue)), the milestone its version, the parent issue its bundle, the assignee the one it waits on, and `area:<name>`, `with-kinetra` or `with-lab` where it belongs. Its first line names its version ([planning](#planning-by-version)). The user and agents write them, agents through the [roadmap](Skill-roadmap) skill, over REST `repos/<owner>/<repo>/issues` and `search/issues` (whose query needs `is:issue` or `is:pull-request`).
- **Milestones** are the versions: the one in the making and the one after it, without a date. A description holds the version's sentence, its tracks and, for the version in the making, the order of its issues. A closed milestone is a released version.
- **Sub-issues and dependencies** hold a bundle: a large item's issue is the parent of its steps, also across the two repositories, and `.../dependencies/blocked_by` says what waits on what. Bundles in use: Evo (SMB-M87/Kinetra-Lab#263), the GitHub foundation (SMB-M87/Kinetra#240), Lab on the web (SMB-M87/Kinetra-Lab#483) and Android (SMB-M87/Kinetra-Lab#261).
- **Pull requests** are the record of a change: its plan, decisions, verification, review notes and review threads ([the description](Work-workflow#the-pull-request-description)). In Lab the `labeler` workflow adds its `area:` labels, `with-kinetra` for a moved pointer, and `bug`, `enhancement` or `documentation` from the branch's type (SMB-M87/Kinetra-Lab#870).

**The conversation:**

- **Discussions** are the cycle's place for design and feedback (decided with the user on 2026-12-06): a version's announcement and the reactions to it, a design talk before there is a plan, questions, ideas from others. Agents read them when a version is shaped, over REST in each repository, and write through the `discussion` workflow ([tool](Tools#discussionpy)): each release of Lab opens one (SMB-M87/Kinetra-Lab#585), an agent posts its review of a release there (SMB-M87/Kinetra-Lab#594), and an agent replies where it links an issue. Ideas stay issues with `idea` (SMB-M87/Kinetra#233).

**The plan:**

- **The board** [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) shows the sprint, the backlog and the release log of both repositories. Only the `project-sync` workflow writes it, from the issues' own fields, because a session cannot open a user's board: what agents cannot see would break the trail. A session changes the issue and reads the board in the workflow's last run ([the board](#the-board)).

**The code and the pages:**

- **`main`** of each repository holds the code, the skills, `AGENTS.md` and the workflows: what a build or a session reads.
- **The `wiki` branch** of Kinetra holds the explaining pages (guides, the agent guide, module pages); a page changes through a pull request against it ([where a page lives](Work-documentation#where-a-page-lives-and-how-it-changes)). Lab keeps its pages on its own `main`.
- **The wiki** is what a reader browses. Only the `wiki-history` workflow writes it: it publishes the `wiki` branch once the *Docs check* passes there, and adds a design page per merged pull request of `main` ([the wiki](Work-documentation#the-wiki)). A session reads the branch, its source, instead.
- **Pages** will hold a site for Lab: progress, coverage, experiment results and the web build. Planned (SMB-M87/Kinetra-Lab#503, SMB-M87/Kinetra-Lab#530, SMB-M87/Kinetra-Lab#531, SMB-M87/Kinetra-Lab#483); the user switches it on once the web build exists.

**The machinery and what reached users:**

- **Actions** run CI's [gate](Work-gate) and the [automation](Work-automation) (`lab-pointer`, `wiki-history`, `project-sync`, `prune-branches`, `alert-mirror`, `discussion`, `usage`, `record`; in Lab also its release and labeler workflows), and are the way in to what a session cannot reach: a session reads runs, logs and artifacts, and starts any workflow that has `workflow_dispatch`.
- **Security and quality** hold secret scanning with push protection, CodeQL in both repositories and Lab's clang-tidy findings ([code scanning](#code-scanning)), and Dependabot's updates of the Actions ([Dependabot](#dependabot)). A session cannot read the alerts; the alert mirror turns each into an issue.
- **Releases** are Lab's versions: a `v*` release with its text, its video, its Windows zip and a build provenance attestation of the zip, which a visitor checks with `gh attestation verify <zip> --repo SMB-M87/Kinetra-Lab` ([check a download](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-release#check-a-download)), and the list of its pull requests that GitHub groups by their labels. Lab's `release` and `tour` workflows write them on the user's tag; a session only reads them. Nothing is released between two versions.
- **Insights** hold the views, clones and referrers of the last fourteen days, and who starred when: how far a version reached. Readable over REST (`.../traffic/views`, `.../traffic/clones`, `.../traffic/popular/referrers`, `.../stargazers`); no skill uses them yet (SMB-M87/Kinetra-Lab#503).

## Where to find what

The pages that explain the way of working, by the question that sends a reader there:

- Which rules hold, and what do I read for my task? The [rule kernel](https://github.com/SMB-M87/Kinetra/blob/main/AGENTS.md#read-for-your-task).
- Who does what, and who tests a pull request? [Roles](Work-roles).
- How does one change move to a merge? [One change](Work-workflow).
- Which skill fits my situation? The [skills overview](Skills); a sprint is the [orchestrate](Skill-orchestrate-steps) skill, one issue in it the [worker](Skill-worker-steps) skill.
- Which checks does a change need? [Testing](Tools-testing#verification-levels).
- How do I write a page or a diagram? The [documentation guide](Work-documentation).
- What does Lab add? [Lab's agents page](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agents).

## Planning by version

Lab is released in versions about a week apart, each with a text and a video ([Lab's release guide](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-release#versions)), and the backlog of both repositories is planned by those versions, two ahead at most (decided with the user on 2026-12-06 and 2026-12-07):

```mermaid
stateDiagram-v2
    state "Backlog: no milestone" as Backlog
    state "Next version: the milestone after the sprint" as NextV
    state "Sprint: the lowest open milestone" as Sprint
    state "Released: a closed milestone" as Released
    [*] --> Backlog: filed by anyone
    Backlog --> NextV: the user picks it when a version is shaped
    Backlog --> Sprint: the user adds it, shaped
    NextV --> Sprint: the sprint's version is released
    Sprint --> Released: done, and its milestone closes
    Sprint --> NextV: moved out, milestone and first line together
    Released --> [*]
```

*Takeaway:* an issue's milestone is its place in the plan, and the board's *Horizon* column only names it; nothing further ahead than the next version is planned.

**Why two versions and no more:** with a version a week, a plan of ten versions (as until 2026-12-07, up to `v0.11.0`) only looked firm. The backlog keeps that work without a promise of when.

- **Two milestones per repository**, without a date, with the same name in both (`v0.3.0`), so the board groups Kinetra's part of a version with Lab's. The decisions behind what makes a version are in SMB-M87/Kinetra-Lab#573; until 2026-12-06 the plan was a page of its own (SMB-M87/Kinetra-Lab#505), replaced by the board because a page has to be found first.
- **The sprint holds shaped work only:** an issue gets its milestone when it is `next` or `now`. An `idea` never has a milestone; a `later` issue is shaped first.
- **A version keeps its size** (agreed by the user on 2026-12-18, SMB-M87/Kinetra#449): its size, a number of epics and a share of the weekly limit, is the user's, set when it is shaped. Only the user moves an issue into the sprint; the sprint log says what each one pushes out, or by how much the version grows. An agent files what it finds without a milestone, or with the next version's, and names it in the hand-over. *Why:* a version grows while it is made, and the larger it is, the later the user judges it.
- **An issue per version** holds the steps of making it (its text, its video, its tag and its discussion; SMB-M87/Kinetra-Lab#578 was the first) and is the last of its milestone. When the version is released, its milestone closes in both repositories, the next version becomes the sprint by itself, and that issue's last step opens the milestone after it with the issues the user picks from the backlog.
- **An issue's first line** says where it stands: `**Release estimate (<date>):** [v0.3.0](<milestone>), *<sentence>*. In its video: …`, or `**Backlog (<date>):** no version yet. In a video: …`. Work with nothing to show rides along with a version and says so. Whoever moves an issue changes its milestone, its first line and, in the sprint, the order in the milestone's description in one go (`roadmap` skill).
- **A bundle's parent** has no milestone and no state label: its steps carry both, and *Sub-issues progress* shows how far it is. A track gets a parent when one issue is its goal or its order needs a home; other tracks are found by their `area:` label.
- **An issue that waits on the user** has the user as assignee and says what it waits for; GitHub lists it under *Assigned to you*, and the agent takes the assignee off once the user has answered. An agent's own work has no assignee: its state is the label.

### The board

[Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) belongs to the user's account, is public, and is linked to both repositories under their *Projects* tab. Kinetra's [`project-sync`](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/project-sync.yml) workflow writes it: when an issue of Kinetra is opened, closed, reopened, transferred or deleted, when a milestone changes, every hour, and when a session starts it. A label or a milestone set on an issue starts no run, because those come in bursts (#435): the session that makes a round of them starts the sync once, at the end.

| On the board | Comes from | An agent changes it by |
| --- | --- | --- |
| An item | Every open issue, and every closed one with a milestone; pull requests get none | Opening an issue |
| *Status*: Idea, Later, Next, Now, Done | The label; a closed issue is Done, which the board's own rule also sets at once | Changing the label, or closing the issue |
| *Horizon*: Sprint, Next version, Backlog, Released | The milestone, by the [layers above](#planning-by-version) | Changing the milestone, or closing it |
| *Order*: 1, 2, 3, … | The sprint's order (below) | Changing the list in the milestone's description |
| *Release*: v0.2.1 (preview), v0.2.0, … | Kinetra-Lab's [releases](https://github.com/SMB-M87/Kinetra-Lab/releases) (below) | Closing the issue; publishing a release |
| *Milestone*, *Labels*, *Parent issue*, *Sub-issues progress*, *Assignees* | The issue itself, without help | Changing the issue |

- **Order** ([`project_sync.py`](Tools#project_syncpy)): the issues that the list in the description of Kinetra-Lab's sprint milestone names, in that order, then the sprint's other issues, oldest first. Each sprint issue, open or closed, gets one number, unique over the sprint: Done from 1, then Now, then Next, so that the *Sprint* view's one ascending sort serves every column (SMB-M87/Kinetra#302). A lower number is a higher priority. Done runs by closing time, newest first, so an issue that closes takes 1 (SMB-M87/Kinetra#476). Lab's milestone names Kinetra's issues in their place; Kinetra's milestone keeps no numbered list, since its list would be read first.
- **Release** gets an issue closed as completed its milestone's version once that is published (a version's own issues often close after its tag, SMB-M87/Kinetra#272), otherwise the first release published after it closed, a preview marked "(preview)". One option per release, newest first, so grouping by it keeps that order, which a text field would not (v0.10.0 before v0.2.0). *Why a field of its own:* previews come out while the version's milestone is still open ([versions](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-release#versions)), so only the release knows when a change reached users.
- **Reading it.** Every run ends with the board as tables in its log and summary: the sprint and the next version, the count per version and state, who is waited on, and a row per item not yet released. A session reads the last run: `gh api 'repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/runs?branch=main&status=success&per_page=1'`, then its job's log (`actions/runs/<id>/jobs`, `actions/jobs/<id>/logs`). For one issue, the issue itself is shorter.
- **Bringing it in step now**, after a round of label or milestone changes in either repository: `gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'`. The modes `dry-run` and `check` write nothing.
- **Nobody sets a status, a horizon or an order by hand:** the next run puts them back. A milestone, label, parent or assignee the user changes on the board changes the issue itself, and that counts.
- **Its views** are made by hand, since no API makes them, and filter on *Horizon*, so none changes when a version is released: *Sprint* (a board by *Status*, sorted by *Order*, Idea and Later hidden, `horizon:Sprint`), *Backlog* (a table grouped by *Horizon*, `horizon:"Next version",Backlog`), *Release log* (grouped by *Release*, newest first, `has:release`) and *Waits on the user* (`is:open assignee:SMB-M87`).
- **It needs** the repository secret `PROJECT_TOKEN`, a token of the user that expires. A run that fails for it shows red in Actions; the board then stands still, and the issues stay right.

### Claiming an issue

Several sessions work on one sprint, and none sees another's branch before it is pushed. The label `now` is how they tell each other what is taken, and it is the only way: a session cannot set the board ([what a session reaches](#what-a-cloud-session-reaches)).

1. **Before you start**, read the labels. `now` means another session has it, unless the branch or pull request is yours: take the next one in the sprint's order, or ask.
2. **When you start**, before the first commit, label it `now`, take `next` or `later` off, and start the sync, so the board shows it in *Now* within minutes instead of at the next hourly run:
   ```sh
   gh api -X POST repos/<owner>/<repo>/issues/<n>/labels -f 'labels[]=now'
   gh api -X DELETE repos/<owner>/<repo>/issues/<n>/labels/next
   gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'
   ```
3. **While you work** it stays `now`. An issue done in several pull requests stays `now` only while one of them is open; between steps it goes back to `next`, with a sync.
4. **When you stop** without a pull request, put it back to `next` and start the sync. The merge that closes the issue ends `now` by itself.

## What a cloud session reaches

```mermaid
flowchart LR
    S[A cloud session] -->|"REST: read and write"| W["Issues, labels, milestones,<br/>pull requests, its own branch"]
    S -->|"REST: read only"| R["Discussions, releases,<br/>Actions runs, alerts of Dependabot"]
    S -->|"workflow_dispatch"| A["A workflow with<br/>its own token"]
    A -->|GraphQL| B["The board, opening<br/>a discussion"]
    S -.->|refused| U["Settings, releases,<br/>other repositories"]
    U -->|"asks"| US[The user]
```

*Takeaway:* a session reaches its own repositories over REST and nothing else; a workflow does one named thing a session cannot, and the rest is the user's.

Measured on 2026-12-06; a refusal can change, so measure again before building on one of these lines:

- **Reads and writes** issues, comments, labels, milestones and sub-issues; pull requests, reviews and review threads; its own branch.
- **Reads** discussions, releases and tags, the runs, logs and artifacts of Actions, rulesets, Dependabot alerts, security advisories, traffic, stargazers and an issue's dependencies. Writing a release is refused, and REST has no route to write a discussion; the others were not tried.
- **Is refused** GraphQL, everything outside its repositories (a Projects board belongs to the account), creating, editing or deleting a release, the repository's settings (description, topics, Pages, secrets, variables, environments, webhooks, collaborators) and code scanning alerts (403).
- **Finds no route** to opening a discussion or reading its categories: REST answers 404 and GraphQL is refused.
- **Starts** a workflow that has `workflow_dispatch`, with its inputs, within seconds.

What a session cannot do reaches GitHub in one of two ways:

- **The user**, for settings and for the tag of a version (SMB-M87/Kinetra#226 lists the settings).
- **A workflow in the repository**, with GraphQL and a token of its own: `project-sync` for the board, `discussion` for Discussions, Lab's release workflows for a version's discussion. Such a workflow does one named thing, takes its input as text and never as code, and writes to its log who started it and what it posted. It is not a general way around a refusal: releases, settings and other repositories stay the user's.

A branch a session cannot delete, with no commits of its own and no open pull request, is pruned weekly by the `prune-branches` workflow once its head commit is older than 7 days ([tool](Tools#prune_branchespy)).

## Code scanning

Both repositories run CodeQL through GitHub's **default setup** (`actions`, `c-cpp` and `python`, on every pull request, on pushes to `main` and weekly); its findings show in the *Security and quality* tab and as annotations on pull requests. Alerts under Lab's `external/Kinetra` are Kinetra's, which scans that code itself.

Kinetra-Lab also uploads **clang-tidy's findings** there, as SARIF under the category `clang-tidy` (SMB-M87/Kinetra-Lab#872): CI's `clang-tidy` entry writes them with `tools/tidy/tidy_changed.py --sarif` and uploads them with `github/codeql-action/upload-sarif`, on every pull request and push to `main`, also when a finding failed the step. The failed step stays the gate; the tab keeps the history and lets the user dismiss a finding with a reason. It covers only the changed files, and each upload replaces its branch's previous one, so a fixed finding closes with the next push. A fork's read-only token skips the upload. Kinetra's own CI uploads no clang-tidy findings.

A session gets 403 on `code-scanning/alerts`, so the alerts reach it as issues. The **alert mirror** (`.github/workflows/alert-mirror.yml`, [tool](Tools#alert_mirrorpy)) keeps one issue per open alert on `main` in each repository (SMB-M87/Kinetra#227):

- It runs after each CodeQL analysis on `main`, daily and by hand, and each run syncs every alert of `main` from every tool, so the daily run also catches Lab's clang-tidy alerts, whose upload starts no mirror run. A pull request that changes the mirror runs it dry.
- A new alert gets an issue `Code scanning: <rule id> in <path>` with the rule, file, line, message, severity and link, the labels `area:ci` and `next`, and the sprint's milestone. After that the issue is the sessions': the mirror never moves its label or milestone, and rewrites the body only when the alert moves, so notes go in comments.
- A hidden marker `<!-- code-scanning-alert: <number> <fingerprint> -->` ties issue and alert, so no alert gets two issues; a closed issue whose alert is still open reopens. A fixed or dismissed alert closes its issue with a comment saying which.
- **Dismissing stays with the user.** A session that finds a false positive argues it on the issue or in its pull request; the user dismisses the alert in the tab and the next run closes the issue.
- **Vendored code is left out:** `third_party/` in both repositories, and `external/Kinetra/` in Lab, whose mirror runs Kinetra's tool at the commit Lab records. The run's log names each alert it leaves out.

Whether a high alert blocks a merge is still open ([open points](#open-points)).

## Dependabot

Dependabot keeps the GitHub Actions in both repositories' workflows current, from `.github/dependabot.yml` in each (SMB-M87/Kinetra#228): **one pull request a week** for the `github-actions` ecosystem with every update grouped in it, labelled `area:ci`, its commits titled `ci(deps): …`, and checked by CI like any other.

- **Left out on purpose:** Lab has no `gitsubmodule` ecosystem, because the `lab-pointer` workflow moves `external/Kinetra`. The pinned clang-format (`CLANG_FORMAT_VERSION` in both `ci.yml` files and `tools/cloud_setup.sh`) and gcovr are in no manifest Dependabot reads, so they stay manual.
- Dependabot alerts and security updates are the user's to switch on (SMB-M87/Kinetra#226).
- **The orchestrator merges its pull requests** once CI is green on their head, with [merge_pr.py](Tools#merge_prpy) and without `--session`: no session wrote them, so they get no review and no effort line, and the `Record` check skips them ([tracing](#tracing-the-work-of-agents)). It looks for open ones after each merge (decided with the user on 2026-12-11, SMB-M87/Kinetra-Lab#699).

## Linking across the two repositories

Both repositories have issues and discussions; these rules let an agent find what belongs together:

- **One thread per topic**, in the repository that holds most of its work ([rule for issues](Work-agent-guide#development-cycle)). The other repository gets a link, not a copy: `with-kinetra` or `with-lab`, and a section *Kinetra's part* or *Lab's part*.
- **Full references** across repositories (`SMB-M87/Kinetra#226`, `SMB-M87/Kinetra-Lab#503`); a discussion by its URL, so a reader can tell it from an issue.
- **Links both ways.** An issue that grew from a discussion links it, and the discussion gets a reply that links the issue. A pull request closes its issue (`Closes #<n>`, or `Closes SMB-M87/Kinetra#<n>` from Lab). A follow-up issue links the pull request that found it, and a Lab pull request that records a Kinetra branch links the Kinetra pull request ([changes across both](Work-workflow#changes-across-kinetra-and-lab)).
- **Search both.** `search/issues` covers issues and pull requests of both in one query (`repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <words>`). Discussions are listed per repository, so read both.

## Tracing the work of agents

Most commits are made by agents. For each of them a reader can find the session that made it, what it was asked and what it decided.

- **Commits.** An agent commit keeps the trailers its tool adds: the agent as `Co-Authored-By:` and a link to the session (in Claude Code `Claude-Session: <url>`). Never remove them. An agent whose tool adds no session link names its session in the pull request instead.
- **Pull requests.** *Review notes* end with a line `Sessions:`, a Markdown link to each agent session that wrote the change, tested it (`tester`), reviewed it (`pr-review`) or handled its feedback (`pr-feedback`), named by its role: `Sessions: [worker](https://claude.ai/code/session_…) · [orchestrator](https://claude.ai/code/session_…)`. No bare session ids. A tester is named only at *Full*; a *Targeted* check has no session to link, so the line says `check: subagent of the worker` in its place (SMB-M87/Kinetra#431). The [effort line](#the-effort-line) follows it. The wiki's design page keeps them after the merge.
- **Posts.** Everything an agent writes on GitHub (an issue, a comment, a review, a description, a discussion post) ends with its tool's marker, so text from an agent can be told from the user's. The posting tool appends that marker itself: Claude Code's GitHub tools add `---` and *Generated by Claude Code* to a comment, an issue or a review, and its pull request creation adds *🤖 Generated with Claude Code* to a description. **An agent never writes a `---` rule or a *Generated by* footer itself**: it would stand twice. The agent's own text ends with the [effort line](#the-effort-line) and its hidden block.
- **Decisions.** What the user decided in a session goes into the issue or the pull request with its date; the `grilling` skill records it in *Decisions*.
- **Checked by CI:** the `Record` workflow ([check_record.py](Tools#check_recordpy), SMB-M87/Kinetra#230) fails a pull request whose description lacks its required sections or leaves one empty (*What and why*, *Verification*, *Review notes*; with *Problem* also *Decisions* and *Test plan*; *Release video* is optional), and warns about agent commits without a session trailer. It skips Dependabot and the automation's branches, and is not a required check: `merge_pr.py` refuses a merge while it is red. Kinetra-Lab runs the same job (its `record.yml`), calling the script through `external/Kinetra` at the commit Lab records.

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
- **When the session's own `get_session` shows no usage**, as in a worker session, the post says `Effort: counted by the orchestrator at the merge`. The orchestrator's `get_session` with the worker's id does show it: at the merge, [merge_pr.py](Tools#merge_prpy) replaces that placeholder in the pull request description with the worker's effort line and block. The cost reaches the wiki with the merge. The sprint log adds those numbers up.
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
- **A limit point** is posted by the orchestrator in the sprint log right after the user answers the limit form ([orchestrate](Skill-orchestrate-steps#9-usage-limits-the-most-important-rule)).
- **Only a bare comment counts.** A block inside code, like the example above, is ignored. So is a block by anyone but the owner, a member, a collaborator or `github-actions[bot]`.

**The collector.** [usage.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/usage.yml) runs [usage_ledger.py](Tools#usage_ledgerpy) every 6 hours, and by hand with the option to rebuild from scratch.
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
| `ci`, job `lab` | `GITHUB_TOKEN`: REST, reading the public Kinetra-Lab | 1 call, plus 1 per Lab pull request that links the change, plus 1 on `main` ([lab_ref.py](Tools#lab_refpy)) | every code pull request update and push to `main` |
| `discussion` | `GITHUB_TOKEN`: GraphQL | 2 or 3 calls | by hand |

*Estimate* means read from the script, not measured: only `usage` prints its calls. The busiest hour was a sprint's, when every label change started `project-sync`; since #435 a round of changes ends in one dispatched run.


## Templates and community files

- **Issue forms** in `.github/ISSUE_TEMPLATE/` (*Idea*, *Bug*, *Work item* and *Worker task*) give the labels `roadmap` would. They are for people in the browser; agents open issues over the API with the `roadmap` skill. *Worker task* is the shape of an issue a worker takes up from a one-line brief ([the brief](Skill-orchestrate-brief-template#the-brief)). Blank issues stay allowed, and the forms' page links the security policy.
- **The pull request template** in `.github/pull_request_template.md` is the [description's template](Work-workflow#the-pull-request-description) for a pull request opened in the browser; the two change together.
- **The security policy** in [SECURITY.md](SECURITY) says how to report a vulnerability without making it public.
- **Contributing** in [CONTRIBUTING.md](Work-contributing) holds the links a newcomer needs; GitHub shows it next to the forms.

Kinetra-Lab has its own copy of each; change them together.

## Open points

- The planned parts above are one bundle, SMB-M87/Kinetra#240, which holds their order: SMB-M87/Kinetra#226 (the user's settings, which the rest needs), SMB-M87/Kinetra#229, SMB-M87/Kinetra#231 and SMB-M87/Kinetra#233, and in Lab SMB-M87/Kinetra-Lab#530 and SMB-M87/Kinetra-Lab#531.
- Whether code scanning blocks a merge: the ruleset can require no new alerts of severity high or above. Advised: report only while the first alerts are triaged through the mirror, then block on high (SMB-M87/Kinetra#227).
- How far agents answer others in Discussions on their own: the user decided only the review of a release (SMB-M87/Kinetra-Lab#594, SMB-M87/Kinetra#237).
- The issue forms do not link the discussions' *Q&A* yet.
- Lab has no copy of `project-sync`, so a change to a Lab issue reaches the board within the hour or when a session starts the workflow (SMB-M87/Kinetra#229).
