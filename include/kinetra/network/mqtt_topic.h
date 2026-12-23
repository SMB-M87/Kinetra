#pragma once

#include <cstddef>
#include <string_view>

namespace kinetra::mqtt {

inline constexpr std::size_t max_string_bytes = 65'535;

bool text_valid(std::string_view text);
bool topic_name_valid(std::string_view name);
bool topic_filter_valid(std::string_view filter);
bool topic_matches(std::string_view filter, std::string_view name);

}
