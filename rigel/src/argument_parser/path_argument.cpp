#include "rigel/argument_parser/path_argument.hpp"

#include "rigel/argument_parser/argument_iterator.hpp"
#include "rigel/utilities/string.hpp"

namespace rigel::argument_parser {

PathArgument::PathArgument(
    std::string name,
    std::string description,
    const bool required,
    const std::size_t quantity,
    const std::optional<std::vector<std::filesystem::path>> &default_value)
    : Argument(std::move(name), std::move(description), required, quantity),
      default_value_(default_value) {}

ArgumentValue PathArgument::Parse(ArgumentIterator &argument_iterator) const {
  return std::filesystem::path{argument_iterator.Next()};
}

ArgumentValue PathArgument::default_value() const {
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
