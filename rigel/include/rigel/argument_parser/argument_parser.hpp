#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <variant>

#include "rigel/argument_parser/argument_value.hpp"

namespace rigel::argument_parser {

class Argument;

class ArgumentParser {
public:
  using ArgumentValues = std::unordered_map<std::string, ArgumentValue>;

  explicit ArgumentParser(std::string help = {});

  void Add(std::unique_ptr<Argument> &&argument);

  [[nodiscard]] ArgumentValues Parse(int argc, const char **argv) const;

  [[nodiscard]] std::string GetHelp() const;

private:
  std::unordered_map<std::string, std::unique_ptr<Argument>> arguments_;
  std::string help_;
};

} // namespace rigel::argument_parser
