# Comments of tools/bench/tests/comparison_tests.cpp

Raw material, not published: the comments removed from `tools/bench/tests/comparison_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of kinetra_bench's paired comparison: the verdict rule, the pairing of runs, the rows of
````

Before: `#include "bench/comparison.h"`

## Line 2

````cpp
// comparison.csv and report.md, on runs made up so that the answer is known.
````

Before: `#include "bench/comparison.h"`

## Line 21

````cpp
/// Tier 1 a count that should be zero (no margin), tier 2 a rate pooled by log ratio (1 %),
````

Before: `bench::Objective objective() {`

## Line 22

````cpp
/// tier 3 a waiting time (5 %), and one descriptive metric.
````

Before: `bench::Objective objective() {`

## Line 35

````cpp
/// The values of one run: `seed` spreads the baseline over seeds, as floors and seeds do.
````

Before: `using Values = std::function<std::vector<double>(std::size_t scenario, std::uint32_t seed)>;`

## Line 38

````cpp
/// Runs of `variant` on two scenarios, a hundred times apart, and `seeds` seeds each.
````

Before: `std::vector<bench::RunValues> runs(const std::string &variant, const Values &values,`

## Line 53

````cpp
/// The baseline: a few cuts, products and waiting that vary over seeds, a hundred times more on
````

Before: `std::vector<double> baseline_values(std::size_t scenario, std::uint32_t seed) {`

## Line 54

````cpp
/// the large scenario.
````

Before: `std::vector<double> baseline_values(std::size_t scenario, std::uint32_t seed) {`

## Line 60

````cpp
/// `values` with `change` applied to the baseline's values.
````

Before: `Values changed(const std::function<void(std::vector<double> &, std::size_t, std::uint32_t)> &change) {`

## Line 69

````cpp
/// One output: the baseline `base` and every candidate, then compared with `base`.
````

Before: `std::vector<bench::CandidateResult>`

## Line 81

````cpp
// namespace
````

Before: `TEST_CASE("a tier is better wholly past minus the margin, worse above zero and past the margin, "`

## Line 87

````cpp
// Better only when the whole interval lies past -margin: below zero without a margin.
````

Before: `CHECK(bench::judge(Interval{-3, -1}, 0) == Verdict::better);`

## Line 91

````cpp
// Below zero but not wholly past -margin is no gain shown (settled with the user on
````

Before: `CHECK(bench::judge(Interval{-0.5, -0.1}, 1) == Verdict::equivalent);`

## Line 92

````cpp
// 2026-12-03): within the margin equivalent, else inconclusive. The departure-check
````

Before: `CHECK(bench::judge(Interval{-0.5, -0.1}, 1) == Verdict::equivalent);`

## Line 93

````cpp
// experiment's waiting, -2.9 % [-5.8, -0.02] with a 5 % margin, is such a tier.
````

Before: `CHECK(bench::judge(Interval{-0.5, -0.1}, 1) == Verdict::equivalent);`

## Line 97

````cpp
// Wholly above zero and past the margin on the worse side.
````

Before: `CHECK(bench::judge(Interval{2, 3}, 1) == Verdict::worse);`

## Line 101

````cpp
// Straddling zero past the margin is not shown worse: inconclusive, the next tier decides
````

Before: `CHECK(bench::judge(Interval{-0.5, 1.5}, 1) == Verdict::inconclusive);`

## Line 102

````cpp
// (the rule settled with the user on 2026-12-03). The departure-check experiment's cuts,
````

Before: `CHECK(bench::judge(Interval{-0.5, 1.5}, 1) == Verdict::inconclusive);`

## Line 103

````cpp
// [-3.4 %, +5.8 %] without a margin, are such a tier.
````

Before: `CHECK(bench::judge(Interval{-0.5, 1.5}, 1) == Verdict::inconclusive);`

## Line 107

````cpp
// Within the margin on both sides, bounds included.
````

Before: `CHECK(bench::judge(Interval{-1, 1}, 1) == Verdict::equivalent);`

## Line 111

````cpp
// Possibly better beyond the margin, not shown better.
````

Before: `CHECK(bench::judge(Interval{-2, 0.5}, 1) == Verdict::inconclusive);`

## Line 126

````cpp
// Every metric, pooled and per scenario: zero difference, an interval of zero width at zero.
````

Before: `CHECK(result.rows.size() == 4 + 4 * 2);`

## Line 143

````cpp
// Two percent fewer products in every run, the cuts and the waiting unchanged.
````

Before: `const auto fewer = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[1] *= 0.98; });`

## Line 156

````cpp
// The same change the other way is better.
````

Before: `const auto more = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[1] *= 1.02; });`

## Line 165

````cpp
// More cuts in every run outweigh more products.
````

Before: `const auto cuts = changed([](std::vector<double> &v, std::size_t, std::uint32_t) {`

## Line 170

````cpp
// Half a percent fewer products, within the 1 % margin, and much less waiting.
````

Before: `const auto waiting = changed([](std::vector<double> &v, std::size_t, std::uint32_t) {`

## Line 185

````cpp
// The margin of a tier pooled by difference is a share of the baseline's mean.
````

Before: `CHECK(pooled(results[1], 2).margin == doctest::Approx(0.05 * pooled(results[1], 2).baseline_mean));`

## Line 190

````cpp
// Cuts up or down by one in alternate seeds: a tier-1 interval around zero, no margin.
````

Before: `const auto cuts = [](std::vector<double> &v, std::uint32_t seed) { v[0] += seed % 2 == 0 ? 1 : -1; };`

## Line 192

````cpp
// With the same products, much less waiting decides on tier 3.
````

Before: `const auto less_waiting = changed([&](std::vector<double> &v, std::size_t, std::uint32_t seed) {`

## Line 198

````cpp
// With nothing else changed, no tier decides: inconclusive, named by tier 1.
````

Before: `const auto alone = changed([&](std::vector<double> &v, std::size_t, std::uint32_t seed) {`

## Line 226

````cpp
// The smaller p-value of two is judged at alpha / 2, the next at alpha.
````

Before: `CHECK(pooled(results[0], 1).confidence == doctest::Approx(1 - 0.05 / 2));`

## Line 229

````cpp
// Descriptive metrics and scenarios are not corrected.
````

Before: `CHECK(pooled(results[0], 3).confidence == doctest::Approx(0.95));`

## Line 246

````cpp
// The candidate makes no product in seed 3 of the small scenario, and its waiting is worst
````

Before: `const auto candidate = changed([](std::vector<double> &v, std::size_t scenario, std::uint32_t seed) {`

## Line 247

````cpp
// in seed 7 of each.
````

Before: `const auto candidate = changed([](std::vector<double> &v, std::size_t scenario, std::uint32_t seed) {`

## Line 274

````cpp
/// Demo's shape: tier 1 a count that should be zero (no margin), tier 2 legs per minute pooled
````

Before: `bench::Objective legs_objective(bench::Pooling legs) {`

## Line 275

````cpp
/// by `legs` (1 %) with a continuity of half a leg per run of a minute, tier 3 waiting (5 %).
````

Before: `bench::Objective legs_objective(bench::Pooling legs) {`

## Line 286

````cpp
/// Demo's scenarios by their legs per minute: Maze's tens, Fleet's and Swarm's thousands, and
````

Before: `constexpr std::array<std::pair<const char *, double>, 4> legs_scenarios{`

## Line 287

````cpp
/// Terrain, which commands no legs.
````

Before: `constexpr std::array<std::pair<const char *, double>, 4> legs_scenarios{`

## Line 291

````cpp
/// Runs of `variant` on the scenarios of legs_scenarios, twelve seeds each; `legs` gives a run's
````

Before: `std::vector<bench::RunValues> legs_runs(const std::string &variant,`

## Line 292

````cpp
/// legs per minute from its scenario and seed.
````

Before: `std::vector<bench::RunValues> legs_runs(const std::string &variant,`

## Line 306

````cpp
/// The baseline's legs per minute: the scenario's rate, a few percent apart over seeds.
````

Before: `double baseline_legs(std::size_t scenario, std::uint32_t seed) {`

## Line 318

````cpp
// namespace
````

Before: `TEST_CASE("legs per minute pooled where defined: a loss in Maze alone is worse, Terrain left out") {`

## Line 321

````cpp
// Ten percent fewer legs in Maze, every other scenario unchanged.
````

Before: `const auto fewer = [](std::size_t scenario, std::uint32_t seed) {`

## Line 328

````cpp
// Today's log ratio falls back to a difference for Terrain's zeros: Maze's loss of about
````

Before: `const auto fallback = compare_legs(bench::Pooling::log_ratio, outputs).at(0);`

## Line 329

````cpp
// two legs per minute weighs nothing against Fleet's and Swarm's thousands, within 1 %.
````

Before: `const auto fallback = compare_legs(bench::Pooling::log_ratio, outputs).at(0);`

## Line 335

````cpp
// By log ratio where defined, each scenario with legs weighs the same: -10 % in one of three
````

Before: `const auto results = compare_legs(bench::Pooling::log_ratio_where_defined, outputs);`

## Line 336

````cpp
// is about -3.5 %, worse past the 1 % margin.
````

Before: `const auto results = compare_legs(bench::Pooling::log_ratio_where_defined, outputs);`

## Line 350

````cpp
// Per scenario the rows stay as they were, Terrain's among them.
````

Before: `const auto terrain = std::find_if(result.rows.begin(), result.rows.end(), [](const auto &row) {`

## Line 380

````cpp
// One percent fewer legs in Maze alone is within the margin.
````

Before: `const auto slower = [](std::size_t scenario, std::uint32_t seed) {`

## Line 384

````cpp
// And completing no leg in seed 5 of Maze besides is a loss: half a leg per run on both
````

Before: `const auto stuck = [&](std::size_t scenario, std::uint32_t seed) {`

## Line 385

````cpp
// sides of that pair (Haldane's correction) gives it a log ratio near log(0.5 / 23.7).
````

Before: `const auto stuck = [&](std::size_t scenario, std::uint32_t seed) {`

## Line 412

````cpp
// A rate pooled where defined needs a continuity.
````

Before: `auto objective = legs_objective(bench::Pooling::log_ratio_where_defined);`

## Line 420

````cpp
// Only Terrain: the tier has no scenario and no verdict, and passes to the next, where
````

Before: `std::vector<bench::RunValues> all;`

## Line 421

````cpp
// more waiting decides.
````

Before: `std::vector<bench::RunValues> all;`

## Line 436

````cpp
// Under a gate on it, the tier cannot show equivalence.
````

Before: `const auto gated =`

## Line 455

````cpp
// Across two outputs, each variant against itself.
````

Before: `auto other = runs("base", baseline_values);`

## Line 508

````cpp
// The cuts never occur in seeds divisible by three: 8 of 24 runs show none.
````

Before: `CHECK(report.find("| 'cuts' | 16 of 24 |") != std::string::npos);`

## Line 535

````cpp
// As i4sim's tier 1 in mover-seconds: a descriptive metric becomes a gated tier 4.
````

Before: `const auto gated = bench::with_gate(objective(), "speed", 0.01);`

## Line 552

````cpp
// A gated metric is a tier, so it is no longer descriptive.
````

Before: `CHECK(report.find("Descriptive") == std::string::npos);`

## Line 567

````cpp
// A/A: every gate equivalent, every interval [0, 0], cuts without a margin among them.
````

Before: `const auto same = compare_gated(baseline_values);`

## Line 575

````cpp
// More cuts and half the waiting: the cuts gate decides worse, and the waiting gate, better
````

Before: `const auto cuts_and_waiting = changed([](std::vector<double> &v, std::size_t, std::uint32_t) {`

## Line 576

````cpp
// by more than its margin, fails as well; the report names both.
````

Before: `const auto cuts_and_waiting = changed([](std::vector<double> &v, std::size_t, std::uint32_t) {`

## Line 593

````cpp
// A later gate decides when an earlier one is equivalent: half the waiting alone is better on
````

Before: `const auto waiting = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[2] *= 0.5; });`

## Line 594

````cpp
// gate 3, which fails it.
````

Before: `const auto waiting = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[2] *= 0.5; });`

## Line 600

````cpp
// A difference inside every margin but cuts that differ: the cuts gate, with no margin, is
````

Before: `const auto one_cut = changed([](std::vector<double> &v, std::size_t, std::uint32_t seed) {`

## Line 601

````cpp
// inconclusive or worse, never equivalent; an inconclusive gate decides before a later
````

Before: `const auto one_cut = changed([](std::vector<double> &v, std::size_t, std::uint32_t seed) {`

## Line 602

````cpp
// equivalent one.
````

Before: `const auto one_cut = changed([](std::vector<double> &v, std::size_t, std::uint32_t seed) {`

## Line 616

````cpp
// One-sided: only the upper end counts against the bound.
````

Before: `CHECK(bench::judge_not_worse(Interval{-0.02, 0.04}, 0.05) == Verdict::not_worse);`

## Line 626

````cpp
// The baseline's cuts average one per run on both scenarios, so 10 % of it is 0.1 per run.
````

Before: `const auto gated = [](double floor, double relative) {`

## Line 645

````cpp
// A/A passes: every difference zero, below the bound.
````

Before: `const auto same = compare_gated(convergence, baseline_values);`

## Line 659

````cpp
// Fewer cuts never fail it, however many fewer; an equivalence gate without a margin fails
````

Before: `const auto none = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[0] = 0; });`

## Line 660

````cpp
// the same candidate as better.
````

Before: `const auto none = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[0] = 0; });`

## Line 670

````cpp
// Just above the floor fails, just below passes, when the floor is the larger bound.
````

Before: `const auto floor_only = gated(0.05, 0.01);`

## Line 684

````cpp
// The bound is the larger of the two: 10 % of one cut, 0.1, over a floor of 0.05 ...
````

Before: `const auto relative_wins = compare_gated(convergence, shifted(0.08));`

## Line 689

````cpp
// ... and a floor of 0.2 over 10 %.
````

Before: `const auto large_floor = gated(0.2, 0.1);`

## Line 696

````cpp
// Any tier can take the rule: on a rate pooled by log ratio the bound is relative, and 2 %
````

Before: `const auto products = bench::with_gate(objective(), "products_per_hour", 0.01, bench::Rule::not_worse, 0);`

## Line 697

````cpp
// fewer products fail 1 % where half a percent fewer, or half as many more, pass.
````

Before: `const auto products = bench::with_gate(objective(), "products_per_hour", 0.01, bench::Rule::not_worse, 0);`

## Line 706

````cpp
// A configuration that cannot mean what it says is refused, naming the gate.
````

Before: `CHECK_THROWS_WITH_AS(`

## Line 735

````cpp
// No cuts in any run, as a guarantee asks (#245); the baseline's cuts do not matter.
````

Before: `const auto guarantee = bench::with_gate(objective(), "cuts", 0, bench::Rule::at_most, 0, 0);`

## Line 758

````cpp
// One cut in one run of thirty-six fails it, where the pooled interval alone could not.
````

Before: `const auto one_cut = changed([](std::vector<double> &v, std::size_t scenario, std::uint32_t seed) {`

## Line 767

````cpp
// A limit of one lets that run pass.
````

Before: `const auto one = bench::with_gate(objective(), "cuts", 0, bench::Rule::at_most, 0, 1);`

## Line 771

````cpp
// A configuration that cannot mean what it says is refused, naming the gate.
````

Before: `CHECK_THROWS_WITH_AS(bench::with_gate(objective(), "cuts", 0.1, bench::Rule::at_most, 0, 0),`

## Line 788

````cpp
// 10 % more products, as #247 asks 10 % less turning; products is tier 2, so the gate keeps
````

Before: `const auto gain = bench::with_gate(objective(), "products_per_hour", 0.1, bench::Rule::better);`

## Line 789

````cpp
// its index.
````

Before: `const auto gain = bench::with_gate(objective(), "products_per_hour", 0.1, bench::Rule::better);`

## Line 799

````cpp
// An A/A, as paths.json runs on main: equivalent, so not better, and the gate fails.
````

Before: `const auto same = compare_gated(baseline_values);`

## Line 810

````cpp
// 5 % more is better on its own, but not beyond the margin: not better.
````

Before: `const auto little = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[1] *= 1.05; });`

## Line 813

````cpp
// 20 % more passes: better on the gate decides nothing, and the candidate passes.
````

Before: `const auto much = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[1] *= 1.2; });`

## Line 822

````cpp
// 20 % fewer stays worse.
````

Before: `const auto fewer = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[1] *= 0.8; });`

## Line 828

````cpp
// No floor and no limit under it.
````

Before: `CHECK_THROWS_WITH_AS(bench::with_gate(objective(), "products_per_hour", 0.1, bench::Rule::better, 1),`

## Line 841

````cpp
// More cuts in every run and the same products: worse on tier 1 without a gate; with one,
````

Before: `const auto cuts = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[0] += 2; });`

## Line 842

````cpp
// equivalent on the gate, the cuts a finding.
````

Before: `const auto cuts = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[0] += 2; });`

## Line 862

````cpp
// A gate asks for equivalence: 2 % more products is better on the gate, which fails it.
````

Before: `const auto more = changed([](std::vector<double> &v, std::size_t, std::uint32_t) { v[1] *= 1.02; });`

## Line 868

````cpp
// Without a gate, better passes.
````

Before: `CHECK(bench::verdict_status(compare_with_baseline({runs("base", baseline_values), runs("more", more)})) ==`

## Line 911

````cpp
// A fingerprint ignores the carriage returns of a checkout on Windows.
````

Before: `CHECK(bench::fingerprint("a\r\nb\r\n") == bench::fingerprint("a\nb\n"));`
