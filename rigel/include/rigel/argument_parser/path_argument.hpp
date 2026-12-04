#pragma once

#include <filesystem>

#include "rigel/argument_parser/argument.hpp"

namespace rigel::argument_parser {

class PathArgument : public Argument {
public:
  explicit PathArgument(
      std::string name,
      std::string description,
      bool required,
      std::size_t quantity,
      const std::optional<std::vector<std::filesystem::path>> &default_value);

  [[nodiscard]] ArgumentValue Parse(ArgumentIterator &argument_iterator) const override;

  [[nodiscard]] ArgumentValue default_value() const override;

private:
  std::optional<std::vector<std::filesystem::path>> default_value_;
};

} // namespace rigel::argument_parser
