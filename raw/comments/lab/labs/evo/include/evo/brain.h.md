# Comments of labs/evo/include/evo/brain.h

Raw material, not published: the comments removed from `labs/evo/include/evo/brain.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// What a creature perceives at one decision, as numbers without a unit, in its own frame:
````

Before: `namespace senses {`

## Line 14

````cpp
/// forward is the way it faces, left a quarter turn counterclockwise from that. sense()
````

Before: `namespace senses {`

## Line 15

````cpp
/// (evo/senses.h) fills it, for a creature of this lab and for a teacher alike.
````

Before: `namespace senses {`

## Line 16

````cpp
///
````

Before: `namespace senses {`

## Line 17

````cpp
/// | Index | Meaning |
````

Before: `namespace senses {`

## Line 18

````cpp
/// | --- | --- |
````

Before: `namespace senses {`

## Line 19

````cpp
/// | `attractor_forward`, `attractor_left` | Unit direction to the attractor, zero without one |
````

Before: `namespace senses {`

## Line 20

````cpp
/// | `attractor_near` | 1 at the attractor, 0 at the sense range and beyond |
````

Before: `namespace senses {`

## Line 21

````cpp
/// | `speed` | Own speed as a share of the top speed |
````

Before: `namespace senses {`

## Line 22

````cpp
/// | `hunger` | 0 with a full store of energy, 1 with an empty one |
````

Before: `namespace senses {`

## Line 23

````cpp
/// | `neighbors` + s | Nearness of the nearest moving body in sector s, 1 touching, 0 none |
````

Before: `namespace senses {`

## Line 24

````cpp
/// | `obstacles` + s | Nearness of the nearest fixed surface in sector s |
````

Before: `namespace senses {`

## Line 25

````cpp
/// | `hunters` + s | Nearness of the nearest hunter in sector s (evo::Role); a teacher has none |
````

Before: `namespace senses {`

## Line 26

````cpp
/// | `heard_forward`, `heard_left` | Unit direction to the loudest call heard, zero without one |
````

Before: `namespace senses {`

## Line 27

````cpp
/// | `heard_loud` | Its loudness: the caller's Action::call times its nearness within hearing range |
````

Before: `namespace senses {`

## Line 28

````cpp
///
````

Before: `namespace senses {`

## Line 29

````cpp
/// The eight sectors are the octants around the creature, counted counterclockwise from
````

Before: `namespace senses {`

## Line 30

````cpp
/// straight ahead: sector 0 is ahead to the left, sector 7 ahead to the right.
````

Before: `namespace senses {`

## Line 37

````cpp
// namespace senses
````

Before: `using Senses = std::array<float, senses::count>;`

## Line 39

````cpp
/// The senses of one decision (see evo::senses for the layout).
````

Before: `using Senses = std::array<float, senses::count>;`

## Line 42

````cpp
/// What a creature does until its next decision: the acceleration it wants in its own frame,
````

Before: `struct Action {`

## Line 43

````cpp
/// forward and to the left, each as a share of its largest acceleration in [-1, 1], and how
````

Before: `struct Action {`

## Line 44

````cpp
/// loud it calls, in [-1, 1]: above zero it calls, and others hear it; at zero or below it is
````

Before: `struct Action {`

## Line 45

````cpp
/// silent. A teacher is never heard calling, so a lesson's call is not taught.
````

Before: `struct Action {`

## Line 50

````cpp
/// Outputs of every brain: forward, left and call.
````

Before: `inline constexpr std::size_t output_count = 3;`

## Line 53

````cpp
/// Hidden units of every brain.
````

Before: `inline constexpr std::size_t hidden_count = 12;`

## Line 55

````cpp
/// Numbers in a reflex brain's genome: per hidden unit a weight for each sense and a bias, per
````

Before: `inline constexpr std::size_t gene_count =`

## Line 56

````cpp
/// output a weight for each hidden unit and a bias.
````

Before: `inline constexpr std::size_t gene_count =`

## Line 60

````cpp
/// The weights of a reflex brain, hidden layer first.
````

Before: `using Genome = std::array<float, gene_count>;`

## Line 63

````cpp
/// What a mind can attend to (#651): the objects nearest a creature, each as nine numbers in its
````

Before: `namespace objects {`

## Line 64

````cpp
/// own frame, as sense() fills them (evo/senses.h).
````

Before: `namespace objects {`

## Line 65

````cpp
///
````

Before: `namespace objects {`

## Line 66

````cpp
/// | Index | Meaning |
````

Before: `namespace objects {`

## Line 67

````cpp
/// | --- | --- |
````

Before: `namespace objects {`

## Line 68

````cpp
/// | `forward`, `left` | Unit direction to the object |
````

Before: `namespace objects {`

## Line 69

````cpp
/// | `near` | 1 touching, 0 at the sense range |
````

Before: `namespace objects {`

## Line 70

````cpp
/// | `closing` | How fast the gap between the two closes, as a share of the sensor's top speed; below zero
````

Before: `namespace objects {`

## Line 71

````cpp
/// while it opens | | `food`, `kin`, `stranger`, `hunter`, `fire` | 1 for the object's kind, 0 for the others
````

Before: `namespace objects {`

## Line 72

````cpp
/// |
````

Before: `namespace objects {`

## Line 73

````cpp
///
````

Before: `namespace objects {`

## Line 74

````cpp
/// `food` is what the sensor is drawn to (its attractor: food for a grazer, its prey for a
````

Before: `namespace objects {`

## Line 75

````cpp
/// hunter, where a teacher heads); `kin` a moving body of its own tribe, `stranger` one of
````

Before: `namespace objects {`

## Line 76

````cpp
/// another, `hunter` a hunter of any tribe; `fire` a camp's burning fire. Every object has
````

Before: `namespace objects {`

## Line 77

````cpp
/// exactly one kind; a slot without one is empty.
````

Before: `namespace objects {`

## Line 81

````cpp
// namespace objects
````

Before: `using Object = std::array<float, objects::count>;`

## Line 83

````cpp
/// One object a mind can attend to (see evo::objects).
````

Before: `using Object = std::array<float, objects::count>;`

## Line 85

````cpp
/// The objects nearest a creature at one decision, nearest first; the slots after the last
````

Before: `using Objects = std::array<Object, objects::slots>;`

## Line 86

````cpp
/// object are empty (all zero).
````

Before: `using Objects = std::array<Object, objects::slots>;`

## Line 89

````cpp
/// Whether `object` holds an object: whether one of its kind flags is set.
````

Before: `bool filled(const Object &object);`

## Line 92

````cpp
/// Which network a brain is (#651). A world's brains are all of one kind
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 93

````cpp
/// (WorldSettings::brain_kind).
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 94

````cpp
///
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 95

````cpp
/// - `reflex`: a feed-forward network that decides from what it senses now and remembers
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 96

````cpp
///   nothing; its genome is evo::Genome.
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 97

````cpp
/// - `mind`: a continuous-time recurrent network after Beer's minimal cognition. Each hidden
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 98

````cpp
///   unit holds a state `y` that leaks toward its input with a time constant of its own,
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 99

````cpp
///   `y = (1 - a) * y + a * input` with `a = 1 / tau` per decision, so slow units keep what
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 100

````cpp
///   was sensed for a while; the input adds recurrent weights on every unit's squashed state
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 101

````cpp
///   and four weights on the creature's temperament (evo::Mood), and attention: a query from
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 102

````cpp
///   the senses and a key per object weigh the objects near (evo::Objects), and their weighted
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 103

````cpp
///   sum is nine more inputs of every unit.
````

Before: `enum class BrainKind : std::uint8_t { reflex, mind };`

## Line 106

````cpp
/// The name of `kind` as the program's arguments and the lab's files spell it: `reflex` or
````

Before: `std::string_view brain_kind_name(BrainKind kind);`

## Line 107

````cpp
/// `mind`.
````

Before: `std::string_view brain_kind_name(BrainKind kind);`

## Line 109

````cpp
/// The kind that `name` spells, or nothing for any other word.
````

Before: `std::optional<BrainKind> brain_kind_named(std::string_view name);`

## Line 112

````cpp
/// The layout of a mind's genome, which starts with the reflex genome as it is, gene for gene,
````

Before: `namespace mind {`

## Line 113

````cpp
/// so that a reflex brain converts to a mind by appending (Brain::as()). After it, per hidden
````

Before: `namespace mind {`

## Line 114

````cpp
/// unit its four temperament weights, then per hidden unit a recurrent weight on each unit's
````

Before: `namespace mind {`

## Line 115

````cpp
/// squashed state, then per hidden unit the gene of its time constant. A gene `g` gives the
````

Before: `namespace mind {`

## Line 116

````cpp
/// time constant `least_time + (most_time - least_time) * min(g * g, 1)` decisions: 1 at
````

Before: `namespace mind {`

## Line 117

````cpp
/// `g = 0`, which a converted brain has, so that the unit takes its input at once, and 64 from
````

Before: `namespace mind {`

## Line 118

````cpp
/// `|g| = 1` on. The square is even, so a mutation away from zero either way makes a unit
````

Before: `namespace mind {`

## Line 119

````cpp
/// slower, and fine near 1: a step of the brain's mutation strength (0.12) gives about 1.9.
````

Before: `namespace mind {`

## Line 120

````cpp
/// Attention follows (step 2 of #651): per hidden unit a weight on each number of the
````

Before: `namespace mind {`

## Line 121

````cpp
/// attended value, then per part of the query a weight on each sense and a bias, then per
````

Before: `namespace mind {`

## Line 122

````cpp
/// part of the keys a weight on each number of an object and a bias.
````

Before: `namespace mind {`

## Line 123

````cpp
///
````

Before: `namespace mind {`

## Line 124

````cpp
/// The attention weight of object j is `(1 + squash(q . k_j))^2` over the sum of all filled
````

Before: `namespace mind {`

## Line 125

````cpp
/// slots', with `q` the query and `k_j` the object's key; an empty slot weighs zero, and with
````

Before: `namespace mind {`

## Line 126

````cpp
/// every slot empty the attended value is zero. A mind of step 1 (`first_count` genes, no
````

Before: `namespace mind {`

## Line 127

````cpp
/// slots) reads with every attention gene zero (mind_genes()).
````

Before: `namespace mind {`

## Line 138

````cpp
// namespace mind
````

Before: `std::optional<std::size_t> mind_genes(std::size_t slots);`

## Line 140

````cpp
/// Genes a stored mind with `slots` attention slots holds: mind::first_count for none (a mind
````

Before: `std::optional<std::size_t> mind_genes(std::size_t slots);`

## Line 141

````cpp
/// of #651's step 1), mind::count for mind::attention_slots, nothing for any other number.
````

Before: `std::optional<std::size_t> mind_genes(std::size_t slots);`

## Line 144

````cpp
/// Genes of a brain of `kind`: gene_count or mind::count.
````

Before: `std::size_t gene_count_of(BrainKind kind);`

## Line 147

````cpp
/// A creature's temperament as a mind's inputs: its boldness, curiosity, sociability and
````

Before: `using Mood = std::array<float, mind::temperament_inputs>;`

## Line 148

````cpp
/// diligence, each as its distance from the default (evo::mood_of), so that a creature of
````

Before: `using Mood = std::array<float, mind::temperament_inputs>;`

## Line 149

````cpp
/// today's temperament, a teacher and a converted brain feel zero.
````

Before: `using Mood = std::array<float, mind::temperament_inputs>;`

## Line 152

````cpp
/// Reward within a life (#651 step 3), a neuromodulator after dopamine: a critic learns what a
````

Before: `namespace reward {`

## Line 153

````cpp
/// mind's state is worth, the error of its expectation (temporal difference) gates a traced
````

Before: `namespace reward {`

## Line 154

````cpp
/// Hebbian change of the output weights of the brain the creature decides with. The constants
````

Before: `namespace reward {`

## Line 155

````cpp
/// of the rule, and what a creature is rewarded for (evo/world.h).
````

Before: `namespace reward {`

## Line 157

````cpp
/// The discount of the next decision's value, and the decay of an eligibility trace per decision.
````

Before: `inline constexpr float discount = 0.9f, trace_decay = 0.8f;`

## Line 159

````cpp
/// Bounds that keep a long life finite at any rate: the error is clamped to
````

Before: `inline constexpr float surprise_limit = 1, weight_limit = 8;`

## Line 160

````cpp
/// [-surprise_limit, surprise_limit] before it moves anything, and each output weight and
````

Before: `inline constexpr float surprise_limit = 1, weight_limit = 8;`

## Line 161

````cpp
/// critic number it moves to [-weight_limit, weight_limit]. A trace is bounded by itself (at
````

Before: `inline constexpr float surprise_limit = 1, weight_limit = 8;`

## Line 162

````cpp
/// most 1 / (1 - trace_decay) = 5 in size). The stored graduates' output weights stay below 1.6.
````

Before: `inline constexpr float surprise_limit = 1, weight_limit = 8;`

## Line 164

````cpp
/// Numbers of the critic (a weight per hidden unit and a bias) and of the traces (one per
````

Before: `inline constexpr std::size_t critic_count = hidden_count + 1, trace_count = output_count * (hidden_count + 1);`

## Line 165

````cpp
/// output weight and bias, output by output as in the genome).
````

Before: `inline constexpr std::size_t critic_count = hidden_count + 1, trace_count = output_count * (hidden_count + 1);`

## Line 167

````cpp
// namespace reward
````

Before: `struct MindState {`

## Line 169

````cpp
/// A mind's state within a life: the state of each hidden unit, zero at rest, and what reward
````

Before: `struct MindState {`

## Line 170

````cpp
/// has made of it (#651 step 3): the critic's weights, the output weights' eligibility traces,
````

Before: `struct MindState {`

## Line 171

````cpp
/// the reward collected since the last decision and the last temporal-difference error
````

Before: `struct MindState {`

## Line 172

````cpp
/// (`surprise`), all zero at birth. A creature carries it beside its learned brain
````

Before: `struct MindState {`

## Line 173

````cpp
/// (Creature::mind); a founder and a child start at rest. A reflex brain neither reads nor
````

Before: `struct MindState {`

## Line 174

````cpp
/// changes it.
````

Before: `struct MindState {`

## Line 184

````cpp
/// What the units of a mind in `state` pass on: each unit's state squashed, within one of
````

Before: `std::array<float, hidden_count> hidden_values(const MindState &state);`

## Line 185

````cpp
/// zero.
````

Before: `std::array<float, hidden_count> hidden_values(const MindState &state);`

## Line 188

````cpp
/// A creature's brain: a fixed network of senses::count inputs, hidden_count hidden units and
````

Before: `class Brain {`

## Line 189

````cpp
/// the three outputs of an Action, whose weights are its genome, of one BrainKind.
````

Before: `class Brain {`

## Line 190

````cpp
///
````

Before: `class Brain {`

## Line 191

````cpp
/// Every unit squashes its sum with x / (1 + |x|), which needs no function of the C library;
````

Before: `class Brain {`

## Line 192

````cpp
/// a mind's leak needs a division and products only: a brain decides the same on every
````

Before: `class Brain {`

## Line 193

````cpp
/// platform, bit for bit. A value type.
````

Before: `class Brain {`

## Line 196

````cpp
/// A reflex brain whose every weight is zero: it always decides to do nothing.
````

Before: `Brain() = default;`

## Line 198

````cpp
/// A reflex brain with the weights of `genome`.
````

Before: `explicit Brain(const Genome &genome) : genome_(genome.begin(), genome.end()) {}`

## Line 200

````cpp
/// A brain of `kind` with the genes `genes`. Throws std::invalid_argument unless there
````

Before: `Brain(BrainKind kind, std::vector<float> genes);`

## Line 201

````cpp
/// are gene_count_of(kind) of them.
````

Before: `Brain(BrainKind kind, std::vector<float> genes);`

## Line 203

````cpp
/// A reflex brain with every weight drawn uniformly from [-scale, scale), one draw of
````

Before: `static Brain random(std::mt19937 &random, float scale);`

## Line 204

````cpp
/// `random` per gene in genome order.
````

Before: `static Brain random(std::mt19937 &random, float scale);`

## Line 206

````cpp
/// A brain of `kind` for a school to teach: a reflex brain as random(random, scale); a mind
````

Before: `static Brain random(std::mt19937 &random, float scale, BrainKind kind);`

## Line 207

````cpp
/// draws the same genes first, then its attention's weights in genome order, with every
````

Before: `static Brain random(std::mt19937 &random, float scale, BrainKind kind);`

## Line 208

````cpp
/// temperament and recurrent weight zero and every time constant 1. The query and keys
````

Before: `static Brain random(std::mt19937 &random, float scale, BrainKind kind);`

## Line 209

````cpp
/// must not start at zero, where their gradient is zero too.
````

Before: `static Brain random(std::mt19937 &random, float scale, BrainKind kind);`

## Line 213

````cpp
/// The genes, gene_count_of(kind()) of them: for a mind in the order of evo::mind.
````

Before: `const std::vector<float> &genome() const { return genome_; }`

## Line 215

````cpp
/// This brain as a brain of `kind` that decides exactly as it does, bit for bit: a reflex
````

Before: `Brain as(BrainKind kind) const;`

## Line 216

````cpp
/// brain as a mind with every time constant 1 and every temperament, recurrent and attention
````

Before: `Brain as(BrainKind kind) const;`

## Line 217

````cpp
/// weight zero. A mind's sums add a reflex brain's terms in its order first and the new terms
````

Before: `Brain as(BrainKind kind) const;`

## Line 218

````cpp
/// after, so these zeros leave every sum as it was. A brain of `kind` is returned as it
````

Before: `Brain as(BrainKind kind) const;`

## Line 219

````cpp
/// is; a mind does not convert to a reflex brain (std::invalid_argument).
````

Before: `Brain as(BrainKind kind) const;`

## Line 222

````cpp
/// The action for `senses`; a mind decides from rest, with the mood of today's
````

Before: `Action decide(const Senses &senses) const;`

## Line 223

````cpp
/// temperament. Nonfinite senses give a nonfinite action.
````

Before: `Action decide(const Senses &senses) const;`

## Line 225

````cpp
/// The action for `senses` and the objects near, `state` the mind's state before it, which
````

Before: `Action decide(const Senses &senses, MindState &state, const Mood &mood,`

## Line 226

````cpp
/// becomes the state after it. A reflex brain leaves `state` alone and ignores `mood` and
````

Before: `Action decide(const Senses &senses, MindState &state, const Mood &mood,`

## Line 227

````cpp
/// `objects`.
````

Before: `Action decide(const Senses &senses, MindState &state, const Mood &mood,`

## Line 230

````cpp
/// What decide() computes on its way, for a view that draws a brain at work: the value of
````

Before: `struct Thought {`

## Line 231

````cpp
/// every hidden unit (its squashed state), each within one of zero; for a mind also what
````

Before: `struct Thought {`

## Line 232

````cpp
/// each unit leaks toward (its squashed input) and the state after the step, the attention
````

Before: `struct Thought {`

## Line 233

````cpp
/// weight of each object slot (zero for an empty one, together one while a slot is filled)
````

Before: `struct Thought {`

## Line 234

````cpp
/// and the attended value; and the action.
````

Before: `struct Thought {`

## Line 244

````cpp
/// A unit's time constant in decisions as a mind reads its gene (evo::mind), within
````

Before: `float time_constant(std::size_t unit) const;`

## Line 245

````cpp
/// [mind::least_time, mind::most_time]; 1 for a reflex brain.
````

Before: `float time_constant(std::size_t unit) const;`

## Line 247

````cpp
/// One step of gradient descent toward answering `senses` with the acceleration of
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 248

````cpp
/// `wanted`: every weight moves by `rate` against the gradient of the squared error, summed
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 249

````cpp
/// over forward and left. The call is not taught: its weights stay as they are, and
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 250

````cpp
/// `wanted.call` is ignored. A mind takes the step from `earlier`, its state held as a
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 251

````cpp
/// constant (truncation at one decision), and changes its sense, temperament and output
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 252

````cpp
/// weights and biases: its time constants and recurrent weights are left to evolution. A
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 253

````cpp
/// school (`Teaching::school`) also changes its attention: the weights on the attended
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 254

````cpp
/// value, the query's and the keys'; learning in a life leaves them alone. Returns that
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 255

````cpp
/// squared error as it was before the step.
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 256

````cpp
///
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 257

````cpp
/// A school may give a second target (#633), `attend`: the object a teacher's steering
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 258

````cpp
/// answered, which a mind's attention should weigh. Its squared error, the attended value
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 259

````cpp
/// less that object's numbers summed over all nine, times AttentionTarget::weight, is added
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 260

````cpp
/// to the error the step descends; it depends on the attention weights alone, so it moves
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 261

````cpp
/// only the query and the keys. Only a mind under `Teaching::school` takes it, and only
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 262

````cpp
/// for a filled slot; a reflex brain, a life and no target (the default) take the step
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 263

````cpp
/// as without one, bit for bit. The error returned is the action's alone.
````

Before: `enum class Teaching : std::uint8_t { life, school };`

## Line 266

````cpp
/// The slot of `objects` to attend to.
````

Before: `std::size_t slot{};`

## Line 268

````cpp
/// The weight of its squared error beside the action's, finite and not negative.
````

Before: `float weight{};`

## Line 274

````cpp
/// A copy in which each gene changed with probability `chance` by a normal value of
````

Before: `Brain mutated(std::mt19937 &random, float chance, float strength) const;`

## Line 275

````cpp
/// standard deviation `strength` (kinetra::standard_normal). Each gene takes one uniform
````

Before: `Brain mutated(std::mt19937 &random, float chance, float strength) const;`

## Line 276

````cpp
/// draw of `random`, in the order of genome(), and a changed gene the draws of its normal
````

Before: `Brain mutated(std::mt19937 &random, float chance, float strength) const;`

## Line 277

````cpp
/// value.
````

Before: `Brain mutated(std::mt19937 &random, float chance, float strength) const;`

## Line 279

````cpp
/// One step of reward learning of a mind (evo::reward), after it decided from `earlier`
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 280

````cpp
/// to `state` and did `done`: with `h` the hidden values of `state` and `h_prev` those of
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 281

````cpp
/// `earlier`, the critic's value `V = c . h + c0` and `V_prev = c . h_prev + c0`, the error
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 282

````cpp
/// `delta = state.reward + discount * V - V_prev`, clamped to reward::surprise_limit. Each
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 283

````cpp
/// output weight and bias moves by
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 284

````cpp
/// `rate * delta` times its trace, the critic by `rate * delta * h_prev` (its bias by
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 285

````cpp
/// `rate * delta`); then each trace decays by trace_decay and adds the output it belongs to
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 286

````cpp
/// (as `done` has it) times its hidden value (1 for a bias). A moved weight or critic number
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 287

````cpp
/// is clamped to reward::weight_limit. The reward is spent (zero)
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 288

````cpp
/// and `delta` kept as `state.surprise`. Only + - * and the squash; a reflex brain is left
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 289

````cpp
/// as it is.
````

Before: `void reinforce(const MindState &earlier, MindState &state, const Action &done, float rate);`

## Line 297

````cpp
// namespace evo
````
