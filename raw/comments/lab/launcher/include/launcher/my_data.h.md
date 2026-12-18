# Comments of launcher/include/launcher/my_data.h

Raw material, not published: the comments removed from `launcher/include/launcher/my_data.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// MY DATA, what the launcher keeps between runs (SMB-M87/Kinetra-Lab#475, step 5), as rows of every
````

Before: `#include "launcher/applications.h"`

## Line 3

````cpp
// lab's settings panel (#937, step 3b). On the desktop it is one row, DATA FOLDER, that names the
````

Before: `#include "launcher/applications.h"`

## Line 4

````cpp
// folder the run's store keeps its files in: a person copies that folder to move to another
````

Before: `#include "launcher/applications.h"`

## Line 5

````cpp
// computer. In the web build, whose storage is no folder, it is EXPORT, a download of every entry
````

Before: `#include "launcher/applications.h"`

## Line 6

````cpp
// as one bundle (kinetra_lab::export_bundle, kinetra-lab-data.json), and IMPORT, which takes such a
````

Before: `#include "launcher/applications.h"`

## Line 7

````cpp
// file back through the browser's file picker and starts the page again with it. IMPORT also takes
````

Before: `#include "launcher/applications.h"`

## Line 8

````cpp
// one scene file of Demo, a friend's download, into Demo's `scenes/` (#502, step 6).
````

Before: `#include "launcher/applications.h"`

## Line 9

````cpp
// A press leaves a notice (Notice, ImportWait) that WithMyData shows over the lab's session.
````

Before: `#include "launcher/applications.h"`

## Line 26

````cpp
/// MY DATA's rows in the web build, in the order of the settings panel.
````

Before: `inline constexpr std::size_t my_data_export = 0, my_data_import = 1;`

## Line 29

````cpp
/// MY DATA of one run: its rows for the settings panel of every lab (GuideMemory::data_rows), and
````

Before: `class MyData : public std::enable_shared_from_this<MyData> {`

## Line 30

````cpp
/// the notice a press of one leaves, which WithMyData takes and shows. One notice waits at a time,
````

Before: `class MyData : public std::enable_shared_from_this<MyData> {`

## Line 31

````cpp
/// for every lab of the run: the launcher runs one session at a time, and that session's wrapper
````

Before: `class MyData : public std::enable_shared_from_this<MyData> {`

## Line 32

````cpp
/// takes it in the frame of the press. Made with std::make_shared:
````

Before: `class MyData : public std::enable_shared_from_this<MyData> {`

## Line 33

````cpp
/// its rows reach it through a weak pointer, and do nothing once it is gone.
````

Before: `class MyData : public std::enable_shared_from_this<MyData> {`

## Line 36

````cpp
/// MY DATA over `store`: with `files` (the web build, Options::page_files) EXPORT and IMPORT,
````

Before: `MyData(std::shared_ptr<kinetra_lab::Store> store, std::shared_ptr<kinetra_lab::PageFiles> files);`

## Line 37

````cpp
/// without (the desktop) DATA FOLDER. Throws std::invalid_argument without a store.
````

Before: `MyData(std::shared_ptr<kinetra_lab::Store> store, std::shared_ptr<kinetra_lab::PageFiles> files);`

## Line 40

````cpp
/// The settings panel's action rows: EXPORT and IMPORT (my_data_export, my_data_import), or one
````

Before: `[[nodiscard]] std::vector<kinetra::ActionRow> rows();`

## Line 41

````cpp
/// DATA FOLDER row whose text names the data folder (data_place()). A press acts in the frame of
````

Before: `[[nodiscard]] std::vector<kinetra::ActionRow> rows();`

## Line 42

````cpp
/// the press, as the browser's file picker demands, and leaves its notice for take().
````

Before: `[[nodiscard]] std::vector<kinetra::ActionRow> rows();`

## Line 44

````cpp
/// The notice the latest press left, once: what EXPORT did (export_data()), IMPORT waiting for
````

Before: `[[nodiscard]] std::unique_ptr<kinetra::Session> take() { return std::move(pending_); }`

## Line 45

````cpp
/// its file (ImportWait), or the DATA FOLDER notice; null when no press is waiting.
````

Before: `[[nodiscard]] std::unique_ptr<kinetra::Session> take() { return std::move(pending_); }`

## Line 49

````cpp
/// What a press of row `row` does, and the notice it leaves.
````

Before: `[[nodiscard]] std::unique_ptr<kinetra::Session> press(std::size_t row);`

## Line 57

````cpp
/// A lab's session with MY DATA's notices over it: after each frame of the lab, it takes the notice
````

Before: `class WithMyData final : public kinetra::Session {`

## Line 58

````cpp
/// a press in the settings panel left (MyData::take) and runs it in the lab's place until the notice
````

Before: `class WithMyData final : public kinetra::Session {`

## Line 59

````cpp
/// asks to leave; the lab, its settings panel still open, then runs on. Its title stays the lab's.
````

Before: `class WithMyData final : public kinetra::Session {`

## Line 62

````cpp
/// `lab` with the notices of `data`. Neither may be null.
````

Before: `WithMyData(std::unique_ptr<kinetra::Session> lab, std::shared_ptr<MyData> data);`

## Line 67

````cpp
/// The lab's request; none while a notice shows.
````

Before: `kinetra::SessionRequest request() const override;`

## Line 69

````cpp
/// The notice's while one shows, so Escape leaves it; the lab's otherwise.
````

Before: `bool close_on_escape() const override;`

## Line 71

````cpp
/// The notice showing, or null.
````

Before: `[[nodiscard]] kinetra::Session *notice() const { return notice_.get(); }`

## Line 73

````cpp
/// The lab's session.
````

Before: `[[nodiscard]] kinetra::Session &lab() const { return *lab_; }`

## Line 82

````cpp
/// Where `store` keeps a person's data, in words for a person: the data folder's path, or that a
````

Before: `std::string data_place(const kinetra_lab::Store &store);`

## Line 83

````cpp
/// memory store keeps nothing past the run, or the browser's storage.
````

Before: `std::string data_place(const kinetra_lab::Store &store);`

## Line 86

````cpp
/// What EXPORT shows once the browser has the download, or why it has none: the bundle of every
````

Before: `std::unique_ptr<kinetra::Session> export_data(const kinetra_lab::Store &store, kinetra_lab::PageFiles &files);`

## Line 87

````cpp
/// entry of `store`, handed to `files` as kinetra_lab::export_entry.
````

Before: `std::unique_ptr<kinetra::Session> export_data(const kinetra_lab::Store &store, kinetra_lab::PageFiles &files);`

## Line 90

````cpp
/// What IMPORT does with the text of the chosen file: an export bundle goes through
````

Before: `kinetra_lab::ImportResult import_file(kinetra_lab::Store &store, std::string_view text);`

## Line 91

````cpp
/// kinetra_lab::import_bundle(); a scene file of Demo (`demo.scene`) is
````

Before: `kinetra_lab::ImportResult import_file(kinetra_lab::Store &store, std::string_view text);`

## Line 92

````cpp
/// written as it is under Demo's `scenes/`, at free_scene_entry() of its envelope's name, so it
````

Before: `kinetra_lab::ImportResult import_file(kinetra_lab::Store &store, std::string_view text);`

## Line 93

````cpp
/// never replaces a person's file and its problems, if any, show where the lab lists it. Any other
````

Before: `kinetra_lab::ImportResult import_file(kinetra_lab::Store &store, std::string_view text);`

## Line 94

````cpp
/// text is refused, and a store without room keeps nothing (`full`). Throws what the store throws
````

Before: `kinetra_lab::ImportResult import_file(kinetra_lab::Store &store, std::string_view text);`

## Line 95

````cpp
/// when it cannot read or write for another reason than room.
````

Before: `kinetra_lab::ImportResult import_file(kinetra_lab::Store &store, std::string_view text);`

## Line 98

````cpp
/// IMPORT, after it opened the browser's file picker: waits for the file, imports it into the
````

Before: `class ImportWait final : public kinetra::Session {`

## Line 99

````cpp
/// store, and says what it did. When something was imported, leaving starts the page again, so
````

Before: `class ImportWait final : public kinetra::Session {`

## Line 100

````cpp
/// every lab reads its settings and records anew; otherwise it goes back to the lab (WithMyData).
````

Before: `class ImportWait final : public kinetra::Session {`

## Line 101

````cpp
/// Escape or the gamepad's B goes back while it waits, and so does a picker closed without a file.
````

Before: `class ImportWait final : public kinetra::Session {`

## Line 104

````cpp
/// Waits for the file of `files`' last choose(), to import into `store`. Neither may be null.
````

Before: `ImportWait(std::shared_ptr<kinetra_lab::Store> store, std::shared_ptr<kinetra_lab::PageFiles> files);`

## Line 107

````cpp
/// While waiting: asks `files` for the file and imports it; Escape or B goes back. With the
````

Before: `void advance(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera) override;`

## Line 108

````cpp
/// result: Enter, Space, Escape, A, B or a click leaves, starting the page again after an import.
````

Before: `void advance(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera) override;`

## Line 110

````cpp
/// A notice that says to choose the file, then what the import did.
````

Before: `void render(kinetra::Runtime &runtime) override;`

## Line 114

````cpp
/// Escape goes back to the page instead of closing the window.
````

Before: `bool close_on_escape() const override { return false; }`

## Line 117

````cpp
/// What the import did, once the file came.
````

Before: `[[nodiscard]] const std::optional<kinetra_lab::ImportResult> &result() const { return result_; }`

## Line 119

````cpp
/// The notice's heading and text as render() draws them.
````

Before: `[[nodiscard]] std::string heading() const;`

## Line 124

````cpp
/// Whether the import wrote an entry, so leaving starts the page again.
````

Before: `[[nodiscard]] bool restarts() const;`

## Line 133

````cpp
// namespace launcher
````
