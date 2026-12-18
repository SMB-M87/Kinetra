# Comments of src/runtime/audio.cpp

Raw material, not published: the comments removed from `src/runtime/audio.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Asked of the device; SDL converts to what the device has (no allowed changes), so the
````

Before: `constexpr int sample_rate = 48000;`

## Line 11

````cpp
/// mixer's rate and format always match what the callback is given.
````

Before: `constexpr int sample_rate = 48000;`

## Line 13

````cpp
/// Samples per callback: about 11 ms at 48 kHz, short enough for a click to feel immediate,
````

Before: `constexpr Uint16 buffer_samples = 512;`

## Line 14

````cpp
/// long enough that a busy machine does not starve the device.
````

Before: `constexpr Uint16 buffer_samples = 512;`

## Line 17

````cpp
// namespace
````

Before: `struct Audio::Device {`

## Line 23

````cpp
/// Runs on SDL's audio thread with the device's lock held, so the main thread's
````

Before: `static void callback(void *userdata, Uint8 *stream, int bytes) {`

## Line 24

````cpp
/// SDL_LockAudioDevice() calls serialize with it.
````

Before: `static void callback(void *userdata, Uint8 *stream, int bytes) {`

## Line 33

````cpp
// Balances open()'s SDL_InitSubSystem; Runtime destroys its Audio before the window
````

Before: `SDL_QuitSubSystem(SDL_INIT_AUDIO);`

## Line 34

````cpp
// calls SDL_Quit.
````

Before: `SDL_QuitSubSystem(SDL_INIT_AUDIO);`

## Line 61

````cpp
// the Device's destructor quits the subsystem again
````

Before: `}`

## Line 92

````cpp
// namespace kinetra
````
