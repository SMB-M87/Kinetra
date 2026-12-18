# Comments of labs/evo/include/evo/hand.h

Raw material, not published: the comments removed from `labs/evo/include/evo/hand.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// The hand of someone who watches: the tools a right click uses, and the toolbar that picks
````

Before: `namespace evo {`

## Line 14

````cpp
/// one (#628). Headless: the toolbar's buttons are screen rectangles from fixed numbers, and
````

Before: `namespace evo {`

## Line 15

````cpp
/// the keys and clicks that pick a tool are read from a kinetra::Input, so the mapping is
````

Before: `namespace evo {`

## Line 16

````cpp
/// tested without a window. The presentation only draws the toolbar and the preview.
````

Before: `namespace evo {`

## Line 19

````cpp
/// What a right click on the world does.
````

Before: `enum class HandTool : std::uint8_t {`

## Line 21

````cpp
/// Scatters food around the point (World::scatter_food), in every world.
````

Before: `food,`

## Line 23

````cpp
/// Lights the cold hearth under the point (World::light_camp_fire), in a settling world.
````

Before: `fire,`

## Line 25

````cpp
/// Gives stone to the camp under the point (World::give_stone), in a settling world.
````

Before: `stone,`

## Line 27

````cpp
/// Starts a drought over the whole world, wherever the click is (World::start_drought), in
````

Before: `drought,`

## Line 28

````cpp
/// every world; nothing while one runs.
````

Before: `drought,`

## Line 30

````cpp
/// Releases a pack of hunters around the point (World::release_hunters), where the program
````

Before: `hunters,`

## Line 31

````cpp
/// gave the hand a hunter founder.
````

Before: `hunters,`

## Line 35

````cpp
/// The tools in toolbar order; the key of the tool at index i is the digit i + 1.
````

Before: `inline constexpr std::array<HandTool, 5> hand_tools{HandTool::food, HandTool::fire, HandTool::stone,`

## Line 39

````cpp
/// One flag per tool of hand_tools, in its order: which tools a world offers, or which tools'
````

Before: `using HandToolFlags = std::array<bool, hand_tools.size()>;`

## Line 40

````cpp
/// keys or touch buttons started this frame.
````

Before: `using HandToolFlags = std::array<bool, hand_tools.size()>;`

## Line 43

````cpp
/// The digit keys in order, as far as kinetra::Key has them: the tool at index i of
````

Before: `inline constexpr std::array<kinetra::Key, 6> tool_keys{kinetra::Key::one,   kinetra::Key::two,`

## Line 44

````cpp
/// hand_tools is picked by tool_keys[i].
````

Before: `inline constexpr std::array<kinetra::Key, 6> tool_keys{kinetra::Key::one,   kinetra::Key::two,`

## Line 50

````cpp
/// The tool's name on its button and in the touched counter: FOOD, FIRE, STONE, DROUGHT or
````

Before: `std::string_view hand_tool_label(HandTool tool);`

## Line 51

````cpp
/// HUNTERS.
````

Before: `std::string_view hand_tool_label(HandTool tool);`

## Line 54

````cpp
/// The toolbar's place and size in screen pixels (Y down): on the row of the settings
````

Before: `struct HandToolbar {`

## Line 55

````cpp
/// overlay's SETTINGS button, the explain guide's `?` button beside it
````

Before: `struct HandToolbar {`

## Line 56

````cpp
/// (kinetra_lab::Guide::help_rect) and DEBUG, right of where the DEBUG cell ends, also while
````

Before: `struct HandToolbar {`

## Line 57

````cpp
/// DEBUG is not shown, so the tools never move (#643, #728, #939). The row starts with a HAND label, which
````

Before: `struct HandToolbar {`

## Line 58

````cpp
/// names what the buttons are, then a cell per tool, clickable as a whole; a button is drawn `inset` inside
````

Before: `struct HandToolbar {`

## Line 59

````cpp
/// its cell, as SETTINGS and DEBUG are. `height` and `inset` equal kinetra::SettingsOverlay's public
````

Before: `struct HandToolbar {`

## Line 60

````cpp
/// `toolbar_height` and `toolbar_inset`, and `left` is its `debug_button_right`; logic may not include that
````

Before: `struct HandToolbar {`

## Line 61

````cpp
/// runtime header, so the presentation holds the equalities with static_asserts
````

Before: `struct HandToolbar {`

## Line 62

````cpp
/// (src/presentation/presentation.cpp), and a graphics test reads a drawn frame to hold that the rows do not
````

Before: `struct HandToolbar {`

## Line 63

````cpp
/// overlap.
````

Before: `struct HandToolbar {`

## Line 64

````cpp
///
````

Before: `struct HandToolbar {`

## Line 65

````cpp
/// Where the row grows as tools are added (#694, choice U1) is decided by `named_cells` alone:
````

Before: `struct HandToolbar {`

## Line 66

````cpp
/// true is (a), a cell of 60 pixels per tool with its digit and name, so the habitat's title
````

Before: `struct HandToolbar {`

## Line 67

````cpp
/// moves right of the last one; false is (b), a narrow cell per tool with its digit and a
````

Before: `struct HandToolbar {`

## Line 68

````cpp
/// swatch of the tool's color, the name in the preview's hint beside the pointer (FOOD, the
````

Before: `struct HandToolbar {`

## Line 69

````cpp
/// first tool, has none: its green ring is its hint). (b), the user's pick of 2026-12-12:
````

Before: `struct HandToolbar {`

## Line 70

````cpp
/// with (a) four tools already push the title past the launcher's smallest window.
````

Before: `struct HandToolbar {`

## Line 76

````cpp
/// Screen rectangle of the HAND label, the row's first cell; a click there picks nothing.
````

Before: `static kinetra::Aabb label();`

## Line 78

````cpp
/// Screen rectangle of the cell of `hand_tools[index]`. Requires index < hand_tools.size().
````

Before: `static kinetra::Aabb button(std::size_t index);`

## Line 80

````cpp
/// Screen rectangle around the label and all the cells.
````

Before: `static kinetra::Aabb bounds();`

## Line 84

````cpp
/// The tool this frame's input picks: the digit key of a tool (tool_keys), or a left click on
````

Before: `std::optional<HandTool> picked_tool(const kinetra::Input &input, const HandToolFlags &available);`

## Line 85

````cpp
/// its button. A tool is picked only where `available` holds for it; otherwise its key and its
````

Before: `std::optional<HandTool> picked_tool(const kinetra::Input &input, const HandToolFlags &available);`

## Line 86

````cpp
/// button do nothing. Returns nullopt when the input picks nothing.
````

Before: `std::optional<HandTool> picked_tool(const kinetra::Input &input, const HandToolFlags &available);`

## Line 88

````cpp
/// The tool a frame picks from its actions: `started[i]` when the key or the touch button of
````

Before: `std::optional<HandTool> picked_tool(const HandToolFlags &started, bool clicked, kinetra::Vec2 pointer,`

## Line 89

````cpp
/// `hand_tools[i]` started, or a `clicked` press at `pointer` on its toolbar button (a left
````

Before: `std::optional<HandTool> picked_tool(const HandToolFlags &started, bool clicked, kinetra::Vec2 pointer,`

## Line 90

````cpp
/// click or a tap); only a tool `available` holds for. picked_tool(input, available) is this
````

Before: `std::optional<HandTool> picked_tool(const HandToolFlags &started, bool clicked, kinetra::Vec2 pointer,`

## Line 91

````cpp
/// with the digit keys' hits and the left click.
````

Before: `std::optional<HandTool> picked_tool(const HandToolFlags &started, bool clicked, kinetra::Vec2 pointer,`

## Line 95

````cpp
/// Whether the screen point is on the toolbar, its label included, where a click picks a tool
````

Before: `bool over_toolbar(kinetra::Vec2 screen_point);`

## Line 96

````cpp
/// or nothing and does not reach the world.
````

Before: `bool over_toolbar(kinetra::Vec2 screen_point);`

## Line 99

````cpp
/// What the selected tool shows under the pointer before a right click: the ring a click
````

Before: `struct HandPreview {`

## Line 100

````cpp
/// would reach and the hint beside it.
````

Before: `struct HandPreview {`

## Line 102

````cpp
/// Center and radius of the ring, in world units; a radius of zero draws no ring, as for
````

Before: `kinetra::Vec2 center{};`

## Line 103

````cpp
/// DROUGHT, which has no target.
````

Before: `kinetra::Vec2 center{};`

## Line 106

````cpp
/// Whether a right click there would act: false for FIRE away from a cold hearth, for
````

Before: `bool ready{};`

## Line 107

````cpp
/// STONE away from a camp, for DROUGHT while one runs, and for HUNTERS where no hunter
````

Before: `bool ready{};`

## Line 108

````cpp
/// fits (World::pack_size()).
````

Before: `bool ready{};`

## Line 110

````cpp
/// The text beside the ring; empty for FOOD, whose green ring is the hint.
````

Before: `std::string_view hint{};`

## Line 112

````cpp
/// The hunters a right click would release (HUNTERS' pack, World::pack_size()); zero for
````

Before: `int pack{};`

## Line 113

````cpp
/// every other tool.
````

Before: `int pack{};`

## Line 117

````cpp
// namespace evo
````
