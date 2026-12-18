# Comments of src/runtime/renderer.cpp

Raw material, not published: the comments removed from `src/runtime/renderer.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
// Divide the byte count before comparing dimensions so their product cannot overflow.
````

Before: `constexpr std::size_t channels = 4;`

## Line 27

````cpp
// Filter premultiplied colors so transparent texels contribute no RGB at an edge.
````

Before: `constexpr int opaque = 255;`

## Line 43

````cpp
/// `color` with its alpha multiplied by `opacity`.
````

Before: `Color faded(Color color, float opacity) {`

## Line 48

````cpp
// namespace
````

Before: `ScopedOpacity::ScopedOpacity(Renderer &renderer, float factor)`

## Line 76

````cpp
// Bound the polygon's radial error to roughly a quarter drawable pixel.
````

Before: `const int segments = int(`

## Line 114

````cpp
// Checks `inner` before it draws anything.
````

Before: `const Color clear{color.r, color.g, color.b, 0};`

## Line 115

````cpp
// Each edge's band is two triangles, opaque on the inner edge and transparent on the
````

Before: `const Color clear{color.r, color.g, color.b, 0};`

## Line 116

````cpp
// outer one; blending then fades it, with no texture and no extra shader.
````

Before: `const Color clear{color.r, color.g, color.b, 0};`

## Line 183

````cpp
// namespace kinetra
````
