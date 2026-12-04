#include "rigel/argument_parser/argument_parser.hpp"

#include "rigel/argument_parser/argument.hpp"
#include "rigel/argument_parser/argument_iterator.hpp"
#include "rigel/exception.hpp"

namespace rigel::argument_parser {

ArgumentParser::ArgumentParser(std::string help) : help_(std::move(help)) {}

void ArgumentParser::Add(std::unique_ptr<Argument> &&argument) {
  if (!arguments_.try_emplace(argument->name(), std::move(argument)).second) {
    throw Exception("Duplicate argument: " + argument->name());
  }
}

ArgumentParser::ArgumentValues ArgumentParser::Parse(const int argc, const char **argv) const {
  ArgumentValues argument_values;

  for (const auto &[name, argument] : arguments_) {
    const auto &default_value = argument->default_value();

    if (!std::holds_alternative<std::monostate>(default_value)) {
      argument_values.try_emplace(name, default_value);
    }
  }

  std::unordered_map<std::string, std::unique_ptr<Argument>>::const_iterator iter;
  ArgumentIterator argument_iterator(argc, argv);

  while (argument_iterator.HasNext()) {
    const std::string argument = argument_iterator.Next();

    if (0 == argument.find("--")) {
      const std::string name = argument.substr(2);
      iter = arguments_.find(name);

      if (arguments_.end() == iter) {
        throw std::runtime_error("Unknown command line argument: " + name);
      }

      argument_values[name] = iter->second->Parse(argument_iterator);
    } else {
      throw std::runtime_error("Expected argument with --");
    }
  }

  for (const auto &[name, argument] : arguments_) {
    if (argument->required() && !argument_values.contains(name)) {
      throw std::runtime_error("Required argument missing: " + name);
    }
  }

  return argument_values;
}

std::string ArgumentParser::GetHelp() const {
  std::ostringstream oss;
  oss << help_ << 'n';

  for (const auto &[name, argument] : arguments_) {
    oss << name << ": " << argument->description() << '\n';
  }

  return oss.str();
}

} // namespace rigel::argument_parser
