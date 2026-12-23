---
name: release-review
description: Review a released version of Kinetra-Lab as a newcomer would, after trying it, and post the review in the release's discussion in a fixed form that later sessions turn into work. File each bug found as an issue. Use when the user asks for it ("/release-review v0.2.0", "review de release", "probeer de release uit") or to review the draft release's video before the user sets the tag.
argument-hint: "<version or preview tag, such as v0.2.0 or v0.2.3> | draft"
---

# Release review: an agent tries a version as a newcomer would

A version, or a preview, is reviewed once, by a session that did not build it: it has the release and nothing of the sessions that made it, so it meets the release as a newcomer does (SMB-M87/Kinetra-Lab#594). The review is input for other agents: bugs to fix now, ideas to work out when the next version is shaped. Talk to the user in Dutch; the review, the issues and the commands are in English.

## 1. Know what was released

- **A preview tag** (`v0.2.x` while `v0.3.0` is made, [the release model](../orchestrate/SKILL.md#8-previews-and-the-release)) is reviewed like a version: in its own discussion. Its text lists what changed since the previous preview; review those changes first, then what a newcomer meets. The user's roast lands in the same discussion; leave it to the orchestrator.
- `draft` reviews the version's draft release *Video vX.Y.Z* (its version's video and shorts, seen only by people with push access) and the text on `main`, before the user sets the tag. The review then goes to the user in the chat and is not posted; the review of the version itself follows its release.
- For a tag: `gh api repos/SMB-M87/Kinetra-Lab/releases/tags/<tag>` gives the text, the files and `discussion_url`. Read the text whole: it is what the release promises. Note the tagged commit (`gh api repos/SMB-M87/Kinetra-Lab/commits/<tag> --jq .sha`) and the Kinetra commit it records (`git ls-tree <tag> external/Kinetra`).
- Do not read the pull requests or the sessions behind the version before step 4. The review is of what a newcomer gets.

## 2. Try it, in a newcomer's order

A cloud session runs Linux without a screen; the release's download is a Windows zip. So:

1. Check out the tag with its submodule and build it on Linux: `cmake --preset graphics` and `cmake --build --preset graphics --target kinetra kinetra_capture` (the applications the text names too, such as `kinetra_evo`).
2. Start each thing in the order the text names it, from the launcher on, with SDL's offscreen driver and software OpenGL (`SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1`). Look at it through screenshots and short clips of `kinetra_capture` (Lab's `tools/capture/README.md`), and run what the text says to run without a window, such as a census.
3. For each promise of the text: is it there within a minute of starting, which is the measure of a version (SMB-M87/Kinetra-Lab#573)? Does it look and behave as the text says?
4. Download the video (`kinetra-lab-video.mp4`) from the version's draft release *Video vX.Y.Z*, not from the public release, which holds only the zip and the text from v0.3.0 on, and look at frames of it (`ffmpeg -i kinetra-lab-video.mp4 -vf fps=1/10 frame-%03d.png`), at least one per chapter of the transcript (`kinetra-lab-video-transcript.json`). Check that what the voice says matches the picture and the text.
5. Write down what you did as you go: the review's *What I tried* is that list.

Measure nothing the text does not claim; a review is not a benchmark.

### The newcomer test

Before every version's tag (`draft`) and for every version (`vX.Y.0`), answer Lab's fixed questions about Evo, in `docs/releases/newcomer-test.md` (SMB-M87/Kinetra-Lab#790). They ask what a viewer sees and what a developer needs, and they are the same for every version, so a gap in the documentation shows however much else changed.

- **Answer from three sources only:** the release's text (for `draft`, `docs/releases/<version>.md` on `main`), the explain cards (the cards pages `labs/<lab>/docs/cards.md`, which Evo shows in explain mode, or the game itself), and the READMEs a newcomer reaches by links from Lab's root `README.md`. No code, no issue, no pull request, no session.
- **Answer each question in a line or two**, with the place where the answer stood. Check an answer about the screen against what you saw in step 2.
- **A gap** is a question without an answer in those sources, or with an answer that the game contradicts. Name it as **G1**, **G2** and on, with the question's number; a gap is no bug, so it gets no issue here.

## 3. Write the review

Fixed headings, so a later session finds each part. Keep it short: a bug or an idea is one entry, not a paragraph.

```markdown
## Review of <tag> by an agent

An agent wrote this after trying the release: tag <tag> at <commit>, Kinetra <commit>, built on Linux from the tag, <date>, session <link>. It is not a person's opinion.

### In one sentence
<the verdict>

### What I tried
1. <step>

### What works
- <what a newcomer gets right away>

### Bugs
- **B1** <what happened>. Steps: <how to see it again>. Expected: <what>. Sure: <high | medium | low>. Issue: <link>

### Rough edges
- <no bug: an unclear sentence, a moment that confuses>

### Ideas
- **I1** <one line>, because <why>

### Newcomer test
- **G1** Question <number>: <what was missing or wrong>, looked for in <where>
- <or "Every question was answered.">

### The text and the video against the release
- <where a promise and the release differ, or "They agree.">

### Not checked
- The Windows zip itself, sound, and how the controls feel. <anything else not seen or not tried>

Effort: <this session's numbers, by the effort line's rules>
<!-- kinetra-usage {…} -->
```

Leave a heading with "None." rather than dropping it. The [effort line](https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-effort-line) says where its numbers come from. Write no `---` and no footer: the posting tool adds its own.

## 4. File the bugs

Each bug is a fact, so it becomes an issue at once, with the `roadmap` skill's rules: label `bug` and an area label, the steps from the review, and a link to the review once it is posted (edit the issue after step 5). Search both repositories first (`gh api -X GET search/issues -f q='repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <words>'`): a known bug gets a comment with the link instead. Now read the version's pull requests where a bug needs it, to point the issue at the code. Rough edges and ideas stay in the review; `roadmap` reads them when the next version is shaped.

## 5. Post it

Through the `discussion` workflow, which finds the release's discussion by its tag ([discussion.py](https://github.com/SMB-M87/Kinetra/wiki/Tools#discussionpy)):

```sh
gh api -X POST repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/dispatches \
  -f ref=main -f 'inputs[action]=comment' -f 'inputs[target]=<tag>' -F 'inputs[text]=@review.md'
gh api 'repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/runs?per_page=1' --jq '.workflow_runs[0] | .html_url, .status, .conclusion'
```

Read the run's log for the link of the comment. If the release has no discussion, the run fails with *links no discussion*: tell the user, and leave the review in the chat. Do not post twice; a correction is a reply to the review (`inputs[reply_to]`).

## 6. Hand over (in Dutch)

The verdict, the bugs with their issues, the newcomer test's gaps, the ideas in a line each, what was not checked, and the link of the review. For `draft`: the whole review, and whether you would advise the tag.
