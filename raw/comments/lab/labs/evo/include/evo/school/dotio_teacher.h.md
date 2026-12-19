# Comments of labs/evo/include/evo/school/dotio_teacher.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/dotio_teacher.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Dotio's difficulties, as the school names them; the school's public headers keep Dotio's
````

Before: `enum class DotioDifficulty { easy, medium, hard };`

## Line 11

````cpp
/// own out.
````

Before: `enum class DotioDifficulty { easy, medium, hard };`

## Line 14

````cpp
/// One game of the Dotio lab to watch.
````

Before: `struct DotioCourse {`

## Line 16

````cpp
/// Seed of Dotio's world.
````

Before: `std::uint32_t seed{1};`

## Line 18

````cpp
/// Simulated seconds to watch, positive.
````

Before: `double seconds{60};`

## Line 20

````cpp
/// The difficulty Dotio's session runs at.
````

Before: `DotioDifficulty difficulty{DotioDifficulty::medium};`

## Line 22

````cpp
/// Factors of the difficulty's movement and of its limit of enemies awake at once,
````

Before: `float speed{1}, enemies{1};`

## Line 23

````cpp
/// positive; one keeps the difficulty's own. The limit is rounded to a whole number, and
````

Before: `float speed{1}, enemies{1};`

## Line 24

````cpp
/// the movement kept within what Dotio accepts.
````

Before: `float speed{1}, enemies{1};`

## Line 28

````cpp
/// Watches the enemies of a Dotio game at its course's difficulty from outside and returns what
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 29

````cpp
/// they did as lessons, as watch_demo() does for Demo's agents: ten times per simulated
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 30

````cpp
/// second, for every enemy that is awake, what a creature in its place would sense and the
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 31

````cpp
/// velocity change it then made over the next tenth of a second, in its own frame, as a share
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 32

````cpp
/// of the largest change its AI state allows.
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 33

````cpp
///
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 34

````cpp
/// The player takes no input and stands where it spawned. An enemy's attractor is the next
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 35

````cpp
/// waypoint of its route; without a route, the player while it sees it, and nothing while it
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 36

````cpp
/// wanders out of sight. Its neighbors are the other enemies and the player, its obstacles
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 37

````cpp
/// the wall cells within its reach. Dotio's legacy coordinates, with +Y down the screen, are
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 38

````cpp
/// mirrored into the lab's, so left stays left. Crates are not sensed.
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 39

````cpp
///
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 40

````cpp
/// Dotio is only read through its public headless interface and runs as a session without
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 41

````cpp
/// input does. Throws std::invalid_argument for nonpositive seconds.
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range = {});`

## Line 44

````cpp
/// The tribe of the founders that went to school at Dotio, and at Demo.
````

Before: `inline constexpr std::uint8_t demo_tribe = 0, dotio_tribe = 1;`

## Line 47

````cpp
// namespace evo::school
````
