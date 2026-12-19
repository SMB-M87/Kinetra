# Comments of labs/shared/include/kinetra_lab/storage.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/storage.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// What a Lab program keeps between runs: named entries of text in a `Store` (in memory, in a
````

Before: `namespace kinetra_lab {`

## Line 18

````cpp
/// folder), and versioned JSON documents on top of them (`Document`). Only presentation targets
````

Before: `namespace kinetra_lab {`

## Line 19

````cpp
/// and composition roots link `kinetra_lab_storage`; logic never does.
````

Before: `namespace kinetra_lab {`

## Line 22

````cpp
/// One stored entry: its name and its size in bytes.
````

Before: `struct StoreEntry {`

## Line 26

````cpp
/// Whether name and size match.
````

Before: `friend bool operator==(const StoreEntry &, const StoreEntry &) = default;`

## Line 30

````cpp
/// Whether `text` is well-formed UTF-8 (RFC 3629): no overlong form, no surrogate, nothing past
````

Before: `[[nodiscard]] bool valid_utf8(std::string_view text);`

## Line 31

````cpp
/// U+10FFFF, no sequence cut short. Only such text crosses to a JavaScript string and back
````

Before: `[[nodiscard]] bool valid_utf8(std::string_view text);`

## Line 32

````cpp
/// byte for byte (a WebStore), and only such text a JSON string holds (an export bundle).
````

Before: `[[nodiscard]] bool valid_utf8(std::string_view text);`

## Line 35

````cpp
/// Whether `name` may name an entry: a relative path of segments split by `/`, each of the
````

Before: `[[nodiscard]] bool valid_entry_name(std::string_view name);`

## Line 36

````cpp
/// characters `a-z 0-9 . _ -`, none empty, `.` or `..`, and not ending in `.tmp`, which a
````

Before: `[[nodiscard]] bool valid_entry_name(std::string_view name);`

## Line 37

````cpp
/// `FolderStore` keeps for its writes in progress. For example `dotio/record.json`.
````

Before: `[[nodiscard]] bool valid_entry_name(std::string_view name);`

## Line 40

````cpp
/// Named entries of text that outlive a run. Every name passes `valid_entry_name`, or the call
````

Before: `class Store {`

## Line 41

````cpp
/// throws std::invalid_argument before it touches anything. A backend that has no room for an
````

Before: `class Store {`

## Line 42

````cpp
/// entry says so with `write`'s result (a full browser storage); one that cannot read or write
````

Before: `class Store {`

## Line 43

````cpp
/// for any other reason throws std::runtime_error.
````

Before: `class Store {`

## Line 51

````cpp
/// The text of `name`, or nothing when there is no such entry.
````

Before: `[[nodiscard]] std::optional<std::string> read(std::string_view name) const;`

## Line 53

````cpp
/// Stores `text` as `name`, replacing an entry of that name whole; false when the backend
````

Before: `bool write(std::string_view name, std::string_view text);`

## Line 54

````cpp
/// has no room for it, and the entry of that name, if any, then stays as it was.
````

Before: `bool write(std::string_view name, std::string_view text);`

## Line 56

````cpp
/// Removes `name`; nothing happens when there is no such entry.
````

Before: `void remove(std::string_view name);`

## Line 58

````cpp
/// Every entry with its size, sorted by name.
````

Before: `[[nodiscard]] std::vector<StoreEntry> entries() const { return list(); }`

## Line 68

````cpp
/// A store that keeps nothing past its own life: captures, benchmarks and tests use it, so a
````

Before: `class MemoryStore final : public Store {`

## Line 69

````cpp
/// person's saved data never changes them.
````

Before: `class MemoryStore final : public Store {`

## Line 80

````cpp
/// A store in a folder: entry `a/b.json` is the file `<root>/a/b.json`. A write goes to
````

Before: `class FolderStore final : public Store {`

## Line 81

````cpp
/// `<name>.tmp` first, is flushed, and then renamed over `<name>`, so a crash or a failed write
````

Before: `class FolderStore final : public Store {`

## Line 82

````cpp
/// leaves the old file whole (no fsync: a power loss may still lose the latest write); a
````

Before: `class FolderStore final : public Store {`

## Line 83

````cpp
/// left-over `.tmp` file is never read or listed. Two programs writing one entry at once share
````

Before: `class FolderStore final : public Store {`

## Line 84

````cpp
/// its `.tmp`, so the entry may hold bytes of both writes, which a `Document` read then sets
````

Before: `class FolderStore final : public Store {`

## Line 85

````cpp
/// aside. A read whose file exists but cannot be examined throws, rather than reading as no
````

Before: `class FolderStore final : public Store {`

## Line 86

````cpp
/// entry. The folder is made at the first write; files whose names are no valid entry names are
````

Before: `class FolderStore final : public Store {`

## Line 87

````cpp
/// not listed.
````

Before: `class FolderStore final : public Store {`

## Line 90

````cpp
/// A store over `root`, which need not exist yet.
````

Before: `explicit FolderStore(std::filesystem::path root);`

## Line 92

````cpp
/// The folder this store keeps its entries in.
````

Before: `[[nodiscard]] const std::filesystem::path &root() const { return root_; }`

## Line 104

````cpp
/// The key-value storage of a web page, as `WebStore` uses it: `localStorage` in a web build
````

Before: `class PageStorage {`

## Line 105

````cpp
/// (`local_storage()`), a fake in a test. Keys and values are text; the page's other scripts
````

Before: `class PageStorage {`

## Line 106

````cpp
/// may keep keys of their own beside a store's.
````

Before: `class PageStorage {`

## Line 114

````cpp
/// The value of `key`, or nothing when there is no such key.
````

Before: `[[nodiscard]] virtual std::optional<std::string> get(const std::string &key) const = 0;`

## Line 116

````cpp
/// Sets `key` to `value`; false when the storage is full, and `key` then keeps its value.
````

Before: `virtual bool set(const std::string &key, std::string_view value) = 0;`

## Line 118

````cpp
/// Removes `key`; nothing happens when there is no such key.
````

Before: `virtual void remove(const std::string &key) = 0;`

## Line 120

````cpp
/// Every key of the storage, a store's and any other script's, in no particular order.
````

Before: `[[nodiscard]] virtual std::vector<std::string> keys() const = 0;`

## Line 124

````cpp
/// A store in a web page's storage (the browser's `localStorage`, about 5 MB per site): entry
````

Before: `class WebStore final : public Store {`

## Line 125

````cpp
/// `a/b.json` is the key `kinetra-lab/a/b.json`, so other keys of the page are never read,
````

Before: `class WebStore final : public Store {`

## Line 126

````cpp
/// listed or changed. A write to a full storage returns false and leaves the old entry. It
````

Before: `class WebStore final : public Store {`

## Line 127

````cpp
/// keeps only well-formed UTF-8 text (NUL characters included), which crosses to the browser's
````

Before: `class WebStore final : public Store {`

## Line 128

````cpp
/// strings and back byte for byte: a write of other bytes throws std::invalid_argument and
````

Before: `class WebStore final : public Store {`

## Line 129

````cpp
/// changes nothing, so binary data needs an encoding first. A size is in bytes of UTF-8.
````

Before: `class WebStore final : public Store {`

## Line 132

````cpp
/// What every key of an entry starts with.
````

Before: `static constexpr std::string_view key_prefix = "kinetra-lab/";`

## Line 135

````cpp
/// A store over `storage`, which must not be null.
````

Before: `explicit WebStore(std::unique_ptr<PageStorage> storage);`

## Line 148

````cpp
/// This page's `localStorage`, or null when the browser refuses it (storage switched off, or a
````

Before: `[[nodiscard]] std::unique_ptr<PageStorage> local_storage();`

## Line 149

````cpp
/// sandboxed frame). Only in a web build.
````

Before: `[[nodiscard]] std::unique_ptr<PageStorage> local_storage();`

## Line 153

````cpp
/// One file in and out of a web page, as the web build's EXPORT and IMPORT use it
````

Before: `class PageFiles {`

## Line 154

````cpp
/// (SMB-M87/Kinetra-Lab#475, step 5): a download, and an upload that the browser's file picker
````

Before: `class PageFiles {`

## Line 155

````cpp
/// delivers frames later. `page_files()` in a web build, a fake in a test.
````

Before: `class PageFiles {`

## Line 158

````cpp
/// What became of the last choose().
````

Before: `enum class Choice {`

## Line 160

````cpp
/// The picker is open, or the file is still being read.
````

Before: `waiting,`

## Line 162

````cpp
/// The person closed the picker without a file, or the file could not be read.
````

Before: `cancelled,`

## Line 164

````cpp
/// The file's text is ready.
````

Before: `chosen,`

## Line 173

````cpp
/// Hands `text` to the browser as a download named `file_name`; false when the page cannot.
````

Before: `virtual bool download(std::string_view file_name, std::string_view text) = 0;`

## Line 175

````cpp
/// Opens the browser's file picker for one file, forgetting an earlier choice. A browser
````

Before: `virtual void choose() = 0;`

## Line 176

````cpp
/// opens it only shortly after a click or a key, so call it in the frame of one.
````

Before: `virtual void choose() = 0;`

## Line 178

````cpp
/// Where the last choose() stands; with `chosen`, `text` holds the file's text.
````

Before: `[[nodiscard]] virtual Choice chosen(std::string &text) = 0;`

## Line 180

````cpp
/// Loads the page again, so the program starts over and reads its store anew.
````

Before: `virtual void restart() = 0;`

## Line 185

````cpp
/// This page's download, file picker and reload. Only in a web build.
````

Before: `[[nodiscard]] std::unique_ptr<PageFiles> page_files();`

## Line 189

````cpp
/// A versioned JSON format kept in one entry: `{"format": <format>, "version": <n>, "data": …}`.
````

Before: `class Document {`

## Line 190

````cpp
///
````

Before: `class Document {`

## Line 191

````cpp
/// Its current version is one more than the number of its migrations; migration `i` turns the
````

Before: `class Document {`

## Line 192

````cpp
/// data of version `i + 1` into that of version `i + 2`. Reading never throws for what an entry
````

Before: `class Document {`

## Line 193

````cpp
/// holds: an older entry is migrated (and written back in the current version only at the next
````

Before: `class Document {`

## Line 194

````cpp
/// `write`); a newer one is left untouched and never overwritten by `write`; an entry that does
````

Before: `class Document {`

## Line 195

````cpp
/// not parse, has another format or whose migration fails is renamed to `<name>.unreadable`
````

Before: `class Document {`

## Line 196

````cpp
/// (replacing an earlier one), so the evidence stays.
````

Before: `class Document {`

## Line 199

````cpp
/// Turns the data of one version into that of the next.
````

Before: `using Migration = std::function<nlohmann::json(nlohmann::json)>;`

## Line 201

````cpp
/// What `read` found.
````

Before: `enum class Read {`

## Line 203

````cpp
/// No entry: the fallback.
````

Before: `fresh,`

## Line 205

````cpp
/// An entry in the current version.
````

Before: `read,`

## Line 207

````cpp
/// An entry in an older version, migrated to the current one.
````

Before: `migrated,`

## Line 209

````cpp
/// An entry of a newer build: the fallback, and the entry is kept as it is.
````

Before: `newer,`

## Line 211

````cpp
/// An entry that could not be read, now set aside: the fallback.
````

Before: `unreadable,`

## Line 214

````cpp
/// The data `read` returns and what it found.
````

Before: `struct Result {`

## Line 220

````cpp
/// The format named `format` (such as `dotio.record`) with its chain of migrations.
````

Before: `explicit Document(std::string format, std::vector<Migration> migrations = {});`

## Line 223

````cpp
/// The format's name.
````

Before: `[[nodiscard]] const std::string &format() const { return format_; }`

## Line 225

````cpp
/// The version `write` stores: one more than the number of migrations.
````

Before: `[[nodiscard]] int version() const;`

## Line 228

````cpp
/// The data of entry `name` in the current version, or `fallback` with the reason.
````

Before: `[[nodiscard]] Result read(Store &store, std::string_view name, nlohmann::json fallback) const;`

## Line 230

````cpp
/// Stores `data` as entry `name` in the current version, unless the entry holds this format
````

Before: `bool write(Store &store, std::string_view name, const nlohmann::json &data) const;`

## Line 231

````cpp
/// in a newer version or the store has no room; returns whether it wrote. An entry `read`
````

Before: `bool write(Store &store, std::string_view name, const nlohmann::json &data) const;`

## Line 232

````cpp
/// would set aside is set aside first, so a write without a read before it keeps the
````

Before: `bool write(Store &store, std::string_view name, const nlohmann::json &data) const;`

## Line 233

````cpp
/// evidence too, and nothing is written when it cannot be set aside.
````

Before: `bool write(Store &store, std::string_view name, const nlohmann::json &data) const;`

## Line 235

````cpp
/// Renames entry `name` to `<name>.unreadable`, replacing an earlier one: what `read` does
````

Before: `[[nodiscard]] static bool set_aside(Store &store, std::string_view name);`

## Line 236

````cpp
/// with an entry it cannot read, and what a caller does whose data does not decode. False
````

Before: `[[nodiscard]] static bool set_aside(Store &store, std::string_view name);`

## Line 237

````cpp
/// when the store has no room for the copy: the entry then stays as it is.
````

Before: `[[nodiscard]] static bool set_aside(Store &store, std::string_view name);`

## Line 245

````cpp
/// The format of an export bundle: every entry of a store in one JSON document,
````

Before: `inline constexpr std::string_view export_format = "kinetra-lab.export";`

## Line 246

````cpp
/// `{"format": "kinetra-lab.export", "version": 1, "data": {"entries": {<name>: <text>, …}}}`,
````

Before: `inline constexpr std::string_view export_format = "kinetra-lab.export";`

## Line 247

````cpp
/// each entry's text kept as a string, byte for byte (SMB-M87/Kinetra-Lab#475, step 5).
````

Before: `inline constexpr std::string_view export_format = "kinetra-lab.export";`

## Line 249

````cpp
/// The version of export_format this build writes, and the newest it imports.
````

Before: `inline constexpr int export_version = 1;`

## Line 251

````cpp
/// The bundle's file name: on the desktop it is also an entry of the data folder, which an
````

Before: `inline constexpr std::string_view export_entry = "kinetra-lab-data.json";`

## Line 252

````cpp
/// export never puts in a bundle and an import never writes.
````

Before: `inline constexpr std::string_view export_entry = "kinetra-lab-data.json";`

## Line 255

````cpp
/// What export_bundle() made.
````

Before: `struct ExportBundle {`

## Line 257

````cpp
/// The bundle, as JSON text.
````

Before: `std::string text;`

## Line 259

````cpp
/// The entries it holds, sorted by name.
````

Before: `std::vector<StoreEntry> entries;`

## Line 261

````cpp
/// Entries left out because their text is not UTF-8, which a JSON string cannot hold.
````

Before: `std::vector<std::string> skipped;`

## Line 265

````cpp
/// Every entry of `store` in one bundle of export_format, except export_entry and the
````

Before: `[[nodiscard]] ExportBundle export_bundle(const Store &store);`

## Line 266

````cpp
/// `.unreadable` copies Document sets aside: those are this computer's own evidence. Throws
````

Before: `[[nodiscard]] ExportBundle export_bundle(const Store &store);`

## Line 267

````cpp
/// what the store throws when it cannot read.
````

Before: `[[nodiscard]] ExportBundle export_bundle(const Store &store);`

## Line 270

````cpp
/// What import_bundle() did.
````

Before: `struct ImportResult {`

## Line 272

````cpp
/// Whether the bundle was read. When it was not, nothing in the store changed.
````

Before: `enum class Status {`

## Line 274

````cpp
/// Read: its entries are written, but for those in `skipped` and `full`.
````

Before: `imported,`

## Line 276

````cpp
/// The bundle of a newer build: refused.
````

Before: `newer,`

## Line 278

````cpp
/// Not a bundle: no JSON, another format, or no entries: refused.
````

Before: `unreadable,`

## Line 282

````cpp
/// Entries that replaced one of the same name, and entries that were new, sorted by name.
````

Before: `std::vector<std::string> replaced, added;`

## Line 284

````cpp
/// Entries of the bundle not written: an invalid name or export_entry, or no text.
````

Before: `std::vector<std::string> skipped;`

## Line 286

````cpp
/// Entries the store had no room for; an entry of that name stays as it was.
````

Before: `std::vector<std::string> full;`

## Line 288

````cpp
/// One or two sentences for a person: what was imported, or why nothing was.
````

Before: `std::string message;`

## Line 292

````cpp
/// Writes every entry of the bundle `text` into `store`: an entry replaces one of the same name,
````

Before: `ImportResult import_bundle(Store &store, std::string_view text);`

## Line 293

````cpp
/// and the store's other entries stay. A bundle that is not export_format, or of a newer
````

Before: `ImportResult import_bundle(Store &store, std::string_view text);`

## Line 294

````cpp
/// version than export_version, changes nothing. Throws what the store throws when it cannot
````

Before: `ImportResult import_bundle(Store &store, std::string_view text);`

## Line 295

````cpp
/// write for another reason than room.
````

Before: `ImportResult import_bundle(Store &store, std::string_view text);`

## Line 298

````cpp
/// The UTF-8 text of `units` (a path's u8string() or generic_u8string()) as std::string, for a path
````

Before: `[[nodiscard]] std::string utf8_text(std::u8string_view units);`

## Line 299

````cpp
/// shown or written as text. path::string() gives the code page on Windows, and libc++ throws on a
````

Before: `[[nodiscard]] std::string utf8_text(std::u8string_view units);`

## Line 300

````cpp
/// character outside it (#920).
````

Before: `[[nodiscard]] std::string utf8_text(std::u8string_view units);`

## Line 302

````cpp
/// The path of UTF-8 `text`, such as an argument of utf8_arguments(). A narrow string means the
````

Before: `[[nodiscard]] std::filesystem::path utf8_path(std::string_view text);`

## Line 303

````cpp
/// code page on Windows (#920), so the path is built from char8_t; elsewhere it is the same path.
````

Before: `[[nodiscard]] std::filesystem::path utf8_path(std::string_view text);`

## Line 306

````cpp
/// The command line of this program in UTF-8, the program's name first, for `main`'s `argc` and
````

Before: `[[nodiscard]] std::vector<std::string> utf8_arguments(int argc, const char *const *argv);`

## Line 307

````cpp
/// `argv`. On Windows the narrow `argv` holds the code page, where a character outside it is `?`
````

Before: `[[nodiscard]] std::vector<std::string> utf8_arguments(int argc, const char *const *argv);`

## Line 308

````cpp
/// (#925), so the command line is read wide (GetCommandLineW) and split by Windows' rules; elsewhere
````

Before: `[[nodiscard]] std::vector<std::string> utf8_arguments(int argc, const char *const *argv);`

## Line 309

````cpp
/// `argv` is UTF-8 already and is kept as given. A path among them is opened through utf8_path().
````

Before: `[[nodiscard]] std::vector<std::string> utf8_arguments(int argc, const char *const *argv);`

## Line 312

````cpp
/// The Windows command line `command_line` split by Windows' rules (CommandLineToArgvW), in UTF-8.
````

Before: `[[nodiscard]] std::vector<std::string> utf8_arguments(const wchar_t *command_line);`

## Line 316

````cpp
/// A variable of the environment: its value in UTF-8, or nothing when it is unset.
````

Before: `using EnvironmentVariable = std::function<std::optional<std::string>(const char *name)>;`

## Line 319

````cpp
/// Where a person's saved data lives on this computer, by the variables of its environment:
````

Before: `[[nodiscard]] std::filesystem::path data_folder(bool windows, const EnvironmentVariable &variable);`

## Line 320

````cpp
/// on Windows (`windows`) `%APPDATA%\Kinetra-Lab`; elsewhere `$XDG_DATA_HOME/kinetra-lab`, or
````

Before: `[[nodiscard]] std::filesystem::path data_folder(bool windows, const EnvironmentVariable &variable);`

## Line 321

````cpp
/// `$HOME/.local/share/kinetra-lab` when XDG_DATA_HOME is unset, empty or not an absolute path
````

Before: `[[nodiscard]] std::filesystem::path data_folder(bool windows, const EnvironmentVariable &variable);`

## Line 322

````cpp
/// (the XDG rule). Empty when no variable names a folder. Only reads `variable`.
````

Before: `[[nodiscard]] std::filesystem::path data_folder(bool windows, const EnvironmentVariable &variable);`

## Line 324

````cpp
/// The data folder of this program: this build's platform and its environment (std::getenv;
````

Before: `[[nodiscard]] std::filesystem::path data_folder();`

## Line 325

````cpp
/// on Windows _wgetenv, so a user name outside the code page keeps its folder).
````

Before: `[[nodiscard]] std::filesystem::path data_folder();`

## Line 328

````cpp
/// The value of `--data` that keeps nothing: the run's store is then a MemoryStore.
````

Before: `inline constexpr std::string_view memory_data = "memory";`

## Line 331

````cpp
/// The store of a run a person started, by the value `data` of its `--data` option: none (no
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 332

````cpp
/// option) for a FolderStore in data_folder(), `memory` for a MemoryStore, any other text for a
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 333

````cpp
/// FolderStore in that directory, named in UTF-8 as utf8_arguments() gives it. An empty value (an
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 334

````cpp
/// unset variable in a script) throws std::invalid_argument, so only a missing option reaches a
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 335

````cpp
/// person's data folder. A MemoryStore also when no variable names a data folder. In a web build,
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 336

````cpp
/// no option means a WebStore in the page's `localStorage`, or a MemoryStore when the browser
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 337

````cpp
/// refuses it. Captures, benchmarks and tests never call it: they keep a MemoryStore.
````

Before: `[[nodiscard]] std::shared_ptr<Store> run_store(const std::optional<std::string> &data);`

## Line 340

````cpp
/// The UTC day of `time` as `YYYY-MM-DD`, as saved records date their rounds.
````

Before: `[[nodiscard]] std::string iso_date(std::chrono::system_clock::time_point time);`

## Line 342

````cpp
/// The UTC second of `time` as `YYYYMMDD-HHMMSS`, valid in an entry name: large entries begin
````

Before: `[[nodiscard]] std::string time_stamp(std::chrono::system_clock::time_point time);`

## Line 343

````cpp
/// their file names (the part after the last `/`) with it, so that their order by file name is
````

Before: `[[nodiscard]] std::string time_stamp(std::chrono::system_clock::time_point time);`

## Line 344

````cpp
/// their order by age (`Budget`).
````

Before: `[[nodiscard]] std::string time_stamp(std::chrono::system_clock::time_point time);`

## Line 347

````cpp
/// The room of a family of large entries (replays, saved worlds, recordings): the entries whose
````

Before: `struct Budget {`

## Line 348

````cpp
/// names begin with `prefix` hold `bytes` at most, and `keep` of them at most when it is not 0.
````

Before: `struct Budget {`

## Line 349

````cpp
/// Too much is made room for by removing the oldest first, where the oldest is the first by file
````

Before: `struct Budget {`

## Line 350

````cpp
/// name, the part after the last `/` (so such entries begin it with time_stamp()), then by whole
````

Before: `struct Budget {`

## Line 351

````cpp
/// name; so a family may keep its entries in folders, such as Evo's `evo/generations/` and
````

Before: `struct Budget {`

## Line 352

````cpp
/// `evo/worlds/`. Never a name of `pinned`, which counts toward the room but stays.
````

Before: `struct Budget {`

## Line 360

````cpp
/// Removes the oldest entries of `budget`'s family, never a pinned one nor `spare`, until the
````

Before: `std::vector<std::string> trim(Store &store, const Budget &budget, std::string_view spare = {});`

## Line 361

````cpp
/// family fits, or only those are left. Returns the names removed, oldest first.
````

Before: `std::vector<std::string> trim(Store &store, const Budget &budget, std::string_view spare = {});`

## Line 364

````cpp
/// Stores `text` as `name`, which begins with `budget.prefix`, and then trims the family with
````

Before: `bool write_within(Store &store, const Budget &budget, std::string_view name, std::string_view text);`

## Line 365

````cpp
/// `name` spared. False, with nothing written or removed, when `text` alone is larger than the
````

Before: `bool write_within(Store &store, const Budget &budget, std::string_view name, std::string_view text);`

## Line 366

````cpp
/// budget or the backend has no room for it.
````

Before: `bool write_within(Store &store, const Budget &budget, std::string_view name, std::string_view text);`

## Line 369

````cpp
/// The budgets of the Lab's large entries, in one place: the advice of O4 (#475), until a
````

Before: `namespace budgets {`

## Line 370

````cpp
/// measurement says otherwise. Evo's saved generations and worlds share 200 MB. Dotio keeps its
````

Before: `namespace budgets {`

## Line 371

````cpp
/// last 10 replays, in 2 MB at most in a browser's storage (`web`), and its best replay per
````

Before: `namespace budgets {`

## Line 372

````cpp
/// difficulty pinned (#477 writes them).
````

Before: `namespace budgets {`

## Line 379

````cpp
/// Evo's saved generations and worlds, under `evo/`.
````

Before: `[[nodiscard]] inline Budget evo() {`

## Line 383

````cpp
/// Dotio's replays under `dotio/replays/`, with `pinned` (its best per difficulty) kept.
````

Before: `[[nodiscard]] inline Budget dotio_replays(bool web, std::vector<std::string> pinned = {}) {`

## Line 388

````cpp
// namespace budgets
````

Before: `}`

## Line 390

````cpp
// namespace kinetra_lab
````
