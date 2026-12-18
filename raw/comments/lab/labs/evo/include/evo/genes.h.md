# Comments of labs/evo/include/evo/genes.h

Raw material, not published: the comments removed from `labs/evo/include/evo/genes.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The genome in parts (#650): beside the brain (evo/brain.h), whose weights keep their
````

Before: `struct Body {`

## Line 15

````cpp
/// layout, a creature inherits a body and a temperament. Every gene starts at the value that
````

Before: `struct Body {`

## Line 16

````cpp
/// gives the world as it was before the genes existed, and changes only when an option of
````

Before: `struct Body {`

## Line 17

````cpp
/// the world lets it drift, from a random stream of its own; with every drift off a world
````

Before: `struct Body {`

## Line 18

````cpp
/// runs exactly as it did.
````

Before: `struct Body {`

## Line 20

````cpp
/// What a body is. Size and elongation set what the body costs and how it moves
````

Before: `struct Body {`

## Line 21

````cpp
/// (BodyScale); hue and pattern act on no rule at all: they are what a viewer sees of a line,
````

Before: `struct Body {`

## Line 22

````cpp
/// so their drift is neutral, not selected.
````

Before: `struct Body {`

## Line 24

````cpp
/// The body's size, as a scale of its radius, within size_range; and its length over its
````

Before: `float size{1}, elongation{1};`

## Line 25

````cpp
/// width, within elongation_range. Both 1 for the round body every creature had before.
````

Before: `float size{1}, elongation{1};`

## Line 27

````cpp
/// Its color as a turn of the color wheel away from its tribe's color, within [0, 1):
````

Before: `float hue{0};`

## Line 28

````cpp
/// 0 is the tribe's own color, 0.5 the opposite hue.
````

Before: `float hue{0};`

## Line 30

````cpp
/// How strongly its body is marked, within [0, 1]: 0 is plain, 1 a dark mark over most
````

Before: `float pattern{0};`

## Line 31

````cpp
/// of its body.
````

Before: `float pattern{0};`

## Line 37

````cpp
/// The sizes and elongations a body can have: drift keeps a gene within its range, and
````

Before: `inline constexpr float size_range[2]{0.5f, 2}, elongation_range[2]{1, 3};`

## Line 38

````cpp
/// genes_from() refuses one outside it.
````

Before: `inline constexpr float size_range[2]{0.5f, 2}, elongation_range[2]{1, 3};`

## Line 41

````cpp
/// What a body's size and elongation do (#650), as factors of WorldSettings' values for the
````

Before: `struct BodyScale {`

## Line 42

````cpp
/// body of size 1 and elongation 1, which are all exactly 1 for it. The body is flat: its mass
````

Before: `struct BodyScale {`

## Line 43

````cpp
/// grows with its area, the square of its size. From biology and physics:
````

Before: `struct BodyScale {`

## Line 44

````cpp
/// - It burns energy at rest and in motion by Kleiber's law, mass^(3/4): a larger body burns
````

Before: `struct BodyScale {`

## Line 45

````cpp
///   more in all, less per unit of mass.
````

Before: `struct BodyScale {`

## Line 46

````cpp
/// - It stores energy, and pays for a child, in proportion to its mass; with burn growing
````

Before: `struct BodyScale {`

## Line 47

````cpp
///   slower than mass, it outlasts hunger for longer, by mass^(1/4).
````

Before: `struct BodyScale {`

## Line 48

````cpp
/// - It lives mass^(1/4) times as long, as lifespans grow across animals.
````

Before: `struct BodyScale {`

## Line 49

````cpp
/// - Its muscles' power grows as its burn does, so its acceleration falls as mass^(-1/4), and
````

Before: `struct BodyScale {`

## Line 50

````cpp
///   its top speed with it. Length eases its way straight ahead and hinders a turn: by the
````

Before: `struct BodyScale {`

## Line 51

````cpp
///   fourth root of its elongation forward, and by its inverse sideways.
````

Before: `struct BodyScale {`

## Line 52

````cpp
/// - Under Movement::body (#652) its drag forward is its push over its top speed, so full
````

Before: `struct BodyScale {`

## Line 53

````cpp
///   thrust ends at that speed; sideways a keel makes it elongation times stronger. It turns
````

Before: `struct BodyScale {`

## Line 54

````cpp
///   toward an asked turn in a time that grows with its size and its length, as a larger and
````

Before: `struct BodyScale {`

## Line 55

````cpp
///   longer body has more to swing round, and at most at a rate that falls with its length.
````

Before: `struct BodyScale {`

## Line 56

````cpp
/// Its radius, as it touches, eats, hunts and senses (in body radii), is its size times
````

Before: `struct BodyScale {`

## Line 57

````cpp
/// WorldSettings::creature_radius; it is round for all of these, and its elongation shapes only
````

Before: `struct BodyScale {`

## Line 58

````cpp
/// how it moves and how it is drawn.
````

Before: `struct BodyScale {`

## Line 61

````cpp
/// mass^(3/4) and mass^(1/4).
````

Before: `float kleiber{1}, lifetime{1};`

## Line 63

````cpp
/// Top speed, the push forward and the push sideways, as shares of the settings'.
````

Before: `float speed{1}, forward{1}, sideways{1};`

## Line 65

````cpp
/// Under Movement::body, as shares of WorldSettings' values for the round body of size 1:
````

Before: `float forward_drag{1}, side_drag{1}, turn_time{1}, turn_rate{1};`

## Line 66

````cpp
/// the drag forward (forward / speed) and sideways (that times elongation), relative to
````

Before: `float forward_drag{1}, side_drag{1}, turn_time{1}, turn_rate{1};`

## Line 67

````cpp
/// max_acceleration / max_speed; the turn time (size times elongation), relative to
````

Before: `float forward_drag{1}, side_drag{1}, turn_time{1}, turn_rate{1};`

## Line 68

````cpp
/// turn_time; and the turn rate at rest (1 / elongation), relative to turn_rate.
````

Before: `float forward_drag{1}, side_drag{1}, turn_time{1}, turn_rate{1};`

## Line 70

````cpp
/// For drawing: its half length and half width as shares of its radius, sqrt(elongation)
````

Before: `float length{1}, width{1};`

## Line 71

````cpp
/// and its inverse, so that it covers the area of its round body.
````

Before: `float length{1}, width{1};`

## Line 74

````cpp
/// The scale of `body`. With a mass of size squared, mass^(3/4) is size * sqrt(size) and
````

Before: `BodyScale scale_of(const Body &body);`

## Line 75

````cpp
/// mass^(1/4) is sqrt(size): square roots alone, correctly rounded on every compiler.
````

Before: `BodyScale scale_of(const Body &body);`

## Line 78

````cpp
/// How a creature tends to behave, after the boldness-shyness axis that animal behaviour
````

Before: `struct Temperament {`

## Line 79

````cpp
/// research measures (#650). Its genes set the thresholds of the fixed jobs, so that two
````

Before: `struct Temperament {`

## Line 80

````cpp
/// creatures with one brain still act differently; the brain does not read them. Each starts
````

Before: `struct Temperament {`

## Line 81

````cpp
/// at the value that gives the world as it was before the genes existed.
````

Before: `struct Temperament {`

## Line 83

````cpp
/// How much a grazer of a settling world works (WorldSettings::diligence). A founder takes
````

Before: `float diligence{};`

## Line 84

````cpp
/// it from the world's settings and a child from its parent, changed by
````

Before: `float diligence{};`

## Line 85

````cpp
/// WorldSettings::diligence_drift from a stream of its own; it is not one of the genes a
````

Before: `float diligence{};`

## Line 86

````cpp
/// line carries in its founder or its code.
````

Before: `float diligence{};`

## Line 88

````cpp
/// How close a grazer of a settling world works to a hunter, within boldness_range: it
````

Before: `float boldness{1};`

## Line 89

````cpp
/// sees a hunter as a threat within (2 - boldness) times the reach of
````

Before: `float boldness{1};`

## Line 90

````cpp
/// World::hunter_in_sight(), so a bold one goes on working where a shy one walks to its fire.
````

Before: `float boldness{1};`

## Line 92

````cpp
/// How often it tries a move beside its brain's in experience mode
````

Before: `float curiosity{.25f};`

## Line 93

````cpp
/// (WorldSettings::experience_rate, #552): the chance at each decision, within [0, 1].
````

Before: `float curiosity{.25f};`

## Line 95

````cpp
/// How far from its camp a grazer of a settling world still counts as home, as a share of
````

Before: `float sociability{1};`

## Line 96

````cpp
/// WorldSettings::camp_spacing within sociability_range: a solitary one stops walking home
````

Before: `float sociability{1};`

## Line 97

````cpp
/// to the fire, the carts and the field, and founds a camp of its own, nearer its camp than
````

Before: `float sociability{1};`

## Line 98

````cpp
/// a sociable one does.
````

Before: `float sociability{1};`

## Line 104

````cpp
/// The boldness and sociability a temperament can have: drift keeps a gene within its range,
````

Before: `inline constexpr float boldness_range[2]{.5f, 1.5f}, sociability_range[2]{.5f, 2};`

## Line 105

````cpp
/// and genes_from() refuses one outside it.
````

Before: `inline constexpr float boldness_range[2]{.5f, 1.5f}, sociability_range[2]{.5f, 2};`

## Line 108

````cpp
/// Whether the genes a line carries of `temperament` (all but its diligence) are the defaults.
````

Before: `bool usual(const Temperament &temperament);`

## Line 111

````cpp
/// `temperament` as a mind feels it (#651): its boldness, curiosity, sociability and diligence,
````

Before: `Mood mood_of(const Temperament &temperament, float usual_diligence);`

## Line 112

````cpp
/// each minus its default, the diligence's being `usual_diligence`, the world's
````

Before: `Mood mood_of(const Temperament &temperament, float usual_diligence);`

## Line 113

````cpp
/// (WorldSettings::diligence). Zero for a creature of today's temperament.
````

Before: `Mood mood_of(const Temperament &temperament, float usual_diligence);`

## Line 116

````cpp
/// How fast a line changes (#650): its mutation chance and strength as factors of
````

Before: `struct Mutation {`

## Line 117

````cpp
/// WorldSettings::mutation_chance and mutation_strength, within mutation_range. A child's brain
````

Before: `struct Mutation {`

## Line 118

````cpp
/// mutates with the settings times its own factors, and its body and temperament drift by
````

Before: `struct Mutation {`

## Line 119

````cpp
/// steps scaled by its strength factor. Both are 1 for every line until
````

Before: `struct Mutation {`

## Line 120

````cpp
/// WorldSettings::mutation_adaptation lets them change at birth (adapted()), so that how fast
````

Before: `struct Mutation {`

## Line 121

````cpp
/// a line changes is itself inherited and selected: its evolvability.
````

Before: `struct Mutation {`

## Line 128

````cpp
/// The factors a mutation gene can have: a factor of 1/8 to 8 of the world's chance and
````

Before: `inline constexpr float mutation_range[2]{.125f, 8};`

## Line 129

````cpp
/// strength. adapted() keeps a gene within it, and genes_from() refuses one outside it.
````

Before: `inline constexpr float mutation_range[2]{.125f, 8};`

## Line 132

````cpp
/// WorldSettings::mutation_adaptation with `--evolve-mutation`: a step of standard deviation
````

Before: `inline constexpr float evolved_mutation_adaptation = 0.2f;`

## Line 133

````cpp
/// 0.2 in the logarithm, so that a factor moves by about a fifth per generation and crosses
````

Before: `inline constexpr float evolved_mutation_adaptation = 0.2f;`

## Line 134

````cpp
/// its range in a few dozen generations of selection, not in one.
````

Before: `inline constexpr float evolved_mutation_adaptation = 0.2f;`

## Line 137

````cpp
/// Whether `mutation` is the default, factors of 1.
````

Before: `bool usual(const Mutation &mutation);`

## Line 140

````cpp
/// Genes beside the brain that a line carries, in the order the formats store them as one list: the
````

Before: `inline constexpr std::size_t body_gene_count = 4, line_gene_count = body_gene_count + 3 + 2;`

## Line 141

````cpp
/// body's size, elongation, hue and pattern, then the temperament's boldness, curiosity and
````

Before: `inline constexpr std::size_t body_gene_count = 4, line_gene_count = body_gene_count + 3 + 2;`

## Line 142

````cpp
/// sociability, then the mutation's chance and strength. A gene added later goes at the end, and a
````

Before: `inline constexpr std::size_t body_gene_count = 4, line_gene_count = body_gene_count + 3 + 2;`

## Line 143

````cpp
/// reader fills the genes a file lacks with their defaults, so a file of fewer genes still reads
````

Before: `inline constexpr std::size_t body_gene_count = 4, line_gene_count = body_gene_count + 3 + 2;`

## Line 144

````cpp
/// and a new gene needs no new version.
````

Before: `inline constexpr std::size_t body_gene_count = 4, line_gene_count = body_gene_count + 3 + 2;`

## Line 147

````cpp
/// The genes beside the brain of a line.
````

Before: `struct LineGenes {`

## Line 150

````cpp
/// Its diligence is not among them and stays 0.
````

Before: `Temperament temperament{};`

## Line 157

````cpp
/// The genes of `body`, `temperament` and `mutation` in the order of the list: the body's
````

Before: `std::vector<float> genes_of(const Body &body, const Temperament &temperament = {},`

## Line 158

````cpp
/// four; the temperament's three when it or the mutation is not usual(); and the mutation's two
````

Before: `std::vector<float> genes_of(const Body &body, const Temperament &temperament = {},`

## Line 159

````cpp
/// when it is not usual(). A file whose temperaments and mutations are all the defaults is so
````

Before: `std::vector<float> genes_of(const Body &body, const Temperament &temperament = {},`

## Line 160

````cpp
/// written as it was before they were genes, and a gene keeps its position in the list.
````

Before: `std::vector<float> genes_of(const Body &body, const Temperament &temperament = {},`

## Line 163

````cpp
/// What `genes` describe, the first of them in the list's order; a gene that `genes` lacks
````

Before: `std::optional<LineGenes> genes_from(std::span<const float> genes);`

## Line 164

````cpp
/// keeps its default. Nothing when there are more genes than the list has, or when a gene is
````

Before: `std::optional<LineGenes> genes_from(std::span<const float> genes);`

## Line 165

````cpp
/// out of its range: a size outside size_range, an elongation outside elongation_range, a hue
````

Before: `std::optional<LineGenes> genes_from(std::span<const float> genes);`

## Line 166

````cpp
/// outside [0, 1), a pattern outside [0, 1], a boldness outside boldness_range, a curiosity
````

Before: `std::optional<LineGenes> genes_from(std::span<const float> genes);`

## Line 167

````cpp
/// outside [0, 1], a sociability outside sociability_range, or a mutation factor outside
````

Before: `std::optional<LineGenes> genes_from(std::span<const float> genes);`

## Line 168

````cpp
/// mutation_range.
````

Before: `std::optional<LineGenes> genes_from(std::span<const float> genes);`

## Line 171

````cpp
/// `body` of a child: its hue turned, its pattern, size and elongation moved by normal steps of
````

Before: `Body drifted(const Body &body, std::mt19937 &random, float drift);`

## Line 172

````cpp
/// standard deviation `drift`, a draw of `random` each, in that order; the hue wraps around the
````

Before: `Body drifted(const Body &body, std::mt19937 &random, float drift);`

## Line 173

````cpp
/// wheel and every other gene stays within its range. With a drift of zero `body` itself, and
````

Before: `Body drifted(const Body &body, std::mt19937 &random, float drift);`

## Line 174

````cpp
/// nothing is drawn.
````

Before: `Body drifted(const Body &body, std::mt19937 &random, float drift);`

## Line 177

````cpp
/// `temperament` of a child: its boldness, curiosity and sociability moved by normal steps of
````

Before: `Temperament drifted(const Temperament &temperament, std::mt19937 &random, float drift);`

## Line 178

````cpp
/// standard deviation `drift`, a draw of `random` each, in that order, each kept within its
````

Before: `Temperament drifted(const Temperament &temperament, std::mt19937 &random, float drift);`

## Line 179

````cpp
/// range; its diligence is left as it is. With a drift of zero `temperament` itself, and
````

Before: `Temperament drifted(const Temperament &temperament, std::mt19937 &random, float drift);`

## Line 180

````cpp
/// nothing is drawn.
````

Before: `Temperament drifted(const Temperament &temperament, std::mt19937 &random, float drift);`

## Line 183

````cpp
/// `mutation` of a child, by the self-adaptation of evolution strategies (Schwefel): its chance
````

Before: `Mutation adapted(const Mutation &mutation, std::mt19937 &random, float adaptation);`

## Line 184

````cpp
/// and then its strength each multiplied by a log-normal step, `exp(adaptation * N(0, 1))`, a
````

Before: `Mutation adapted(const Mutation &mutation, std::mt19937 &random, float adaptation);`

## Line 185

````cpp
/// draw of `random` each, and kept within mutation_range. The exponential is kinetra::exp, the
````

Before: `Mutation adapted(const Mutation &mutation, std::mt19937 &random, float adaptation);`

## Line 186

````cpp
/// same on every platform. With an adaptation of zero `mutation` itself, and nothing is drawn.
````

Before: `Mutation adapted(const Mutation &mutation, std::mt19937 &random, float adaptation);`

## Line 189

````cpp
// namespace evo
````
