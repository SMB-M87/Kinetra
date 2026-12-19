# Comments of tools/capture/src/tour/tour.cpp

Raw material, not published: the comments removed from `tools/capture/src/tour/tour.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 28

````cpp
/// How long a button stays down in a click, and a key in the second half of Shift+Ctrl.
````

Before: `constexpr double click_seconds = 0.09, chord_lead_seconds = 0.1;`

## Line 30

````cpp
/// A click ring grows from the first to the second radius while it fades.
````

Before: `constexpr double ring_seconds = 0.45;`

## Line 34

````cpp
/// Seconds a keycap takes to fade after its key is released, and a caption to fade in or out.
````

Before: `constexpr double keycap_fade_seconds = 0.45, caption_fade_seconds = 0.25;`

## Line 36

````cpp
/// Share of the remaining way the pointer covers per frame while it tracks a moving target,
````

Before: `constexpr float tracking_gain = 0.22f, tracking_step = 34;`

## Line 37

````cpp
/// and the longest step it takes then, in pixels.
````

Before: `constexpr float tracking_gain = 0.22f, tracking_step = 34;`

## Line 39

````cpp
/// Distance at which the pointer counts as being on a target it follows, in pixels.
````

Before: `constexpr float on_target = 3;`

## Line 41

````cpp
/// Frames between two notches of the wheel.
````

Before: `constexpr int frames_per_notch = 5;`

## Line 43

````cpp
/// Seconds between two clicks on a `[-]` or `[+]` button.
````

Before: `constexpr double step_click_seconds = 0.17;`

## Line 46

````cpp
/// Captions: text size, distance from the top edge, padding of the backdrop.
````

Before: `constexpr int caption_scale = 3, title_scale = 8;`

## Line 50

````cpp
/// Where a title's top edge sits, as a fraction of the picture's height: below the middle,
````

Before: `constexpr float title_height_fraction = 0.79f;`

## Line 51

````cpp
/// which the launcher's menu, its EXIT button and the settings panel occupy.
````

Before: `constexpr float title_height_fraction = 0.79f;`

## Line 53

````cpp
/// Keycaps: distance of the row from the bottom edge and between two caps.
````

Before: `constexpr float keycap_bottom = 22, keycap_gap = 10;`

## Line 55

````cpp
/// A term line sits below the caption, smaller and in the color of what is for programmers.
````

Before: `constexpr int term_scale = 2;`

## Line 59

````cpp
/// A chapter's card: a band across the picture with the title on it, and how long it stays.
````

Before: `constexpr int card_scale = 6, card_mark_scale = 3;`

## Line 64

````cpp
/// The chapter's name in the lower right corner: text size and distance from the edges.
````

Before: `constexpr int corner_scale = 2;`

## Line 67

````cpp
/// A slide: how dark the picture behind it gets, where its heading and lines sit, and how
````

Before: `constexpr float slide_brightness = 0.05f;`

## Line 68

````cpp
/// fast it and each of its lines fade in.
````

Before: `constexpr float slide_brightness = 0.05f;`

## Line 74

````cpp
/// The keys the tour shows as caps, in the order of the row, with their labels.
````

Before: `constexpr std::pair<Key, std::string_view> keycaps[]{`

## Line 90

````cpp
/// `text` on a dark backdrop, centered on x `center` with its top at `top`.
````

Before: `void draw_caption(Canvas &canvas, std::string_view text, float center, float top, int scale, float padding,`

## Line 99

````cpp
// namespace
````

Before: `struct Tour::PanelMirror {`

## Line 108

````cpp
/// The lab's own action rows after MY DATA's, which the tour has none of.
````

Before: `std::size_t actions;`

## Line 120

````cpp
// settings_rows adds the two lines every application shares.
````

Before: `std::vector<std::string>(debug_lines > 2 ? debug_lines - 2 : 0, "LINE"),`

## Line 124

````cpp
/// Screen position of panel point {x, y}.
````

Before: `Vec2 screen(float x, float y) const { return overlay.screen_point(camera.viewport, {x, y}); }`

## Line 126

````cpp
/// Applies the click the session's panel got at `point`, so sections open here too.
````

Before: `void click(Vec2 point) { overlay.update(input.move_to(point).click().next_frame(), camera); }`

## Line 135

````cpp
// read_frame() takes each picture from the frame that end() read back.
````

Before: `runtime_.reader().read_back(true);`

## Line 151

````cpp
// Evo's founders go to school on a thread: the tour films their world, never the
````

Before: `if (auto *wait = dynamic_cast<launcher::SchoolWait *>(host_.session()))`

## Line 152

````cpp
// wait, so its frames do not depend on the thread's pace.
````

Before: `if (auto *wait = dynamic_cast<launcher::SchoolWait *>(host_.session()))`

## Line 159

````cpp
// The step run_launcher takes: a session that asks for the menu or its configurations
````

Before: `finished_ = true;`

## Line 160

````cpp
// is gone before the menu draws, with the menu on the page of what ran.
````

Before: `finished_ = true;`

## Line 174

````cpp
// The canvas has the window's logical size; with display scaling the drawable is larger.
````

Before: `if (frame.width != scene_.width || frame.height != scene_.height)`

## Line 177

````cpp
// Both run top-down; the canvas has no alpha, and the window is opaque.
````

Before: `for (std::size_t pixel = 0; pixel < scene_.rgb.size() / 3; ++pixel)`

## Line 207

````cpp
// The chapter's name stays in the lower right corner, the one no application draws in.
````

Before: `if (!chapter_title_.empty() && slide_strength_ == 0) {`

## Line 228

````cpp
// A slide has the chapter's name as its heading, so the card gives way as the slide comes.
````

Before: `if (card_strength_ * (1 - slide_strength_) > 0)`

## Line 231

````cpp
// The keys that are down, or were a moment ago, as a centered row of caps.
````

Before: `float row_width = 0;`

## Line 273

````cpp
// The mark sits above the title, and the two are centered in the band together.
````

Before: `const float gap = 26;`

## Line 293

````cpp
// An edge happens once; what is held stays for the next frame.
````

Before: `const Input input = input_.move_to(pointer_).next_frame();`

## Line 295

````cpp
// After EXIT nothing runs any more; the last picture stays, for a fade-out.
````

Before: `if (!finished_)`

## Line 309

````cpp
// A new caption waits until the old one has faded.
````

Before: `const double caption_fade = frame_seconds / caption_fade_seconds;`

## Line 421

````cpp
// A target that kept ahead of the pointer is reached with one more planned move rather
````

Before: `if (kinetra::length(target() - pointer_) > on_target)`

## Line 422

````cpp
// than a jump, which would give the script away.
````

Before: `if (kinetra::length(target() - pointer_) > on_target)`

## Line 455

````cpp
// The frame of the release: the settings panel acts on it.
````

Before: `frame();`

## Line 518

````cpp
// A card's overlay is wider than its card, stays while the pointer is on it and takes a
````

Before: `const Vec2 edge{target.x, target.y < viewport().y / 2 ? 1.f : viewport().y - 1};`

## Line 519

````cpp
// click before the cards and page arrows below it. A pointer that travels across a card
````

Before: `const Vec2 edge{target.x, target.y < viewport().y / 2 ? 1.f : viewport().y - 1};`

## Line 520

````cpp
// reaches its target under that card's overlay, so it comes from the window's edge above or
````

Before: `const Vec2 edge{target.x, target.y < viewport().y / 2 ? 1.f : viewport().y - 1};`

## Line 521

````cpp
// below the target instead, past every overlay.
````

Before: `const Vec2 edge{target.x, target.y < viewport().y / 2 ? 1.f : viewport().y - 1};`

## Line 527

````cpp
// i4sim's blueprint screen shows no overlay to the tour: always from the edge there.
````

Before: `if (!in_menu())`

## Line 568

````cpp
// i4sim's blueprint screen is a menu with LAUNCHER on every page.
````

Before: `if (in_menu() && !menu_.shows(button))`

## Line 578

````cpp
// Shift goes down first and Ctrl joins it, as a hand presses the two.
````

Before: `input_.press(Key::shift);`

## Line 589

````cpp
// On the label's text, a little into it, where a hand would aim.
````

Before: `const float into = std::min(kinetra::text_width(label) / 2, 34.f);`

## Line 616

````cpp
// On the row's label, right of its mark.
````

Before: `const Vec2 point =`

## Line 629

````cpp
// namespace capture
````
