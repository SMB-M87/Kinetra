# Scripts for alerts, branches and discussions

An agent in the cloud may do a lot on GitHub, but not everything. It cannot read the security alerts, delete a branch or write in a discussion. For each of these there is a small script that a workflow runs with its own rights. The agent then reads the result, or asks for it.

## Table of contents

- [Alerts become issues](#alerts-become-issues)
- [Empty branches are removed](#empty-branches-are-removed)
- [Posting in a discussion](#posting-in-a-discussion)
- [A discussion for each release](#a-discussion-for-each-release)

[Tools](Tools) · [Documentation index](Home)

## Alerts become issues

GitHub's scanner reads the code for security faults and keeps its findings on a page that a session cannot open. [alert_mirror.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/alert_mirror.py) copies each open alert of `main` into an issue. What a session does with such an issue is on [code scanning](Work-github-security#code-scanning); here is how the script behaves.

- **One alert, one issue.** A hidden marker in the issue holds the alert's number and a *fingerprint*: a short hash of the rule, file, line, severity and message. The script searches all issues with `area:ci` for it, closed ones too. A second run on the same alerts writes nothing.
- **Your changes stay.** Labels (`area:ci`, `next`) and the milestone, the lowest open version, are set only when the issue is made. The text is written again only when the fingerprint changes, so put notes in a comment.
- **Closing and reopening.** When the alert is fixed, dismissed or gone, the script comments and closes the issue. An issue that someone closed while its alert is still open is opened again.
- **It never dismisses an alert.** That is the user's decision.

`--exclude` leaves out folders with code that is not ours to fix: `third_party/`, and in Lab also `external/Kinetra/`. The log names what was left out. The daily run catches what the run after each scan missed.

```sh
GH_TOKEN=<token that may read security events> python3 tools/alert_mirror.py --repo SMB-M87/Kinetra --dry-run
```

## Empty branches are removed

A branch disappears when its pull request merges. A branch that a session pushed and then never used stays forever. [prune_branches.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/prune_branches.py) removes those, once a week. It deletes a branch only when all of this is true:

- it is not the default branch, and not protected;
- no open pull request comes from it, and none is built on top of it;
- it has no commit that the default branch lacks;
- its newest commit is more than seven days old (`--min-age-days`).

**A branch with work of its own is never deleted**, however old. That is up to the user.

One case may surprise you. GitHub knows the age of a commit, not of a branch. If you make a branch today from a `main` that has not moved for a week, it already counts as old. A first commit of your own, or an open pull request, protects it.

```sh
GH_TOKEN=<token> python3 -B tools/prune_branches.py --repo SMB-M87/Kinetra --dry-run
```

A session may do this dry run with its own token, to see the list. The log has a line for every branch with the reason it stays or goes. A run you start by hand in Actions is a dry run unless you say otherwise.

## Posting in a discussion

GitHub accepts a discussion post only through an interface that a session cannot reach. So the session starts the workflow [discussion](Work-automation#discussion-posts-for-a-session), which runs [discussion.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/discussion.py). It can do three things for a session:

- `categories` lists the categories, which a session cannot read either;
- `open` starts a discussion in a category;
- `comment` replies in one, given by its number or by the tag of the release it belongs to. `--reply-to` answers one particular comment.

```sh
gh api -X POST repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/dispatches \
  -f ref=main -f 'inputs[action]=comment' -f 'inputs[target]=v0.2.0' -F 'inputs[text]=@review.md'
gh api 'repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/runs?per_page=1' --jq '.workflow_runs[0].html_url'
```

The post appears under the name `github-actions[bot]`, never under a person's name. It ends with a link to the run, and the run says who started it, so every post can be traced. End your text with the [effort line](Work-usage-tracing#the-effort-line), as in any other post. The text reaches GitHub as plain data and is never run as code.

Both repositories have this workflow. Keep the two the same, apart from where they take the script from.

## A discussion for each release

Lab's release workflow uses a fourth action, `announce`. It lets GitHub open a discussion with the text of the release and link the two. Three details:

- **A text that is too long.** Above 60,000 characters the discussion gets the version's short text with a link to the release, and the release gets a link back.
- **A release that has a discussion already** keeps it. If its title or text changed after the discussion was made, the discussion is brought up to date.
- **It never stops a release.** Whatever goes wrong here is a warning.
