#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>

#include "rigel/argument_parser/argument_value.hpp"

namespace rigel::argument_parser {

class Argument;

class ArgumentParser {
public:
  using ArgumentValues = std::unordered_map<std::string, ArgumentValue>;

  explicit ArgumentParser(std::string help = {});

  void Add(std::unique_ptr<Argument> &&argument);

  void SetMutuallyExclusive(const std::unordered_set<std::string> &mutually_exclusive);

  [[nodiscard]] ArgumentValues Parse(int argc, const char **argv) const;

private:
  void ShowHelpAndExit() const;

  std::unordered_map<std::string, std::unordered_set<std::string>> mutually_exclusive_;
  std::unordered_map<std::string, std::unique_ptr<Argument>> arguments_;
  std::string help_;
};

} // namespace rigel::argument_parser
