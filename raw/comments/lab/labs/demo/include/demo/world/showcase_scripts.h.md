# Comments of labs/demo/include/demo/world/showcase_scripts.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/showcase_scripts.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// When the agents of a shuttle turn toward their next stop.
````

Before: `enum class Turn {`

## Line 20

````cpp
/// All at once, when every agent has held for the pause (as i4sim's showcase scenes do).
````

Before: `together,`

## Line 22

````cpp
/// Each agent on its own, when it has held for the pause.
````

Before: `alone,`

## Line 26

````cpp
/// A closed loop that a lure travels at a fixed speed, for a FollowScript.
````

Before: `struct Lure {`

## Line 28

````cpp
/// Corners of the loop in world units, at least two; the last one connects to the first.
````

Before: `std::vector<kinetra::Vec2> loop;`

## Line 30

````cpp
/// Units per second along the loop.
````

Before: `float speed{};`

## Line 32

````cpp
/// Where the lure starts, as a distance along the loop in world units.
````

Before: `float start{};`

## Line 36

````cpp
/// An agent's place behind a lure, for a FollowScript.
````

Before: `struct Slot {`

## Line 38

````cpp
/// Index into the lures.
````

Before: `std::size_t lure{};`

## Line 40

````cpp
/// Offset from the lure in world units: in the lure's frame (x ahead, y to its left) when
````

Before: `kinetra::Vec2 offset;`

## Line 41

````cpp
/// the script rotates slots, in the world's frame otherwise.
````

Before: `kinetra::Vec2 offset;`

## Line 45

````cpp
/// How a FollowScript keeps its agents in their slots in one update (#247, step 12): by default
````

Before: `struct SlotKeeping {`

## Line 46

````cpp
/// agent i owns slot i and is sent to it every quarter second.
````

Before: `struct SlotKeeping {`

## Line 48

````cpp
/// At every command, the agents of each lure take its slots by the least total squared
````

Before: `bool assign{};`

## Line 49

````cpp
/// distance from where they stand to where the slots are (kinetra::min_cost_assignment()).
````

Before: `bool assign{};`

## Line 51

````cpp
/// With `assign`: the agents hold their slots by velocity (FollowScript::tracking_velocity()),
````

Before: `bool track{};`

## Line 52

````cpp
/// which their steering reads, and get no leg; without, each is sent to its slot as before.
````

Before: `bool track{};`

## Line 54

````cpp
/// With `assign`: where each agent's body stands, one per agent.
````

Before: `std::span<const kinetra::Vec2> positions;`

## Line 58

````cpp
// The three scripts of a Showcase, one alternative each of its std::variant. A script decides
````

Before: `class ShuttleScript {`

## Line 59

````cpp
// which agents start a leg in an update and where they go; the ShowcaseLegs it is handed keep
````

Before: `class ShuttleScript {`

## Line 60

````cpp
// what all three share (the time held, the user's release, the agents commanded) and start
````

Before: `class ShuttleScript {`

## Line 61

````cpp
// the leg. Agent i of the simulation is agent i of a script. Distances are world units, times
````

Before: `class ShuttleScript {`

## Line 62

````cpp
// simulated seconds. Value types: a copy is an independent script.
````

Before: `class ShuttleScript {`

## Line 64

````cpp
/// Agents cycle through their own stops and wait at each one.
````

Before: `class ShuttleScript {`

## Line 67

````cpp
/// Agent i cycles through `stops[i]`, starting at its first stop, and waits `pause`
````

Before: `ShuttleScript(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 68

````cpp
/// seconds at each stop; `turn` says whether agents turn together or alone. The agents
````

Before: `ShuttleScript(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 69

````cpp
/// hold at their first stop for the whole pause already, so the first update sends
````

Before: `ShuttleScript(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 70

````cpp
/// every agent to its second stop at once. Throws std::invalid_argument for a negative
````

Before: `ShuttleScript(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 71

````cpp
/// or non-finite pause, then for an agent with fewer than two stops or a non-finite stop.
````

Before: `ShuttleScript(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 74

````cpp
/// Number of agents.
````

Before: `std::size_t agent_count() const { return stops_.size(); }`

## Line 76

````cpp
/// Seconds an agent waits at a stop.
````

Before: `float pause() const { return pause_; }`

## Line 78

````cpp
/// The stop that agent `index` heads for or holds at. Throws std::out_of_range for an
````

Before: `kinetra::Vec2 stop(std::size_t index) const { return stops_.at(index)[next_.at(index)]; }`

## Line 79

````cpp
/// index beyond agent_count().
````

Before: `kinetra::Vec2 stop(std::size_t index) const { return stops_.at(index)[next_.at(index)]; }`

## Line 81

````cpp
/// All stops of agent `index`, in the order it visits them (#255). Throws
````

Before: `std::span<const kinetra::Vec2> stops(std::size_t index) const { return stops_.at(index); }`

## Line 82

````cpp
/// std::out_of_range for an index beyond agent_count().
````

Before: `std::span<const kinetra::Vec2> stops(std::size_t index) const { return stops_.at(index); }`

## Line 85

````cpp
/// Sends on, after `dt` more seconds, the agents whose pause is over: together, the
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs);`

## Line 86

````cpp
/// group of agents `legs` does not release once every one of them holds, with an awake
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs);`

## Line 87

````cpp
/// one among them, and the group has held for the pause, each to the group's next stop;
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs);`

## Line 88

````cpp
/// alone, every agent that has held for the pause, to its own next stop.
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs);`

## Line 93

````cpp
/// Per agent, the index into its stops of the stop it heads for or holds at.
````

Before: `std::vector<std::size_t> next_;`

## Line 97

````cpp
/// Together: seconds every agent has held at once.
````

Before: `float group_held_;`

## Line 99

````cpp
/// Together: the shared turns so far; a turn sends its agents to this stop of their lists.
````

Before: `std::size_t turns_{};`

## Line 102

````cpp
/// Sends agent `index` to its next stop, unless it is dormant.
````

Before: `void send(std::size_t index, Agent &agent, ShowcaseLegs &legs);`

## Line 106

````cpp
/// Agents travel to random points of an area and wait at each one.
````

Before: `class RoamScript {`

## Line 109

````cpp
/// `agents` agents each travel to a random point of `area`, hold there for `pause`
````

Before: `RoamScript(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 110

````cpp
/// seconds and choose the next point; the points come from `seed`. The agents hold for
````

Before: `RoamScript(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 111

````cpp
/// the whole pause already, so the first update sends them all. Throws
````

Before: `RoamScript(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 112

````cpp
/// std::invalid_argument for a negative or non-finite pause, then for an area that is
````

Before: `RoamScript(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 113

````cpp
/// not finite or empty.
````

Before: `RoamScript(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 116

````cpp
/// Number of agents.
````

Before: `std::size_t agent_count() const { return agents_; }`

## Line 118

````cpp
/// Seconds an agent waits at a point.
````

Before: `float pause() const { return pause_; }`

## Line 121

````cpp
/// Sends every agent that has held for the pause to the next random point; the points
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs);`

## Line 122

````cpp
/// are drawn in agent order, x before y, only for the agents sent.
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs);`

## Line 132

````cpp
/// Agents follow slots behind lures that travel closed loops.
````

Before: `class FollowScript {`

## Line 135

````cpp
/// Agent i follows `slots[i]` of `lures`. Every quarter second each agent is sent to its
````

Before: `FollowScript(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 136

````cpp
/// slot, half a second ahead of its lure's motion, starting with the first update; with
````

Before: `FollowScript(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 137

````cpp
/// `rotate` the offsets turn with the lure's heading, as in a formation. Throws
````

Before: `FollowScript(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 138

````cpp
/// std::invalid_argument for a lure with fewer than two corners, a loop of zero length,
````

Before: `FollowScript(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 139

````cpp
/// a negative or non-finite speed, or a slot that names no lure.
````

Before: `FollowScript(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 142

````cpp
/// Number of agents.
````

Before: `std::size_t agent_count() const { return slots_.size(); }`

## Line 144

````cpp
/// Current position of lure `index`. Throws std::out_of_range for another index.
````

Before: `kinetra::Vec2 lure_position(std::size_t index) const;`

## Line 146

````cpp
/// Number of lures.
````

Before: `std::size_t lure_count() const { return lures_.size(); }`

## Line 148

````cpp
/// The corners of lure `index`'s loop (#255). Throws std::out_of_range for another index.
````

Before: `std::span<const kinetra::Vec2> lure_loop(std::size_t index) const { return lures_.at(index).loop; }`

## Line 150

````cpp
/// The slot agent `index` holds: slot `index` until an update with SlotKeeping::assign
````

Before: `std::size_t slot_of(std::size_t index) const { return slot_of_.at(index); }`

## Line 151

````cpp
/// assigns another of its lure's slots (#247, step 12). Throws std::out_of_range for an
````

Before: `std::size_t slot_of(std::size_t index) const { return slot_of_.at(index); }`

## Line 152

````cpp
/// index beyond the slots.
````

Before: `std::size_t slot_of(std::size_t index) const { return slot_of_.at(index); }`

## Line 154

````cpp
/// Where agent `index` heads now: its slot, half a second ahead of its lure. Throws
````

Before: `kinetra::Vec2 slot_target(std::size_t index) const;`

## Line 155

````cpp
/// std::out_of_range for an index beyond the slots.
````

Before: `kinetra::Vec2 slot_target(std::size_t index) const;`

## Line 157

````cpp
/// Where agent `index`'s slot is now, at its lure's current position (#247, step 12).
````

Before: `kinetra::Vec2 slot_position(std::size_t index) const;`

## Line 158

````cpp
/// Throws std::out_of_range for an index beyond the slots.
````

Before: `kinetra::Vec2 slot_position(std::size_t index) const;`

## Line 160

````cpp
/// The velocity that holds agent `index` in its slot, for an agent at `position` whose top
````

Before: `kinetra::Vec2 tracking_velocity(std::size_t index, kinetra::Vec2 position, float max_speed) const;`

## Line 161

````cpp
/// speed is `max_speed` (kinetra::track_slot()): the slot's velocity, its displacement over
````

Before: `kinetra::Vec2 tracking_velocity(std::size_t index, kinetra::Vec2 position, float max_speed) const;`

## Line 162

````cpp
/// the quarter second centered on now divided by it, plus tracking_gain times the offset from
````

Before: `kinetra::Vec2 tracking_velocity(std::size_t index, kinetra::Vec2 position, float max_speed) const;`

## Line 163

````cpp
/// `position` to slot_position(), capped at `max_speed`. Throws std::out_of_range for an
````

Before: `kinetra::Vec2 tracking_velocity(std::size_t index, kinetra::Vec2 position, float max_speed) const;`

## Line 164

````cpp
/// index beyond the slots, and what kinetra::track_slot() throws.
````

Before: `kinetra::Vec2 tracking_velocity(std::size_t index, kinetra::Vec2 position, float max_speed) const;`

## Line 167

````cpp
/// Moves the lures on by `dt` seconds and, every quarter second, sends every agent that
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 168

````cpp
/// `legs` does not release to its slot. A command is due a quarter second after the last
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 169

````cpp
/// one was due, not after the tick that gave it, so four commands per second at every tick
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 170

````cpp
/// rate (#244, S5). With `keeping.assign`, a command first assigns the slots, and with
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 171

````cpp
/// `keeping.track` sends no agent: each holds its slot by tracking_velocity(). Throws
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 172

````cpp
/// std::invalid_argument when a command assigns and `keeping.positions` does not hold one
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 173

````cpp
/// finite position per slot.
````

Before: `void update(float dt, std::span<Agent> agents, ShowcaseLegs &legs, const SlotKeeping &keeping = {});`

## Line 176

````cpp
/// Rate, per second, at which an agent that tracks its slot closes its offset from it
````

Before: `static constexpr float tracking_gain = 2;`

## Line 177

````cpp
/// (kinetra::SlotTracking::gain).
````

Before: `static constexpr float tracking_gain = 2;`

## Line 179

````cpp
/// Share of the current assignment's total cost by which a new assignment must be cheaper
````

Before: `static constexpr double reassign_margin = 0.1;`

## Line 180

````cpp
/// to replace it, so agents do not swap slots for a hair (the design's D8).
````

Before: `static constexpr double reassign_margin = 0.1;`

## Line 184

````cpp
/// Seconds between two commands of a following agent.
````

Before: `static constexpr float follow_interval = 0.25f;`

## Line 186

````cpp
/// Seconds of its lure's travel by which a following agent's target leads the lure.
````

Before: `static constexpr float follow_lead = 0.5f;`

## Line 192

````cpp
/// Per agent, the index of the slot it holds; a permutation that keeps each agent among its
````

Before: `std::vector<std::size_t> slot_of_;`

## Line 193

````cpp
/// first slot's lure.
````

Before: `std::vector<std::size_t> slot_of_;`

## Line 195

````cpp
/// Per lure, the length of its loop and of each of its segments, the one from corner i to
````

Before: `std::vector<float> loop_lengths_;`

## Line 196

````cpp
/// the next: kept, as each command reads them for every slot.
````

Before: `std::vector<float> loop_lengths_;`

## Line 199

````cpp
/// How far along its loop each lure is, kept within one lap, so a long run keeps its
````

Before: `std::vector<float> travelled_;`

## Line 200

````cpp
/// precision.
````

Before: `std::vector<float> travelled_;`

## Line 202

````cpp
/// Seconds until the next command; in double, so that the remainder it keeps does not
````

Before: `double command_due_{};`

## Line 203

````cpp
/// drift by a float's rounding per command.
````

Before: `double command_due_{};`

## Line 206

````cpp
/// Whether a command is due after `dt` more seconds, as update() describes.
````

Before: `bool command_due(float dt);`

## Line 209

````cpp
/// Position and unit direction of lure `lure` after `distance` units along its loop.
````

Before: `std::pair<kinetra::Vec2, kinetra::Vec2> along(std::size_t lure, float distance) const;`

## Line 211

````cpp
/// Where slot `slot` is when its lure has travelled `ahead` units beyond its current place.
````

Before: `kinetra::Vec2 slot_at(std::size_t slot, float ahead) const;`

## Line 213

````cpp
/// Assigns each lure's slots to the agents that hold them, by least total squared distance
````

Before: `void assign(std::span<const kinetra::Vec2> positions);`

## Line 214

````cpp
/// from `positions`, where that lowers the lure's total cost by more than reassign_margin.
````

Before: `void assign(std::span<const kinetra::Vec2> positions);`

## Line 217

````cpp
// namespace demo
````
