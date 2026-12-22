#include <kinetra/runtime/detail/file_dialog.h>

#include <algorithm>
#include <stdexcept>
#include <utility>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <shobjidl.h>

#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cwchar>
#include <system_error>
#include <thread>
#elif defined(__linux__) && !defined(__EMSCRIPTEN__)
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include <array>
#include <cerrno>
#include <cstdlib>
#include <system_error>

extern char **environ;
#endif

namespace kinetra::detail {
namespace {

bool extension_character(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' ||
           c == '_' || c == '-' || c == '+';
}

std::string without_separators(std::string text) {
    for (char &c : text)
        if (static_cast<unsigned char>(c) < ' ' || c == '|')
            c = ' ';
        else if (c == ';')
            c = ',';
    return text;
}

std::string escaped_backslashes(std::string_view text) {
    std::string escaped;
    for (char c : text)
        escaped.append(c == '\\' ? 2 : 1, c);
    return escaped;
}

FileFilter any_case(FileFilter filter) {
    for (std::string &extension : filter.extensions) {
        std::string patterns;
        for (const char c : extension) {
            const bool lower = c >= 'a' && c <= 'z', upper = c >= 'A' && c <= 'Z';
            if (lower || upper)
                patterns.append({'[', static_cast<char>(c | 0x20), static_cast<char>(c & ~0x20), ']'});
            else
                patterns += c;
        }
        extension = std::move(patterns);
    }
    return filter;
}

}

void validate(const FileRequest &request) {
    for (const FileFilter &filter : request.filters) {
        if (filter.name.empty())
            throw std::invalid_argument("A file filter needs a name");
        for (const std::string &extension : filter.extensions)
            if (extension.empty() || extension.front() == '.' ||
                !std::all_of(extension.begin(), extension.end(), extension_character))
                throw std::invalid_argument("The file filter " + filter.name + " has the extension \"" +
                                            extension +
                                            "\"; write it without its dot, in letters, digits and . _ - +");
    }
}

std::string filter_patterns(const FileFilter &filter, std::string_view separator) {
    if (filter.extensions.empty())
        return "*";
    std::string patterns;
    for (const std::string &extension : filter.extensions) {
        if (!patterns.empty())
            patterns += separator;
        patterns += "*." + extension;
    }
    return patterns;
}

std::vector<std::string> dialog_arguments(DialogProgram program, const FileRequest &request) {
    std::vector<std::string> arguments;
    if (!request.title.empty())
        arguments.push_back("--title=" + request.title);
    if (program == DialogProgram::zenity) {
        arguments.emplace_back("--file-selection");
        for (const FileFilter &filter : request.filters)
            arguments.push_back("--file-filter=" + without_separators(filter.name) + " | " +
                                filter_patterns(any_case(filter), " "));
        return arguments;
    }
    arguments.emplace_back("--getopenfilename");
    if (request.filters.empty())
        return arguments;
    std::string filters;
    for (const FileFilter &filter : request.filters) {
        if (!filters.empty())
            filters += '|';
        filters +=
            escaped_backslashes(without_separators(filter.name)) + " (" + filter_patterns(filter, " ") + ")";
    }
    arguments.insert(arguments.end(), {"--", "", filters});
    return arguments;
}

#if defined(_WIN32)

namespace {

constexpr auto closing_patience = std::chrono::seconds{5};
constexpr auto closing_step = std::chrono::milliseconds{10};

struct Shared {
    std::atomic<DWORD> thread{};
    std::atomic<bool> stop{}, done{};
    FileAnswer answer{};
};

std::wstring wide(std::string_view text) {
    const int bytes = static_cast<int>(text.size());
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), bytes, nullptr, 0);
    std::wstring converted(static_cast<std::size_t>(length), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), bytes, converted.data(), length);
    return converted;
}

std::string utf8(std::wstring_view text) {
    const int units = static_cast<int>(text.size());
    const int length = WideCharToMultiByte(CP_UTF8, 0, text.data(), units, nullptr, 0, nullptr, nullptr);
    std::string converted(static_cast<std::size_t>(length), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), units, converted.data(), length, nullptr, nullptr);
    return converted;
}

FileAnswer failed(const char *step, HRESULT code) {
    std::array<char, 16> number{};
    std::snprintf(number.data(), number.size(), "0x%08lx", static_cast<unsigned long>(code));
    return {FileOutcome::failed, {}, std::string(step) + " failed with " + number.data()};
}

template <typename Interface> struct Held {
    Interface *object{};
    Held() = default;
    Held(const Held &) = delete;
    Held &operator=(const Held &) = delete;
    ~Held() {
        if (object)
            object->Release();
    }
};

struct Apartment {
    HRESULT entered{CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE)};
    Apartment() = default;
    Apartment(const Apartment &) = delete;
    Apartment &operator=(const Apartment &) = delete;
    ~Apartment() {
        if (SUCCEEDED(entered))
            CoUninitialize();
    }
};

FileAnswer show(const FileRequest &request, const std::atomic<bool> &stop) {
    const Apartment apartment;
    if (FAILED(apartment.entered))
        return failed("CoInitializeEx", apartment.entered);
    Held<IFileOpenDialog> dialog;
    HRESULT result =
        CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog.object));
    if (FAILED(result))
        return failed("The file dialog's creation", result);
    FILEOPENDIALOGOPTIONS options{};
    result = dialog.object->GetOptions(&options);
    if (SUCCEEDED(result))
        result = dialog.object->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST |
                                           FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR);
    if (SUCCEEDED(result) && !request.title.empty())
        result = dialog.object->SetTitle(wide(request.title).c_str());
    std::vector<std::pair<std::wstring, std::wstring>> texts;
    for (const FileFilter &filter : request.filters)
        texts.emplace_back(wide(filter.name), wide(filter_patterns(filter, ";")));
    std::vector<COMDLG_FILTERSPEC> types;
    for (const auto &[name, patterns] : texts)
        types.push_back({name.c_str(), patterns.c_str()});
    if (SUCCEEDED(result) && !types.empty())
        result = dialog.object->SetFileTypes(static_cast<UINT>(types.size()), types.data());
    if (FAILED(result))
        return failed("The file dialog's setup", result);
    if (stop)
        return {};
    result = dialog.object->Show(nullptr);
    if (result == HRESULT_FROM_WIN32(ERROR_CANCELLED))
        return {};
    if (FAILED(result))
        return failed("The file dialog", result);
    Held<IShellItem> item;
    result = dialog.object->GetResult(&item.object);
    PWSTR path{};
    if (SUCCEEDED(result))
        result = item.object->GetDisplayName(SIGDN_FILESYSPATH, &path);
    if (FAILED(result))
        return failed("Reading the chosen file's path", result);
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> owned(path, &CoTaskMemFree);
    return {FileOutcome::chosen, utf8(path), {}};
}

BOOL CALLBACK close_dialog(HWND window, LPARAM) {
    std::array<wchar_t, 16> name{};
    GetClassNameW(window, name.data(), static_cast<int>(name.size()));
    if (IsWindowVisible(window) && std::wcscmp(name.data(), L"#32770") == 0)
        PostMessageW(window, WM_CLOSE, 0, 0);
    return TRUE;
}

}

struct FileDialog::State {
    std::shared_ptr<Shared> shared;
    std::thread worker;
    std::optional<FileAnswer> unstarted;

    State() = default;
    State(const State &) = delete;
    State &operator=(const State &) = delete;
    ~State() {
        if (!worker.joinable())
            return;
        shared->stop = true;
        const auto deadline = std::chrono::steady_clock::now() + closing_patience;
        while (!shared->done && std::chrono::steady_clock::now() < deadline) {
            if (const DWORD thread = shared->thread)
                EnumThreadWindows(thread, close_dialog, 0);
            std::this_thread::sleep_for(closing_step);
        }
        if (shared->done)
            worker.join();
        else
            worker.detach();
    }

    bool available() const { return true; }
    bool open() const { return worker.joinable() || unstarted; }

    void start(const FileRequest &request) {
        shared = std::make_shared<Shared>();
        try {
            worker = std::thread([shared = shared, request] {
                shared->thread = GetCurrentThreadId();
                try {
                    shared->answer = show(request, shared->stop);
                } catch (const std::exception &error) {
                    shared->answer = {FileOutcome::failed, {}, error.what()};
                }
                shared->done = true;
            });
        } catch (const std::system_error &error) {
            unstarted = {FileOutcome::failed, {}, error.what()};
        }
    }

    std::optional<FileAnswer> poll() {
        if (unstarted)
            return std::exchange(unstarted, std::nullopt);
        if (!worker.joinable() || !shared->done)
            return std::nullopt;
        worker.join();
        return std::move(shared->answer);
    }
};

#elif defined(__linux__) && !defined(__EMSCRIPTEN__)

namespace {

struct Program {
    DialogProgram kind{};
    std::string path{};
};

std::string_view environment(const char *name) {
    const char *value = std::getenv(name);
    return value ? value : "";
}

template <typename Visit> void each_part(std::string_view list, Visit visit) {
    while (!list.empty()) {
        const auto end = std::min(list.find(':'), list.size());
        visit(list.substr(0, end));
        list.remove_prefix(std::min(end + 1, list.size()));
    }
}

std::optional<std::string> on_the_path(std::string_view name) {
    std::optional<std::string> found;
    each_part(environment("PATH"), [&](std::string_view folder) {
        if (found || !folder.starts_with('/'))
            return;
        std::string path(folder);
        path.append("/").append(name);
        struct stat file{};
        if (::stat(path.c_str(), &file) == 0 && S_ISREG(file.st_mode) && ::access(path.c_str(), X_OK) == 0)
            found = std::move(path);
    });
    return found;
}

bool kde_session() {
    bool kde = false;
    each_part(environment("XDG_CURRENT_DESKTOP"), [&](std::string_view name) { kde = kde || name == "KDE"; });
    return kde;
}

std::optional<Program> dialog_program() {
    if (environment("DISPLAY").empty() && environment("WAYLAND_DISPLAY").empty())
        return std::nullopt;
    auto zenity = on_the_path("zenity"), kdialog = on_the_path("kdialog");
    if (kdialog && (kde_session() || !zenity))
        return Program{DialogProgram::kdialog, std::move(*kdialog)};
    if (zenity)
        return Program{DialogProgram::zenity, std::move(*zenity)};
    return std::nullopt;
}

FileAnswer failed(std::string_view step, int code) {
    return {FileOutcome::failed, {}, std::string(step) + ": " + std::generic_category().message(code)};
}

struct SpawnSetup {
    posix_spawn_file_actions_t actions{};
    posix_spawnattr_t attributes{};
    SpawnSetup() {
        posix_spawn_file_actions_init(&actions);
        posix_spawnattr_init(&attributes);
    }
    SpawnSetup(const SpawnSetup &) = delete;
    SpawnSetup &operator=(const SpawnSetup &) = delete;
    ~SpawnSetup() {
        posix_spawnattr_destroy(&attributes);
        posix_spawn_file_actions_destroy(&actions);
    }
};

}

struct FileDialog::State {
    std::optional<Program> program{dialog_program()};
    pid_t child{-1};
    int output{-1};
    std::string text;
    std::optional<FileAnswer> unstarted;

    State() = default;
    State(const State &) = delete;
    State &operator=(const State &) = delete;
    ~State() {
        if (child < 0)
            return;
        ::kill(-child, SIGKILL);
        while (::waitpid(child, nullptr, 0) < 0 && errno == EINTR) {
        }
        ::close(output);
    }

    bool available() const { return program.has_value(); }
    bool open() const { return child >= 0 || unstarted; }

    void start(const FileRequest &request) {
        std::array<int, 2> ends{};
        if (::pipe2(ends.data(), O_CLOEXEC) != 0) {
            unstarted = failed("The file dialog's pipe", errno);
            return;
        }
        ::fcntl(ends[0], F_SETFL, O_NONBLOCK);
        std::vector<std::string> words = dialog_arguments(program->kind, request);
        words.insert(words.begin(), program->path);
        std::vector<char *> pointers;
        for (std::string &word : words)
            pointers.push_back(word.data());
        pointers.push_back(nullptr);
        SpawnSetup setup;
        posix_spawn_file_actions_adddup2(&setup.actions, ends[1], STDOUT_FILENO);
        posix_spawn_file_actions_addopen(&setup.actions, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
        posix_spawnattr_setflags(&setup.attributes, POSIX_SPAWN_SETPGROUP);
        const int error = ::posix_spawn(&child, program->path.c_str(), &setup.actions, &setup.attributes,
                                        pointers.data(), environ);
        ::close(ends[1]);
        if (error != 0) {
            child = -1;
            ::close(ends[0]);
            unstarted = failed(program->path, error);
            return;
        }
        output = ends[0];
        text.clear();
    }

    void read_output() {
        constexpr int reads_per_frame = 32;
        std::array<char, 4096> part{};
        for (int reads = 0; reads < reads_per_frame; ++reads) {
            const auto count = ::read(output, part.data(), part.size());
            if (count <= 0)
                return;
            text.append(part.data(), static_cast<std::size_t>(count));
        }
    }

    FileAnswer named() {
        if (text.ends_with('\n'))
            text.pop_back();
        if (!text.starts_with('/'))
            return {FileOutcome::failed, {}, program->path + " named no file"};
        return {FileOutcome::chosen, std::move(text), {}};
    }

    FileAnswer ended(int status) {
        constexpr int cancelled = 1;
        if (WIFSIGNALED(status))
            return {FileOutcome::failed,
                    {},
                    program->path + " was stopped by signal " + std::to_string(WTERMSIG(status))};
        if (WEXITSTATUS(status) == cancelled)
            return {};
        if (WEXITSTATUS(status) != 0)
            return {FileOutcome::failed,
                    {},
                    program->path + " ended with code " + std::to_string(WEXITSTATUS(status))};
        return named();
    }

    FileAnswer ended_unseen() { return text.empty() ? FileAnswer{} : named(); }

    std::optional<FileAnswer> poll() {
        if (unstarted)
            return std::exchange(unstarted, std::nullopt);
        if (child < 0)
            return std::nullopt;
        int status = 0;
        const pid_t waited = ::waitpid(child, &status, WNOHANG);
        read_output();
        if (waited == 0)
            return std::nullopt;
        ::close(output);
        child = -1;
        return waited < 0 ? ended_unseen() : ended(status);
    }
};

#else

struct FileDialog::State {
    bool available() const { return false; }
    bool open() const { return false; }
    void start(const FileRequest &) {}
    std::optional<FileAnswer> poll() { return std::nullopt; }
};

#endif

FileDialog::FileDialog() : state_(std::make_unique<State>()) {
}
FileDialog::~FileDialog() = default;

bool FileDialog::available() const {
    return state_->available();
}

bool FileDialog::open(const FileRequest &request) {
    validate(request);
    if (!state_->available() || state_->open())
        return false;
    state_->start(request);
    return true;
}

std::optional<FileAnswer> FileDialog::poll() {
    return state_->poll();
}
}
