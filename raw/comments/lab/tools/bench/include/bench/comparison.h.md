# Comments of tools/bench/include/bench/comparison.h

Raw material, not published: the comments removed from `tools/bench/include/bench/comparison.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The paired comparison of kinetra_bench, whatever the lab: candidates against a baseline on the
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 3

````cpp
// same scenarios and seeds, each metric's differences with a bootstrap interval, effect sizes and
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 4

````cpp
// the worst seed, and the verdict of the lab's objective, an ordered list of tiers. The
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 5

````cpp
// statistics are Kinetra's (kinetra/experiment/statistics.h); this file pairs the runs, orients
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 6

````cpp
// the intervals by each metric's direction, applies the margins and writes comparison.csv and
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 7

````cpp
// report.md.
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 8

````cpp
//
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 9

````cpp
// A comparison is either of two variants within one output (`run` with a `baseline` in the
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 10

````cpp
// experiment) or of one variant across two outputs of the same experiment (`compare`, a
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 11

````cpp
// baseline build against a candidate build).
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 23

````cpp
/// Which way a metric improves.
````

Before: `enum class Direction { lower_is_better, higher_is_better };`

## Line 26

````cpp
/// How the differences of a metric are pooled over scenarios whose values differ by orders of
````

Before: `enum class Pooling {`

## Line 27

````cpp
/// magnitude.
````

Before: `enum class Pooling {`

## Line 29

````cpp
/// The stratified mean of `log(candidate / baseline)`, as a relative change: for rates that
````

Before: `log_ratio,`

## Line 30

````cpp
/// are positive in every run, such as products per hour. A metric with a value that is not
````

Before: `log_ratio,`

## Line 31

````cpp
/// positive in some run falls back to `difference` for that comparison.
````

Before: `log_ratio,`

## Line 33

````cpp
/// The stratified mean of `candidate - baseline`, every scenario weighing the same: for
````

Before: `difference,`

## Line 34

````cpp
/// counts that can be zero.
````

Before: `difference,`

## Line 36

````cpp
/// The stratified mean of `log(candidate / baseline)` over the scenarios where the metric
````

Before: `log_ratio_where_defined,`

## Line 37

````cpp
/// occurs, each weighing the same: for a rate that some scenarios lack, such as Demo's legs
````

Before: `log_ratio_where_defined,`

## Line 38

````cpp
/// per minute, zero in Terrain, which commands no legs. A scenario in which a pair has the
````

Before: `log_ratio_where_defined,`

## Line 39

````cpp
/// metric zero on both sides leaves the pooled row. A pair with it zero on one side only
````

Before: `log_ratio_where_defined,`

## Line 40

````cpp
/// adds the metric's `continuity` to both sides before its log ratio (Haldane's
````

Before: `log_ratio_where_defined,`

## Line 41

````cpp
/// correction), so that a total loss shows as a loss. Never falls back to `difference`, so
````

Before: `log_ratio_where_defined,`

## Line 42

````cpp
/// that a scenario with a large rate does not outweigh one with a small rate (settled with
````

Before: `log_ratio_where_defined,`

## Line 43

````cpp
/// the user on 2026-12-03).
````

Before: `log_ratio_where_defined,`

## Line 47

````cpp
/// A metric the comparison reads from every run.
````

Before: `struct Metric {`

## Line 49

````cpp
/// Its column name in comparison.csv, with its unit (`products_per_hour`).
````

Before: `std::string name;`

## Line 51

````cpp
/// What it measures, for a reader of report.md.
````

Before: `std::string label;`

## Line 55

````cpp
/// A count that should be zero in every run (contacts, cuts): the report gives how many runs
````

Before: `bool zero_goal{};`

## Line 56

````cpp
/// show one, or the rule-of-three bound when none does.
````

Before: `bool zero_goal{};`

## Line 58

````cpp
/// Pooled by log ratio where defined: what a pair with the metric zero on one side only adds
````

Before: `double continuity{};`

## Line 59

````cpp
/// to both of its sides before the log ratio, in the metric's units; positive. For Demo's
````

Before: `double continuity{};`

## Line 60

````cpp
/// legs per minute, half a leg per run.
````

Before: `double continuity{};`

## Line 64

````cpp
/// How a tier judges its interval.
````

Before: `enum class Rule {`

## Line 66

````cpp
/// Two-sided, by judge(): better, equivalent, worse or inconclusive within the margin.
````

Before: `equivalent,`

## Line 68

````cpp
/// One-sided, for a gate that asks only that the candidate is no worse, as i4sim's tier 1 in
````

Before: `not_worse,`

## Line 69

````cpp
/// a convergence check (settled with the user on 2026-12-04): it passes, `not_worse`, when
````

Before: `not_worse,`

## Line 70

````cpp
/// the upper end of the interval oriented so that positive is worse stays below the larger
````

Before: `not_worse,`

## Line 71

````cpp
/// of the tier's `floor` and its `margin` as a fraction of the baseline. A smaller value
````

Before: `not_worse,`

## Line 72

````cpp
/// never fails it. By judge_not_worse().
````

Before: `not_worse,`

## Line 74

````cpp
/// Absolute, for a gate that asks a bound of every run of the candidate, as Demo's guarantee
````

Before: `at_most,`

## Line 75

````cpp
/// gate asks zero contact episodes between agents in every run (#245): it passes,
````

Before: `at_most,`

## Line 76

````cpp
/// `within_limit`, when the metric is at most the tier's `limit` in every run of the
````

Before: `at_most,`

## Line 77

````cpp
/// candidate, and is `worse` otherwise, whatever the baseline and the interval say.
````

Before: `at_most,`

## Line 79

````cpp
/// One-sided toward a gain, for a gate that asks the candidate to improve, as #247's path
````

Before: `better,`

## Line 80

````cpp
/// columns ask turning per metre and peak curvature to fall by more than 10 %: it passes,
````

Before: `better,`

## Line 81

````cpp
/// `better`, only when judge() finds the tier better, its whole interval past the margin on
````

Before: `better,`

## Line 82

````cpp
/// the better side; it is `worse` when judge() finds it worse, and `not_better` otherwise.
````

Before: `better,`

## Line 86

````cpp
/// A tier of an objective: a metric and its margin.
````

Before: `struct Tier {`

## Line 88

````cpp
/// Index into Objective::metrics.
````

Before: `std::size_t metric{};`

## Line 90

````cpp
/// The margin as a fraction of the baseline (0.01 is 1 %): of the relative change for a
````

Before: `double margin{};`

## Line 91

````cpp
/// metric pooled by log ratio, of the stratified baseline mean for one pooled by difference.
````

Before: `double margin{};`

## Line 92

````cpp
/// Zero or more. Under Rule::not_worse, the relative part of the bound.
````

Before: `double margin{};`

## Line 95

````cpp
/// Under Rule::not_worse, the absolute part of the bound, in the metric's units per run
````

Before: `double floor{};`

## Line 96

````cpp
/// (i4sim's tier 1: 0.05 mover-seconds); zero or more, and zero under the other rules.
````

Before: `double floor{};`

## Line 98

````cpp
/// Under Rule::at_most, the largest value a run of the candidate may have, in the metric's
````

Before: `double limit{};`

## Line 99

````cpp
/// units per run; finite, and zero under the other rules. The margin is zero under it.
````

Before: `double limit{};`

## Line 103

````cpp
/// A lab's objective: its metrics, and the tiers that decide, most important first. The
````

Before: `struct Objective {`

## Line 104

````cpp
/// metrics that are no tier are descriptive.
````

Before: `struct Objective {`

## Line 108

````cpp
/// The gates, indices into `tiers` in the experiment's order: the tiers that decide, where
````

Before: `std::vector<std::size_t> gates;`

## Line 109

````cpp
/// the experiment asks for equivalence on each, as a metamorphic relation or a convergence
````

Before: `std::vector<std::size_t> gates;`

## Line 110

````cpp
/// check does. The other tiers are judged alike but only reported: a better or worse one is
````

Before: `std::vector<std::size_t> gates;`

## Line 111

````cpp
/// a finding, never the verdict. Empty: every tier decides in its order.
````

Before: `std::vector<std::size_t> gates;`

## Line 114

````cpp
/// Whether tier `t` is a gate.
````

Before: `bool gated(std::size_t t) const;`

## Line 118

````cpp
/// What one run gives the comparison.
````

Before: `struct RunValues {`

## Line 122

````cpp
/// One value per metric of the objective, in its order; each finite.
````

Before: `std::vector<double> values;`

## Line 124

````cpp
/// The command that repeats the run alone.
````

Before: `std::string replay;`

## Line 128

````cpp
/// One seed of one scenario, run by the baseline and by the candidate.
````

Before: `struct Pair {`

## Line 135

````cpp
/// A candidate against its baseline: their runs paired by scenario and seed.
````

Before: `struct Pairing {`

## Line 137

````cpp
/// Names for a reader: the variants, or a variant in two outputs.
````

Before: `std::string candidate, baseline;`

## Line 139

````cpp
/// The scenarios in the order of the runs, and the pairs of each, in the order of the runs.
````

Before: `std::vector<std::string> scenarios;`

## Line 144

````cpp
/// Pairs each variant of `runs` but `baseline` with `baseline`, by scenario and seed, in the
````

Before: `std::vector<Pairing> pair_variants(std::span<const RunValues> runs, std::string_view baseline);`

## Line 145

````cpp
/// order the variants first appear. Throws std::runtime_error when `baseline` has no run, or a
````

Before: `std::vector<Pairing> pair_variants(std::span<const RunValues> runs, std::string_view baseline);`

## Line 146

````cpp
/// candidate's runs and the baseline's differ in their scenarios and seeds.
````

Before: `std::vector<Pairing> pair_variants(std::span<const RunValues> runs, std::string_view baseline);`

## Line 149

````cpp
/// Pairs every variant of `candidate` with the same variant of `baseline`, two outputs of the
````

Before: `std::vector<Pairing> pair_outputs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 150

````cpp
/// same experiment, by scenario and seed. Names the sides `variant` and `variant` in
````

Before: `std::vector<Pairing> pair_outputs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 151

````cpp
/// `baseline_name`. Throws std::runtime_error unless both hold the same runs.
````

Before: `std::vector<Pairing> pair_outputs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 155

````cpp
/// `objective` with one more gate on the metric named `metric`, with `margin` and `rule` (an
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 156

````cpp
/// experiment's `gates`, applied in their order); under Rule::not_worse, `margin` is the
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 157

````cpp
/// relative part of the bound and `floor` its absolute part; under Rule::at_most, `limit` is the
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 158

````cpp
/// largest value a run may have. A tier with that metric takes the gate's margin, rule, floor and
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 159

````cpp
/// limit and becomes a gate; a metric of the lab that is no tier becomes
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 160

````cpp
/// a tier after the lab's and a gate. Gated, only the gates decide, and every gate must pass:
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 161

````cpp
/// equivalent, under Rule::not_worse not worse, under Rule::at_most within the limit, under
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 162

````cpp
/// Rule::better better; the other tiers are reported. Throws std::invalid_argument, naming the tiers'
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 163

````cpp
/// metrics, when no metric has that name; when the metric is gated already; for a margin or floor that is
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 164

````cpp
/// negative or not finite, or a limit that is not finite; for a floor under Rule::equivalent or Rule::better;
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 165

````cpp
/// under Rule::not_worse with a floor and a margin both zero, a bound that only a candidate shown better
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 166

````cpp
/// could pass; for a margin or floor under Rule::at_most; or for a limit under another rule.
````

Before: `Objective with_gate(Objective objective, std::string_view metric, double margin, Rule rule = Rule::equivalent,`

## Line 170

````cpp
/// What a tier, or a whole comparison, concludes. `not_worse` only on a tier under
````

Before: `enum class Verdict { better, equivalent, worse, inconclusive, not_worse, within_limit, not_better };`

## Line 171

````cpp
/// Rule::not_worse and `within_limit` only on one under Rule::at_most, where each passes as
````

Before: `enum class Verdict { better, equivalent, worse, inconclusive, not_worse, within_limit, not_better };`

## Line 172

````cpp
/// `equivalent` does; `not_better` only on a tier under Rule::better, where it fails as `worse`
````

Before: `enum class Verdict { better, equivalent, worse, inconclusive, not_worse, within_limit, not_better };`

## Line 173

````cpp
/// does, and only there does `better` pass.
````

Before: `enum class Verdict { better, equivalent, worse, inconclusive, not_worse, within_limit, not_better };`

## Line 176

````cpp
/// The name of `verdict` as the report writes it.
````

Before: `std::string_view verdict_name(Verdict verdict);`

## Line 179

````cpp
/// The verdict of one tier from its interval oriented so that positive is worse, in the units of
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 180

````cpp
/// `margin` (zero or more): `better` when the whole interval lies below `-margin` (below zero
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 181

````cpp
/// with no margin); `worse` when it lies wholly above zero and reaches past the margin;
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 182

````cpp
/// `equivalent` when it lies within the margin on both sides; `inconclusive` otherwise, an
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 183

````cpp
/// interval that straddles zero or `-margin` among them, and when there is no interval. The
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 184

````cpp
/// asymmetry is deliberate, so that a real loss is still caught quickly (rules settled with the
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 185

````cpp
/// user on 2026-12-03).
````

Before: `Verdict judge(const std::optional<kinetra::Interval> &worse_oriented, double margin);`

## Line 188

````cpp
/// The verdict of a tier under Rule::not_worse from its interval oriented so that positive is
````

Before: `Verdict judge_not_worse(const std::optional<kinetra::Interval> &worse_oriented, double bound);`

## Line 189

````cpp
/// worse, in the units of `bound` (positive): `not_worse` when its upper end lies below `bound`,
````

Before: `Verdict judge_not_worse(const std::optional<kinetra::Interval> &worse_oriented, double bound);`

## Line 190

````cpp
/// however far below zero; `worse` when it reaches `bound` and lies wholly above zero;
````

Before: `Verdict judge_not_worse(const std::optional<kinetra::Interval> &worse_oriented, double bound);`

## Line 191

````cpp
/// `inconclusive` otherwise, and when there is no interval.
````

Before: `Verdict judge_not_worse(const std::optional<kinetra::Interval> &worse_oriented, double bound);`

## Line 194

````cpp
/// The verdict of a tier under Rule::at_most from the largest value of its metric over the
````

Before: `Verdict judge_at_most(double largest, double limit);`

## Line 195

````cpp
/// candidate's runs: `within_limit` when it is at most `limit`, otherwise `worse`.
````

Before: `Verdict judge_at_most(double largest, double limit);`

## Line 198

````cpp
/// One line of comparison.csv: one metric of one candidate, on one scenario or pooled.
````

Before: `struct ComparisonRow {`

## Line 201

````cpp
/// The scenario, or empty for the row pooled over every scenario.
````

Before: `std::string scenario;`

## Line 204

````cpp
/// Means of each side; pooled, the mean over scenarios of each scenario's mean.
````

Before: `double baseline_mean{}, candidate_mean{};`

## Line 206

````cpp
/// How the estimate and its interval are expressed: per scenario and for a metric pooled by
````

Before: `Pooling statistic{Pooling::difference};`

## Line 207

````cpp
/// difference, the mean difference; pooled by log ratio, the mean log ratio (never
````

Before: `Pooling statistic{Pooling::difference};`

## Line 208

````cpp
/// `log_ratio_where_defined`, which pools by log ratio).
````

Before: `Pooling statistic{Pooling::difference};`

## Line 210

````cpp
/// Pooled by log ratio where defined: the scenarios the row leaves out, in which a pair has
````

Before: `std::vector<std::string> left_out;`

## Line 211

````cpp
/// the metric zero on both sides. Its pairs, means and counts are those of the other
````

Before: `std::vector<std::string> left_out;`

## Line 212

````cpp
/// scenarios; with none left, the row has no pair and its tier no verdict.
````

Before: `std::vector<std::string> left_out;`

## Line 214

````cpp
/// Pooled by log ratio where defined: the pairs with the metric zero on one side only, whose
````

Before: `std::size_t corrected{};`

## Line 215

````cpp
/// log ratio takes the metric's continuity on both sides.
````

Before: `std::size_t corrected{};`

## Line 217

````cpp
/// The estimate, and its interval at `confidence`; no interval with too few pairs.
````

Before: `double estimate{};`

## Line 221

````cpp
/// The estimate and its interval as a relative change (0.02 is 2 %); none when the baseline
````

Before: `std::optional<double> relative_change;`

## Line 222

````cpp
/// mean is zero.
````

Before: `std::optional<double> relative_change;`

## Line 225

````cpp
/// d_z of the differences (of the log ratios, pooled by log ratio); none pooled by difference
````

Before: `std::optional<double> effect_size;`

## Line 226

````cpp
/// over scenarios, where scales mix.
````

Before: `std::optional<double> effect_size;`

## Line 228

````cpp
/// Pairs in which the candidate is better, equal and worse, by the metric's direction.
````

Before: `std::size_t wins{}, ties{}, losses{};`

## Line 230

````cpp
/// Correlation within pairs; per scenario only.
````

Before: `std::optional<double> correlation;`

## Line 233

````cpp
/// The candidate's seed with the worst value of the metric, and that value and its replay
````

Before: `std::optional<std::uint32_t> worst_seed;`

## Line 234

````cpp
/// command; per scenario only.
````

Before: `std::optional<std::uint32_t> worst_seed;`

## Line 238

````cpp
/// Runs of the candidate in which the metric is not zero.
````

Before: `std::size_t candidate_nonzero{};`

## Line 240

````cpp
/// The tier this pooled row decides, and its margin in the units of the oriented interval
````

Before: `std::optional<std::size_t> tier;`

## Line 241

````cpp
/// (under Rule::not_worse, the bound the upper end must stay below; under Rule::at_most, the
````

Before: `std::optional<std::size_t> tier;`

## Line 242

````cpp
/// limit every run must stay at or below) and its verdict. No verdict when the
````

Before: `std::optional<std::size_t> tier;`

## Line 243

````cpp
/// row has no pair, every scenario left out: the tier says nothing and passes to the next, and under a
````

Before: `std::optional<std::size_t> tier;`

## Line 244

````cpp
/// gate leaves it inconclusive.
````

Before: `std::optional<std::size_t> tier;`

## Line 250

````cpp
/// The comparison of one candidate with its baseline.
````

Before: `struct CandidateResult {`

## Line 253

````cpp
/// Pooled rows first, one per metric in the objective's order, then per scenario.
````

Before: `std::vector<ComparisonRow> rows;`

## Line 256

````cpp
/// The tier that decided, an index into Objective::tiers: the first better or worse one, or
````

Before: `std::optional<std::size_t> deciding_tier;`

## Line 257

````cpp
/// without one the first inconclusive one; none when every tier is equivalent. Under gates,
````

Before: `std::optional<std::size_t> deciding_tier;`

## Line 258

````cpp
/// the same over the gates in their order: the first gate that does not pass.
````

Before: `std::optional<std::size_t> deciding_tier;`

## Line 260

````cpp
/// Under gates: the verdict asks for equivalence, so `better` fails it as `worse` does.
````

Before: `bool gated{};`

## Line 262

````cpp
/// Under gates: the gates that do not pass (neither equivalent nor, under Rule::not_worse,
````

Before: `std::vector<std::size_t> failed_gates;`

## Line 263

````cpp
/// not worse), in the gates' order, the deciding one first; empty when the candidate passes
````

Before: `std::vector<std::size_t> failed_gates;`

## Line 264

````cpp
/// every gate.
````

Before: `std::vector<std::size_t> failed_gates;`

## Line 266

````cpp
/// Under gates: the other tiers that are better or worse, in the objective's order; each a
````

Before: `std::vector<std::size_t> findings;`

## Line 267

````cpp
/// finding, reported with the candidate's worst seeds and their replay commands.
````

Before: `std::vector<std::size_t> findings;`

## Line 271

````cpp
/// How the statistics are taken.
````

Before: `struct ComparisonSettings {`

## Line 273

````cpp
/// The family-wise error rate of the tiers' intervals: each tier's intervals over the
````

Before: `double alpha{0.05};`

## Line 274

````cpp
/// candidates are Holm-corrected at this level; every other interval is at `1 - alpha`.
````

Before: `double alpha{0.05};`

## Line 279

````cpp
/// Compares every pairing under `objective`. A tier's verdict uses its pooled interval, at the
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 280

````cpp
/// confidence Holm's step-down gives it among the candidates (kinetra::holm_levels). A
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 281

````cpp
/// candidate's verdict is that of its first tier that is better or worse: an equivalent or
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 282

````cpp
/// inconclusive tier passes to the next. With none such, it is inconclusive when a tier is,
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 283

````cpp
/// decided by the first inconclusive tier, and otherwise equivalent. A tier pooled by log ratio
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 284

````cpp
/// where defined whose every scenario is left out has no verdict and passes to the next; as a
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 285

````cpp
/// gate it is inconclusive. Under gates, the same rule runs over the gates alone, in their
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 286

````cpp
/// order, so the candidate is equivalent only when every gate passes, a gate under
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 287

````cpp
/// Rule::not_worse when it is not worse, a gate under Rule::at_most when every run of the
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 288

````cpp
/// candidate is within its limit, a gate under Rule::better when it is better, which then
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 289

````cpp
/// decides nothing, while one that is not better decides as a worse one does; the other tiers
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 290

````cpp
/// that are better or worse are findings.
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 291

````cpp
/// Throws std::invalid_argument for an objective whose tier names no metric, has a negative
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 292

````cpp
/// margin or floor, a floor under Rule::equivalent, or a bound of zero under Rule::not_worse, a
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 293

````cpp
/// margin or floor under Rule::at_most or a limit under another rule, or one that is not finite,
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 294

````cpp
/// a metric pooled by log ratio where defined without a positive finite continuity,
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 295

````cpp
/// a gate that names no tier or one tier twice, a run with another number of values than the objective has
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 296

````cpp
/// metrics, or a nonfinite value.
````

Before: `std::vector<CandidateResult> compare(const Objective &objective, std::span<const Pairing> pairings,`

## Line 300

````cpp
/// The exit status of a comparison: 1 when a candidate is worse, or better under gates (a
````

Before: `int verdict_status(std::span<const CandidateResult> results);`

## Line 301

````cpp
/// difference where equivalence is asked), or not better on a gate under Rule::better,
````

Before: `int verdict_status(std::span<const CandidateResult> results);`

## Line 302

````cpp
/// otherwise 3 when one is inconclusive, otherwise 0.
````

Before: `int verdict_status(std::span<const CandidateResult> results);`

## Line 305

````cpp
/// The text of comparison.csv: a header and one line per row of every result.
````

Before: `std::string comparison_csv(const Objective &objective, std::span<const CandidateResult> results);`

## Line 308

````cpp
/// What report.md says about where the results come from.
````

Before: `struct ReportContext {`

## Line 310

````cpp
/// The title: the experiment's description or its file.
````

Before: `std::string title;`

## Line 312

````cpp
/// Lines on the experiment and the builds, each written as a list item.
````

Before: `std::vector<std::string> facts;`

## Line 316

````cpp
/// The text of report.md: the verdict per candidate and the tier that decided, the tiers'
````

Before: `std::string report_markdown(const Objective &objective, std::span<const CandidateResult> results,`

## Line 317

````cpp
/// pooled rows, the tiers per scenario, the zero counts with their rule-of-three bounds, the
````

Before: `std::string report_markdown(const Objective &objective, std::span<const CandidateResult> results,`

## Line 318

````cpp
/// worst seeds of the deciding metric with their replay commands, under gates the findings with
````

Before: `std::string report_markdown(const Objective &objective, std::span<const CandidateResult> results,`

## Line 319

````cpp
/// the worst seeds of each, and the descriptive metrics.
````

Before: `std::string report_markdown(const Objective &objective, std::span<const CandidateResult> results,`

## Line 322

````cpp
// namespace bench
````
