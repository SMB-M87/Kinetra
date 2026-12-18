# Comments of include/kinetra/runtime/audio.h

Raw material, not published: the comments removed from `include/kinetra/runtime/audio.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The sound of one Runtime, reached through Runtime::audio() (SMB-M87/Kinetra#223): plays
````

Before: `#include <kinetra/runtime/sound.h>`

## Line 3

````cpp
// procedural effects (runtime/sound.h) on SDL's audio device.
````

Before: `#include <kinetra/runtime/sound.h>`

## Line 11

````cpp
/// Plays sound effects for one Runtime. The audio device opens on the first play() that can
````

Before: `class Audio {`

## Line 12

````cpp
/// be heard, not with the window, so a program that plays nothing opens nothing. When the
````

Before: `class Audio {`

## Line 13

````cpp
/// device cannot open (no sound card, a container, an unknown SDL_AUDIODRIVER) the Runtime
````

Before: `class Audio {`

## Line 14

````cpp
/// stays silent: available() is false, error() says why, and nothing throws; it does not try
````

Before: `class Audio {`

## Line 15

````cpp
/// again. Use from the thread that owns the Runtime; the mixing runs on SDL's audio thread.
````

Before: `class Audio {`

## Line 16

````cpp
/// Call it from presentation code: the simulation never waits for sound, so runs stay
````

Before: `class Audio {`

## Line 17

````cpp
/// deterministic whether or not a device plays.
````

Before: `class Audio {`

## Line 25

````cpp
/// Starts `effect` within one audio buffer (about 11 ms), scaled by `gain` (0 to 1).
````

Before: `void play(const SoundEffect &effect, float gain = 1.0f);`

## Line 26

````cpp
/// Ignored while sound is off. At most SoundMixer::max_voices effects sound at once; a
````

Before: `void play(const SoundEffect &effect, float gain = 1.0f);`

## Line 27

````cpp
/// further one replaces the oldest.
````

Before: `void play(const SoundEffect &effect, float gain = 1.0f);`

## Line 30

````cpp
/// Applies the player's settings: whether sound plays and the master volume.
````

Before: `void apply(const SoundSettings &settings);`

## Line 32

````cpp
/// The settings that apply now; a default SoundSettings until apply().
````

Before: `const SoundSettings &settings() const { return settings_; }`

## Line 35

````cpp
/// Whether the device is open and playing. False before the first play() and after a
````

Before: `bool available() const;`

## Line 36

````cpp
/// device that failed to open.
````

Before: `bool available() const;`

## Line 38

````cpp
/// SDL's reason the device did not open; empty while it did or was not tried.
````

Before: `const std::string &error() const { return error_; }`

## Line 43

````cpp
/// Opens the device once; on failure records error() and leaves device_ empty.
````

Before: `void open();`

## Line 52

````cpp
// namespace kinetra
````
