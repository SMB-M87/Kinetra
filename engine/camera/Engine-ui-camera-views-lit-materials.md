# Materials and murals in a lit world

A gray wall could be concrete, steel or paper; it is the grain that tells. This page shows how to give a surface in a lit world the look of concrete, asphalt, metal, wood, grass or sand, and how to paint a picture on it. You need no image files for either. You will also find how to keep it calm far away, and what to leave out on a phone.

## Table of contents

- [Choosing a material](#choosing-a-material)
- [Where the pattern lies](#where-the-pattern-lies)
- [Far away and on a phone](#far-away-and-on-a-phone)
- [Painting a mural](#painting-a-mural)
- [Several murals in one image](#several-murals-in-one-image)
- [Invariants and contracts](#invariants-and-contracts)

[Drawing a lit world with a sky](Engine-ui-camera-views-lit) · [Shadows in a lit world](Engine-ui-camera-views-lit-shadows) · [Making a mesh](Engine-ui-camera-views-meshes) · [Documentation index](Home)

## Choosing a material

Each piece of a [lit scene](Engine-ui-camera-views-lit#filling-a-scene) has a `Surface` ([surface.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/surface.h)). `made_of` gives one that looks like a material:

```cpp
kinetra::Surface wall = kinetra::made_of(kinetra::Material::concrete);
wall.color = {0.75f, 0.45f, 0.35f}; // painted concrete
scene.fixed.push_back({lit_wall, wall});
```

The color stays the average of the surface, and the pattern goes lighter and darker around it. So you can paint concrete red, and from afar it is the red you chose. Without a material a surface is `Material::plain`: one even color.

Metal also mirrors the sky, the ground's color and the sun, so it changes as you walk past. It does not mirror the other pieces. In shadow it loses the sun and its glow.

The patterns are made for a world in metres. In a world with another unit, the planks and grains get the wrong size.

## Where the pattern lies

Build a floor from three slabs, and a picture glued on each would show where they meet. Here nothing is glued. The pattern fills space, like the grain in a block of wood, and a surface shows the place where it cuts through. What that space is tied to depends on the piece:

| Piece | The pattern is tied to | So |
| --- | --- | --- |
| Fixed: concrete, asphalt, grass, sand | The world | Slabs that meet share one pattern, however they are turned |
| Fixed: wood, metal | The world, turned along with the piece | Pieces with the same rotation share one pattern |
| Moving | The piece itself | A board carries its pattern along |

*Takeaway:* parts that stand still join without a seam, unless they are wood or metal and turned differently, and there a real joint shows too.

**Wood and metal have their grain along the piece's own x.** Make a rail or a plank along x, and place it with the `pose` of its `LitPiece`. A mesh that already lies turned in the world, as `surface_mesh` makes it from a whole `Solid`, has no turn of its own: its grain runs along the world's x.

Concrete has joints, thin dark lines every 3 meters in x and y. The first lie 1.5 meters from the origin of the world, or of the piece when it moves.

## Far away and on a phone

A grain of sand is far smaller than a pixel at fifty meters. Drawn anyway, it would flicker at every step you take. So a pattern consists of layers, from large patches to fine grain, and each layer fades to its average before it gets smaller than a pixel. A layer that has faded costs almost nothing.

The finest layers cost the most up close. `scene.fine_grain = false` leaves them out, for a phone for example; the patches, the joints and the murals stay. You can change it at any frame, and nothing is sent again for it. How much it saves on a real phone has not been measured.

## Painting a mural

A mural is a picture on a piece, like paint sprayed through a frame. You say where the frame hangs, and the paint lands on what is behind it:

```cpp
// once: an RgbaImage that the application drew itself
scene.murals = std::make_shared<const kinetra::RgbaImage>(1024, 1024, pixels);

// before the wall goes into the scene: 3 m wide, 1.5 m high, on its side toward -y
wall.mural = kinetra::Mural{.center = {0, -1, 1}, .across = {3, 0, 0}, .up = {0, 0, 1.5f}};
```

`across` runs along the picture from left to right and `up` from bottom to top. Their lengths are its width and height. All three are in the piece's own space, so on a moving board the picture moves along.

- **Which side gets it:** the faces that look toward you when `across` points right and `up` points up. In formula: toward `cross(across, up)`. For the underside of a deck, choose them so that this points down. If the mural is missing, it is probably on the wrong side: turn `across` around.
- **How deep it goes:** `depth`, half a meter by default, to both sides of the center. A face farther away gets no paint, even if it looks the same way. On a curved wall, make it large enough for the whole curve.

The paint takes the place of the color, and the pattern of the material stays visible in it. Where the image is clear, the surface shows; where it is half clear, the two mix. A mural does not use the [places in metres](Engine-ui-camera-views-meshes#places-in-metres) of a mesh: those start again on every flat face, so one picture would show up on several.

## Several murals in one image

A scene has one image for all its murals. That way neither a mural nor a material adds a draw call. Each mural takes a part of the image, with `image_corner` and `image_size` as shares of the whole, from 0 to 1, measured from the top left. By default it takes all of it.

- **Give the image sides that are a power of two,** such as 1024, and let each part begin and end on a whole pixel of it. The graphics card also keeps smaller copies for far away, each half the size of the one before. With other sides, their pixels mix neighbouring parts, and a line of the wrong color can show at an edge.
- **Keep the same pointer.** The image is sent once. A new `shared_ptr` is a new image, and is sent again.
- **Count the memory:** four bytes per pixel and a third more for the smaller copies, so 5.3 MB for 1024 × 1024.
- **For one picture across two panels,** give both the *whole* picture, each with the center as seen from that panel. A mural that ends exactly at the join has a soft edge there, and the panel's color shines through.

## Invariants and contracts

- `runtime.draw` throws `std::invalid_argument`, before anything is drawn, for an unknown material and for a mural in a scene without an image.
- It does the same for a mural that is not finite, whose sides are shorter than 0.0001 or not square to each other, whose `depth` is not above 0, or whose part of the image is empty or reaches outside it.
- An image larger than the graphics card takes is refused with `std::invalid_argument`; one that the driver cannot store gives a `std::runtime_error`. The next scene is drawn as usual.
- The same place shows the same pattern in every frame and every run; there is no seed.
- A piece looks the same in `fixed` and in `moving` as long as it stands at the origin without a turn.
- The alpha of the color decides how [see-through](Engine-ui-camera-views-lit#see-through-pieces-and-fading) a piece is, its mural included. The alpha of the image does not.
- Several lit scenes in a frame may each have their own image and their own `fine_grain`.
- The graphics card frees an image at the first frame after its last pointer is gone.
