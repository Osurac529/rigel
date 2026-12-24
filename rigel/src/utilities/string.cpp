#include "rigel/utilities/string.hpp"

namespace rigel::utilities {

std::wstring Widen(const std::string &narrow) {
  if (narrow.empty()) {
    return L"";
  }

  // Determine the size required for the wide string
  size_t charsConverted = 0;
  mbstowcs_s(&charsConverted, nullptr, 0, narrow.c_str(), _TRUNCATE);

  std::wstring wide(charsConverted, L'\0');
  mbstowcs_s(&charsConverted, wide.data(), charsConverted, narrow.c_str(), _TRUNCATE);

  // Trim the trailing null character added by the system size calculation
  if (!wide.empty() && wide.back() == L'\0') {
    wide.pop_back();
  }

  return wide;
}

void Split(
    std::vector<std::string_view> &split,
    const std::string_view &string,
    const char delimiter) {
  split.clear();

  std::size_t previous_index = 0;
  std::size_t index = 0;

  while (std::string_view::npos != (index = string.find(delimiter, previous_index))) {
    split.emplace_back(string.substr(previous_index, index - previous_index));
    previous_index = index + 1;
  }

  if (!string.empty()) {
    split.emplace_back(string.substr(previous_index));
  }
}

} // namespace rigel::utilities
