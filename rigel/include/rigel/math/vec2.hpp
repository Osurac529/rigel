#pragma once

#include <cmath>
#include <cstdint>
#include <functional>
#include <istream>
#include <ostream>
#include <utility>
#include <vector>

namespace rigel::math {

template <typename T> class vec3;
template <typename T> class vec4;

// column vector
template <typename T> class vec2 {
public:
  static constexpr std::uint32_t num_components = 2;

  vec2() noexcept : vec2(0, 0) {}

  explicit vec2(const T x, const T y) noexcept : x_(x), y_(y) {}

  explicit vec2(const vec3<T> &xy) noexcept : vec2(xy.x(), xy.y()) {}

  explicit vec2(const vec4<T> &xy) noexcept : vec2(xy.x(), xy.y()) {}

  explicit vec2(const std::vector<T> &data) noexcept : vec2(data[0], data[1]) {}

  [[nodiscard]] const T &operator[](const std::size_t index) const {
    switch (index) {
    case 0:
      return x_;
    case 1:
      return y_;
    default:
      throw std::invalid_argument("invalid index");
    }
  }

  [[nodiscard]] const T &x() const { return x_; }

  [[nodiscard]] const T &r() const { return x_; }

  [[nodiscard]] const T &y() const { return y_; }

  [[nodiscard]] const T &g() const { return y_; }

  [[nodiscard]] const T *data() const { return &x_; }

  [[nodiscard]] T *data() { return &x_; }

  [[nodiscard]] std::size_t size() const { return 2; }

  [[nodiscard]] std::size_t BytesSize() const { return size() * sizeof(T); }

  template <typename U> [[nodiscard]] vec2<U> Cast() const {
    return vec2<U>(static_cast<U>(x_), static_cast<U>(y_));
  }

  [[nodiscard]] T Distance(const vec2 &other) const { return (*this - other).Length(); }

  [[nodiscard]] T LengthSquared() const { return x_ * x_ + y_ * y_; }

  [[nodiscard]] T Length() const { return std::sqrt(LengthSquared()); }

  [[nodiscard]] T Dot(const vec2 &vec) const { return x_ * vec.x_ + y_ * vec.y_; }

  [[nodiscard]] T Cross(const vec2 &rhs) const { return x_ * rhs.y_ - y_ * rhs.x_; }

  [[nodiscard]] vec2 Normalized() const { return *this / Length(); }

  [[nodiscard]] T &operator[](const std::size_t index) {
    return const_cast<T &>(std::as_const(*this)[index]);
  }

  [[nodiscard]] T &x() { return x_; }

  [[nodiscard]] T &r() { return x_; }

  [[nodiscard]] T &y() { return y_; }

  [[nodiscard]] T &g() { return y_; }

  vec2<T> &Set(const T x, const T y) {
    x_ = x;
    y_ = y;

    return *this;
  }

  vec2 &Normalize() {
    const T length = Length();
    x_ /= length;
    y_ /= length;

    return *this;
  }

  [[nodiscard]] bool operator==(const vec2 &other) const noexcept {
    return x_ == other.x_ && y_ == other.y_;
  }

  vec2 operator-() const { return vec2(-x_, -y_); }

  vec2 operator-() { return vec2(-x_, -y_); }

  vec2 &operator++() {
    ++x_;
    ++y_;

    return *this;
  }

  vec2 &operator++(std::int32_t) {
    vec2 copy = *this;

    ++(*this);

    return copy;
  }

  vec2 &operator--() {
    --x_;
    --y_;

    return *this;
  }

  vec2 operator--(std::int32_t) {
    vec2 copy = *this;

    --(*this);

    return copy;
  }

  auto operator<=>(const vec2 &) const = default;

  friend vec2 operator+(const vec2 &lhs, const vec2 &rhs) {
    return vec2(lhs.x_ + rhs.x_, lhs.y_ + rhs.y_);
  }

  friend vec2 operator-(const vec2 &lhs, const vec2 &rhs) {
    return vec2(lhs.x_ - rhs.x_, lhs.y_ - rhs.y_);
  }

  friend vec2 operator*(const vec2 &lhs, const vec2 &rhs) {
    return vec2(lhs.x_ * rhs.x_, lhs.y_ * rhs.y_);
  }

  friend vec2 operator*(const T &lhs, const vec2 &rhs) { return vec2(lhs * rhs.x_, lhs * rhs.y_); }

  friend vec2 operator*(const vec2 &lhs, const T &rhs) { return vec2(lhs.x_ * rhs, lhs.y_ * rhs); }

  friend vec2 operator/(const vec2 &lhs, const vec2 &rhs) {
    return vec2(lhs.x_ / rhs.x_, lhs.y_ / rhs.y_);
  }

  friend vec2 operator/(const vec2 &lhs, const T &rhs) { return vec2(lhs.x_ / rhs, lhs.y_ / rhs); }

  vec2 &operator+=(const vec2 &rhs) {
    x_ += rhs.x_;
    y_ += rhs.y_;

    return *this;
  }

  vec2 &operator+=(const T &rhs) {
    x_ += rhs;
    y_ += rhs;

    return *this;
  }

  vec2 &operator-=(const vec2 &rhs) {
    x_ -= rhs.x_;
    y_ -= rhs.y_;

    return *this;
  }

  vec2 &operator-=(const T &rhs) {
    x_ -= rhs;
    y_ -= rhs;

    return *this;
  }

  vec2 &operator*=(const vec2 &rhs) {
    x_ *= rhs.x_;
    y_ *= rhs.y_;

    return *this;
  }

  vec2 &operator*=(const T &rhs) {
    x_ *= rhs;
    y_ *= rhs;

    return *this;
  }

  vec2 &operator/=(const vec2 &rhs) {
    x_ /= rhs.x_;
    y_ /= rhs.y_;

    return *this;
  }

  vec2 &operator/=(const T &rhs) {
    x_ /= rhs;
    y_ /= rhs;

    return *this;
  }

  friend std::istream &operator>>(std::istream &stream, vec2 &rhs) {
    return stream >> rhs.x_ >> rhs.y_;
  }

  friend std::wistream &operator>>(std::wistream &stream, vec2 &rhs) {
    return stream >> rhs.x_ >> rhs.y_;
  }

  friend std::ostream &operator<<(std::ostream &stream, const vec2 &rhs) {
    return stream << rhs.x_ << " " << rhs.y_;
  }

  friend std::wostream &operator<<(std::wostream &stream, const vec2 &rhs) {
    return stream << rhs.x_ << " " << rhs.y_;
  }

  static const vec2 X_AXIS;
  static const vec2 Y_AXIS;

private:
  T x_;
  T y_;
};

template <typename T> const vec2<T> vec2<T>::X_AXIS(1, 0);
template <typename T> const vec2<T> vec2<T>::Y_AXIS(0, 1);

using vec2f = vec2<float>;
using vec2i = vec2<std::int32_t>;
using vec2u = vec2<std::uint32_t>;
using vec2b = vec2<bool>;

} // namespace rigel::math

namespace std {

template <typename T> struct hash<rigel::math::vec2<T>> {
  [[nodiscard]] std::size_t operator()(const rigel::math::vec2<T> &vec) const noexcept {
    std::size_t hash = 17;

    hash = hash * 31 + hasher_(vec.x());
    hash = hash * 31 + hasher_(vec.y());

    return hash;
  }

  std::hash<T> hasher_;
};

} // namespace std
