# The feature skill

You want something changed in Kinetra or Kinetra-Lab, and you want it done properly from start to finish. This skill takes a session through it: plan the tests, build, prove that it works, review the result, and hand it over. What remains is one pull request, whose description is the record. For a design choice that starts with a plan, and it links the sessions that worked on it ([trace](Work-usage-tracing)).

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-feature-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| An issue is ready | “Pak issue #\<n> op.” | One branch and pull request that closes the issue, with the author’s checks in its description. |
| An engine contract appears broken | “/feature Zoek uit waarom een mislukte Navigation::rebuild de vorige kaart wist.” | A test that reproduces the reported failure before the fix, followed by the verified fix. |
| A Lab feature needs engine support | “/feature Voeg de agent-inspector toe aan i4sim.” | A plan in the Kinetra pull request for the engine overlay and the Lab content, with linked pull requests in dependency order. |

## When not to use it

Use `roadmap` to save an idea for later. For an existing branch that only needs its checks run, use `verify`.

## How it works

1. The agent reads the issue, the review checklist, affected code and tests. For a design choice it writes the plan in a draft pull request and asks you about choices that affect the design or its contracts.
2. The author adds tests for uncovered scenarios and shows that the critical cases fail with the wrong behavior. It checks the final diff and verification claims, names in the description what a reader must learn, fixes findings and pushes once the local checks pass.
3. GitHub runs the required checks. The author merges under the [merge rule](Work-agent-guide#git). After the merge the author starts the [writer](Skill-writer), which brings the wiki pages up to date from the description. You can request an independent review or check the result after the merge.
4. In Kinetra-Lab, Kinetra’s `lab-pointer` workflow opens a separate pull request to move the submodule pointer to the Kinetra merge commit, and GitHub merges that update once its gate passes.

## Related skills

[Roadmap](Skill-roadmap) keeps the issues that supply agreed work. [Grilling](Skill-grilling) settles open choices; the plan in the pull request records them. [Verify](Skill-verify) checks the diff. [Writer](Skill-writer) updates the pages after the merge. [pr-review](Skill-pr-review) provides an independent review on request, and [pr-feedback](Skill-pr-feedback) handles feedback already posted on GitHub.
