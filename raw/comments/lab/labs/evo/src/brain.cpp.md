# Comments of labs/evo/src/brain.cpp

Raw material, not published: the comments removed from `labs/evo/src/brain.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Where the genome keeps what: per hidden unit its sense weights then its bias, then per
````

Before: `constexpr std::size_t hidden_stride = senses::count + 1, output_stride = hidden_count + 1,`

## Line 13

````cpp
/// output its hidden weights then its bias; a mind's genes beside these after (evo::mind).
````

Before: `constexpr std::size_t hidden_stride = senses::count + 1, output_stride = hidden_count + 1,`

## Line 17

````cpp
/// x / (1 + |x|): between -1 and 1, the slope 1 at zero.
````

Before: `float squash(float x) {`

## Line 22

````cpp
/// The slope of squash() at `x`, from its value `y` there: (1 - |y|) squared.
````

Before: `float squash_slope(float y) {`

## Line 30

````cpp
/// The time constant of a gene, within [mind::least_time, mind::most_time]: exactly the least
````

Before: `float time_of(float gene) {`

## Line 31

````cpp
/// at a gene of zero.
````

Before: `float time_of(float gene) {`

## Line 37

````cpp
/// The sum of every hidden unit over the senses, as a reflex brain takes it.
````

Before: `Hidden sense_sums(const float *genome, const Senses &senses) {`

## Line 39

````cpp
// The units are summed side by side, sense by sense, and each sum still starts at its bias
````

Before: `Hidden sum;`

## Line 40

````cpp
// and adds its senses in their order, so every value is what one unit at a time gives;
````

Before: `Hidden sum;`

## Line 41

````cpp
// twelve sums apart keep the processor busy where one waits on each addition (#649).
````

Before: `Hidden sum;`

## Line 54

````cpp
/// What a mind's attention makes of the objects near: the query, each filled slot's key, its
````

Before: `struct Attention {`

## Line 55

````cpp
/// match squashed, its leaning 1 + squash(q . k) and weight, their total, and the attended
````

Before: `struct Attention {`

## Line 56

````cpp
/// value.
````

Before: `struct Attention {`

## Line 70

````cpp
// Nothing near: the attended value is zero, without the division 0 / 0.
````

Before: `if (!attention.any)`

## Line 93

````cpp
// Positive, ordered as the match is, and without an exponential.
````

Before: `attention.matched[j] = squash(match);`

## Line 108

````cpp
/// A mind's step: each unit's input, its sense terms first and in a reflex brain's order, then
````

Before: `struct Step {`

## Line 109

````cpp
/// its temperament, recurrent and attended terms, so that zero weights leave a reflex brain's
````

Before: `struct Step {`

## Line 110

````cpp
/// sum; and its state leaking toward it.
````

Before: `struct Step {`

## Line 137

````cpp
// (1 - a) * y + a * input, not y + a * (input - y): at a = 1 it is the input exactly.
````

Before: `step.state[h] = (1 - a) * earlier.units[h] + a * step.input[h];`

## Line 150

````cpp
/// The outputs that school teaches: forward and left.
````

Before: `constexpr std::size_t taught = 2;`

## Line 164

````cpp
/// One step of gradient descent on a mind's attention, `unit_delta` the error's gradient on
````

Before: `void learn_attention(float *genome, const Senses &senses, const Objects &objects, const Attention &attention,`

## Line 165

````cpp
/// each unit's input: the weights on the attended value, then the query's and the keys',
````

Before: `void learn_attention(float *genome, const Senses &senses, const Objects &objects, const Attention &attention,`

## Line 166

````cpp
/// each from the weights as they were before the step.
````

Before: `void learn_attention(float *genome, const Senses &senses, const Objects &objects, const Attention &attention,`

## Line 169

````cpp
// The gradient on the attended value, through the weights on it.
````

Before: `Object toward{};`

## Line 174

````cpp
// A second target (#633): the gradient of weight * |value - object|^2 on the value, its
````

Before: `if (attend)`

## Line 175

````cpp
// factor 2 left to `rate` as the action's is.
````

Before: `if (attend)`

## Line 182

````cpp
// Through w_j = s_j / sum: d/ds_j = (g . x_j - g . value) / sum; s_j = leaning_j^2 and
````

Before: `std::array<float, objects::slots> on_match{};`

## Line 183

````cpp
// leaning_j = 1 + squash(q . k_j).
````

Before: `std::array<float, objects::slots> on_match{};`

## Line 217

````cpp
// namespace
````

Before: `std::string_view brain_kind_name(BrainKind kind) {`

## Line 284

````cpp
// Temperament, recurrent and attention weights zero, and time constant genes zero: a time
````

Before: `genes.resize(mind::count, 0.f);`

## Line 285

````cpp
// constant of 1.
````

Before: `genes.resize(mind::count, 0.f);`

## Line 315

````cpp
// What reward made of the mind goes on as it was; only the units step.
````

Before: `thought.state = earlier;`

## Line 344

````cpp
// Backpropagation; the factor 2 of the squared error's gradient is left to `rate`.
````

Before: `std::array<float, taught> output_delta;`

## Line 361

````cpp
// A mind's unit passes its input on by its rate a; at a = 1 the step is a reflex brain's.
````

Before: `float delta = hidden_delta[h] * squash_slope(hidden[h]);`

## Line 397

````cpp
// Bounded, so that no rate and no life length runs a weight to infinity.
````

Before: `const float delta = std::clamp(state.reward + reward::discount * value_now - value_before,`

## Line 428

````cpp
// namespace evo
````
