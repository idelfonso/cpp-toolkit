#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace cpptoolkit {

// Returns a view of `text` without leading and trailing whitespace.
// The result points into `text`, so it must not outlive it.
[[nodiscard]] std::string_view trim(std::string_view text) noexcept;

// Splits `text` on every occurrence of `delimiter`. Empty fields are kept,
// so split("a,,b", ',') yields {"a", "", "b"} and split("", ',') yields {""}.
[[nodiscard]] std::vector<std::string> split(std::string_view text, char delimiter);

// Joins `parts` with `separator` between each pair of elements.
// An empty `parts` yields an empty string.
[[nodiscard]] std::string join(const std::vector<std::string>& parts, std::string_view separator);

}  // namespace cpptoolkit
