#include "rigel/argument_parser/argument.hpp"

namespace rigel::argument_parser {

Argument::Argument(
    std::string name,
    std::string description,
    const bool required,
    const std::size_t quantity)
    : name_(std::move(name)), description_(std::move(description)), required_(required),
      quantity_(quantity) {}

std::string Argument::GetHelp() const {
  return description_;
}

const std::string &Argument::name() const {
  return name_;
}

std::string Argument::description() const {
  return description_;
}

bool Argument::required() const {
  return required_;
}

std::size_t Argument::quantity() const {
  return quantity_;
}

} // namespace rigel::argument_parser
