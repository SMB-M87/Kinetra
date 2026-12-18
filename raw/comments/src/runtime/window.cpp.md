# Comments of src/runtime/window.cpp

Raw material, not published: the comments removed from `src/runtime/window.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// Gives `window` the Kinetra icon. A missing icon is cosmetic, so failure is logged in `log`,
````

Before: `void set_window_icon(SDL_Window *window, Log &log) {`

## Line 22

````cpp
/// not thrown.
````

Before: `void set_window_icon(SDL_Window *window, Log &log) {`

## Line 24

````cpp
// window_icon.inc holds RGBA bytes
````

Before: `SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom(`

## Line 25

````cpp
// SDL_SetWindowIcon copies the pixels, so the surface may borrow the constant data.
````

Before: `SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom(`

## Line 37

````cpp
/// Refresh rate assumed when SDL does not know the display's, in frames per second.
````

Before: `constexpr int fallback_refresh_rate = 60;`

## Line 40

````cpp
/// Seconds between refreshes of the display that shows `window`.
````

Before: `double display_interval(SDL_Window *window) {`

## Line 124

````cpp
// The context each build asks for: OpenGL 3.3 core on Linux and Windows, OpenGL ES 3.0 with
````

Before: `#ifdef KINETRA_GLES3`

## Line 125

````cpp
// KINETRA_GLES3, the API of WebGL 2 and Android. BatchRenderer's shaders match it.
````

Before: `#ifdef KINETRA_GLES3`

## Line 136

````cpp
/// Loads the context's functions through GLAD's loader for its API; false when none loaded.
````

Before: `bool load_context_functions() {`

## Line 146

````cpp
/// Whether the loaded context is at least the version asked for.
````

Before: `bool context_version_present() {`

## Line 154

````cpp
// namespace
````

Before: `Window::Window(const std::string &title, int width, int height, Log &log) {`

## Line 174

````cpp
// Touch reaches Input::fingers only: a finger that also moved the mouse and pressed its
````

Before: `SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");`

## Line 175

````cpp
// button would be read twice, as a tap and as a click.
````

Before: `SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");`

## Line 179

````cpp
// Game controllers are optional: without the subsystem the pad_ keys stay up. SDL sends a
````

Before: `SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);`

## Line 180

````cpp
// device-added event for each controller already connected, which poll() opens.
````

Before: `SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);`

## Line 194

````cpp
// Input::text needs text events. SDL2 sends them from the start on a desktop, but not
````

Before: `SDL_StartTextInput();`

## Line 195

````cpp
// every backend does (SDL3 under sdl2-compat starts with them off), so ask explicitly.
````

Before: `SDL_StartTextInput();`

## Line 202

````cpp
// A context can be older than the one asked for: without a driver, Windows' own
````

Before: `if (!context_version_present()) {`

## Line 203

````cpp
// opengl32.dll gives OpenGL 1.1, and the 3.3 functions stay null, so the first shader
````

Before: `if (!context_version_present()) {`

## Line 204

````cpp
// call would crash. Report the version instead.
````

Before: `if (!context_version_present()) {`

## Line 235

````cpp
// SDL gives a finger's position as a fraction of the window; Input wants logical pixels.
````

Before: `auto at = [width, height](const SDL_TouchFingerEvent &finger) {`

## Line 239

````cpp
// Whether the mouse moved this frame, by a mouse and by SDL's mouse made from touch.
````

Before: `bool mouse_moved = false, touch_moved = false;`

## Line 260

````cpp
// A platform that still sends mouse events made from touch: the finger events above
````

Before: `if ((event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) &&`

## Line 261

````cpp
// already say what the finger did.
````

Before: `if ((event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) &&`

## Line 280

````cpp
// `which` is a device index here; the other controller events carry the instance id.
````

Before: `if (SDL_GameController *opened = SDL_GameControllerOpen(event.cdevice.which))`

## Line 285

````cpp
// An unplugged controller holds nothing any more.
````

Before: `if (SDL_GameController *removed = SDL_GameControllerFromInstanceID(event.cdevice.which))`

## Line 292

````cpp
// index into Controller::buttons, in Key's order
````

Before: `switch (event.cbutton.button) {`

## Line 318

````cpp
// Pressed as the button goes down, so a press and release within one poll counts.
````

Before: `if (down)`

## Line 324

````cpp
// Half way out leans the stick in a direction; SDL's axes run down and right.
````

Before: `constexpr int lean = 16384;`

## Line 348

````cpp
// preciseY, not the whole notches in `y`: Input::wheel is fractional for smooth wheels
````

Before: `if (event.type == SDL_MOUSEWHEEL)`

## Line 349

````cpp
// and touchpads, and it equals `y` for a notched wheel. sdl2-compat returns an event
````

Before: `if (event.type == SDL_MOUSEWHEEL)`

## Line 350

````cpp
// pushed through SDL_PushEvent with `y` lost and preciseY set from its whole `y`, so
````

Before: `if (event.type == SDL_MOUSEWHEEL)`

## Line 351

````cpp
// preciseY is also the field that carries an injected step.
````

Before: `if (event.type == SDL_MOUSEWHEEL)`

## Line 355

````cpp
// A pad_ key is held while any controller's button or stick holds it, and pressed as it starts.
````

Before: `for (std::size_t pad = 0; pad < 6; ++pad) {`

## Line 364

````cpp
// A pointer that only touch moved stays where the mouse left it: touch never moves the mouse.
````

Before: `if (!touch_moved || mouse_moved) {`

## Line 405

````cpp
// The browser calls each frame from requestAnimationFrame (detail::run_frames), so the
````

Before: `return true;`

## Line 406

````cpp
// display paces every frame, and a sleeping limiter would block the page.
````

Before: `return true;`

## Line 409

````cpp
// Adaptive synchronization avoids halving the presentation rate on a missed refresh.
````

Before: `if (wait)`

## Line 412

````cpp
// A platform that refuses to stop waiting keeps VSync: the limiter would add a wait.
````

Before: `return SDL_GL_SetSwapInterval(0) != 0;`

## Line 420

````cpp
// namespace kinetra::detail
````
