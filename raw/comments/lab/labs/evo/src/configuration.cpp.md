# Comments of labs/evo/src/configuration.cpp

Raw material, not published: the comments removed from `labs/evo/src/configuration.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// Indexed by Configuration.
````

Before: `constexpr std::array<Named, configurations.size()> named{{`

## Line 31

````cpp
/// The offset of the name's generator from the seed, apart from every stream of the world.
````

Before: `constexpr std::uint32_t name_stream = 0x4e414d45u;`

## Line 33

````cpp
// namespace
````

Before: `const std::array<std::string_view, 48> line_names{`

## Line 78

````cpp
// Night and day (#1048): hunters come only by night, none of the world's own.
````

Before: `settings.night.on = true;`

## Line 109

````cpp
// namespace evo
````
