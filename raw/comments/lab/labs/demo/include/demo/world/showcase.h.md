# Comments of labs/demo/include/demo/world/showcase.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/showcase.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The script of a Demo showcase: it tells the agents of an authored scenario where to go
````

Before: `class Showcase {`

## Line 19

````cpp
/// next, so its motion repeats without input. It commands agents only through
````

Before: `class Showcase {`

## Line 20

````cpp
/// Agent::retarget(), and each agent must hold on arrival (Agent::hold_on_arrival()), which
````

Before: `class Showcase {`

## Line 21

````cpp
/// is how the script sees that a leg has ended. Agent i of the simulation is agent i here.
````

Before: `class Showcase {`

## Line 22

````cpp
/// The script is one of a closed set held in a std::variant (ShuttleScript, RoamScript,
````

Before: `class Showcase {`

## Line 23

````cpp
/// FollowScript); the ShowcaseLegs beside it keep what the three share: the time each agent
````

Before: `class Showcase {`

## Line 24

````cpp
/// held, the user's release and the agents commanded.
````

Before: `class Showcase {`

## Line 25

````cpp
///
````

Before: `class Showcase {`

## Line 26

````cpp
/// Distances are world units, times simulated seconds. A value type: a copy is an
````

Before: `class Showcase {`

## Line 27

````cpp
/// independent script.
````

Before: `class Showcase {`

## Line 30

````cpp
/// Agent i cycles through `stops[i]`, starting at its first stop, and waits `pause`
````

Before: `static Showcase shuttle(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 31

````cpp
/// seconds at each stop; `turn` says whether agents turn together or alone. The first
````

Before: `static Showcase shuttle(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 32

````cpp
/// update() sends every agent to its second stop at once. Throws std::invalid_argument
````

Before: `static Showcase shuttle(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 33

````cpp
/// for an agent with fewer than two stops, a non-finite stop or a negative or
````

Before: `static Showcase shuttle(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 34

````cpp
/// non-finite pause.
````

Before: `static Showcase shuttle(std::vector<std::vector<kinetra::Vec2>> stops, Turn turn, float pause);`

## Line 36

````cpp
/// `agents` agents each travel to a random point of `area`, hold there for `pause`
````

Before: `static Showcase roam(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 37

````cpp
/// seconds and choose the next point; the points come from `seed`. Throws
````

Before: `static Showcase roam(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 38

````cpp
/// std::invalid_argument for an empty area or a negative or non-finite pause.
````

Before: `static Showcase roam(std::size_t agents, kinetra::Aabb area, float pause, std::uint32_t seed);`

## Line 40

````cpp
/// Agent i follows `slots[i]` of `lures`. Every quarter second each agent is sent to its
````

Before: `static Showcase follow(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 41

````cpp
/// slot, half a second ahead of its lure's motion; with `rotate` the offsets turn with
````

Before: `static Showcase follow(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 42

````cpp
/// the lure's heading, as in a formation. Throws std::invalid_argument for a lure with
````

Before: `static Showcase follow(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 43

````cpp
/// fewer than two corners, a loop of zero length, a negative or non-finite speed, or a
````

Before: `static Showcase follow(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 44

````cpp
/// slot that names no lure or has a non-finite offset.
````

Before: `static Showcase follow(std::vector<Lure> lures, std::vector<Slot> slots, bool rotate);`

## Line 47

````cpp
/// Number of agents the script expects.
````

Before: `std::size_t agent_count() const { return legs_.size(); }`

## Line 49

````cpp
/// Current position of lure `index` of a follow script. Throws std::out_of_range for
````

Before: `kinetra::Vec2 lure_position(std::size_t index) const;`

## Line 50

````cpp
/// another index, and in a shuttle or roam script, which has no lures.
````

Before: `kinetra::Vec2 lure_position(std::size_t index) const;`

## Line 52

````cpp
/// Number of lures: those of a follow script, none in a shuttle or roam script (#255).
````

Before: `std::size_t lure_count() const;`

## Line 54

````cpp
/// The corners of lure `index`'s loop in a follow script (#255). Throws as lure_position().
````

Before: `std::span<const kinetra::Vec2> lure_loop(std::size_t index) const;`

## Line 56

````cpp
/// The stop that agent `index` of a shuttle heads for or holds at; none in a roam or
````

Before: `std::optional<kinetra::Vec2> stop(std::size_t index) const;`

## Line 57

````cpp
/// follow script. Throws std::out_of_range for an index beyond agent_count().
````

Before: `std::optional<kinetra::Vec2> stop(std::size_t index) const;`

## Line 59

````cpp
/// All stops of agent `index` of a shuttle, in the order it visits them; none in a roam
````

Before: `std::span<const kinetra::Vec2> stops(std::size_t index) const;`

## Line 60

````cpp
/// or follow script (#255). Throws std::out_of_range for an index beyond agent_count().
````

Before: `std::span<const kinetra::Vec2> stops(std::size_t index) const;`

## Line 62

````cpp
/// Where agent `index` of a follow script heads now: its slot, half a second ahead of
````

Before: `kinetra::Vec2 slot_target(std::size_t index) const;`

## Line 63

````cpp
/// its lure. Throws std::out_of_range for an index beyond the slots, and in a shuttle or
````

Before: `kinetra::Vec2 slot_target(std::size_t index) const;`

## Line 64

````cpp
/// roam script, which has no slots.
````

Before: `kinetra::Vec2 slot_target(std::size_t index) const;`

## Line 66

````cpp
/// Where the slot of agent `index` of a follow script is now (FollowScript::slot_position()).
````

Before: `kinetra::Vec2 slot_position(std::size_t index) const;`

## Line 67

````cpp
/// Throws as slot_target().
````

Before: `kinetra::Vec2 slot_position(std::size_t index) const;`

## Line 69

````cpp
/// The velocity that holds agent `index` of a follow script, `agent` at `position` with top
````

Before: `std::optional<kinetra::Vec2> tracking_velocity(std::size_t index, const Agent &agent,`

## Line 70

````cpp
/// speed `max_speed`, in its slot (FollowScript::tracking_velocity(), #247 step 12): for an
````

Before: `std::optional<kinetra::Vec2> tracking_velocity(std::size_t index, const Agent &agent,`

## Line 71

````cpp
/// awake agent the script owns that holds, after an update whose SlotKeeping tracked; none
````

Before: `std::optional<kinetra::Vec2> tracking_velocity(std::size_t index, const Agent &agent,`

## Line 72

````cpp
/// for any other agent, and in a shuttle or roam script. Throws std::out_of_range for an
````

Before: `std::optional<kinetra::Vec2> tracking_velocity(std::size_t index, const Agent &agent,`

## Line 73

````cpp
/// index beyond agent_count().
````

Before: `std::optional<kinetra::Vec2> tracking_velocity(std::size_t index, const Agent &agent,`

## Line 77

````cpp
/// Advances the script by `dt` seconds and commands the awake agents whose leg begins.
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 78

````cpp
/// A dormant agent waits until it wakes. In a shared turn the group does not wait for a
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 79

````cpp
/// dormant agent that holds, and the agent joins the first turn after it wakes, at the
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 80

````cpp
/// group's stop; one that fell asleep during its leg holds the group until it wakes (the
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 81

````cpp
/// authored scenarios keep every agent awake). An agent released to a user's command misses
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 82

````cpp
/// the shared turns until it holds, then joins the next one at the group's stop.
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 83

````cpp
/// Returns the indices of the agents it commanded, valid until the next update(), so
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 84

````cpp
/// the caller can end what their old goal started (a passing plan). A follow script keeps
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 85

````cpp
/// its slots as `keeping` says (#247, step 12); the other scripts ignore it. Throws
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 86

````cpp
/// std::invalid_argument, before anything changes, for a negative or non-finite `dt`,
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 87

````cpp
/// or when `agents` holds another number of agents than agent_count(), and what
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 88

````cpp
/// FollowScript::update() throws.
````

Before: `std::span<const std::size_t> update(float dt, std::span<Agent> agents, const SlotKeeping &keeping = {});`

## Line 90

````cpp
/// Leaves agent `index` to a command of the user until it holds at that goal; then the
````

Before: `void release(std::size_t index);`

## Line 91

````cpp
/// script takes it back. Throws std::out_of_range for an index beyond agent_count().
````

Before: `void release(std::size_t index);`

## Line 95

````cpp
/// The closed set of scripts.
````

Before: `using Script = std::variant<ShuttleScript, RoamScript, FollowScript>;`

## Line 99

````cpp
/// Whether the last update's SlotKeeping tracked the slots by velocity.
````

Before: `bool tracking_{};`

## Line 101

````cpp
/// Per agent, the seconds held and the user's release, and the agents commanded by the
````

Before: `ShowcaseLegs legs_;`

## Line 102

````cpp
/// last update().
````

Before: `ShowcaseLegs legs_;`

## Line 105

````cpp
/// Runs `script`, whose agents have held for `held` seconds already.
````

Before: `Showcase(Script script, float held);`

## Line 109

````cpp
// namespace demo
````
