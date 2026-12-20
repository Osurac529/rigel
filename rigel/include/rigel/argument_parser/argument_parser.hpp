#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>

#include <functional>

#include "rigel/argument_parser/argument_value.hpp"
#include "rigel/exception.hpp"

namespace rigel::argument_parser {

class Argument;

class ArgumentValues {
public:
  explicit ArgumentValues(std::unordered_map<std::string, ArgumentValue> &&argument_values)
      : argument_values_(std::move(argument_values)) {}

  bool
  Run(const std::string &argument_name,
      const std::function<void(const ArgumentValue &)> &function) const {
    if (const auto iter = argument_values_.find(argument_name); argument_values_.end() != iter) {
      function(iter->second);
      return true;
    }

    return false;
  }

  template <typename T> [[nodiscard]] const T &Get(const std::string &name) const {
    const auto iter = argument_values_.find(name);

    if (argument_values_.end() == iter) {
      throw Exception("Unknown argument: " + name);
    }

    return std::get<T>(iter->second);
  }

  template <typename T> [[nodiscard]] const T &Get(const std::string_view &name) const {
    return Get<T>(std::string{name});
  }

private:
  std::unordered_map<std::string, ArgumentValue> argument_values_;
};

class ArgumentParser {
public:
  //  using ArgumentValues = std::unordered_map<std::string, ArgumentValue>;

  explicit ArgumentParser(std::string help = {});

  void Add(std::unique_ptr<Argument> &&argument);

  void SetMutuallyExclusive(const std::unordered_set<std::string> &mutually_exclusive);

  [[nodiscard]] ArgumentValues Parse(int argc, const char **argv) const;

private:
  void ShowHelpAndExit() const;

  [[nodiscard]] bool HasMutuallyExclusiveCounterPart(
      const std::string &name,
      const std::unordered_map<std::string, ArgumentValue> &argument_values) const;

  void ThrowIfMutuallyExclusive(
      std::unordered_set<std::string> &disallowed,
      const std::string &name) const;

  std::unordered_map<std::string, std::unordered_set<std::string>> mutually_exclusive_;
  std::unordered_map<std::string, std::unique_ptr<Argument>> arguments_;
  std::string help_;
};

} // namespace rigel::argument_parser
