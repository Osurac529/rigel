#pragma once

#include "rigel/argument_parser/argument.hpp"

namespace rigel::argument_parser {

class FloatArgument : public Argument {
public:
  explicit FloatArgument(
      std::string name,
      std::string description,
      bool required,
      std::size_t quantity,
      const std::optional<std::vector<float>> &default_value);

  [[nodiscard]] ArgumentValue Parse(ArgumentIterator &argument_iterator) const override;

  [[nodiscard]] ArgumentValue default_value() const override;

private:
  std::optional<std::vector<float>> default_value_;
};

} // namespace rigel::argument_parser
