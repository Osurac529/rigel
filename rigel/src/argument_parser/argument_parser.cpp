#include "rigel/argument_parser/argument_parser.hpp"

#include <iomanip>
#include <iostream>

#include "rigel/argument_parser/argument.hpp"
#include "rigel/argument_parser/argument_iterator.hpp"
#include "rigel/exception.hpp"
#include "rigel/utilities/safe_numeric_cast.hpp"

namespace rigel::argument_parser {

namespace {

const std::string_view HELP("help");

}

ArgumentParser::ArgumentParser(std::string help) : help_(std::move(help)) {}

void ArgumentParser::Add(std::unique_ptr<Argument> &&argument) {
  const std::string name = argument->name();

  if (HELP == name || !arguments_.try_emplace(name, std::move(argument)).second) {
    throw Exception("Duplicate argument: " + name);
  }
}

void ArgumentParser::SetMutuallyExclusive(
    const std::unordered_set<std::string> &mutually_exclusive) {
  for (const std::string &name : mutually_exclusive) {
    std::unordered_set<std::string> others = mutually_exclusive;
    others.erase(name);

    mutually_exclusive_[name].insert(others.begin(), others.end());
  }
}

bool ArgumentParser::HasMutuallyExclusiveCounterPart(
    const std::string &name,
    const std::unordered_map<std::string, ArgumentValue> &argument_values) const {
  const auto iter = mutually_exclusive_.find(name);

  if (mutually_exclusive_.end() == iter) {
    return false;
  }

  return std::ranges::any_of(
      iter->second.begin(), iter->second.end(),
      [&argument_values](const std::string &counter_part) {
        return argument_values.contains(counter_part);
      });
}

ArgumentValues ArgumentParser::Parse(const int argc, const char **argv) const {
  std::unordered_map<std::string, ArgumentValue> argument_values;

  for (const auto &[name, argument] : arguments_) {
    const auto &default_value = argument->default_value();

    if (!std::holds_alternative<std::monostate>(default_value)) {
      argument_values.try_emplace(name, default_value);
    }
  }

  std::unordered_set<std::string> disallowed;
  std::unordered_map<std::string, std::unique_ptr<Argument>>::const_iterator iter;
  ArgumentIterator argument_iterator(argc, argv);

  while (argument_iterator.HasNext()) {
    const std::string argument = argument_iterator.Next();

    if (argument.starts_with("--")) {
      const std::string name = argument.substr(2);

      if (HELP == name) {
        ShowHelpAndExit();
      }

      iter = arguments_.find(name);

      if (arguments_.end() == iter) {
        throw std::runtime_error("Unknown command line argument: " + name);
      }

      ThrowIfMutuallyExclusive(disallowed, name);

      argument_values[name] = iter->second->Parse(argument_iterator);
    } else {
      throw std::runtime_error("Expected argument with --");
    }
  }

  for (const auto &[name, argument] : arguments_) {
    if (!argument->required()) {
      continue;
    }

    if (HasMutuallyExclusiveCounterPart(name, argument_values)) {
      continue;
    }

    if (!argument_values.contains(name)) {
      throw std::runtime_error("Required argument missing: " + name);
    }
  }

  return ArgumentValues{std::move(argument_values)};
}

void ArgumentParser::ShowHelpAndExit() const {
  std::cout << help_ << '\n';

  std::streamsize max_width = 0;

  for (const auto &[name, argument] : arguments_) {
    max_width = std::max(max_width, utilities::SafeNumericCast<std::streamsize>(name.length() + 2));
  }

  for (const auto &[name, argument] : arguments_) {
    const std::string name_with_dashes = "--" + name;

    std::cout << '\n'
              << std::setw(max_width) << name_with_dashes << ": " << argument->GetHelp() << '\n';
  }

  std::exit(1);
}

void ArgumentParser::ThrowIfMutuallyExclusive(
    std::unordered_set<std::string> &disallowed,
    const std::string &name) const {
  // check if this argument has mutually exclusive arguments
  if (disallowed.contains(name)) {
    throw Exception("Mutually exclusive " + name);
  }

  if (const auto mutually_exclusive_iter = mutually_exclusive_.find(name);
      mutually_exclusive_.end() != mutually_exclusive_iter) {
    disallowed.insert(
        mutually_exclusive_iter->second.begin(), mutually_exclusive_iter->second.end());
  }
}

} // namespace rigel::argument_parser
