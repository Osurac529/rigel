#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

#include "rigel/argument_parser/choice_argument.hpp"
#include "rigel/argument_parser/float_argument.hpp"
#include "rigel/argument_parser/path_argument.hpp"
#include "rigel/argument_parser/uint32_argument.hpp"

namespace rigel::argument_parser {

class Argument;

template <typename Derived> class ArgumentBuilder {
public:
  Derived &SetName(const std::string &name) {
    name_ = name;

    return *static_cast<Derived *>(this);
  }

  Derived &SetDescription(const std::string &description) {
    description_ = description;

    return *static_cast<Derived *>(this);
  }

  Derived &SetRequired(const bool required) {
    required_ = required;

    return *static_cast<Derived *>(this);
  }

protected:
  std::string description_;
  std::string name_;
  bool required_ = false;
};

template <typename Derived> class ArgumentBuilderWithQuantity : public ArgumentBuilder<Derived> {
public:
  Derived &SetQuantity(const std::size_t quantity) {
    quantity_ = quantity;

    return *static_cast<Derived *>(this);
  }

protected:
  std::size_t quantity_ = 1;
};

class ChoiceArgumentBuilder : public ArgumentBuilder<ChoiceArgumentBuilder> {
public:
  ChoiceArgumentBuilder &SetChoices(const std::unordered_set<std::string> &choices) {
    choices_ = choices;

    return *this;
  }

  ChoiceArgumentBuilder &SetDefault(const std::string &default_value) {
    default_value_ = default_value;

    return *this;
  }

  [[nodiscard]] std::unique_ptr<Argument> Build() {
    return std::make_unique<ChoiceArgument>(
        name_, description_, required_, default_value_, choices_);
  }

private:
  std::unordered_set<std::string> choices_;
  std::optional<std::string> default_value_;
};

template <typename T>
class PrimitiveArgumentBuilder : public ArgumentBuilderWithQuantity<PrimitiveArgumentBuilder<T>> {
public:
  PrimitiveArgumentBuilder &SetMin(const T min) {
    min_ = min;

    return *this;
  }

  PrimitiveArgumentBuilder &SetMax(const T max) {
    max_ = max;

    return *this;
  }

  PrimitiveArgumentBuilder &SetDefault(const T default_value) {
    default_value_ = std::make_optional<std::vector<float>>(1, default_value);

    return *this;
  }

  PrimitiveArgumentBuilder &SetDefault(const std::vector<T> &default_value) {
    default_value_ = default_value;

    return *this;
  }

  [[nodiscard]] std::unique_ptr<Argument> Build() {
    return std::make_unique<PrimitiveArgument<T>>(
        this->name_, this->description_, this->required_, this->quantity_, min_, max_,
        default_value_);
  }

private:
  std::optional<std::vector<T>> default_value_;
  std::optional<T> min_;
  std::optional<T> max_;
};

using FloatArgumentBuilder = PrimitiveArgumentBuilder<float>;
using UIint32ArgumentBuilder = PrimitiveArgumentBuilder<std::uint32_t>;

class PathArgumentBuilder : public ArgumentBuilderWithQuantity<PathArgumentBuilder> {
public:
  PathArgumentBuilder &SetDefault(const std::filesystem::path default_value) {
    default_value_ = std::make_optional<std::vector<std::filesystem::path>>(1, default_value);

    return *this;
  }

  PathArgumentBuilder &SetDefault(const std::vector<std::filesystem::path> &default_value) {
    default_value_ = default_value;

    return *this;
  }

  [[nodiscard]] std::unique_ptr<Argument> Build() {
    return std::make_unique<PathArgument>(
        name_, description_, required_, quantity_, default_value_);
  }

private:
  std::optional<std::vector<std::filesystem::path>> default_value_;
};

} // namespace rigel::argument_parser
