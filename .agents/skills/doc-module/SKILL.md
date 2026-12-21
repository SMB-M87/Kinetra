---
name: doc-module
description: Write or deepen the documentation of one module in Kinetra or Kinetra-Lab, consisting of a module README following the template (purpose, concepts, diagrams, how it works, invariants, contracts, how to change it, tests); own source holds no comments. Use when the user asks to document or explain a module ("/doc-module labs/i4sim", "documenteer deze module"), or when the writer finds a module page that only lists files and links. The writer skill keeps pages current after each merge; this is the deep pass.
argument-hint: "<module directory>"
---

# Document a module

Produces documentation that gives insight, following the [documentation guide](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation). Every claim must be true for the current code.

In both repositories, a module README is a wiki page (`https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation` is the page `Simulation`) on the `wiki` branch: write it in a worktree of that branch (`git worktree add ../<repository>-wiki origin/wiki`) and change it by a pull request against `wiki` ([where a page lives](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation#where-a-page-lives-and-how-it-changes)).

## 1. Read before writing

1. Read the existing module README and its sub-READMEs, the architecture and contract pages that mention the module; design pages in the wiki only when one is linked.
2. Read **all** headers of the module and the main `.cpp` files. For a large file (over ~500 lines), read it in sections. Build a list of public types and functions and what they do.
3. Read the tests: they show the intended behavior and which edge cases matter.
4. Write down questions you cannot answer from the code, such as *why* a constant has its value. Ask the user in one form at the end of step 1, or record them as open points; never invent a reason.

## 2. Contracts

Own source holds no comments (`tools/check_comments.py`, SMB-M87/Kinetra#438): the code explains itself, the wiki explains the rest. So the contract of every public type, function, non-trivial data member and unclear enum goes into the README's *Invariants and contracts*: purpose, units and coordinate space, ownership and lifetime, preconditions, invariants and behavior on invalid input. Take the raw material from `raw/comments/<source path>.md` on the `wiki` branch where it exists, and delete that file once its content is in the page.

- Do not change code. If the code contradicts a sensible contract, note it as an open point (possible bug) instead of documenting the bug as the intent.
- Where a name or a small type could carry a unit, an ownership rule or a precondition, propose the rename as an issue (`roadmap` skill); it is a code change of its own.
- The *why* of a non-obvious algorithm, invariant or tuning constant goes into *How it works*.

## 3. Module README

Fill in the [template](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation#module-readme-template):

- **Concepts:** domain terms with units, the vocabulary a newcomer needs to read the code.
- **Structure:** a diagram of the real types, files or targets, plus a file table.
- **How it works:** the main loop or data flow (sequence or state diagram) and each key algorithm with its reasoning and trade-offs. This is the most important section; it is where the user learns the code.
- **Invariants and contracts:** what must always hold.
- **Changing this module:** two or three recipes for likely changes, plus pitfalls.
- **Tests:** coverage and gaps, plus the commands.
- **Open points:** questions from step 1, suspected bugs, missing tests.
- **Explain cards:** a module that has them keeps them in a cards file of blocks only (Kinetra: `tools/cards/<module>.md`; an application: its own), one `##` section per part of the screen ([card blocks](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation#card-blocks)), linked from "What you see" or "On screen"; the README itself holds no card blocks.

Fold sub-READMEs that contain only navigation into the module README, and remove them. Update every link that pointed to them; search with `grep -rn "<old path>" --include='*.md'`.

## 4. Check and commit

1. Check every path, type name, target name and test name you mention against the code (`grep`).
2. Make sure each Mermaid diagram matches the implementation and has a takeaway sentence.
3. Run the docs check (`verify` skill, Docs level); for a page on the `wiki` branch, `python3 -B <main checkout>/tools/check_docs.py --wiki .` in its worktree, until clean and without a `warning:` on your page (in Lab, [the writer's command](../writer/SKILL.md#3-check-open-merge)).
4. Commit as `docs(<module>): ...`; in Kinetra the page's commit goes in its pull request against `wiki`.
