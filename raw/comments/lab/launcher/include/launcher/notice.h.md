# Comments of launcher/include/launcher/notice.h

Raw material, not published: the comments removed from `launcher/include/launcher/notice.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// A notice between two pages of the launcher (SMB-M87/Kinetra-Lab#502): a panel that says what
````

Before: `#include <kinetra/runtime/session.h>`

## Line 3

````cpp
// a row did or why it could not start, such as where SAVE AS FILE wrote a scene, until Enter,
````

Before: `#include <kinetra/runtime/session.h>`

## Line 4

````cpp
// Space, Escape, the gamepad's A or B, or a click goes back to the page the row is on.
````

Before: `#include <kinetra/runtime/session.h>`

## Line 13

````cpp
/// A session that only shows `title` and `text` and then asks for its lab's page again.
````

Before: `class Notice : public kinetra::Session {`

## Line 16

````cpp
/// A notice titled `title` (the panel's heading) saying `text`, wrapped to the panel; a line
````

Before: `Notice(std::string title, std::string text, std::string window);`

## Line 17

````cpp
/// break starts a new line. `window` is the window's title while it shows.
````

Before: `Notice(std::string title, std::string text, std::string window);`

## Line 20

````cpp
/// Enter, Space, Escape, the gamepad's A or B, or a click asks for the configurations; nothing
````

Before: `void advance(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera) override;`

## Line 21

````cpp
/// else happens.
````

Before: `void advance(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera) override;`

## Line 23

````cpp
/// The panel in the middle of the window, in the runtime's theme.
````

Before: `void render(kinetra::Runtime &runtime) override;`

## Line 27

````cpp
/// Escape goes back to the page instead of closing the window.
````

Before: `bool close_on_escape() const override { return false; }`

## Line 30

````cpp
/// The heading and the text the notice shows.
````

Before: `const std::string &heading() const { return title_; }`

## Line 39

````cpp
/// Draws a notice's panel in the middle of the window, in the runtime's theme: `title` as its
````

Before: `void draw_notice(kinetra::Runtime &runtime, const std::string &title, const std::string &text,`

## Line 40

````cpp
/// heading, `text` wrapped to it (a line break starts a new line), and `footer`, the keys that
````

Before: `void draw_notice(kinetra::Runtime &runtime, const std::string &title, const std::string &text,`

## Line 41

````cpp
/// leave it, small below. Notice and the sessions that wait like one (ImportWait) draw with it.
````

Before: `void draw_notice(kinetra::Runtime &runtime, const std::string &title, const std::string &text,`

## Line 45

````cpp
// namespace launcher
````
