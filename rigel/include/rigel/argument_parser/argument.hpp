#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

#include "rigel/argument_parser/argument_value.hpp"

namespace rigel::argument_parser {

class ArgumentIterator;

class Argument {
public:
  explicit Argument(std::string name, std::string description, bool required, std::size_t quantity);

  Argument(const Argument &) = default;
  Argument(Argument &&) = default;
  Argument &operator=(const Argument &) = default;
  Argument &operator=(Argument &&) = default;

  virtual ~Argument() = default;

  [[nodiscard]] virtual ArgumentValue Parse(ArgumentIterator &argument_iterator) const = 0;

  [[nodiscard]] virtual std::string GetHelp() const;

  [[nodiscard]] virtual ArgumentValue default_value() const = 0;

  [[nodiscard]] const std::string &name() const;

  [[nodiscard]] std::string description() const;

  [[nodiscard]] bool required() const;

  [[nodiscard]] std::size_t quantity() const;

private:
  std::string name_;
  std::string description_;
  bool required_;
  std::size_t quantity_;
};

} // namespace rigel::argument_parser
