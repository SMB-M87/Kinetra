# Comments of launcher/src/alone.cpp

Raw material, not published: the comments removed from `launcher/src/alone.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
// The launcher's own starts attach the log in applications(); the first session is the caller's.
````

Before: `attach_log(first.get(), options.log);`

## Line 19

````cpp
// The factory is copied by std::function, so the first session is shared, and handed out once.
````

Before: `auto pending = std::make_shared<std::unique_ptr<kinetra::Session>>(std::move(first));`

## Line 28

````cpp
// Every field of the registration, Demo's refresh of a person's scenes included (#919).
````

Before: `result.push_back({std::move(own.choice), std::move(create), own.theme, std::move(own.preview),`

## Line 36

````cpp
// The only registration is index 0; the configuration is the variant's own.
````

Before: `auto initial = selection(variant, options);`

## Line 43

````cpp
// namespace launcher
````
