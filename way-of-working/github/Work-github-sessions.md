# What a cloud session reaches on GitHub

An agent's session runs on a computer in the cloud and talks to GitHub with limited rights. Some doors are open, some are locked, and some look open until you try. Knowing which is which saves a lot of attempts. This page lists what was tried, and who opens the locked doors.

## Table of contents

- [Three kinds of doors](#three-kinds-of-doors)
- [What a session can do](#what-a-session-can-do)
- [What it cannot do](#what-it-cannot-do)
- [Who does the rest](#who-does-the-rest)

[Where what lives](Work-github) · [Documentation index](Home)

## Three kinds of doors

GitHub has two interfaces for programs. The older one, REST, has an address for each thing. The newer one, GraphQL, takes a query, and a few things exist only there: a Projects board, and writing in a discussion. A session may use REST for its own repositories, and GraphQL not at all.

```mermaid
flowchart LR
    S[A cloud session] -->|"REST: read and write"| W["Issues, labels, milestones,<br/>pull requests, its own branch"]
    S -->|"REST: read only"| R["Discussions, releases,<br/>Actions runs, alerts of Dependabot"]
    S -->|"workflow_dispatch"| A["A workflow with<br/>its own token"]
    A -->|GraphQL| B["The board, opening<br/>a discussion"]
    S -.->|refused| U["Settings, releases,<br/>other repositories"]
    U -->|"asks"| US[The user]
```

*Takeaway:* a session reaches its own repositories and nothing else. A workflow does one named thing that a session cannot, and the rest is the user's.

These lists were measured on 6 December 2026. GitHub changes, so try again before you build something on one line of them.

## What a session can do

- **Read and write:** issues, comments, labels, milestones and sub-issues; pull requests, reviews and the threads in them; its own branch.
- **Read:** discussions; releases and tags; the runs of Actions with their logs and files; the rules of a repository; Dependabot's alerts and security advisories; visitor numbers and stars; which issue waits for which.
- **Start** a workflow that allows it (`workflow_dispatch`), with its inputs. It starts within seconds.

## What it cannot do

- **GraphQL,** and with it the board and writing in a discussion. For opening a discussion or reading its categories REST has no address at all and answers 404.
- **Anything outside its repositories.**
- **Create, edit or delete a release.**
- **Change settings:** the description, topics, Pages, secrets, variables, environments, webhooks, collaborators.
- **Read the alerts of code scanning,** which answer 403.
- **Delete a branch.**

## Who does the rest

**A workflow,** when the same thing is needed again and again. `project-sync` writes the board, `discussion` posts in a discussion, `alert-mirror` turns alerts into issues, `prune-branches` removes a branch that was never used, once its last commit is more than seven days old. Each does one named thing. It takes its input as text and never as code, and its log says who started it and what it did. They are on [the automation](Work-automation).

A workflow is not a general way around a refusal. Releases, settings and other repositories remain the user's.

**The user,** for settings, and for the tag of a version. Ask for it in an issue that is assigned to the user and says exactly what is needed.
