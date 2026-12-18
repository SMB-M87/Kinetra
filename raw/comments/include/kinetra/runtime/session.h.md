# Comments of include/kinetra/runtime/session.h

Raw material, not published: the comments removed from `include/kinetra/runtime/session.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// What a session asks its host to do after an advance.
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 7

````cpp
///
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 8

````cpp
/// A request is state, not an event: the host reads it after every advance and acts on
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 9

````cpp
/// it once. `menu` leaves the session for the host's menu; `configurations` leaves it for
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 10

````cpp
/// the menu's configuration page of the application that ran, with its configuration
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 11

````cpp
/// selected (run_launcher; an application without configurations gets the application
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 12

````cpp
/// list). run_session has no menu and ends the run on both. `exit` ends the program.
````

Before: `enum class SessionRequest { none, menu, configurations, exit };`

## Line 15

````cpp
/// Application-owned behavior. The host owns one session at a time on the runtime thread.
````

Before: `class Session {`

## Line 19

````cpp
/// Advances by `elapsed` seconds with this frame's input. The camera is the host's.
````

Before: `virtual void advance(double elapsed, const Input &input, Camera2D &camera) = 0;`

## Line 21

````cpp
/// Draws the current state; called only when request() is `none` after advance().
````

Before: `virtual void render(Runtime &runtime) = 0;`

## Line 23

````cpp
/// Window title for the running session: the application's name only. State belongs in
````

Before: `virtual std::string title() = 0;`

## Line 24

````cpp
/// the window itself, not in the title. Hosts may refresh the title less often than
````

Before: `virtual std::string title() = 0;`

## Line 25

````cpp
/// every frame.
````

Before: `virtual std::string title() = 0;`

## Line 27

````cpp
/// Read after every advance and before render. Defaults to `none`.
````

Before: `virtual SessionRequest request() const { return SessionRequest::none; }`

## Line 29

````cpp
/// Whether Escape closes the window while this session runs. Sessions with their own
````

Before: `virtual bool close_on_escape() const { return true; }`

## Line 30

````cpp
/// exit action return false.
````

Before: `virtual bool close_on_escape() const { return true; }`

## Line 34

````cpp
/// Runs a directly launched session until the window closes, the session requests `menu`
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 35

````cpp
/// or `exit`, or `frame_limit` frames were presented. A request ends the run without
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 36

````cpp
/// rendering that frame. Zero means no frame limit; returns the frames presented.
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 37

````cpp
/// Throws std::invalid_argument for a negative frame limit. In a browser (Emscripten) it never
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 38

````cpp
/// returns: the browser calls each frame, and the code after it does not run
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 39

````cpp
/// (detail::run_frames). There an exception from the session's advance or render cannot reach
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 40

````cpp
/// the caller: it ends the page, which shows the shell's error line.
````

Before: `int run_session(Runtime &runtime, Session &session, int frame_limit = 0);`

## Line 42

````cpp
// namespace kinetra
````
