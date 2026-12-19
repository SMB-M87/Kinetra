# Comments of launcher/src/my_data.cpp

Raw material, not published: the comments removed from `launcher/src/my_data.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// The window's title while one of MY DATA's notices shows.
````

Before: `std::string window() {`

## Line 26

````cpp
/// `count` entries, in words: "1 entry", "3 entries".
````

Before: `std::string entries_text(std::size_t count) {`

## Line 31

````cpp
/// `bytes` in words: bytes below a kilobyte, else kilobytes with one decimal.
````

Before: `std::string size_text(std::size_t bytes) {`

## Line 40

````cpp
/// The text of DATA FOLDER's notice.
````

Before: `std::string folder_text(const kinetra_lab::Store &store) {`

## Line 49

````cpp
// namespace
````

Before: `std::string data_place(const kinetra_lab::Store &store) {`

## Line 67

````cpp
// A press leaves its notice for take(); a row that outlives its MyData does nothing.
````

Before: `const auto pressed = [self = weak_from_this()](std::size_t row) {`

## Line 77

````cpp
// The folder's path; a memory store keeps nothing, which the press explains.
````

Before: `const bool folder = dynamic_cast<const kinetra_lab::FolderStore *>(store_.get()) != nullptr;`

## Line 88

````cpp
// In the frame of the click or key that pressed IMPORT, as the browser demands.
````

Before: `files_->choose();`

## Line 102

````cpp
// A notice asks only to leave: back to the lab, whose panel is still open.
````

Before: `if (notice_->request() != kinetra::SessionRequest::none)`

## Line 161

````cpp
// The labs whose scene files IMPORT takes, by their envelope's format.
````

Before: `struct SceneLab {`

## Line 175

````cpp
// A name of only blanks is no name: the scene is then "Scene", as one without a name.
````

Before: `const auto found = document.find("name");`

## Line 265

````cpp
// namespace launcher
````
