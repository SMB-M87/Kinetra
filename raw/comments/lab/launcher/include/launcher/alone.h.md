# Comments of launcher/include/launcher/alone.h

Raw material, not published: the comments removed from `launcher/include/launcher/alone.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// One lab started on its own, by its direct executable (`kinetra_demo`, `kinetra_dotio`,
````

Before: `namespace launcher {`

## Line 12

````cpp
/// `kinetra_i4sim`, `kinetra_evo`): the launcher's loop with only that lab's registration, so
````

Before: `namespace launcher {`

## Line 13

````cpp
/// the first button of its settings panel and i4sim's LAUNCHER open its own menu instead of
````

Before: `namespace launcher {`

## Line 14

````cpp
/// ending the program (SMB-M87/Kinetra-Lab#777).
````

Before: `namespace launcher {`

## Line 17

````cpp
/// `variant`'s registration from applications(`options`) as the only application. Its first
````

Before: `std::vector<kinetra::ApplicationRegistration> alone(Variant variant, const Options &options,`

## Line 18

````cpp
/// start returns `first`, the session the executable built from its command line; every
````

Before: `std::vector<kinetra::ApplicationRegistration> alone(Variant variant, const Options &options,`

## Line 19

````cpp
/// later start creates a fresh session from `options`, as the launcher does. Throws
````

Before: `std::vector<kinetra::ApplicationRegistration> alone(Variant variant, const Options &options,`

## Line 20

````cpp
/// std::invalid_argument when `first` is null.
````

Before: `std::vector<kinetra::ApplicationRegistration> alone(Variant variant, const Options &options,`

## Line 24

````cpp
/// Runs `first` in the loop of kinetra::run_launcher with alone()'s registration and Lab's
````

Before: `int run_alone(kinetra::Runtime &runtime, Variant variant, const Options &options,`

## Line 25

````cpp
/// bindings, starting it at once with selection(`variant`, `options`). A request for the menu
````

Before: `int run_alone(kinetra::Runtime &runtime, Variant variant, const Options &options,`

## Line 26

````cpp
/// or the configurations shows the lab's own page, with the lab as the application list's
````

Before: `int run_alone(kinetra::Runtime &runtime, Variant variant, const Options &options,`

## Line 27

````cpp
/// only entry; EXIT and the window's close button end the run. Zero `frame_limit` means no
````

Before: `int run_alone(kinetra::Runtime &runtime, Variant variant, const Options &options,`

## Line 28

````cpp
/// limit; returns the frames presented. Throws as alone() and kinetra::run_launcher do.
````

Before: `int run_alone(kinetra::Runtime &runtime, Variant variant, const Options &options,`

## Line 32

````cpp
// namespace launcher
````
