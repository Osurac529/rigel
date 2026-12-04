#include "rigel/argument_parser/uint32_argument.hpp"

#include "rigel/argument_parser/argument_iterator.hpp"
#include "rigel/utilities/string.hpp"

namespace rigel::argument_parser {

Uint32Argument::Uint32Argument(
    std::string name,
    std::string description,
    const bool required,
    const std::size_t quantity,
    const std::optional<std::vector<std::uint32_t>> &default_value)
    : Argument(name, description, required, quantity), default_value_(default_value) {}

ArgumentValue Uint32Argument::Parse(ArgumentIterator &argument_iterator) const {
  if (1 == quantity()) {
    return utilities::FromString<float>(argument_iterator.Next());
  }

  std::vector<float> values(quantity());

  for (std::size_t i = 0; i < quantity(); ++i) {
    values[i] = utilities::FromString<float>(argument_iterator.Next());
  }

  return values;
}

ArgumentValue Uint32Argument::default_value() const {
  if (default_value_) {
    if (default_value_->size() > 1) {
      return *default_value_;
    }

    if (1 == default_value_->size()) {
      return default_value_->front();
    }
  }

  return {};
}

} // namespace rigel::argument_parser
