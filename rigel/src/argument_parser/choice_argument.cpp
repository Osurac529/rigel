#include "rigel/argument_parser/choice_argument.hpp"

#include "rigel/argument_parser/argument_iterator.hpp"

namespace rigel::argument_parser {

ChoiceArgument::ChoiceArgument(
    std::string name,
    std::string description,
    const bool required,
    const std::optional<std::string> &default_value,
    const std::unordered_set<std::string> &choices)
    : Argument(std::move(name), std::move(description), required, 1), default_value_(default_value),
      choices_(choices) {}

ArgumentValue ChoiceArgument::Parse(ArgumentIterator &argument_iterator) const {
  std::string choice = argument_iterator.Next();

  if (!choices_.contains(choice)) {
    throw Exception("Choice not one of the available choices: " + choice);
  }

  return choice;
}

ArgumentValue ChoiceArgument::default_value() const {
  if (default_value_) {
    return *default_value_;
  }

  return {};
}

} // namespace rigel::argument_parser
