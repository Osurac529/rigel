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
  using Argument =
      std::variant<std::filesystem::path, std::string, std::uint32_t, std::vector<float>, float>;
  using Arguments = std::unordered_map<std::string, Argument>;

  explicit ArgumentParser(std::string help = {});

  void AddPath(
      const std::string &name,
      bool required = false,
      const std::filesystem::path &default_path = {});

  void AddPath(const std::string &name, const std::filesystem::path &default_path);

  void AddChoice(
      const std::string &name,
      const std::vector<std::string> &choices,
      bool required = false,
      const std::string &default_choice = {});

  void AddChoice(
      const std::string &name,
      const std::vector<std::string> &choices,
      const std::string &default_choice);

  void AddUint32(const std::string &name, std::uint32_t default_value);

  void AddUint32(const std::string &name, bool required = false);

  void AddFloat(const std::string &name, std::uint32_t quantity, bool required = false);

  void AddFloat(const std::string &name, float default_value);

  void AddFloat(const std::string &name, const std::vector<float> &default_value);

  void AddFloat(const std::string &name, bool required = false);

  [[nodiscard]] Arguments Parse(const int argc, const char **argv) const;

  [[nodiscard]] const std::string &help() const;

private:
  struct Float {
    explicit Float(const std::uint32_t quantity = 1) : quantity(quantity) {}

    explicit Float(const float default_value)
        : default_value(1, default_value), quantity(1), has_default(true) {}

    explicit Float(const std::vector<float> &default_value)
        : default_value(default_value), quantity(static_cast<std::uint32_t>(default_value.size())),
          has_default(true) {}

    std::vector<float> default_value;
    std::uint32_t quantity;
    bool has_default = false;
  };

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

  using ArgumentDefinition =
      std::variant<Float, Uint32, Choice, std::filesystem::path, std::string>;

  struct FillDefault {
    explicit FillDefault(Arguments &arguments, const std::string &name);

    void operator()(const Float &argument);

    void operator()(const Uint32 &argument);

    void operator()(const Choice &argument);

    void operator()(const std::filesystem::path &argument);

    void operator()(const std::string &argument);

    Arguments &arguments;
    const std::string &name;
  };

  class ArgumentIterator {
  public:
    explicit ArgumentIterator(int argc, const char **argv);

    [[nodiscard]] bool HasNext() const;

    [[nodiscard]] std::string Next();

  private:
    int index_ = 1;
    int argc_;
    const char **argv_;
  };

  struct ParseArgument {
    explicit ParseArgument(
        Arguments &arguments,
        ArgumentIterator &argument_iterator,
        const std::string &name);

    void operator()(const Float &);

    void operator()(const Uint32 &);

    void operator()(const Choice &);

    void operator()(const std::filesystem::path &);

    void operator()(const std::string &);

    Arguments &arguments;
    const std::string &name;
    ArgumentIterator &argument_iterator;
  };

  std::string help_;
  std::unordered_map<std::string, ArgumentDefinition> arguments_;
  std::unordered_set<std::string> required_;
};

} // namespace rigel::utilities