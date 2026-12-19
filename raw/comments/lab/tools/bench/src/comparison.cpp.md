# Comments of tools/bench/src/comparison.cpp

Raw material, not published: the comments removed from `tools/bench/src/comparison.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The runs of `runs` whose variant is `variant`, in order.
````

Before: `std::vector<const RunValues *> runs_of(std::span<const RunValues> runs, std::string_view variant) {`

## Line 25

````cpp
/// The variants of `runs` in the order they first appear.
````

Before: `std::vector<std::string> variants_of(std::span<const RunValues> runs) {`

## Line 38

````cpp
/// Pairs `candidate`'s runs with `baseline`'s by scenario and seed. Both must hold the same
````

Before: `Pairing make_pairing(std::string candidate_name, std::string baseline_name,`

## Line 39

````cpp
/// scenarios and seeds; `where` names the baseline's side in an error.
````

Before: `Pairing make_pairing(std::string candidate_name, std::string baseline_name,`

## Line 73

````cpp
/// The values of metric `m` of one side of `pairs`.
````

Before: `std::vector<double> side(const std::vector<Pair> &pairs, std::size_t m, bool candidate) {`

## Line 84

````cpp
/// Wins, ties and losses of the candidate from a paired summary, by `direction`.
````

Before: `void count_outcomes(ComparisonRow &row, const kinetra::PairedSummary &summary, Direction direction) {`

## Line 92

````cpp
/// An interval divided by `denominator`, which is not zero.
````

Before: `kinetra::Interval scaled(const kinetra::Interval &interval, double denominator) {`

## Line 98

````cpp
/// The row of metric `m` on scenario `s` of `pairing`.
````

Before: `ComparisonRow scenario_row(const Metric &metric, std::size_t m, const Pairing &pairing, std::size_t s,`

## Line 135

````cpp
/// The row of metric `m` pooled over every scenario of `pairing`, and its bootstrap. Pooled by
````

Before: `std::pair<ComparisonRow, kinetra::Bootstrap>`

## Line 136

````cpp
/// log ratio where defined, over the scenarios in which no pair lacks the metric on both sides.
````

Before: `std::pair<ComparisonRow, kinetra::Bootstrap>`

## Line 156

````cpp
// Pooled by log ratio only when every value is positive, otherwise by difference; where
````

Before: `row.statistic = where_defined || (metric.pooling == Pooling::log_ratio && positive) ? Pooling::log_ratio`

## Line 157

````cpp
// defined always by log ratio.
````

Before: `row.statistic = where_defined || (metric.pooling == Pooling::log_ratio && positive) ? Pooling::log_ratio`

## Line 179

````cpp
// A pair with the metric zero on one side only takes the continuity on both sides
````

Before: `auto corrected_baseline = baseline, corrected_candidate = candidate;`

## Line 180

````cpp
// (Haldane's correction), so that its log ratio exists and a total loss shows.
````

Before: `auto corrected_baseline = baseline, corrected_candidate = candidate;`

## Line 199

````cpp
// No scenario left gives no distribution and so no interval.
````

Before: `auto bootstrap = strata.empty() ? kinetra::Bootstrap{.pairs = row.pairs, .estimate = {}, .resampled = {}}`

## Line 204

````cpp
// Log ratios are dimensionless, so their d_z over every scenario means something; differences
````

Before: `if (logs)`

## Line 205

````cpp
// of scenarios whose values differ by orders of magnitude mix their scales.
````

Before: `if (logs)`

## Line 215

````cpp
/// Sets the interval of `row` from `bootstrap` at `confidence`, and its relative interval.
````

Before: `void set_interval(ComparisonRow &row, const kinetra::Bootstrap &bootstrap, double confidence) {`

## Line 228

````cpp
/// The tier's verdict on its pooled row: the interval oriented so that positive is worse, in
````

Before: `void judge_tier(ComparisonRow &row, const Metric &metric, const Tier &tier) {`

## Line 229

````cpp
/// relative terms for a log ratio and in the metric's units for a difference.
````

Before: `void judge_tier(ComparisonRow &row, const Metric &metric, const Tier &tier) {`

## Line 231

````cpp
// Every scenario left out: the tier says nothing.
````

Before: `if (row.pairs == 0)`

## Line 244

````cpp
// One-sided the other way (#247): only an interval wholly past the margin on the better
````

Before: `const auto verdict = judge(interval, row.margin);`

## Line 245

````cpp
// side passes; one that is worse stays worse, and anything else is not better.
````

Before: `const auto verdict = judge(interval, row.margin);`

## Line 250

````cpp
// The floor is in the metric's units per run; a relative interval takes it as a share of the
````

Before: `const double floor = !relative                ? tier.floor`

## Line 251

````cpp
// baseline, which a log ratio's positive values give.
````

Before: `const double floor = !relative                ? tier.floor`

## Line 259

````cpp
/// Whether a gate under `rule` with `verdict` passes: equivalent, not worse under
````

Before: `bool passes(Verdict verdict, Rule rule) {`

## Line 260

````cpp
/// Rule::not_worse, within the limit under Rule::at_most, or better under Rule::better.
````

Before: `bool passes(Verdict verdict, Rule rule) {`

## Line 268

````cpp
/// The largest value of metric `m` over the candidate's runs of `pairing`.
````

Before: `double largest_candidate(const Pairing &pairing, std::size_t m) {`

## Line 318

````cpp
// --- Writing ---------------------------------------------------------------------------------
````

Before: `std::string csv_number(double value) {`

## Line 320

````cpp
/// A number as comparison.csv writes it: twelve significant digits, so a last bit that a C
````

Before: `std::string csv_number(double value) {`

## Line 321

````cpp
/// library rounds differently does not show.
````

Before: `std::string csv_number(double value) {`

## Line 337

````cpp
/// A number for a reader: four significant digits at most, without an exponent.
````

Before: `std::string readable(double value) {`

## Line 353

````cpp
/// A fraction as a signed percentage with one decimal (0.0234 is `+2.3 %`).
````

Before: `std::string percent(double fraction) {`

## Line 365

````cpp
/// The change of a row for a reader: relative when the baseline is not zero, else the difference.
````

Before: `std::string change_text(const ComparisonRow &row) {`

## Line 374

````cpp
/// The interval of a row for a reader, relative when the change is.
````

Before: `std::string interval_text(const ComparisonRow &row) {`

## Line 406

````cpp
/// The pooled row of metric `m` in `result`.
````

Before: `const ComparisonRow &pooled(const CandidateResult &result, std::size_t m) {`

## Line 489

````cpp
/// The candidate's worst seed per scenario in metric `m`, with its replay command.
````

Before: `void write_worst_seeds_of(std::ostream &out, const CandidateResult &result, std::size_t m) {`

## Line 501

````cpp
// Without a deciding tier, every tier or gate equivalent: the first gate's, or tier 1's.
````

Before: `const auto t = result.deciding_tier      ? *result.deciding_tier`

## Line 511

````cpp
/// Under gates: each other tier that is better or worse, a finding with its replay commands.
````

Before: `void write_findings(std::ostream &out, const Objective &objective, const CandidateResult &result) {`

## Line 544

````cpp
// namespace
````

Before: `std::vector<Pairing> pair_variants(std::span<const RunValues> runs, std::string_view baseline) {`

## Line 605

````cpp
// A metric that is no tier, such as a tier's metric in other units, is judged as a tier
````

Before: `if (tier == objective.tiers.end()) {`

## Line 606

````cpp
// after the lab's own.
````

Before: `if (tier == objective.tiers.end()) {`

## Line 645

````cpp
// Better only when the whole interval lies past the margin on the better side, below zero
````

Before: `if (worse_oriented->high < -margin)`

## Line 646

````cpp
// without one; worse as soon as it lies wholly above zero and reaches past the margin. The
````

Before: `if (worse_oriented->high < -margin)`

## Line 647

````cpp
// asymmetry is deliberate: a real loss is caught quickly, a gain must be shown beyond the
````

Before: `if (worse_oriented->high < -margin)`

## Line 648

````cpp
// margin (settled with the user on 2026-12-03).
````

Before: `if (worse_oriented->high < -margin)`

## Line 651

````cpp
// Worse only when the whole interval lies above zero, so that a change shown worse is
````

Before: `if (worse_oriented->low > 0 && worse_oriented->high > margin)`

## Line 652

````cpp
// worse; one that straddles zero is inconclusive on this tier and the next tier decides
````

Before: `if (worse_oriented->low > 0 && worse_oriented->high > margin)`

## Line 653

````cpp
// (settled with the user on 2026-12-03).
````

Before: `if (worse_oriented->low > 0 && worse_oriented->high > margin)`

## Line 662

````cpp
// One-sided: only the upper end counts, so a candidate that is better, however much, passes
````

Before: `if (worse_oriented->high < bound)`

## Line 663

````cpp
// (settled with the user on 2026-12-04). It fails as worse as judge() does, once the whole
````

Before: `if (worse_oriented->high < bound)`

## Line 664

````cpp
// interval lies above zero; one that straddles zero and reaches the bound is open.
````

Before: `if (worse_oriented->high < bound)`

## Line 678

````cpp
// The pooled bootstrap of every tier of every candidate, for Holm's correction over the
````

Before: `std::vector<std::vector<kinetra::Bootstrap>> tier_bootstraps(objective.tiers.size());`

## Line 679

````cpp
// candidates.
````

Before: `std::vector<std::vector<kinetra::Bootstrap>> tier_bootstraps(objective.tiers.size());`

## Line 699

````cpp
// A candidate without a distribution has no interval and is never rejected.
````

Before: `std::vector<double> p_values;`

## Line 710

````cpp
// Absolute: every run of the candidate, whatever the baseline and the interval.
````

Before: `row.margin = tier.limit;`

## Line 720

````cpp
// The tiers that decide: under gates the gates in their order, otherwise every tier in
````

Before: `std::vector<std::size_t> deciding = objective.gates;`

## Line 721

````cpp
// the objective's.
````

Before: `std::vector<std::size_t> deciding = objective.gates;`

## Line 726

````cpp
// The first tier that is better or worse decides. An equivalent or inconclusive tier
````

Before: `std::optional<std::size_t> open;`

## Line 727

````cpp
// passes to the next, as does one that says nothing; with none decisive, an inconclusive
````

Before: `std::optional<std::size_t> open;`

## Line 728

````cpp
// tier leaves the candidate inconclusive, named by the first such tier. A gate that says
````

Before: `std::optional<std::size_t> open;`

## Line 729

````cpp
// nothing, every scenario left out, cannot show equivalence: it is inconclusive.
````

Before: `std::optional<std::size_t> open;`

## Line 741

````cpp
// A gate under Rule::better that passes decides nothing; one that is not better
````

Before: `if (!passed &&`

## Line 742

````cpp
// decides as a worse one does.
````

Before: `if (!passed &&`

## Line 759

````cpp
// The deciding gate first, then the others that failed in their order.
````

Before: `if (result.deciding_tier)`

## Line 835

````cpp
// Under gates, every other gate that is not equivalent, so the report says each that
````

Before: `for (std::size_t f = 1; f < result.failed_gates.size(); ++f) {`

## Line 836

````cpp
// failed.
````

Before: `for (std::size_t f = 1; f < result.failed_gates.size(); ++f) {`

## Line 845

````cpp
// A gate under the rule not_worse, at_most or better passes without being equivalent.
````

Before: `const bool not_worse =`

## Line 915

````cpp
// namespace bench
````
