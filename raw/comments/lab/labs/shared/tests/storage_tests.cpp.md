# Comments of labs/shared/tests/storage_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/storage_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for what a Lab program keeps between runs (kinetra_lab/storage.h): entry
````

Before: `#include "kinetra_lab/storage.h"`

## Line 2

````cpp
// names, the memory and folder stores, the atomic write, and the versioned documents with their
````

Before: `#include "kinetra_lab/storage.h"`

## Line 3

````cpp
// migrations, newer entries and unreadable ones; export and import of every entry in one
````

Before: `#include "kinetra_lab/storage.h"`

## Line 4

````cpp
// bundle; the data folder and the run's store.
````

Before: `#include "kinetra_lab/storage.h"`

## Line 35

````cpp
/// A fresh, empty folder under the system's temporary one, removed again at the end of a case.
````

Before: `struct TemporaryFolder {`

## Line 36

````cpp
/// Its name ends in a clock reading, so two runs at once do not remove each other's folders.
````

Before: `struct TemporaryFolder {`

## Line 63

````cpp
/// A test format at version 2: version 1 kept `{"name": …}`, version 2 keeps `{"title": …}`.
````

Before: `Document test_format() {`

## Line 74

````cpp
/// A page's storage as a browser keeps it: keys and values, with room for `room` characters of
````

Before: `class FakePageStorage final : public kinetra_lab::PageStorage {`

## Line 75

````cpp
/// keys and values together (a browser counts its quota so). The test keeps `keys` to look in.
````

Before: `class FakePageStorage final : public kinetra_lab::PageStorage {`

## Line 104

````cpp
// A browser lists keys in no particular order.
````

Before: `std::ranges::reverse(result);`

## Line 114

````cpp
/// A web store over a fake page storage of `room` characters, whose keys the test sees.
````

Before: `std::unique_ptr<WebStore> web_store(const std::shared_ptr<FakePageStorage::Keys> &keys,`

## Line 120

````cpp
/// The same cases run over every store: one in memory, one in a folder and one in a page.
````

Before: `std::vector<std::unique_ptr<Store>> stores(const TemporaryFolder &folder) {`

## Line 129

````cpp
// namespace
````

Before: `TEST_CASE("entry names are relative paths of lower-case letters, digits, dots, dashes and underscores") {`

## Line 177

````cpp
// A write that a crash cut off leaves its .tmp beside the whole old file.
````

Before: `put_file(folder.path / "dotio" / "record.json.tmp", "cut o");`

## Line 181

````cpp
// The next write replaces both.
````

Before: `store.write("dotio/record.json", "new");`

## Line 186

````cpp
// A file whose name is no entry name is neither listed nor touched.
````

Before: `put_file(folder.path / "Notes.TXT", "mine");`

## Line 189

````cpp
// A second store over the same folder reads what the first wrote.
````

Before: `CHECK(FolderStore(folder.path).read("dotio/record.json") == "new");`

## Line 196

````cpp
// A folder where the entry's file belongs: the rename over it fails.
````

Before: `put_file(folder.path / "record.json" / "inside.txt", "kept");`

## Line 206

````cpp
// A file where a folder of the name belongs: no such entry.
````

Before: `put_file(folder.path / "dotio", "a file");`

## Line 209

````cpp
// A link to itself cannot be examined: an error, never "no entry" that a write then replaces.
````

Before: `std::error_code error;`

## Line 254

````cpp
// Room for the key kinetra-lab/test.json (21 characters) and 40 characters of text.
````

Before: `const auto store = web_store(keys, 61);`

## Line 261

````cpp
// A document's write says so too, and an unreadable entry without room to be set aside
````

Before: `store->write("test.json", "not json");`

## Line 262

````cpp
// stays where it is.
````

Before: `store->write("test.json", "not json");`

## Line 299

````cpp
// Reading alone leaves the entry as it was; the next write stores version 2.
````

Before: `CHECK(store.read("test.json") == stored("lab.test", 1, {{"name", "old"}}));`

## Line 348

````cpp
// Another format: set aside too, replacing the earlier unreadable entry.
````

Before: `const auto other = stored("lab.other", 1, {{"title", "x"}});`

## Line 355

````cpp
// A header without data, a version below 1 and a migration that fails are unreadable.
````

Before: `for (const auto &text :`

## Line 364

````cpp
// After it was set aside, the next write stores the current version.
````

Before: `CHECK(format.write(*store, "test.json", {{"title", "new"}}));`

## Line 373

````cpp
// Any UTF-8 text: a document, a text world with no JSON in it, an empty entry.
````

Before: `source->write("settings.json", stored("kinetra-lab.settings", 1, {{"calm", true}}));`

## Line 455

````cpp
// Room for the key kinetra-lab/a.json (18 characters) and 3 characters of text.
````

Before: `const auto store = web_store(keys, 21);`

## Line 492

````cpp
/// The names of `store`'s entries, sorted.
````

Before: `std::vector<std::string> names(const kinetra_lab::Store &store) {`

## Line 499

````cpp
// namespace
````

Before: `TEST_CASE("a budget removes its family's oldest entries first, never a pinned one or another family's") {`

## Line 506

````cpp
// Too many: keep 3 of them.
````

Before: `CHECK(kinetra_lab::trim(store, {"r/", 1000, 3, {}}) == std::vector<std::string>{"r/1"});`

## Line 508

````cpp
// Too large: 30 bytes in 25, with the oldest pinned.
````

Before: `CHECK(kinetra_lab::trim(store, {"r/", 25, 0, {"r/2"}}) == std::vector<std::string>{"r/3"});`

## Line 511

````cpp
// Within the budget: nothing goes.
````

Before: `CHECK(kinetra_lab::trim(store, {"r/", 20, 2, {}}).empty());`

## Line 513

````cpp
// Only pinned ones and the spared one left: they stay, though the family is too large.
````

Before: `CHECK(kinetra_lab::trim(store, {"r/", 5, 0, {"r/2"}}, "r/4").empty());`

## Line 525

````cpp
// The newest is spared even where it is not last by name.
````

Before: `CHECK(kinetra_lab::write_within(store, budget, "evo/0", std::string(20, '0')));`

## Line 549

````cpp
// The second a time falls in, also before the epoch: never the next one.
````

Before: `CHECK(kinetra_lab::time_stamp(system_clock::time_point{} - 1ms) == "19691231-235959");`

## Line 560

````cpp
// One byte over: only as many as it takes go, oldest first.
````

Before: `CHECK(kinetra_lab::trim(store, {"r/", 29, 0, {}}) == std::vector<std::string>{"r/1"});`

## Line 584

````cpp
// The same name again, as large: the old text does not count, so nothing else goes.
````

Before: `CHECK(kinetra_lab::write_within(store, budget, "evo/b", std::string(15, 'B')));`

## Line 588

````cpp
// Exactly the budget: it stays, and everything older makes room for it.
````

Before: `CHECK(kinetra_lab::write_within(store, budget, "evo/c", std::string(20, 'c')));`

## Line 594

````cpp
/// A store whose backend has no room for any write, as a full browser storage.
````

Before: `class FullStore final : public kinetra_lab::Store {`

## Line 613

````cpp
// namespace
````

Before: `TEST_CASE("a write within a budget that the backend has no room for removes nothing") {`

## Line 625

````cpp
/// An environment of exactly `variables`, as data_folder reads one.
````

Before: `kinetra_lab::EnvironmentVariable environment(std::map<std::string, std::string> variables) {`

## Line 634

````cpp
// namespace
````

Before: `TEST_CASE("the data folder is APPDATA's on Windows and XDG's elsewhere, with HOME's as the fallback") {`

## Line 640

````cpp
// A value is UTF-8, on Windows too, where a narrow path would mean the code page (#920).
````

Before: `CHECK(data_folder(true, environment({{"APPDATA", "C:/Users/Zo\u00eb/AppData/Roaming"}}))`

## Line 650

````cpp
// An empty or relative XDG_DATA_HOME is ignored, as the XDG rule says.
````

Before: `CHECK(data_folder(false, environment({{"XDG_DATA_HOME", ""}, {"HOME", "/home/a"}})) ==`

## Line 661

````cpp
/// APPDATA set to `value` for the length of a case, and the old value (or none) back at its end.
````

Before: `struct ScopedAppData {`

## Line 662

````cpp
/// Wide, so the value reaches the environment whatever the code page holds.
````

Before: `struct ScopedAppData {`

## Line 675

````cpp
// namespace
````

Before: `TEST_CASE("on Windows a user name outside ASCII keeps its data folder, in the code page and outside it") {`

## Line 678

````cpp
// ë is in every Western code page; Greek and Japanese are outside code page 1252, the one of
````

Before: `for (const std::wstring &user :`

## Line 679

````cpp
// the CI runners. The narrow getenv gives such a character as `?` (#920).
````

Before: `for (const std::wstring &user :`

## Line 688

````cpp
// Through the run's store, as the launcher's first start writes its settings.
````

Before: `const auto run = kinetra_lab::run_store(std::nullopt);`

## Line 711

````cpp
// Nothing is made before the first write.
````

Before: `CHECK_FALSE(fs::exists(folder.path));`

## Line 714

````cpp
// An empty value, such as an unset variable in a script, never means the data folder.
````

Before: `CHECK_THROWS_AS(static_cast<void>(kinetra_lab::run_store(std::string())), std::invalid_argument);`

## Line 717

````cpp
// Without --data: a folder store in this machine's data folder, or memory when it has none.
````

Before: `const auto run = kinetra_lab::run_store(std::nullopt);`

## Line 718

````cpp
// Never written to here, so a person's data stays as it is.
````

Before: `const auto run = kinetra_lab::run_store(std::nullopt);`

## Line 730

````cpp
// e with diaeresis is in every Western code page; Greek and Japanese are outside code page 1252,
````

Before: `const std::vector<std::string> names{"Zo\u00eb", "Zo\u00eb \u0396\u03c9\u03ae \u6771\u4eac"};`

## Line 731

````cpp
// the one of the CI runners, where the narrow argv and a narrow path give them as `?`.
````

Before: `const std::vector<std::string> names{"Zo\u00eb", "Zo\u00eb \u0396\u03c9\u03ae \u6771\u4eac"};`

## Line 738

````cpp
// --data: the run's store writes into the folder of that name.
````

Before: `const TemporaryFolder folder("kinetra-lab-run-store-utf8");`

## Line 744

````cpp
// As UTF-8: doctest prints a path with string(), which throws outside the code page on libc++.
````

Before: `CHECK(store->root().u8string() == data.u8string());`

## Line 759

````cpp
// The program's own command line: this test's name first.
````

Before: `const char *const narrow[] = {"ignored"};`
