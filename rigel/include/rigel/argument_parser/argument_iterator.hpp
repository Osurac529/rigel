#pragma once

#include <string>

#include "rigel/exception.hpp"

namespace rigel::argument_parser {

class ArgumentIterator {
public:
  explicit ArgumentIterator(int argc, const char **argv) : argc_(argc), argv_(argv) {}

  [[nodiscard]] bool HasNext() const { return index_ < argc_; }

  [[nodiscard]] std::string Next() {
    if (index_ >= argc_) {
      throw Exception("Expected argument");
    }

    return argv_[index_++];
  }

private:
  int index_ = 1;
  int argc_;
  const char **argv_;
};

} // namespace rigel::argument_parser
