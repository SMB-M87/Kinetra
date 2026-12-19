# Comments of tools/capture/include/capture/tour/clip_recorder.h

Raw material, not published: the comments removed from `tools/capture/include/capture/tour/clip_recorder.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Writes frames of a Tour as the numbered PNG files of a clip, which capture_media.sh turns
````

Before: `#include "capture/tour/canvas.h"`

## Line 3

````cpp
// into a GIF like the frames Stage::record writes.
````

Before: `#include "capture/tour/canvas.h"`

## Line 9

````cpp
/// A sink for Tour frames that records a clip: after start(), every `keep_every`-th frame,
````

Before: `class ClipRecorder {`

## Line 10

````cpp
/// the first one included, as `<directory>/frame-NNNN.png` counted from 1, and the clip's
````

Before: `class ClipRecorder {`

## Line 11

````cpp
/// rate in `<directory>/framerate`, as Stage::record writes them.
````

Before: `class ClipRecorder {`

## Line 12

````cpp
///
````

Before: `class ClipRecorder {`

## Line 13

````cpp
/// Frames before start() or after stop() are dropped, so a script can go through the
````

Before: `class ClipRecorder {`

## Line 14

````cpp
/// launcher to the scene it shows first. Not copyable; pass it to a Tour through a lambda
````

Before: `class ClipRecorder {`

## Line 15

````cpp
/// that calls record().
````

Before: `class ClipRecorder {`

## Line 18

````cpp
/// Creates `directory` and writes `frames_per_second` into its `framerate` file. Throws
````

Before: `ClipRecorder(std::filesystem::path directory, int keep_every, int frames_per_second);`

## Line 19

````cpp
/// std::invalid_argument when `keep_every` or `frames_per_second` is not positive, and
````

Before: `ClipRecorder(std::filesystem::path directory, int keep_every, int frames_per_second);`

## Line 20

````cpp
/// std::runtime_error when the directory or file cannot be written.
````

Before: `ClipRecorder(std::filesystem::path directory, int keep_every, int frames_per_second);`

## Line 25

````cpp
/// Records from the next frame on; that frame is kept.
````

Before: `void start();`

## Line 27

````cpp
/// Drops the frames from the next one on, until start().
````

Before: `void stop() { recording_ = false; }`

## Line 30

````cpp
/// Takes one frame of the tour: writes it when it is recorded and its turn.
````

Before: `void record(const Canvas &frame);`

## Line 32

````cpp
/// Number of frame files written.
````

Before: `int written() const { return written_; }`

## Line 39

````cpp
/// Frames seen since start().
````

Before: `int seen_{};`

## Line 43

````cpp
// namespace capture
````
