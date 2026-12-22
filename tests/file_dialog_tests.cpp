#include <kinetra/runtime/detail/file_dialog.h>

#include <doctest/doctest.h>

#include <cerrno>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__linux__) && !defined(__EMSCRIPTEN__)
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

using kinetra::FileAnswer;
using kinetra::FileOutcome;
using kinetra::FileRequest;
using kinetra::detail::dialog_arguments;
using kinetra::detail::DialogProgram;
using kinetra::detail::FileDialog;

using Words = std::vector<std::string>;

TEST_CASE("zenity gets one argument per title and filter, whatever they hold") {
    const FileRequest request{"--help me \"open\" it's",
                              {{"-Dotio \"replays\"", {"dotio", "tar.gz"}}, {"Every file", {}}}};
    CHECK(dialog_arguments(DialogProgram::zenity, request) ==
          Words{"--title=--help me \"open\" it's", "--file-selection",
                "--file-filter=-Dotio \"replays\" | *.[dD][oO][tT][iI][oO] *.[tT][aA][rR].[gG][zZ]",
                "--file-filter=Every file | *"});
}

TEST_CASE("only zenity needs both cases of a letter, and no other character changes") {
    const FileRequest request{"", {{"Mixed", {"TxT", "7z", "a_b-c+1"}}}};
    CHECK(dialog_arguments(DialogProgram::zenity, request).back() ==
          "--file-filter=Mixed | *.[tT][xX][tT] *.7[zZ] *.[aA]_[bB]-[cC]+1");
    CHECK(dialog_arguments(DialogProgram::kdialog, request).back() == "Mixed (*.TxT *.7z *.a_b-c+1)");
}

TEST_CASE("kdialog gets its filters as one argument behind the end of its options") {
    const FileRequest request{"-Open", {{"-Dotio \"replays\"", {"dotio", "txt"}}, {"Every file", {}}}};
    CHECK(dialog_arguments(DialogProgram::kdialog, request) ==
          Words{"--title=-Open", "--getopenfilename", "--", "",
                "-Dotio \"replays\" (*.dotio *.txt)|Every file (*)"});
}

TEST_CASE("a request without a title or filters leaves both to the dialog") {
    CHECK(dialog_arguments(DialogProgram::zenity, {}) == Words{"--file-selection"});
    CHECK(dialog_arguments(DialogProgram::kdialog, {}) == Words{"--getopenfilename"});
}

TEST_CASE("a filter's name cannot start another filter or an escape") {
    const FileRequest request{"", {{"a|b\nc;;d\\n", {"x"}}}};
    CHECK(dialog_arguments(DialogProgram::zenity, request).back() == "--file-filter=a b c,,d\\n | *.[xX]");
    CHECK(dialog_arguments(DialogProgram::kdialog, request).back() == "a b c,,d\\\\n (*.x)");
}

TEST_CASE("a filter needs a name and plain extensions, also where no dialog exists") {
    FileDialog dialog;
    CHECK_THROWS_AS(dialog.open({"", {{"", {"txt"}}}}), std::invalid_argument);
    for (const char *extension : {"", ".txt", "*", "a b", "a|b", "a;b", "a/b", "\xc3\xa9"}) {
        CAPTURE(extension);
        CHECK_THROWS_AS(dialog.open({"", {{"Text", {"txt", extension}}}}), std::invalid_argument);
    }
    CHECK_FALSE(dialog.poll());
}

#if defined(_WIN32) || (defined(__linux__) && !defined(__EMSCRIPTEN__))

namespace {

constexpr auto patience = std::chrono::seconds{30};
constexpr auto pause = std::chrono::milliseconds{5};

template <typename Ready> bool wait_until(Ready ready) {
    const auto deadline = std::chrono::steady_clock::now() + patience;
    while (!ready()) {
        if (std::chrono::steady_clock::now() > deadline)
            return false;
        std::this_thread::sleep_for(pause);
    }
    return true;
}

std::optional<FileAnswer> wait_for_answer(FileDialog &dialog) {
    std::optional<FileAnswer> answer;
    wait_until([&] { return (answer = dialog.poll()).has_value(); });
    return answer;
}

struct Folder {
    std::filesystem::path path;
    explicit Folder(const std::string &name)
        : path(std::filesystem::temp_directory_path() /
               ("kinetra_" + name + "_" +
                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()))) {
        std::filesystem::create_directories(path);
    }
    Folder(const Folder &) = delete;
    Folder &operator=(const Folder &) = delete;
    ~Folder() {
        std::error_code ignored;
        std::filesystem::remove_all(path, ignored);
    }
};

}

#endif

#if defined(__linux__) && !defined(__EMSCRIPTEN__)

namespace {

class Variable {
  public:
    Variable(const char *name, const std::string &value) : name_(name) {
        if (const char *old = std::getenv(name))
            old_ = old;
        ::setenv(name, value.c_str(), 1);
    }
    Variable(const Variable &) = delete;
    Variable &operator=(const Variable &) = delete;
    ~Variable() {
        if (old_)
            ::setenv(name_, old_->c_str(), 1);
        else
            ::unsetenv(name_);
    }

  private:
    const char *name_;
    std::optional<std::string> old_;
};

struct Desktop {
    Folder folder{"file_dialog"};
    Variable path{"PATH", folder.path.string()};
    Variable display{"DISPLAY", ":0"};
    Variable wayland{"WAYLAND_DISPLAY", ""};
    Variable session{"XDG_CURRENT_DESKTOP", "GNOME"};

    void install(const std::string &program, const std::string &script) const {
        const auto file = folder.path / program;
        std::ofstream(file) << "#!/bin/sh\nhere='" << folder.path.string()
                            << "'\nprintf '%s\\n' \"${0##*/}\" \"$@\" > \"$here/called\"\n"
                            << script << '\n';
        std::filesystem::permissions(file, std::filesystem::perms::owner_all);
    }
    Words lines(const std::string &name) const {
        std::ifstream file(folder.path / name);
        Words read;
        for (std::string line; std::getline(file, line);)
            read.push_back(line);
        return read;
    }
    std::optional<FileAnswer> ask(const std::string &script) const {
        install("zenity", script);
        FileDialog dialog;
        REQUIRE(dialog.available());
        REQUIRE(dialog.open({}));
        const auto answer = wait_for_answer(dialog);
        CHECK_FALSE(dialog.poll());
        return answer;
    }
};

bool runs(pid_t process) {
    std::ifstream file("/proc/" + std::to_string(process) + "/stat");
    const std::string stat{std::istreambuf_iterator<char>(file), {}};
    const auto name_end = stat.rfind(')');
    return name_end != std::string::npos && stat.at(name_end + 2) != 'Z';
}

}

TEST_CASE("the chosen path arrives once, with its spaces and other letters") {
    const Desktop desktop;
    for (const std::string path :
         {"/tmp/run.txt", "/tmp/my run/r\xc3\xa9play \xe6\x97\xa5 \"x\".txt", "/ "}) {
        const auto answer = desktop.ask("printf '%s\\n' '" + path + "'");
        REQUIRE(answer);
        CHECK(answer->outcome == FileOutcome::chosen);
        CHECK(answer->path == path);
        CHECK(answer->reason.empty());
    }
}

TEST_CASE("closing the dialog without a file cancels") {
    const auto answer = Desktop{}.ask("exit 1");
    REQUIRE(answer);
    CHECK(answer->outcome == FileOutcome::cancelled);
    CHECK(answer->path.empty());
}

TEST_CASE("a dialog that breaks or names no file fails with its reason") {
    const Desktop desktop;
    struct Case {
        std::string script, reason;
    };
    for (const Case &broken :
         {Case{"echo /tmp/x; exit 5", "ended with code 5"}, Case{"kill -9 $$", "was stopped by signal 9"},
          Case{"exit 0", "named no file"}, Case{"echo '(null)'", "named no file"}}) {
        CAPTURE(broken.script);
        const auto answer = desktop.ask(broken.script);
        REQUIRE(answer);
        CHECK(answer->outcome == FileOutcome::failed);
        CHECK(answer->path.empty());
        CHECK_MESSAGE(answer->reason.ends_with(broken.reason), answer->reason);
    }
}

TEST_CASE("an application that ignores its children's ends still gets the choice and the cancel") {
    const Desktop desktop;
    const struct IgnoredChildren {
        void (*before)(int) = ::signal(SIGCHLD, SIG_IGN);
        ~IgnoredChildren() { ::signal(SIGCHLD, before); }
    } ignored;
    const auto chosen = desktop.ask("echo '/tmp/my run.txt'");
    REQUIRE(chosen);
    CHECK_MESSAGE(chosen->outcome == FileOutcome::chosen, chosen->reason);
    CHECK(chosen->path == "/tmp/my run.txt");
    const auto cancelled = desktop.ask("exit 1");
    REQUIRE(cancelled);
    CHECK_MESSAGE(cancelled->outcome == FileOutcome::cancelled, cancelled->reason);
    const auto broken = desktop.ask("echo '(null)'");
    REQUIRE(broken);
    CHECK(broken->outcome == FileOutcome::failed);
    CHECK_MESSAGE(broken->reason.ends_with("named no file"), broken->reason);
}

TEST_CASE("a program that cannot start fails in the next poll, and the next request may try again") {
    const Desktop desktop;
    desktop.install("zenity", "");
    FileDialog dialog;
    std::filesystem::remove(desktop.folder.path / "zenity");
    REQUIRE(dialog.open({}));
    CHECK_MESSAGE(!dialog.open({}), "its answer is still to be read");
    const auto answer = dialog.poll();
    REQUIRE(answer);
    CHECK(answer->outcome == FileOutcome::failed);
    CHECK_FALSE(answer->reason.empty());
    CHECK_FALSE(dialog.poll());
    desktop.install("zenity", "echo /tmp/x");
    REQUIRE(dialog.open({}));
    CHECK(wait_for_answer(dialog)->outcome == FileOutcome::chosen);
}

TEST_CASE("the program gets the request word for word, past no shell") {
    const Desktop desktop;
    desktop.install("zenity", "exit 1");
    FileDialog dialog;
    REQUIRE(dialog.open({"-x $(touch pwned) `id` 'q' \"d\" \\", {{"-a $HOME", {"txt"}}}}));
    REQUIRE(wait_for_answer(dialog));
    CHECK(desktop.lines("called") == Words{"zenity", "--title=-x $(touch pwned) `id` 'q' \"d\" \\",
                                           "--file-selection", "--file-filter=-a $HOME | *.[tT][xX][tT]"});
}

TEST_CASE("one dialog at a time: a second request is refused until the first has answered") {
    const Desktop desktop;
    desktop.install("zenity", "while [ ! -e \"$here/go\" ]; do /bin/sleep 0.01; done; echo /tmp/first");
    FileDialog dialog;
    REQUIRE(dialog.open({}));
    REQUIRE(wait_until([&] { return !desktop.lines("called").empty(); }));
    CHECK_FALSE(dialog.poll());
    CHECK_FALSE(dialog.open({}));
    std::ofstream(desktop.folder.path / "go") << "go";
    const auto answer = wait_for_answer(dialog);
    REQUIRE(answer);
    CHECK(answer->path == "/tmp/first");
    CHECK(dialog.open({}));
}

TEST_CASE("without a program or a display there is no dialog, and a request is refused") {
    const Desktop desktop;
    const auto missing = [] {
        FileDialog dialog;
        return !dialog.available() && !dialog.open({}) && !dialog.poll();
    };
    CHECK_MESSAGE(missing(), "an empty folder on the PATH");
    std::ofstream(desktop.folder.path / "zenity") << "no program";
    std::filesystem::create_directory(desktop.folder.path / "kdialog");
    CHECK_MESSAGE(missing(), "a file that may not run, and a folder");
    std::filesystem::remove(desktop.folder.path / "zenity");
    desktop.install("zenity", "exit 1");
    CHECK_FALSE(missing());
    const Variable no_display{"DISPLAY", ""};
    CHECK_MESSAGE(missing(), "no display to show it on");
    const Variable wayland{"WAYLAND_DISPLAY", "wayland-0"};
    CHECK_FALSE(missing());
    const Variable no_path{"PATH", ""};
    CHECK_MESSAGE(missing(), "no PATH");
}

TEST_CASE("a KDE session asks kdialog first, any other one zenity") {
    const Desktop desktop;
    desktop.install("kdialog", "exit 1");
    const auto called = [&] {
        FileDialog dialog;
        REQUIRE(dialog.open({}));
        REQUIRE(wait_for_answer(dialog));
        return desktop.lines("called").at(0);
    };
    CHECK_MESSAGE(called() == "kdialog", "alone, it serves every session");
    desktop.install("zenity", "exit 1");
    CHECK(called() == "zenity");
    const Variable session{"XDG_CURRENT_DESKTOP", "ubuntu:KDE"};
    CHECK(called() == "kdialog");
    std::filesystem::remove(desktop.folder.path / "kdialog");
    CHECK(called() == "zenity");
}

TEST_CASE("closing the application ends an open dialog and what it started") {
    const Desktop desktop;
    desktop.install("zenity", "trap '' TERM HUP\n/bin/sleep 300 &\necho $$ $! > \"$here/started\"\nwait");
    pid_t shell{}, sleeper{};
    {
        FileDialog dialog;
        REQUIRE(dialog.open({}));
        REQUIRE(wait_until([&] {
            std::ifstream file(desktop.folder.path / "started");
            return static_cast<bool>(file >> shell >> sleeper);
        }));
        CHECK(runs(shell));
        CHECK(runs(sleeper));
    }
    CHECK_FALSE(runs(shell));
    CHECK(wait_until([&] { return !runs(sleeper); }));
}

TEST_CASE("a path keeps every byte of its name, a line break at its end too") {
    const Desktop desktop;
    const auto answer = desktop.ask("printf '/tmp/ two\\nlines \\351\\n\\n'");
    REQUIRE(answer);
    CHECK(answer->outcome == FileOutcome::chosen);
    CHECK(answer->path == "/tmp/ two\nlines \xe9\n");
}

TEST_CASE("a long path that comes in two pieces arrives whole, and only when the dialog has ended") {
    const Desktop desktop;
    const std::string first = "/tmp/" + std::string(5000, 'a'), second = std::string(5000, 'b') + ".txt";
    desktop.install("zenity", "printf '%s' '" + first +
                                  "'\necho > \"$here/half\"\nwhile [ ! -e \"$here/go\" ]; do /bin/sleep "
                                  "0.01; done\nprintf '%s\\n' '" +
                                  second + "'");
    FileDialog dialog;
    REQUIRE(dialog.open({}));
    REQUIRE(wait_until([&] { return !desktop.lines("half").empty(); }));
    for (int frame = 0; frame < 5; ++frame)
        CHECK_FALSE(dialog.poll());
    std::ofstream(desktop.folder.path / "go") << "go";
    const auto answer = wait_for_answer(dialog);
    REQUIRE(answer);
    CHECK(answer->outcome == FileOutcome::chosen);
    CHECK(answer->path == first + second);
}

TEST_CASE("a dialog that closes its output early is still open until it ends") {
    const Desktop desktop;
    desktop.install("zenity", "exec >&-\n: > \"$here/closed\"\nwhile [ ! -e \"$here/go\" ]; do /bin/sleep "
                              "0.01; done\nexit 1");
    FileDialog dialog;
    REQUIRE(dialog.open({}));
    REQUIRE(wait_until([&] { return std::filesystem::exists(desktop.folder.path / "closed"); }));
    CHECK_FALSE(dialog.poll());
    CHECK_FALSE(dialog.open({}));
    std::ofstream(desktop.folder.path / "go") << "go";
    const auto answer = wait_for_answer(dialog);
    REQUIRE(answer);
    CHECK(answer->outcome == FileOutcome::cancelled);
}

TEST_CASE("what the dialog's program warns about is no part of the path") {
    const auto answer = Desktop{}.ask("echo 'Gtk-WARNING: no theme' >&2\necho /tmp/x\necho 'late' >&2");
    REQUIRE(answer);
    CHECK(answer->outcome == FileOutcome::chosen);
    CHECK(answer->path == "/tmp/x");
}

TEST_CASE("each answer stands alone, whatever the dialog before it wrote") {
    const Desktop desktop;
    desktop.install("zenity", "echo /tmp/old\nexit 1");
    FileDialog dialog;
    REQUIRE(dialog.open({}));
    const auto cancelled = wait_for_answer(dialog);
    REQUIRE(cancelled);
    CHECK(cancelled->outcome == FileOutcome::cancelled);
    CHECK(cancelled->path.empty());
    desktop.install("zenity", "echo /tmp/new");
    REQUIRE(dialog.open({}));
    const auto chosen = wait_for_answer(dialog);
    REQUIRE(chosen);
    CHECK(chosen->outcome == FileOutcome::chosen);
    CHECK(chosen->path == "/tmp/new");
    desktop.install("zenity", "exit 0");
    REQUIRE(dialog.open({}));
    const auto failed = wait_for_answer(dialog);
    REQUIRE(failed);
    CHECK(failed->outcome == FileOutcome::failed);
    CHECK(failed->path.empty());
}

TEST_CASE("dialogs leave no open file and no ended process behind, however they end") {
    const Desktop desktop;
    const auto open_files = [] {
        const std::filesystem::directory_iterator files("/proc/self/fd");
        return std::distance(begin(files), end(files));
    };
    const auto before = open_files();
    for (const char *script : {"echo /tmp/x", "exit 1", "exit 5", "kill -9 $$"}) {
        CAPTURE(script);
        CHECK(desktop.ask(script));
        CHECK(open_files() == before);
    }
    desktop.install("zenity", "echo /tmp/x\necho $$ > \"$here/started\"");
    pid_t unread{};
    {
        FileDialog dialog;
        REQUIRE(dialog.open({}));
        REQUIRE(wait_until(
            [&] { return static_cast<bool>(std::ifstream(desktop.folder.path / "started") >> unread); }));
        REQUIRE(wait_until([&] { return !runs(unread); }));
    }
    CHECK(open_files() == before);
    {
        FileDialog dialog;
        std::filesystem::remove(desktop.folder.path / "zenity");
        REQUIRE(dialog.open({}));
    }
    CHECK(open_files() == before);
    errno = 0;
    CHECK(::waitpid(-1, nullptr, WNOHANG) == -1);
    CHECK(errno == ECHILD);
}

TEST_CASE("the program comes from the first full path that can run, never from the working folder") {
    const Desktop desktop;
    const Folder working{"file_dialog_working"}, blocked{"file_dialog_blocked"};
    std::ofstream(blocked.path / "zenity") << "no program";
    const auto script = working.path / "zenity";
    std::ofstream(script) << "#!/bin/sh\necho /tmp/planted\n";
    std::filesystem::permissions(script, std::filesystem::perms::owner_all);
    const struct WorkingDirectory {
        std::filesystem::path before = std::filesystem::current_path();
        ~WorkingDirectory() { std::filesystem::current_path(before); }
    } restored;
    std::filesystem::current_path(working.path);
    for (const char *relative : {".", ":", "./:", "../"}) {
        CAPTURE(relative);
        const Variable path{"PATH", relative};
        const FileDialog dialog;
        CHECK_FALSE(dialog.available());
    }
    const Variable path{"PATH", ".::" + blocked.path.string() + ":" + desktop.folder.path.string()};
    const auto answer = desktop.ask("echo /tmp/right");
    REQUIRE(answer);
    CHECK(answer->path == "/tmp/right");
}

#elif defined(_WIN32)

namespace {

constexpr auto closing_patience = std::chrono::seconds{5};
const std::string title = "Kinetra \xc3\xa9 open " + std::to_string(GetCurrentProcessId());
const std::wstring wide_title = L"Kinetra \u00e9 open " + std::to_wstring(GetCurrentProcessId());

HWND shown_dialog() {
    HWND window{};
    wait_until([&] {
        window = FindWindowW(L"#32770", wide_title.c_str());
        return window && IsWindowVisible(window);
    });
    return window;
}

}

TEST_CASE("closing the system's dialog without a file cancels, once") {
    FileDialog dialog;
    REQUIRE(dialog.available());
    REQUIRE(dialog.open({title, {{"Replays", {"txt", "replay"}}, {"Every file", {}}}}));
    CHECK_FALSE(dialog.open({}));
    const HWND window = shown_dialog();
    REQUIRE(window);
    CHECK_FALSE(dialog.poll());
    PostMessageW(window, WM_CLOSE, 0, 0);
    const auto answer = wait_for_answer(dialog);
    REQUIRE(answer);
    CHECK_MESSAGE(answer->outcome == FileOutcome::cancelled, answer->reason);
    CHECK_FALSE(dialog.poll());
}

TEST_CASE("the system's dialog gives the chosen path in UTF-8 and keeps the working directory") {
    constexpr int file_name_box = 1148;
    const Folder folder("file_dialog");
    const auto file = folder.path / L"my r\u00e9play \u65e5.txt";
    std::ofstream(file) << "replay";
    const auto before = std::filesystem::current_path();
    FileDialog dialog;
    REQUIRE(dialog.open({title, {{"Replays", {"txt"}}}}));
    const HWND window = shown_dialog();
    REQUIRE(window);
    std::optional<FileAnswer> answer;
    wait_until([&] {
        SendDlgItemMessageW(window, file_name_box, WM_SETTEXT, 0,
                            reinterpret_cast<LPARAM>(file.wstring().c_str()));
        PostMessageW(window, WM_COMMAND, IDOK, 0);
        std::this_thread::sleep_for(std::chrono::milliseconds{200});
        return (answer = dialog.poll()).has_value();
    });
    REQUIRE(answer);
    CHECK_MESSAGE(answer->outcome == FileOutcome::chosen, answer->reason);
    CHECK_MESSAGE(answer->path.ends_with("\\my r\xc3\xa9play \xe6\x97\xa5.txt"), answer->path);
    CHECK(std::filesystem::current_path() == before);
}

TEST_CASE("closing the application ends an open dialog, shown or not") {
    for (const bool shown : {false, true}) {
        CAPTURE(shown);
        std::optional<FileDialog> dialog(std::in_place);
        REQUIRE(dialog->open({title, {}}));
        if (shown)
            REQUIRE(shown_dialog());
        const auto start = std::chrono::steady_clock::now();
        dialog.reset();
        CHECK(FindWindowW(L"#32770", wide_title.c_str()) == nullptr);
        CHECK_MESSAGE(std::chrono::steady_clock::now() - start < closing_patience,
                      "after that the dialog's thread is left behind");
    }
}

#else

TEST_CASE("the web build has no dialog of its own") {
    FileDialog dialog;
    CHECK_FALSE(dialog.available());
    CHECK_FALSE(dialog.open({}));
    CHECK_FALSE(dialog.poll());
}

#endif
