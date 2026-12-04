#pragma once

#include "rigel/argument_parser/argument.hpp"

namespace rigel::argument_parser {

class ChoiceArgument : public Argument {
public:
  explicit ChoiceArgument(
      std::string name,
      std::string description,
      bool required,
      const std::optional<std::string> &default_value,
      const std::unordered_set<std::string> &choices);

  ArgumentValue Parse(ArgumentIterator &argument_iterator) const override;

  ArgumentValue default_value() const override;

private:
  std::optional<std::string> default_value_;
  std::unordered_set<std::string> choices_;
};

} // namespace rigel::argument_parser
