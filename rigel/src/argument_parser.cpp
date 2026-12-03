#include "rigel/utilities/argument_parser.hpp"

#include "rigel/utilities/string.hpp"

namespace rigel::utilities {

ArgumentParser::ArgumentParser(std::string help) : help_(help) {}

void ArgumentParser::AddPath(
    const std::string &name,
    const bool required,
    const std::filesystem::path &default_path) {
  AddPath(name, default_path);

  if (required) {
    required_.emplace(name);
  }
}

void ArgumentParser::AddPath(const std::string &name, const std::filesystem::path &default_path) {
  if (!arguments_.try_emplace(name, default_path).second) {
    throw std::runtime_error("Duplicate argument: " + name);
  }
}

void ArgumentParser::AddChoice(
    const std::string &name,
    const std::vector<std::string> &choices,
    const bool required,
    const std::string &default_choice) {
  AddChoice(name, choices, default_choice);

  if (required) {
    required_.emplace(name);
  }
}

void ArgumentParser::AddChoice(
    const std::string &name,
    const std::vector<std::string> &choices,
    const std::string &default_choice) {
  if (!arguments_.try_emplace(name, Choice{choices, default_choice}).second) {
    throw std::runtime_error("Duplicate argument: " + name);
  }
}

void ArgumentParser::AddUint32(const std::string &name, const std::uint32_t default_value) {
  if (!arguments_.try_emplace(name, Uint32{default_value}).second) {
    throw std::runtime_error("Duplicate argument: " + name);
  }
}

void ArgumentParser::AddUint32(const std::string &name, const bool required) {
  if (!arguments_.try_emplace(name, Uint32()).second) {
    throw std::runtime_error("Duplicate argument: " + name);
  }

  if (required) {
    required_.emplace(name);
  }
}

ArgumentParser::Arguments ArgumentParser::Parse(int argc, char **argv) const {
  Arguments arguments;

  for (const auto &[name, value] : arguments_) {
    std::visit(FillDefault(arguments, name), value);
  }

  std::string name;
  std::unordered_map<std::string, ArgumentDefinition>::const_iterator iter;

  for (int i = 1; i < argc; ++i) {
    const std::string_view argument(argv[i]);

    if (0 == argument.find("--")) {
      name = argument.substr(2);
      iter = arguments_.find(name);

      if (arguments_.end() == iter) {
        throw std::runtime_error("Unknown command line argument: " + name);
      }
    } else if (!name.empty()) {
      std::visit(ParseArgument(arguments, name, argument), iter->second);

      name.clear();
    } else {
      throw std::runtime_error("Expected argument with --");
    }
  }

  for (const std::string &argument_name : required_) {
    if (arguments.end() == arguments.find(argument_name)) {
      throw std::runtime_error("Required argument missing: " + argument_name);
    }
  }

  return arguments;
}

const std::string &ArgumentParser::help() const {
  return help_;
}

ArgumentParser::FillDefault::FillDefault(Arguments &arguments, const std::string &name)
    : arguments(arguments), name(name) {}

void ArgumentParser::FillDefault::operator()(const Uint32 &argument) {
  if (argument.has_default) {
    arguments.try_emplace(name, argument.default_value);
  }
}

void ArgumentParser::FillDefault::operator()(const ArgumentParser::Choice &argument) {
  if (!argument.default_value.empty()) {
    arguments.try_emplace(name, argument.default_value);
  }
}

void ArgumentParser::FillDefault::operator()(const std::filesystem::path &argument) {
  if (!argument.empty()) {
    arguments.try_emplace(name, argument);
  }
}

void ArgumentParser::FillDefault::operator()(const std::string &argument) {
  if (!argument.empty()) {
    arguments.try_emplace(name, argument);
  }
}

ArgumentParser::ParseArgument::ParseArgument(
    ArgumentParser::Arguments &arguments,
    const std::string &name,
    const std::string_view &argument_string)
    : arguments(arguments), name(name), argument_string(argument_string) {}

void ArgumentParser::ParseArgument::operator()(const ArgumentParser::Uint32 &) {
  arguments.try_emplace(name, FromString<std::uint32_t>(argument_string));
}

void ArgumentParser::ParseArgument::operator()(const ArgumentParser::Choice &) {
  arguments.try_emplace(name, argument_string);
}

void ArgumentParser::ParseArgument::operator()(const std::filesystem::path &) {
  arguments.try_emplace(name, std::filesystem::path{argument_string});
}

void ArgumentParser::ParseArgument::operator()(const std::string &) {
  arguments.try_emplace(name, argument_string);
}

} // namespace rigel::utilities