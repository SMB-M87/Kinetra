# Comments of tools/capture/include/capture/tour/narration.h

Raw material, not published: the comments removed from `tools/capture/include/capture/tour/narration.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the tour tells besides its picture: the chapters of the video and the lines a voice
````

Before: `#include <string>`

## Line 3

````cpp
// speaks, each with the frame it starts at. The video's description and its voice track are
````

Before: `#include <string>`

## Line 4

````cpp
// made from this list, so their times are those of the picture.
````

Before: `#include <string>`

## Line 10

````cpp
/// Who a chapter is for. A chapter for programmers names the algorithm, the choice and the
````

Before: `enum class Audience { everyone, programmers };`

## Line 11

````cpp
/// code; the video's chapter list marks it, so other viewers can skip it.
````

Before: `enum class Audience { everyone, programmers };`

## Line 14

````cpp
/// One chapter of the video.
````

Before: `struct Chapter {`

## Line 16

````cpp
/// The frame the chapter starts at.
````

Before: `long frame{};`

## Line 18

````cpp
/// Its line in the video's chapter list, such as "Demo: a world that walks".
````

Before: `std::string title;`

## Line 21

````cpp
/// What the description says about it: what is shown and why, in a sentence or two.
````

Before: `std::string summary;`

## Line 25

````cpp
/// One line the voice speaks.
````

Before: `struct SpokenLine {`

## Line 27

````cpp
/// The frame the voice starts at, and the frames kept free for the line.
````

Before: `long frame{}, frames{};`

## Line 32

````cpp
/// The transcript of a played tour: its chapters and spoken lines.
````

Before: `struct Transcript {`

## Line 35

````cpp
/// Frames of the whole video.
````

Before: `long frames{};`

## Line 41

````cpp
/// A video platform shows a chapter list only when it starts at the video's first frame, has
````

Before: `inline constexpr int fewest_chapters = 3;`

## Line 42

````cpp
/// at least this many chapters, and none is shorter than this many seconds.
````

Before: `inline constexpr int fewest_chapters = 3;`

## Line 46

````cpp
/// Seconds kept free for a voice to speak `text`: its characters at fifteen a second, the pace
````

Before: `double speech_seconds(std::string_view text);`

## Line 47

````cpp
/// of the slowest voice tried, plus a breath, so a voice ends before the next line starts. The
````

Before: `double speech_seconds(std::string_view text);`

## Line 48

````cpp
/// estimate counts characters, so `text` spells numbers out. At least one second.
````

Before: `double speech_seconds(std::string_view text);`

## Line 51

````cpp
/// Whether the engine's bitmap font draws every character of `text`; a space counts.
````

Before: `bool drawable(std::string_view text);`

## Line 54

````cpp
/// Collects the chapters and spoken lines while a tour plays.
````

Before: `class Narration {`

## Line 55

````cpp
///
````

Before: `class Narration {`

## Line 56

````cpp
/// The tour reports each with the frame it is at; the narration keeps them in order and
````

Before: `class Narration {`

## Line 57

````cpp
/// knows when the voice is free again. Frames count from 0 and never go back.
````

Before: `class Narration {`

## Line 60

````cpp
/// `frames_per_second` of the video. Throws std::invalid_argument when it is not positive.
````

Before: `explicit Narration(int frames_per_second);`

## Line 63

````cpp
/// The first frame at which the voice has finished every line so far.
````

Before: `long voice_free() const { return voice_free_; }`

## Line 65

````cpp
/// Starts a chapter at `frame`. Throws std::invalid_argument for a title the bitmap font
````

Before: `void begin_chapter(long frame, std::string title, std::string summary, Audience audience);`

## Line 66

````cpp
/// cannot draw or text that is not printable ASCII, and std::logic_error when `frame` lies
````

Before: `void begin_chapter(long frame, std::string title, std::string summary, Audience audience);`

## Line 67

````cpp
/// before the previous chapter's.
````

Before: `void begin_chapter(long frame, std::string title, std::string summary, Audience audience);`

## Line 69

````cpp
/// The voice speaks `text` from `frame`. Returns the frames kept free for the line.
````

Before: `long speak(long frame, std::string text);`

## Line 70

````cpp
/// Throws std::invalid_argument for text that is empty or not printable ASCII, and
````

Before: `long speak(long frame, std::string text);`

## Line 71

````cpp
/// std::logic_error when the voice is still speaking at `frame`.
````

Before: `long speak(long frame, std::string text);`

## Line 73

````cpp
/// The transcript of a tour of `frames` frames. Throws std::runtime_error when its chapters
````

Before: `Transcript finish(long frames) const;`

## Line 74

````cpp
/// would not show as a chapter list: fewer than fewest_chapters, a first one that does not
````

Before: `Transcript finish(long frames) const;`

## Line 75

````cpp
/// start at frame 0, or one shorter than shortest_chapter_seconds; and when a line ends
````

Before: `Transcript finish(long frames) const;`

## Line 76

````cpp
/// after the video.
````

Before: `Transcript finish(long frames) const;`

## Line 78

````cpp
/// What was collected so far, unchecked: for a tour cut short on purpose.
````

Before: `Transcript partial(long frames) const;`

## Line 88

````cpp
/// `transcript` as JSON for the tools that write the description and the voice track: an object
````

Before: `std::string to_json(const Transcript &transcript);`

## Line 89

````cpp
/// with `frames_per_second`, `frames`, `chapters` (each `frame`, `seconds`, `title`,
````

Before: `std::string to_json(const Transcript &transcript);`

## Line 90

````cpp
/// `audience` "everyone" or "programmers", `summary`) and `lines` (each `frame`, `seconds`,
````

Before: `std::string to_json(const Transcript &transcript);`

## Line 91

````cpp
/// `slot_seconds`, `text`), in the order of the video.
````

Before: `std::string to_json(const Transcript &transcript);`

## Line 93

````cpp
// namespace capture
````
