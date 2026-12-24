#include <cstdio>
#include <memory>

namespace rigel::utilities {

struct FileCloser {
  void operator()(std::FILE *file) const noexcept {
    if (nullptr != file) {
      std::fclose(file); // NOLINT(cppcoreguidelines-owning-memory)
    }
  }
};

using File = std::unique_ptr<std::FILE, FileCloser>;

} // namespace rigel::utilities
