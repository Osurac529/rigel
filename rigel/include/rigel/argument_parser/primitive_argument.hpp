#pragma once

#include <sstream>

#include "rigel/argument_parser/argument.hpp"
#include "rigel/argument_parser/argument_iterator.hpp"
#include "rigel/utilities/string.hpp"

namespace rigel::argument_parser {

template <typename T> class PrimitiveArgument : public Argument {
public:
  explicit PrimitiveArgument(
      std::string name,
      std::string description,
      const bool required,
      const std::size_t quantity,
      const std::optional<T> &min,
      const std::optional<T> &max,
      const std::optional<std::vector<T>> &default_value)
      : Argument(std::move(name), std::move(description), required, quantity), min_(min), max_(max),
        default_value_(default_value) {}

  [[nodiscard]] ArgumentValue Parse(ArgumentIterator &argument_iterator) const override {
    if (1 == quantity()) {
      return Validate(utilities::FromString<float>(argument_iterator.Next()));
    }

    std::vector<float> values(quantity());

    for (std::size_t i = 0; i < quantity(); ++i) {
      values[i] = Validate(utilities::FromString<float>(argument_iterator.Next()));
    }

    return values;
  }

  [[nodiscard]] std::string GetHelp() const override {
    std::ostringstream stream;

    stream << description();

    if (min_ && max_) {
      stream << " Must be within range [" << *min_ << ", " << *max_ << "].";
    } else if (min_) {
      stream << " Must be greater than or equal to" << *min_ << '.';
    } else if (max_) {
      stream << " Must be less than or equal to" << *max_ << '.';
    }

    if (default_value_) {
      stream << " Defaults to:";

      for (const auto value : *default_value_) {
        stream << ' ' << value;
      }
    }

    return stream.str();
  }

  [[nodiscard]] ArgumentValue default_value() const override {
    if (default_value_) {
      if (default_value_->size() > 1) {
        return *default_value_;
      }

      if (1 == default_value_->size()) {
        return default_value_->front();
      }
    }

    return {};
  }

private:
  [[nodiscard]] T Validate(const T value) const {
    if (max_ && value > *max_) {
      throw Exception(
          "Argument must be less than or equal to " + std::to_string(*max_) +
          " value: " + std::to_string(value));
    }

    if (min_ && value < *min_) {
      throw Exception(
          "Argument must be greater than or equal to " + std::to_string(*min_) +
          " value: " + std::to_string(value));
    }

    return value;
  }

  std::optional<T> min_;
  std::optional<T> max_;
  std::optional<std::vector<T>> default_value_;
};

} // namespace rigel::argument_parser
