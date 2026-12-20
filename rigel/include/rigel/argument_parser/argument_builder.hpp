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

template <typename Builder, typename Derived> class ArgumentBuilder {
  friend Derived;
  friend Builder;

public:
  Builder &SetName(const std::string &name) {
    name_ = name;

    return *static_cast<Builder *>(this);
  }

  Builder &SetName(const std::string_view &name) {
    name_ = name;

    return *static_cast<Builder *>(this);
  }

  Builder &SetDescription(const std::string &description) {
    description_ = description;

    return *static_cast<Builder *>(this);
  }

  Builder &SetRequired(const bool required) {
    required_ = required;

    return *static_cast<Builder *>(this);
  }

  [[nodiscard]] const std::string &description() const { return description_; }

  [[nodiscard]] const std::string &name() const { return name_; }

  [[nodiscard]] bool required() const { return required_; }

private:
  ArgumentBuilder() = default;

  std::string description_;
  std::string name_;
  bool required_ = false;
};

template <typename Derived>
class ArgumentBuilderWithQuantity
    : public ArgumentBuilder<Derived, ArgumentBuilderWithQuantity<Derived>> {
  friend Derived;

public:
  Derived &SetQuantity(const std::size_t quantity) {
    quantity_ = quantity;

    return *static_cast<Derived *>(this);
  }

  [[nodiscard]] std::size_t quantity() const { return quantity_; }

private:
  ArgumentBuilderWithQuantity() = default;

  std::size_t quantity_ = 1;
};

class ChoiceArgumentBuilder : public ArgumentBuilder<ChoiceArgumentBuilder, ChoiceArgumentBuilder> {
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
        name(), description(), required(), default_value_, choices_);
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
        this->name(), this->description(), this->required(), this->quantity(), min_, max_,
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
  PathArgumentBuilder() = default;

  PathArgumentBuilder &SetDefault(const std::filesystem::path &default_value) {
    default_value_ = std::make_optional<std::vector<std::filesystem::path>>(1, default_value);

    return *this;
  }

  PathArgumentBuilder &SetDefault(const std::vector<std::filesystem::path> &default_value) {
    default_value_ = default_value;

    return *this;
  }

  [[nodiscard]] std::unique_ptr<Argument> Build() {
    return std::make_unique<PathArgument>(
        name(), description(), required(), quantity(), default_value_);
  }

private:
  std::optional<std::vector<std::filesystem::path>> default_value_;
};

} // namespace rigel::argument_parser
