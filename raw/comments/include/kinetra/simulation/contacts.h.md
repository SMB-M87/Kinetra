# Comments of include/kinetra/simulation/contacts.h

Raw material, not published: the comments removed from `include/kinetra/simulation/contacts.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Two things that touch, by the ids the application gives them (an index into its bodies,
````

Before: `struct ContactPair {`

## Line 14

````cpp
/// or a border numbered after them). Unordered: a ContactTracker reports every pair with
````

Before: `struct ContactPair {`

## Line 15

````cpp
/// `first < second`.
````

Before: `struct ContactPair {`

## Line 22

````cpp
/// Which contacts start and which end from one tick to the next.
````

Before: `class ContactTracker {`

## Line 23

````cpp
///
````

Before: `class ContactTracker {`

## Line 24

````cpp
/// Each tick the application passes every pair that touches to update(); the tracker compares
````

Before: `class ContactTracker {`

## Line 25

````cpp
/// them with the pairs of the previous update() and reports the pairs that started touching
````

Before: `class ContactTracker {`

## Line 26

````cpp
/// and those that stopped. It holds no geometry: what touching means, and which ids name what,
````

Before: `class ContactTracker {`

## Line 27

````cpp
/// is the application's. Ids are compared as given, so an id must name the same thing from
````

Before: `class ContactTracker {`

## Line 28

````cpp
/// one tick to the next for a contact to continue.
````

Before: `class ContactTracker {`

## Line 29

````cpp
///
````

Before: `class ContactTracker {`

## Line 30

````cpp
/// Every list is in ascending pair order, (first, second) compared in turn, whatever the order
````

Before: `class ContactTracker {`

## Line 31

````cpp
/// of the input: equal input gives equal output on every platform. The tracker keeps its
````

Before: `class ContactTracker {`

## Line 32

````cpp
/// buffers from one tick to the next, so a steady number of contacts allocates nothing.
````

Before: `class ContactTracker {`

## Line 35

````cpp
/// Takes the pairs that touch in this tick. A pair and its reverse are one contact, and a
````

Before: `void update(std::span<const ContactPair> touching);`

## Line 36

````cpp
/// pair listed twice counts once. Throws std::invalid_argument, before changing anything,
````

Before: `void update(std::span<const ContactPair> touching);`

## Line 37

````cpp
/// for a pair of an id with itself.
````

Before: `void update(std::span<const ContactPair> touching);`

## Line 40

````cpp
/// The pairs that touch since the last update(), ascending.
````

Before: `std::span<const ContactPair> touching() const { return touching_; }`

## Line 42

````cpp
/// The pairs of the last update() that did not touch in the one before, ascending.
````

Before: `std::span<const ContactPair> started() const { return started_; }`

## Line 44

````cpp
/// The pairs of the update() before the last that do not touch in the last, ascending.
````

Before: `std::span<const ContactPair> ended() const { return ended_; }`

## Line 46

````cpp
/// Whether `a` and `b` touch since the last update(), in either order.
````

Before: `bool touching(std::size_t a, std::size_t b) const;`

## Line 49

````cpp
/// Forgets every contact without reporting it as ended: the next update() reports each of
````

Before: `void clear();`

## Line 50

````cpp
/// its pairs as started. For a new run, or when the ids change meaning.
````

Before: `void clear();`

## Line 53

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 54

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 56

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 57

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 67

````cpp
// namespace kinetra
````
