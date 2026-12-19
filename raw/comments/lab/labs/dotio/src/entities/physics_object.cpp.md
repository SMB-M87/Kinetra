# Comments of labs/dotio/src/entities/physics_object.cpp

Raw material, not published: the comments removed from `labs/dotio/src/entities/physics_object.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
// Legacy steering supplies a velocity change, not a force in newtons.
````

Before: `kinetra::apply_body_impulse(body, force * body.mass, body.position);`

## Line 41

````cpp
// namespace dotio
````
