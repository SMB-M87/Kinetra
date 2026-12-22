# The grilling skill

Sometimes several good answers would each lead to a different design. This skill asks you about them, in rounds of short forms, until nothing important is open. You get the decisions, the reasons for them, and a plan you can confirm before anything is built.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-grilling-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| The scope of 3D support is open | “/grilling Willen we in Kinetra alleen 3D tekenen of ook in 3D simuleren?” | A round on scope before questions about the renderer and simulation interfaces that depend on it. |
| Engine and application ownership is unclear | “/grilling Wie kiest de agent voor de inspector in i4sim?” | The existing overlay boundary as evidence and a recorded choice about who owns selection. |
| A blueprint format change has compatibility costs | “/grilling Hoe moeten bestaande i4sim-blueprints met de nieuwe velden omgaan?” | Options with migration consequences and the agreed compatibility requirement in the design. |

## When not to use it

Use a repository lookup for a factual question such as which target owns the launcher. Use `roadmap` to collect an idea that only needs a place in the backlog.

## How it works

1. The agent checks the repository first and lists the assumptions it could resolve, with sources you can correct.
2. Each form asks about decisions whose prerequisites are settled. It explains the cost of each option and uses your answers to choose the next round. Reversible details get recommendations.
3. The agreed choices go into the plan in the pull request description, kept in a scratch plan until the pull request exists; choices about the backlog go into their issue, with the date. You confirm the shared understanding before implementation.

## Related skills

[Feature](Skill-feature) uses this skill during design. [Roadmap](Skill-roadmap) can call it to shape an idea and can hold deferred work as issues. A decision that sets a lasting rule also goes into the architecture, the conventions or a contract page.
