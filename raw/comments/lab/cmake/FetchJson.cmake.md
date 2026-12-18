# Comments of cmake/FetchJson.cmake

Raw material, not published: the comments removed from `cmake/FetchJson.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# nlohmann_json for a cross build that cannot use the host's package: the Windows cross build
````

Before: `include_guard(GLOBAL)`

## Line 2

````cmake
# (WindowsDependencies.cmake) and the web build (the root CMakeLists.txt), whose toolchains
````

Before: `include_guard(GLOBAL)`

## Line 3

````cmake
# search only their own sysroot. The official json.tar.xz release, pinned by version and
````

Before: `include_guard(GLOBAL)`

## Line 4

````cmake
# SHA-256, downloaded once per build directory.
````

Before: `include_guard(GLOBAL)`

## Line 13

````cmake
# GitHub publishes no digest for this asset; computed from the downloaded release.
````

Before: `set(KINETRA_LAB_JSON_SHA256 42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa)`

## Line 15

````cmake
# OVERRIDE_FIND_PACKAGE lets i4sim's find_package(nlohmann_json 3.11) use this copy.
````

Before: `FetchContent_Declare(nlohmann_json`

## Line 22

````cmake
# A system include, as the host's package is: Lab's warnings, as errors, are for Lab's code,
````

Before: `get_target_property(kinetra_lab_json_includes nlohmann_json INTERFACE_INCLUDE_DIRECTORIES)`

## Line 23

````cmake
# and Clang (the web build) warns inside this copy's serializer.
````

Before: `get_target_property(kinetra_lab_json_includes nlohmann_json INTERFACE_INCLUDE_DIRECTORIES)`
