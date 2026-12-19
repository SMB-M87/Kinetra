# Comments of labs/i4sim/include/i4sim/simulation/detail/production.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/production.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The factory's production: producers with their queues, open and completed products, and
````

Before: `class Production {`

## Line 17

````cpp
/// the random workload. A product moves through `ProductState`: it waits for a producer
````

Before: `class Production {`

## Line 18

````cpp
/// and a mover, is transported, queues, is processed one recipe step after another, and
````

Before: `class Production {`

## Line 19

````cpp
/// completes when its recipe is done.
````

Before: `class Production {`

## Line 20

````cpp
///
````

Before: `class Production {`

## Line 21

````cpp
/// Products keep their mover until they complete. A producer queue holds at most the
````

Before: `class Production {`

## Line 22

````cpp
/// blueprint's `producer_max_queue` products; only its head occupies the processing goal.
````

Before: `class Production {`

## Line 25

````cpp
/// One producer per blueprint producer; `seed` seeds the workload generator.
````

Before: `Production(const Blueprint &blueprint, std::uint32_t seed);`

## Line 28

````cpp
/// All producers, in blueprint order.
````

Before: `const std::vector<Producer> &producers() const { return producers_; }`

## Line 30

````cpp
/// Open products; completed ones leave this list at the end of their tick.
````

Before: `const std::vector<Product> &products() const { return products_; }`

## Line 32

````cpp
/// The completed products, in the order they completed.
````

Before: `const std::vector<Product> &completed_products() const { return completed_products_; }`

## Line 34

````cpp
/// Products whose recipe completed.
````

Before: `std::uint64_t completed() const { return completed_; }`

## Line 37

````cpp
/// Opens a product of `kind` at `tick` and returns its id. Throws std::runtime_error
````

Before: `std::uint64_t add_product(ProductKind kind, std::size_t movers, std::uint64_t tick);`

## Line 38

````cpp
/// when as many products are open as there are movers (at least one).
````

Before: `std::uint64_t add_product(ProductKind kind, std::size_t movers, std::uint64_t tick);`

## Line 40

````cpp
/// Opens one random product while fewer products than `movers` are open.
````

Before: `void generate(std::size_t movers, std::uint64_t tick);`

## Line 42

````cpp
/// Blocks or unblocks a producer. Throws std::out_of_range for an unknown producer.
````

Before: `void toggle_producer(std::size_t index);`

## Line 44

````cpp
/// Adds `moved` millimeters to the transport distance of open product `product`.
````

Before: `void add_distance(std::uint64_t product, float moved);`

## Line 46

````cpp
/// One production tick: counts idle producers, advances every open product, and
````

Before: `void update(Goals &goals);`

## Line 47

````cpp
/// removes the completed ones.
````

Before: `void update(Goals &goals);`

## Line 50

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 51

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 53

````cpp
/// `movers` is the fleet's size, which a product's mover must fit.
````

Before: `void restore_state(kinetra::StateReader &in, std::size_t movers);`

## Line 57

````cpp
/// Every interaction of `Interaction`, which ends with `remove_assy`.
````

Before: `static constexpr std::size_t interaction_count = std::size_t(Interaction::remove_assy) + 1;`

## Line 59

````cpp
/// Every kind of `ProductKind`, which ends with `personalized`.
````

Before: `static constexpr std::size_t product_kind_count = std::size_t(ProductKind::personalized) + 1;`

## Line 63

````cpp
/// Per interaction, the producers whose model supports it, ascending. A producer's model
````

Before: `std::array<std::vector<std::size_t>, interaction_count> supporting_;`

## Line 64

````cpp
/// never changes, so schedule() visits only these, in the order the loop over every
````

Before: `std::array<std::vector<std::size_t>, interaction_count> supporting_;`

## Line 65

````cpp
/// producer would have chosen among them.
````

Before: `std::array<std::vector<std::size_t>, interaction_count> supporting_;`

## Line 70

````cpp
/// DEPARTURE CHECK: tick since which the head product's mover, by product id, has
````

Before: `std::map<std::uint64_t, std::uint64_t> departure_waits_;`

## Line 71

````cpp
/// waited for a checked departure route.
````

Before: `std::map<std::uint64_t, std::uint64_t> departure_waits_;`

## Line 73

````cpp
/// allocate_mover()'s free movers by distance and index; kept for its storage.
````

Before: `std::vector<std::pair<float, std::size_t>> candidates_;`

## Line 75

````cpp
/// Counts the changes of what schedule()'s search for a producer reads of the producers: a
````

Before: `std::uint64_t availability_{1};`

## Line 76

````cpp
/// queue that gained or lost a product, a producer blocked or unblocked. It starts at one,
````

Before: `std::uint64_t availability_{1};`

## Line 77

````cpp
/// so that zero in unavailable_at_ matches no count.
````

Before: `std::uint64_t availability_{1};`

## Line 79

````cpp
/// Per product kind and recipe step, the count of availability_ at which schedule() last
````

Before: `std::array<std::vector<std::uint64_t>, product_kind_count> unavailable_at_;`

## Line 80

````cpp
/// found every producer that supports the step blocked, full or with a blocked processing
````

Before: `std::array<std::vector<std::uint64_t>, product_kind_count> unavailable_at_;`

## Line 81

````cpp
/// goal; zero before the first. While the count is still that one, a waiting product of
````

Before: `std::array<std::vector<std::uint64_t>, product_kind_count> unavailable_at_;`

## Line 82

````cpp
/// that kind at that step is not scheduled: schedule() would find the same. Each kind has
````

Before: `std::array<std::vector<std::uint64_t>, product_kind_count> unavailable_at_;`

## Line 83

````cpp
/// an entry per step of its recipe; a step beyond it has none, and schedule() rejects it.
````

Before: `std::array<std::vector<std::uint64_t>, product_kind_count> unavailable_at_;`

## Line 85

````cpp
/// `product`'s entry of unavailable_at_, or null when its kind or step has none.
````

Before: `std::uint64_t *unavailable_at(const Product &product) {`

## Line 93

````cpp
/// Appends `product` to `producer`'s queue, or removes it. Every change of a queue goes
````

Before: `void enqueue(Producer &producer, std::uint64_t product);`

## Line 94

````cpp
/// through these two, which count it in availability_.
````

Before: `void enqueue(Producer &producer, std::uint64_t product);`

## Line 100

````cpp
/// Declared inline so that GCC inlines it into update(), whose loop calls it for every
````

Before: `inline void update_product(Product &product, Goals &goals);`

## Line 101

````cpp
/// product every tick: with vector queues it no longer did, at about 10 instructions a
````

Before: `inline void update_product(Product &product, Goals &goals);`

## Line 102

````cpp
/// call. Only production.cpp defines and calls it.
````

Before: `inline void update_product(Product &product, Goals &goals);`

## Line 104

````cpp
/// Sends the mover of a queued product, or of one rescheduled away from a processing
````

Before: `bool approach(Product &product, Mover &mover, Producer &producer, Goals &goals);`

## Line 105

````cpp
/// place, to the processing goal once the product heads the queue, or keeps it at its
````

Before: `bool approach(Product &product, Mover &mover, Producer &producer, Goals &goals);`

## Line 106

````cpp
/// holding place; false while the product does not head it or DEPARTURE CHECK holds the
````

Before: `bool approach(Product &product, Mover &mover, Producer &producer, Goals &goals);`

## Line 107

````cpp
/// mover back.
````

Before: `bool approach(Product &product, Mover &mover, Producer &producer, Goals &goals);`

## Line 109

````cpp
/// The route a product's mover takes to `goal` when the product heads the queue: for an
````

Before: `std::optional<std::vector<Vec2>> departure_route(const Product &product, const Mover &mover, Vec2 goal,`

## Line 110

````cpp
/// idle mover a route checked against stationary movers when one exists, nothing while
````

Before: `std::optional<std::vector<Vec2>> departure_route(const Product &product, const Mover &mover, Vec2 goal,`

## Line 111

````cpp
/// DEPARTURE CHECK keeps it waiting for one, and otherwise an empty route, which the
````

Before: `std::optional<std::vector<Vec2>> departure_route(const Product &product, const Mover &mover, Vec2 goal,`

## Line 112

````cpp
/// caller plans as usual: without a checked route when the setting is off or the wait
````

Before: `std::optional<std::vector<Vec2>> departure_route(const Product &product, const Mover &mover, Vec2 goal,`

## Line 113

````cpp
/// is over, and for a mover that is not idle (still driving, or unreachable). Only an
````

Before: `std::optional<std::vector<Vec2>> departure_route(const Product &product, const Mover &mover, Vec2 goal,`

## Line 114

````cpp
/// idle mover's wait is kept, and only with the setting; any other drops it.
````

Before: `std::optional<std::vector<Vec2>> departure_route(const Product &product, const Mover &mover, Vec2 goal,`

## Line 119

````cpp
// namespace i4sim::detail
````
