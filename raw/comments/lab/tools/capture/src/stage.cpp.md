# Comments of tools/capture/src/stage.cpp

Raw material, not published: the comments removed from `tools/capture/src/stage.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 35

````cpp
// namespace
````

Before: `launcher::Options capture_options() {`

## Line 50

````cpp
// Through the host, as kinetra::run_launcher builds its menu, so each lab's row takes the
````

Before: `return kinetra::SessionHost(launcher::applications(capture_options())).choices();`

## Line 51

````cpp
// accent of its theme (SMB-M87/Kinetra-Lab#482).
````

Before: `return kinetra::SessionHost(launcher::applications(capture_options())).choices();`

## Line 58

````cpp
// save() takes each picture from the frame that end() read back.
````

Before: `runtime_.reader().read_back(true);`

## Line 63

````cpp
// Release the old session first: Dotio's world is a singleton.
````

Before: `session_.reset();`

## Line 70

````cpp
// Evo's founders go to school on a thread; the capture waits for their world, so its
````

Before: `session_ =`

## Line 71

````cpp
// frames never depend on the thread's pace.
````

Before: `session_ =`

## Line 76

````cpp
// A capture plays its Dotio rounds without a person: they start over at once (#476).
````

Before: `if (auto *played = dynamic_cast<dotio::Session *>(session_.get()))`

## Line 86

````cpp
// What the launcher's Dotio entry does, but keeping the session's own type.
````

Before: `runtime_.camera.position = {};`

## Line 91

````cpp
// As in start(): the rounds start over at once; dotio-end-screen-clip asks for the wait itself.
````

Before: `dotio_->simulation().set_after_death(dotio::AfterDeath::restart);`

## Line 199

````cpp
// The device reports an edge (a press, a click) in the first step only; what is down
````

Before: `for (int i = 0; i < steps_per_frame; ++i)`

## Line 200

````cpp
// stays down for the others.
````

Before: `for (int i = 0; i < steps_per_frame; ++i)`

## Line 244

````cpp
// A panel with the same Lab rows and as many action rows has the same layout; the flags and
````

Before: `const std::size_t actions = settings_actions_;`

## Line 245

````cpp
// help lines do not move collapsed rows.
````

Before: `const std::size_t actions = settings_actions_;`

## Line 257

````cpp
// Both keys in one frame and released: the shortcut acts on the press.
````

Before: `release();`

## Line 264

````cpp
// A tap: the panel acts when Ctrl is released, and a press that is not held is complete.
````

Before: `release();`

## Line 305

````cpp
// The encoder reads the rate from here, so it cannot disagree with the steps.
````

Before: `std::ofstream(directory / "framerate") << clip_fps << '\n';`

## Line 321

````cpp
// The drawable size, which equals the logical size without display scaling; rows from
````

Before: `const auto &frame = runtime_.reader().frame();`

## Line 322

````cpp
// the top, as PNG stores them. The window is opaque, so the PNG drops alpha.
````

Before: `const auto &frame = runtime_.reader().frame();`

## Line 332

````cpp
// namespace capture
````
