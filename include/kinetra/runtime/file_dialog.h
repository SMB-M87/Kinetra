#pragma once

#include <string>
#include <vector>

namespace kinetra {

struct FileFilter {
    std::string name{};
    std::vector<std::string> extensions{};
};

struct FileRequest {
    std::string title{};
    std::vector<FileFilter> filters{};
};

}
