---
name: feature
description: Run a change in Kinetra or Kinetra-Lab through the full development cycle (understand, a plan in the pull request for a design choice, decisions, test plan, implementation, verification, review, documentation, commits, push and pull request, hand-over). Use when starting any code or documentation change that will be committed, or when the user says /feature, "nieuwe feature", "pak dit op", "fix deze bug".
argument-hint: "<topic, issue or problem description>"
---

# Feature: the full development cycle

This skill carries out the [workflow](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow); read the section of a step when you reach it. Talk to the user in Dutch; write code, docs and commits in English.

## 1. Understand

1. Determine the repositories involved: Kinetra, Lab or both.
2. In each: `git status --short` and `git branch --show-current`. Leave unrelated changes alone; ask before continuing on a branch that is not `main` and not obviously this topic's.
3. **Claim the issue before anything else** ([claiming an issue](https://github.com/SMB-M87/Kinetra/wiki/Work-github#claiming-an-issue)). If it is labeled `now`, another session has it: take the next one, or ask the user. Otherwise label it `now` and take `next` or `later` off (`gh api -X POST repos/<owner>/<repo>/issues/<n>/labels -f 'labels[]=now'`, `gh api -X DELETE repos/<owner>/<repo>/issues/<n>/labels/next`), then start the board's sync so it shows in *Now* at once: `gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'`.
4. Read the issue, if there is one, and search the issues of both repositories for the topic (`gh api -X GET search/issues -f q='repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <key words>'`). Read the routing table rows this task needs, the module README, the code and tests involved, and the [review checklist](../pr-review/checklist.md).

## 2. Branch, plan and decisions

1. Branch from up-to-date `main` (`git switch -c <type>/<topic>`), or from the branch below in a [stack](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#stacked-pull-requests): one issue is one pull request, and a stack only where [the Git rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git) allow one.
2. **Design choice?** A new mechanism or public API, a boundary between modules or repositories, a data format, or a choice between real alternatives. Then write *Problem*, *Decisions* and *Test plan* ([template](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-pull-request-description)) in the session scratchpad, push the branch with its first commit and open a **draft** pull request with that plan, so it can be read before the code. Otherwise keep a short test plan in the scratchpad.
3. **Seen before built:** a new screen, panel, menu or way of operating waits for the user's choice among sketches ([orchestrate, step 2](../orchestrate/SKILL.md#2-decide-or-ask)).
4. List the open decisions. One load-bearing decision: ask it in a form; several: the `grilling` skill. Record the outcomes in the plan's *Decisions*. A decision that sets a rule for later changes also goes into the architecture, the conventions or a contract page.

## 3. Implement and verify

- Before coding, map each goal to the scenarios it affects and the check that proves each ([rules for tests](https://github.com/SMB-M87/Kinetra/wiki/Tools-testing#rules-for-tests)); a bug fix starts with a failing test.
- Work in small commits: `git add <explicit paths>`, `git commit -m "type(scope): summary"`; refactoring and behavior change separate. Write no comments (`tools/check_comments.py`): names and types carry the code, its wiki page the why.
- An unrelated bug becomes an issue (`roadmap` skill), not part of this change.
- Run the `verify` skill on the whole branch diff; a branch with code changes ends at **Full**: the affected suites locally, then the pull request's gate. Each goal needs a check as wide as its wording, and no more.
- Measure only where a decision needs the answer, and report it in a line or a short table. GIFs, screenshots and captures only when the user asks.

## 4. Review and document

- Review your own final diff against the pull request base by the [workflow's review](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#review) and the review checklist. Fix findings and rerun the affected checks.
- Name in *What and why* what a reader must learn: after the merge the [writer](../writer/SKILL.md) brings the pages up to date from it (SMB-M87/Kinetra#439). Outside a sprint, start the writer yourself.
- Complete the description, short: *What and why* with `Closes #<n>`, *Release video* only for a change a viewer can see (else leave it out), *Verification*, *Review notes* ending with *Sessions*, the link to this session ([trace](https://github.com/SMB-M87/Kinetra/wiki/Work-github#tracing-the-work-of-agents)). Follow-ups someone intends to act on become issues.
- Run the docs check, and check the description: `python3 tools/check_record.py --body <file> --range origin/main..HEAD` (in Lab `external/Kinetra/tools/check_record.py`); the `Record` check on GitHub runs the same.

## 5. Push, pull request, merge

1. `git status --short` shows no stray files; `git log --oneline main..HEAD` holds only this change.
2. Push each branch, Kinetra before Lab (`git push -u origin <branch>`; HTTPS fallback: the agent guide's Git rules).
3. Open the pull request, or update the draft and mark it ready: `gh api repos/<owner>/<repo>/pulls -f title=... -f head=<branch> -f base=<main or branch below> -F body=@<file>`. A Lab pull request with a pointer change links the Kinetra one, which merges first.
4. Follow the checks of the current head; fix failures in this session. Process actual review feedback with `pr-feedback`.
5. Merge under the merge rule, with a merge commit. After the merge, `wiki-history` copies the description to the wiki and `lab-pointer` moves Lab's pointer; check that they ran, and start the writer.

## 6. Hand over (in Dutch)

A few lines: what changed and why, the pull-request links, the verification and anything not run, remaining risks and the issues added or closed, the merge order and the merge state.
