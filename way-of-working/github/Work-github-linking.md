# Linking issues across repositories, and templates

The engine and the games are in two repositories, and much of the work touches both. If each side opened its own issue, the two would soon say different things. A few rules make sure that whoever finds one piece can find the rest. This page holds them, together with the forms that help people write a good issue.

## Table of contents

- [Linking across the two repositories](#linking-across-the-two-repositories)
- [Searching both](#searching-both)
- [Templates and community files](#templates-and-community-files)
- [Open points](#open-points)

[Where what lives](Work-github) · [Documentation index](Home)

## Linking across the two repositories

**One topic, one thread,** in the repository that has most of the work. The other repository gets a link and not a copy. Say a new camera needs a change in the engine and a small one in each game. The issue is in Kinetra. It has the label `with-lab` and a section *Lab's part*. The other way around it is `with-kinetra` and *Kinetra's part*.

**Write references in full:** `SMB-M87/Kinetra#<n>` or `SMB-M87/Kinetra-Lab#<n>`. A bare number means something else in the other repository. Refer to a discussion by its address, so a reader sees that it is not an issue.

**Link both ways:**

- An issue that came from a discussion links it, and the discussion gets a reply with the issue.
- A pull request closes its issue with `Closes #<n>`, or from Lab with `Closes SMB-M87/Kinetra#<n>`.
- An issue for something found along the way links the pull request that found it.
- A Lab pull request that uses a branch of Kinetra links Kinetra's pull request ([changes in both](Work-workflow-lab#changes-across-kinetra-and-lab)).

## Searching both

One search covers the issues and pull requests of both repositories. GitHub asks you to say which of the two you want, `is:issue` or `is:pull-request`:

```sh
gh api -X GET search/issues -f q='repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <words>'
```

Discussions are listed per repository, so look in both.

## Templates and community files

Someone who opens an issue in the browser gets a form that asks the right questions and sets the labels:

- ***Idea*, *Bug* and *Work item*** are for anyone.
- ***Worker task*** is the shape of an issue that an agent can take up from a [brief of one line](Skill-orchestrate-brief-template#the-brief).
- A blank issue is allowed too.

They are in `.github/ISSUE_TEMPLATE/`. Agents do not use them; they open issues with the [roadmap](Skill-roadmap) skill, which sets the same labels.

A pull request opened in the browser starts from `.github/pull_request_template.md`. That is a copy of the [description's template](Work-workflow-description#the-template), and the two change together.

GitHub also shows two files next to the forms: `CONTRIBUTING.md`, which points a newcomer to [making a first change](Work#your-first-change), and the [security policy](SECURITY), which says how to report a vulnerability without making it public.

Kinetra-Lab has a copy of each of these. Change them together.

## Open points

- The issue forms do not point to the *Q&A* category of the discussions yet.
- How far agents may answer other people in a discussion by themselves is not settled. So far they post the review of a release and the reply that links an issue; every other answer is the user's.
