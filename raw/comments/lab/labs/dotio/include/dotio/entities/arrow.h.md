# Comments of labs/dotio/include/dotio/entities/arrow.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/arrow.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
//
````

Before: `#pragma once`

## Line 2

````cpp
// Created by Priory on 3/8/2024.
````

Before: `#pragma once`

## Line 3

````cpp
//
````

Before: `#pragma once`

## Line 10

````cpp
/// An enemy's arrow: flies at constant velocity until Simulation::update_arrows stops it at a wall,
````

Before: `struct Arrow : MovingObject {`

## Line 11

````cpp
/// a crate or the player.
````

Before: `struct Arrow : MovingObject {`

## Line 13

````cpp
/// An arrow at `position` flying at `velocity` legacy pixels per update; inactive until
````

Before: `explicit Arrow(kinetra::Vec2 position, kinetra::Vec2 velocity);`

## Line 14

````cpp
/// its pool slot activates it.
````

Before: `explicit Arrow(kinetra::Vec2 position, kinetra::Vec2 velocity);`

## Line 21

````cpp
// namespace dotio
````
