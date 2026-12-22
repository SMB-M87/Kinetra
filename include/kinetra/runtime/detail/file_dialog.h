#pragma once

#include <kinetra/runtime/file_dialog.h>
#include <kinetra/view/input.h>

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra::detail {

enum class DialogProgram { zenity, kdialog };

void validate(const FileRequest &request);
std::string filter_patterns(const FileFilter &filter, std::string_view separator);
std::vector<std::string> dialog_arguments(DialogProgram program, const FileRequest &request);

class FileDialog {
  public:
    FileDialog();
    ~FileDialog();
    FileDialog(const FileDialog &) = delete;
    FileDialog &operator=(const FileDialog &) = delete;

    bool available() const;
    bool open(const FileRequest &request);
    std::optional<FileAnswer> poll();

  private:
    struct State;
    std::unique_ptr<State> state_;
};
}
