# The release-review skill

An agent that did not build a version tries its release as a newcomer would, files each bug it finds as an issue, and posts a review in a fixed form in the release's discussion. Later sessions turn that review into work.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-release-review-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A version was released | "/release-review v0.2.0" | A review in the release's discussion, an issue per bug, and the verdict in the chat |
| A preview of the version in the making was tagged | "/release-review v0.2.3" | The same review in the preview's own discussion, first on what changed since the previous preview |
| The version's video in the draft *Video vX.Y.Z* waits for the tag | "/release-review draft" | The review in the chat, with the newcomer test's gaps, before the user sets the tag; nothing is posted |
| A version is shaped | `roadmap` reads the last review | Ideas from it become `idea` issues that link the review |

## When not to use it

- To review a pull request: `pr-review`.
- In the session that built the version: the review is worth most from a session that meets the release as a newcomer does.
- To measure: a review checks what the release's text promises, and is no benchmark.

## How it works

```mermaid
flowchart LR
    R[Release: text, video, tag] --> T[Build the tag on Linux and try each promise]
    R --> V[Frames of the video]
    R --> Q[The newcomer test: fixed questions about Evo]
    Q --> W
    T --> W[Review in a fixed form]
    V --> W
    W --> B[An issue per bug]
    W --> P[discussion workflow: a comment in the release's discussion]
    P --> N[roadmap reads it when the next version is shaped]
```

*Takeaway:* the review is the bridge from a release to the next version's work: bugs are issues at once, and ideas wait for the shaping of the next version.

- It reads the release's text first and the pull requests only to point a bug at its code.
- Its newcomer test answers Lab's fixed questions about Evo (`docs/releases/newcomer-test.md`) from the release's text, the explain cards and the READMEs alone. Each unanswered question is a gap, which the orchestrator has closed or filed and named in the version's text before the tag.
- A cloud session runs Linux without a screen, so it builds the tag, looks through `kinetra_capture`'s screenshots and clips, and reads the video as frames. Under *Not checked* it names what it could not see: the Windows zip, sound, and how the controls feel.
- It posts as `github-actions[bot]` through the `discussion` workflow, and its first line says that an agent wrote it, so nobody takes it for a user's opinion.
- It never tags, never edits a release, and posts once per version or preview. The mode for the draft video was called `preview` until previews became tags; it is now `draft`.

## Related skills

- `roadmap` reads the last review when the next version is shaped, and makes `idea` issues of the ideas it would plan.
- `pr-review` is the same independence for a pull request.
