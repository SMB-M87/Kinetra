# Agents

The rule kernel for agents and developers in Kinetra and Kinetra-Lab: the rules that bind every session, a word list, and which page to open for a task. Read only this at the start; open another page when the table below names it for your task. The [agent guide](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide) holds each rule's detail and reason. Explicit user instructions take precedence; Lab's `AGENTS.md` adds what differs there. Talk to the user in Dutch; write code, docs and commits in English.

## Rules

- **One issue, one pull request**, through the [workflow](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow) (`feature` skill; `worker` in a sprint). Split it only where a reviewer could not take it in, a part must merge alone, or two workers would wait on each other. The pull request is the record; a plan only for a design choice; load-bearing decisions settled with the user first.
- **Seen before built:** a new screen, panel, menu or way of operating starts as two or three sketches the user chooses from in a form; a small change to what exists goes on without.
- **Git** ([detail](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git)): branch `<type>/<topic>`, never commit to `main`; small commits `type(scope): summary`, explicit paths; never force-push, rebase pushed history, tag or change remotes; merge under the merge rule, with a merge commit; no merge on a red `main`; Kinetra before Lab.
- **Verify by impact** (`verify` skill): the lowest level that covers the change; report exact commands; never call a check passed that did not run.
- **Issues are the backlog** (`roadmap` skill): claim one with `now` at once; ideas and follow-ups become issues, never files. **A version keeps its size:** only the user adds an issue to a sprint.
- **Code** ([engineering rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#engineering-rules), [boundaries](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#architecture-boundaries)): warning-free, deterministic for a seed, no global mutable state; mechanisms in Kinetra, game rules in applications; math and physics headless; own code before a library.
- **Docs** ([detail](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#repository-documentation)): `///` contracts in headers; one place per concept, and every copy changes with it (`tools/check_copies.py`); captures only when the user asks; never edit the wiki. Explaining pages (guides, module READMEs, the agent guide) live on the `wiki` branch and reach the wiki through a pull request against it ([where a page lives](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation#where-a-page-lives-and-how-it-changes)).
- **Trace:** keep the commit trailers; *Sessions* ends a pull request's review notes; every GitHub post ends with the [effort line](https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-effort-line). No model names in commits, pull requests, code or docs.
- **Thin chats, rich records:** nobody reads a session's chat, so no recap; what matters goes in the issue, the pull request and the wiki.
- **Measure before you build** a tool, skill or rule for cost; run a measurement only where a decision needs its answer.
- **A rule arrives with its measurement and a moment to look again:** it names the number it rests on and the retro that checks it; a rule without either says it is a trial.
- **Lessons become checks:** a lesson a tool can check goes into the tool and leaves the prose.
- **Small mandatory reading:** this file and the skills a worker must read stay under the budget in `.agents/budget.txt`, which `tools/check_docs.py` enforces.

## Words

| Word | Means here | Not |
| --- | --- | --- |
| milestone | GitHub's milestone: a version, such as `v0.3.0` | A piece of a sprint: that is an *epic* |
| epic | A piece of a sprint that can be tried as a whole, with its epic issue | |
| version's video | A version's own video, in Lab's `tools/capture/releases/<version>/` | "Tour": the general tour video (gone, SMB-M87/Kinetra-Lab#1005) and the tour inside the application (removed 2026-12-16) |
| workstream | A manager, or a worker alone, with at most two worker sessions under it | Testers, reviewers and subagents do not count |

## Read for your task

Start from `docs/agent-map.md` (else `python3 tools/agent_map.py`). The pages below are on the wiki; read them from `git worktree add ../Kinetra-wiki origin/wiki`. Read a section by its heading, search before opening, cap every output.

| Task | Read |
| --- | --- |
| A rule's detail or reason | Its section of the [agent guide](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide) |
| Start, plan or hand over a change | `feature` skill; the [workflow](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow) section of your step |
| Work, manage or orchestrate in a sprint | `worker` or `orchestrate` skill ([skills](https://github.com/SMB-M87/Kinetra/wiki/Skills)) |
| Build or review a change | [Review checklist](.agents/skills/pr-review/checklist.md) |
| C++ or CMake | [Conventions](https://github.com/SMB-M87/Kinetra/wiki/Work-conventions) |
| Tests, verification levels | [Testing](https://github.com/SMB-M87/Kinetra/wiki/Tools-testing), `verify` skill, [impact table](tools/verify/impact.md) |
| Find out what a run did | [Troubleshooting as an agent](https://github.com/SMB-M87/Kinetra/wiki/Work-workbench) |
| `///` comments, a README, a diagram | [Documentation guide](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation) |
| A module, or where a capability lives | Its README, through the [documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home) |
| Dependencies, ownership, boundaries | [Architecture](https://github.com/SMB-M87/Kinetra/wiki/Engine-architecture) |
| Planned work, or an idea | Issues of both repositories (`roadmap` skill) |
| GitHub's parts, links across repositories, tracing | [GitHub in the process](https://github.com/SMB-M87/Kinetra/wiki/Work-github) |
| How agents and the user work together | [How agents work here](https://github.com/SMB-M87/Kinetra/wiki/Work-agents) |
| Why an earlier change was made | Its pull request, or its design page in the wiki |
