#pragma once

#include <filesystem>
#include <limits>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

namespace rigel::utilities {

class ArgumentParser {
public:
  using Argument = std::variant<std::filesystem::path, std::string, std::uint32_t, float>;
  using Arguments = std::unordered_map<std::string, Argument>;

  explicit ArgumentParser(std::string help = {});

  void AddPath(
      const std::string &name,
      bool required = false,
      const std::filesystem::path &default_path = {});

  void AddPath(
      const std::string &name,
      const std::filesystem::path &default_path);

  void AddChoice(
      const std::string &name,
      const std::vector<std::string> &choices,
      bool required = false,
      const std::string &default_choice = {});

  void AddChoice(
      const std::string &name,
      const std::vector<std::string> &choices,
      const std::string &default_choice);

  void AddUint32(const std::string &name, const std::uint32_t default_value);

  void AddUint32(const std::string &name, bool required = false);

  [[nodiscard]] Arguments Parse(int argc, char **argv) const;

  [[nodiscard]] const std::string &help() const;

private:
  struct Uint32 {
    Uint32() = default;

    explicit Uint32(const std::uint32_t default_value)
        : default_value(default_value), has_default(true) {}

    std::uint32_t min = std::numeric_limits<std::uint32_t>::lowest();
    std::uint32_t max = std::numeric_limits<std::uint32_t>::max();
    std::uint32_t default_value = 0;
    bool has_default = false;
  };

  struct Choice {
    explicit Choice(const std::vector<std::string> &choices, const std::string &default_value)
        : choices(choices), default_value(default_value) {}

    std::vector<std::string> choices;
    std::string default_value;
  };

  using ArgumentDefinition = std::variant<Uint32, Choice, std::filesystem::path, std::string>;

  struct FillDefault {
    explicit FillDefault(Arguments &arguments, const std::string &name);

    void operator()(const Uint32 &argument);

    void operator()(const Choice &argument);

    void operator()(const std::filesystem::path &argument);

    void operator()(const std::string &argument);

    Arguments &arguments;
    const std::string &name;
  };

  struct ParseArgument {
    explicit ParseArgument(
        Arguments &arguments,
        const std::string &name,
        const std::string_view &argument_string);

    void operator()(const Uint32 &);

    void operator()(const Choice &);

    void operator()(const std::filesystem::path &);

    void operator()(const std::string &);

    Arguments &arguments;
    const std::string &name;
    const std::string_view &argument_string;
  };

  std::string help_;
  std::unordered_map<std::string, ArgumentDefinition> arguments_;
  std::unordered_set<std::string> required_;
};

} // namespace rigel::utilities