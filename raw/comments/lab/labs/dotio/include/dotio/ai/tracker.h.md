# Comments of labs/dotio/include/dotio/ai/tracker.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/ai/tracker.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
//
````

Before: `#pragma once`

## Line 2

````cpp
// Created by Priory on 3/9/2024.
````

Before: `#pragma once`

## Line 3

````cpp
//
````

Before: `#pragma once`

## Line 11

````cpp
/// A pooled object: it has an `is_active` flag that marks a slot in use.
````

Before: `template <typename T>`

## Line 18

````cpp
/// A view of a fixed pool with circular slot reuse, and an iterator over all of its slots,
````

Before: `struct Tracker {`

## Line 19

````cpp
/// active or not. Borrowed: it must not outlive the TrackerData that owns the slots.
````

Before: `struct Tracker {`

## Line 32

````cpp
/// Slot `index`, wrapped around the pool size.
````

Before: `T &operator[](const std::size_t index) { return get_instances()[index % size_]; }`

## Line 35

````cpp
/// Copies `instance` into the next slot in circular order, whether that slot is in use or
````

Before: `void add_instance(T instance)`

## Line 36

````cpp
/// not, and activates it.
````

Before: `void add_instance(T instance)`

## Line 66

````cpp
/// Owns a fixed pool of `size` slots and the Tracker that views it. Slot addresses never
````

Before: `template <typename T, size_t size> struct TrackerData {`

## Line 67

````cpp
/// change, so other objects may keep pointers to them.
````

Before: `template <typename T, size_t size> struct TrackerData {`

## Line 82

````cpp
// namespace dotio
````
