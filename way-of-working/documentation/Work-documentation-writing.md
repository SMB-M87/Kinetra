# Writing a page that teaches

You understand something and want someone else to understand it too. The hard part is that you can no longer see what they do not know. This page gives the habits that help: start from the problem, show a picture, use one real example, and only then give the rule. They hold for pages, issues, skills, videos and an agent's answers.

## Table of contents

- [The shape of a page](#the-shape-of-a-page)
- [Tone](#tone)
- [Picture, table or prose](#picture-table-or-prose)
- [Which diagram](#which-diagram)
- [Diagrams the check holds](#diagrams-the-check-holds)
- [Screenshots](#screenshots)
- [Session answers](#session-answers)

[Documentation guide](Work-documentation) · [Documentation index](Home)

## The shape of a page

A page is for someone who can program and does not know this project. It has this shape:

- **Its title names the subject on its own,** [without help from the folder](Work-documentation-wiki#folders-groups-and-titles).
- **It opens with two to four plain sentences and no code name:** what is this about, which problem does it solve, what will you find here.
- **It is 500 to 1,500 words long.** A longer one becomes an overview that tells the whole story, with subpages named `<Parent>-<topic>`. A shorter one joins another page.
- **A paragraph stays under about 120 words.** The problem or an example comes first, then the idea, then the name it has in the code, and the exact rule last.
- **A table is only for rows that compare the same few things.** Bullets are for things of the same kind. An explanation is neither.
- **No issue or pull request numbers in the text.** A reader cannot do anything with them, and the history is in the design documents.
- **Every fact has one page that owns it.** Other pages link there.
- **When a section grows too long, write it again.** Do not add another sentence at the end: that is how a page becomes unreadable, one good addition at a time.

`check_docs.py` warns about a page that departs from this shape, with a list of the pages that already did, which may only get shorter.

The [templates](Work-documentation-templates) give the order of the parts: title, opening, table of contents, navigation line, sections.

## Tone

- **Short, and the why before the how.** A reader who knows the reason can often guess the rule.
- **Explain a new idea once,** with an example, and link to that place afterwards.
- **One concrete example is worth more than a general statement.** "An enemy with four arrows left" beats "an agent with limited resources".

## Picture, table or prose

```mermaid
flowchart TD
    Q{"What does the reader need?"} -->|"how something flows, decides,<br/>changes state or depends"| D["A diagram first,<br/>prose around it"]
    Q -->|"a value to look up:<br/>options, fields, numbers"| T[A table]
    Q -->|a new concept| E["One concrete example,<br/>then the rule"]
    D --> W[The why before the how]
    T --> W
    E --> W
```

*Takeaway:* a process is drawn, a value to look up goes in a table, and a new idea gets an example.

**Do not put a process in a table.** It hides the order and the way back. Look at a review as rows:

| Step | Who | Next |
| --- | --- | --- |
| Open the pull request | Author | Review |
| Review | Reviewer | Fix, or merge |
| Fix | Author | Review |
| Merge | Author | Done |

And the same as a picture:

```mermaid
flowchart LR
    O[Author opens the pull request] --> R[Review]
    R -->|findings| F[Author fixes in new commits]
    F --> R
    R -->|approved, checks green| M[Author merges]
```

*Takeaway:* the loop between review and fixing, which you had to work out from the table, is now the first thing you see.

A table is a short thing to look something up in, inside a page. When more than half of a page's lines are table rows, the check fails it: draw it, or split it. An old table that describes a process is changed when somebody works on its page anyway.

## Which diagram

Pages use Mermaid, which GitHub draws. Choose by the question:

| Question | Diagram |
| --- | --- |
| What depends on what? How is something decided? | `flowchart` |
| Who calls whom, in which order? | `sequenceDiagram` |
| Which states are there, and what leads from one to the next? | `stateDiagram-v2` |
| Which type owns or uses which? | `classDiagram` (having one is not the same as inheriting from it) |

A diagram shows code that exists, or a process as it really runs. Write on the arrows what they mean. Say in one sentence next to it what the reader should take from it. Do not draw a trivial function, or one diagram per class. For the big picture, link to the [architecture](Engine-architecture).

## Diagrams the check holds

`check_docs.py` reads every diagram on a wiki page, and fails one that GitHub would not draw or a reader could not take in:

- **Only the four kinds above.**
- **At most 12 boxes,** or 8 participants in a sequence. That fits on one screen. A larger one answers two questions, so split it.
- **No loose box.** Every box in a flowchart has an arrow.
- **Quotes around a label** with brackets, slashes or `<br/>`: `A["one<br/>two"]`. GitHub breaks on it otherwise.

The check does not know all of Mermaid. It skips styling, and it cannot see that a diagram is ugly. So look at the page on GitHub after a large change. A fault older than the check is on a [list that only shrinks](Tools-check-docs#what-it-checks-on-the-wiki-branch).

## Screenshots

When a reader has to recognise something on the screen, such as a panel or a menu, a picture of it is the fastest. Make it with Lab's [capture tool](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-capture) from a named seed, so the next person can make the same one again. Commit it on the `wiki` branch, beside its page. Give it a sentence that says what to look at, because without that it is decoration.

Pictures are made again only [when the user asks](Work-agent-guide#repository-documentation).

## Session answers

An agent's answer in a chat follows the same habits: short, the why included, one idea explained when it is new. A chat shows Mermaid as code, so draw with text there:

```text
issue --claim--> worker --PR--> review --green CI--> merge
                   ^                |
                   +---- fixes -----+
```

A video is written for the ear: a listener cannot go back a line. Lab's guide to [writing a script for the ear](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-capture-script) has the rules, from the first sentence to the silences.

Questions to the user go through the form tool (`AskUserQuestion` in Claude Code, `request_user_input` in Codex), never as a sentence in the text.
