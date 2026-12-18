# Comments of include/kinetra/simulation/retrograde.h

Raw material, not published: the comments removed from `include/kinetra/simulation/retrograde.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Retrograde analysis of a finite game between an attacker, who wants to reach a won state,
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// and a defender, who wants to avoid it forever: the exact number of moves to the attacker's
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// win under best play by both, for every state at once. The results depend only on the game:
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// states are numbered and counted, never timed.
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// The value of a state the attacker never wins from: the defender can avoid every won state
````

Before: `inline constexpr std::uint16_t retrograde_never = std::numeric_limits<std::uint16_t>::max();`

## Line 19

````cpp
/// forever.
````

Before: `inline constexpr std::uint16_t retrograde_never = std::numeric_limits<std::uint16_t>::max();`

## Line 22

````cpp
/// A finite game whose states are numbered `0 .. state_count() - 1`, with these const members:
````

Before: `template <class G>`

## Line 23

````cpp
///
````

Before: `template <class G>`

## Line 24

````cpp
/// - `state_count()`: the number of states.
````

Before: `template <class G>`

## Line 25

````cpp
/// - `attacker_won(state)`: whether the attacker has won in `state`; the game ends there.
````

Before: `template <class G>`

## Line 26

````cpp
/// - `attacker_to_move(state)`: whether the attacker moves in `state`, else the defender.
````

Before: `template <class G>`

## Line 27

````cpp
///   Sides need not alternate.
````

Before: `template <class G>`

## Line 28

````cpp
/// - `successors(state, out)`: appends the states one move of the side to move can reach.
````

Before: `template <class G>`

## Line 29

````cpp
///   Repeats are allowed and count once. Called only for a state the attacker has not won,
````

Before: `template <class G>`

## Line 30

````cpp
///   which must have at least one successor.
````

Before: `template <class G>`

## Line 31

````cpp
/// - `predecessors(state, out)`: appends every state that has `state` among its successors.
````

Before: `template <class G>`

## Line 32

````cpp
///   Repeats are allowed and count once, and states the attacker has won may be listed: they
````

Before: `template <class G>`

## Line 33

````cpp
///   are ignored.
````

Before: `template <class G>`

## Line 34

````cpp
///
````

Before: `template <class G>`

## Line 35

````cpp
/// All of them must be deterministic and depend only on their arguments, and the two relations
````

Before: `template <class G>`

## Line 36

````cpp
/// must be each other's inverse; retrograde_analysis() cannot check the second.
````

Before: `template <class G>`

## Line 46

````cpp
/// The exact value of every state of `game`: the number of moves, by both sides, from the state
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 47

````cpp
/// to a state the attacker has won when the attacker wins as soon as it can and the defender
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 48

````cpp
/// delays it as long as it can; 0 in a won state, and `retrograde_never` where the defender
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 49

````cpp
/// can avoid every won state forever. Indexed by state; two bytes per state.
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 50

````cpp
///
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 51

````cpp
/// Works backwards from the won states, layer by layer: a state of the attacker is won in
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 52

````cpp
/// `d + 1` moves once one of its successors is won in `d`, a state of the defender once the
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 53

````cpp
/// last of its successors is. Every state enters the layers at most once, so the time is
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 54

````cpp
/// linear in the states and their moves. Memory beside the result: two bytes per state for
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 55

````cpp
/// the defender's count of unresolved successors and four per resolved state for the queue.
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 56

````cpp
///
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 57

````cpp
/// Throws std::invalid_argument for more than 2^32 - 1 states, a state out of range among
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 58

````cpp
/// successors or predecessors, a state the attacker has not won without successors, and a
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 59

````cpp
/// state with more than 65,535 distinct successors; std::overflow_error for a value of 65,535
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 60

````cpp
/// moves or more. Exceptions from the game pass through.
````

Before: `template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {`

## Line 62

````cpp
// the queue's entries; four bytes per state
````

Before: `const std::size_t count = game.state_count();`

## Line 63

````cpp
// a defender's unresolved successors
````

Before: `const std::size_t count = game.state_count();`

## Line 70

````cpp
// Sorted and without repeats, each in range, so a repeated move counts once.
````

Before: `const auto distinct = [&](const char *relation, std::size_t state) {`

## Line 83

````cpp
// Layer 0: the won states. The defender's states count their distinct successors, which
````

Before: `for (std::size_t state = 0; state < count; ++state) {`

## Line 84

````cpp
// all have to be won before the state is.
````

Before: `for (std::size_t state = 0; state < count; ++state) {`

## Line 104

````cpp
// The queue holds states in the order of their values, so the first successor of an
````

Before: `for (std::size_t head = 0; head < queue.size(); ++head) {`

## Line 105

````cpp
// attacker's state to resolve has the least value and the last of a defender's the most.
````

Before: `for (std::size_t head = 0; head < queue.size(); ++head) {`

## Line 114

````cpp
// resolved earlier, or won
````

Before: `if (!game.attacker_to_move(before) && --unresolved[before] != 0)`

## Line 126

````cpp
// namespace kinetra
````
