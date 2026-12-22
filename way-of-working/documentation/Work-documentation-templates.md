# Templates for documentation pages

When every page about a module has the same order, you find the answer to "what must never happen here?" in the same place each time. These templates give that order. Use the sections that have something to say and leave out the rest.

## Table of contents

- [Every page](#every-page)
- [A page about a module](#a-page-about-a-module)
- [A page about a skill](#a-page-about-a-skill)

[Documentation guide](Work-documentation) · [Documentation index](Home)

## Every page

````markdown
# Title

Two to four plain sentences: what this is about and why you would read it.

## Table of contents

- [First section](#first-section)
- [Second section](#second-section)

[Parent page](Parent-page) · [Documentation index](Home)

Subpages: [A topic](Parent-page-topic)
````

- The table of contents is written out, because GitHub does not make one from `[TOC]`. A page with fewer than three sections needs none.
- The line with links comes right below it. Name each page once, and leave out the page itself. An overview adds the line with its subpages.
- There is no section "Navigation" and no list of links at the end.

What the text itself should look like is in [the shape of a page](Work-documentation-writing#the-shape-of-a-page).

## A page about a module

````markdown
# <Module name>

<What this module is for and who uses it, without a code name.>

## Table of contents

## Purpose and scope
The problem it solves. What it deliberately does not do, and where that lives instead.

## Concepts
The words you need, with units and coordinate spaces.

## Structure
A diagram of the parts, with one sentence on what it shows, and what each file is for.

## How it works
What flows where and in which order, with a diagram. The important algorithms,
why they were chosen and what the alternatives cost.

## Invariants and contracts
What must always hold: ownership, units, determinism, order, invalid input.

## Changing this module
Recipes such as "to add X, change Y and Z, and test with W". Known pitfalls.

## Tests
What is covered, what is not, and the commands.

## Open points
Known gaps and questions.
````

A page that only lists files and links is not finished. When the page gets too long, *How it works* is usually what moves to subpages, one per topic.

A module with [explain cards](Work-documentation-cards) keeps them in a file of their own and links it from the section about the screen.

## A page about a skill

A skill is a procedure for an agent, and it has two readers. The agent reads `SKILL.md`, the steps, in `.agents/skills/<skill>/` on `main`. A person reads a page in this wiki that tells what the skill is good for. The page does not repeat the steps, because then there would be two versions of them. [Skills](Skills) lists every skill with one line.

````markdown
# <skill>

<What the skill does, and what you have when it finishes.>

## Table of contents

## Use cases
Three to five real situations, each with the words that start the skill
and what you get back: files, commits, questions.

## When not to use it
Situations that look like it but belong to another skill, or need none.

## How it works
The main steps as a short list or a flowchart: what it reads, what it changes,
what it asks the user, and what it never does, such as merging.

## Related skills
Which skills it calls, and which call it.
````

A change to a skill changes its page and its line in the overview too.
