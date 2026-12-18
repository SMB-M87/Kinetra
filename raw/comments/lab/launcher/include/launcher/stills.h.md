# Comments of launcher/include/launcher/stills.h

Raw material, not published: the comments removed from `launcher/include/launcher/stills.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// The name of the still of the card that starts configuration `label` of the lab `lab`
````

Before: `std::string still_name(std::string_view lab, std::string_view label);`

## Line 12

````cpp
/// ("demo", "dotio", "i4sim" or "evo"): the file `launcher/previews/<name>.png`. Both in lower
````

Before: `std::string still_name(std::string_view lab, std::string_view label);`

## Line 13

````cpp
/// case: the words of each, its runs of ASCII letters and digits, joined by '-'. The first '+'
````

Before: `std::string still_name(std::string_view lab, std::string_view label);`

## Line 14

````cpp
/// or '-' among the signs that end a label is the word "plus" or "minus", so i4sim's two small
````

Before: `std::string still_name(std::string_view lab, std::string_view label);`

## Line 15

````cpp
/// floors differ: ("evo", "MEADOW WITH HUNTERS") gives "evo-meadow-with-hunters", ("i4sim",
````

Before: `std::string still_name(std::string_view lab, std::string_view label);`

## Line 16

````cpp
/// "corridor-passing") "i4sim-corridor-passing" and ("i4sim", "1680x960+") "i4sim-1680x960-plus".
````

Before: `std::string still_name(std::string_view lab, std::string_view label);`

## Line 19

````cpp
/// The still `name` that the build embeds from `launcher/previews` (EmbedPreviews.cmake),
````

Before: `std::shared_ptr<const kinetra::RgbaImage> still(std::string_view name);`

## Line 20

````cpp
/// decoded (read_png()) on its first call and kept for the run, so every card that shows it
````

Before: `std::shared_ptr<const kinetra::RgbaImage> still(std::string_view name);`

## Line 21

````cpp
/// shares one image; null when the build embeds no still of that name. Throws
````

Before: `std::shared_ptr<const kinetra::RgbaImage> still(std::string_view name);`

## Line 22

````cpp
/// std::invalid_argument when the embedded file is no PNG that read_png() reads.
````

Before: `std::shared_ptr<const kinetra::RgbaImage> still(std::string_view name);`

## Line 25

````cpp
/// The names of the stills the build embeds, sorted.
````

Before: `std::vector<std::string_view> still_names();`

## Line 27

````cpp
// namespace launcher
````
