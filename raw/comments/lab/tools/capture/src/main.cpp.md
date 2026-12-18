# Comments of tools/capture/src/main.cpp

Raw material, not published: the comments removed from `tools/capture/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// kinetra_capture: renders the screenshots and clip frames of docs/media. See README.md.
````

Before: `#include "capture/scenes/scenes.h"`

## Line 25

````cpp
/// Ends a tour that was asked for a limited number of frames.
````

Before: `struct FrameLimitReached {};`

## Line 28

````cpp
/// What `--tour` was asked for.
````

Before: `struct TourRequest {`

## Line 30

````cpp
/// The file the frames go to, or "-" for standard output.
````

Before: `std::string target;`

## Line 32

````cpp
/// The file the chapters and spoken lines go to as JSON; empty for none.
````

Before: `std::string transcript;`

## Line 34

````cpp
/// Stop after this many frames; 0 plays the tour to its end.
````

Before: `long frame_limit{};`

## Line 36

````cpp
/// The parts to play, in the tour's order; empty for all of them.
````

Before: `std::vector<std::string> parts;`

## Line 40

````cpp
/// The request in the arguments after `--tour`. Throws std::invalid_argument for a missing
````

Before: `TourRequest parse_tour_request(const std::vector<std::string> &arguments) {`

## Line 41

````cpp
/// target or value, for a frame limit that is not a positive number, and for a part the tour
````

Before: `TourRequest parse_tour_request(const std::vector<std::string> &arguments) {`

## Line 42

````cpp
/// does not have: before a window opens or the target is written.
````

Before: `TourRequest parse_tour_request(const std::vector<std::string> &arguments) {`

## Line 72

````cpp
/// Plays the tour and writes its frames as raw RGB, eight bits per channel, rows top-down,
````

Before: `long write_tour(const TourRequest &request) {`

## Line 73

````cpp
/// to the request's target, and its chapters and spoken lines to the request's transcript file. A
````

Before: `long write_tour(const TourRequest &request) {`

## Line 74

````cpp
/// whole tour has to make a chapter list (capture::Narration::finish()); a tour of some parts
````

Before: `long write_tour(const TourRequest &request) {`

## Line 75

````cpp
/// or of limited frames writes what it has. Returns the number of frames played.
````

Before: `long write_tour(const TourRequest &request) {`

## Line 83

````cpp
// Frames go to an encoder, not to a viewer: nothing has to wait for a display, and
````

Before: `runtime.pacer().limit_frames(false);`

## Line 84

````cpp
// each frame stands for one refresh of the video's 60 Hz.
````

Before: `runtime.pacer().limit_frames(false);`

## Line 97

````cpp
// NOLINTNEXTLINE(bugprone-empty-catch): the requested end of the tour, not an error.
````

Before: `} catch (const FrameLimitReached &) {`

## Line 116

````cpp
/// The deficiency `name` names for --color-vision. Throws std::invalid_argument for
````

Before: `kinetra::ColorVision parse_color_vision(std::string_view name) {`

## Line 117

````cpp
/// another name, normal vision included, which needs no option.
````

Before: `kinetra::ColorVision parse_color_vision(std::string_view name) {`

## Line 125

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 145

````cpp
// What an encoder has to be told about the raw frames of --tour.
````

Before: `std::cout << capture::tour_width << 'x' << capture::tour_height << ' '`

## Line 151

````cpp
// Offscreen software rendering, unless the caller chose otherwise: no window opens, and
````

Before: `setenv("SDL_VIDEODRIVER", "offscreen", 0);`

## Line 152

````cpp
// software Mesa gives the same pixels on every machine.
````

Before: `setenv("SDL_VIDEODRIVER", "offscreen", 0);`

## Line 155

````cpp
// SDL's silent audio driver: a capture plays no sound, on a machine with speakers too
````

Before: `setenv("SDL_AUDIODRIVER", "dummy", 0);`

## Line 156

````cpp
// (labs/README.md, "Sound").
````

Before: `setenv("SDL_AUDIODRIVER", "dummy", 0);`

## Line 165

````cpp
// Standard output may carry the frames, so the report goes to standard error.
````

Before: `std::cerr << "kinetra_capture: tour of " << frames << " frames, "`

## Line 176

````cpp
// --color-vision writes every picture as that deficiency sees it.
````

Before: `int first = 1;`

## Line 186

````cpp
// An option this tool does not know, such as the removed --tour-check, is no directory.
````

Before: `if (directory_argument.starts_with("--"))`

## Line 194

````cpp
// One Runtime per scene, at the scene's size; only one may exist at a time.
````

Before: `kinetra::Runtime runtime("Kinetra capture", scene->width, scene->height);`

## Line 196

````cpp
// Frames go to files, not to a viewer: nothing has to wait for a display. Every step
````

Before: `runtime.pacer().limit_frames(false);`

## Line 197

````cpp
// advances 1/60 s, so the statistics read 60 frames per second; a frame-time graph
````

Before: `runtime.pacer().limit_frames(false);`

## Line 198

````cpp
// reads the same 60 Hz, and is the same in every capture.
````

Before: `runtime.pacer().limit_frames(false);`
