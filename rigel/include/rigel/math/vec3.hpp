#pragma once

#include <cmath>
#include <cstdint>
#include <functional>
#include <istream>
#include <ostream>
#include <utility>
#include <vector>

namespace rigel::math {

template <typename T> class vec2;
template <typename T> class vec4;

// column vector
template <typename T> class vec3 {
public:
  static constexpr std::uint32_t num_components = 3;

  vec3() noexcept : vec3(0, 0, 0) {}

  explicit vec3(const T x, const T y, const T z) noexcept : x_(x), y_(y), z_(z) {}

  explicit vec3(const vec2<T> &xy, const T z) noexcept : vec3(xy.x(), xy.y(), z) {}

  explicit vec3(const T x, const vec2<T> &yz) noexcept : vec3(x, yz.x(), yz.y()) {}

  explicit vec3(const vec4<T> &xyz) noexcept : vec3(xyz.x(), xyz.y(), xyz.z()) {}

  explicit vec3(const std::vector<T> &data) noexcept : vec3(data[0], data[1], data[2]) {}

  [[nodiscard]] const T &operator[](const std::size_t index) const {
    switch (index) {
    case 0:
      return x_;
    case 1:
      return y_;
    case 2:
      return z_;
    default:
      throw std::invalid_argument("invalid index");
    }
  }

  [[nodiscard]] const T &x() const { return x_; }

  [[nodiscard]] const T &r() const { return x_; }

  [[nodiscard]] const T &y() const { return y_; }

  [[nodiscard]] const T &g() const { return y_; }

  [[nodiscard]] const T &z() const { return z_; }

  [[nodiscard]] const T &b() const { return z_; }

  [[nodiscard]] const T *data() const { return &x_; }

  [[nodiscard]] T *data() { return &x_; }

  [[nodiscard]] std::size_t size() const { return 3; }

  [[nodiscard]] std::size_t BytesSize() const { return size() * sizeof(T); }

  template <typename U> [[nodiscard]] vec3<U> Cast() const {
    return vec3<U>(static_cast<U>(x_), static_cast<U>(y_), static_cast<U>(z_));
  }

  [[nodiscard]] T Distance(const vec3 &other) const { return (*this - other).Length(); }

  [[nodiscard]] T LengthSquared() const { return x_ * x_ + y_ * y_ + z_ * z_; }

  [[nodiscard]] T Length() const { return std::sqrt(LengthSquared()); }

  [[nodiscard]] T Dot(const vec3 &vec) const { return x_ * vec.x_ + y_ * vec.y_ + z_ * vec.z_; }

  [[nodiscard]] vec3 Cross(const vec3 &rhs) const {
    return vec3(y_ * rhs.z_ - z_ * rhs.y_, z_ * rhs.x_ - x_ * rhs.z_, x_ * rhs.z_ - y_ * rhs.x_);
  }

  [[nodiscard]] vec3 Normalized() const { return *this / Length(); }

  [[nodiscard]] vec4<T> Homogeneous() const { return vec4<T>{x_, y_, z_, 1}; }

  [[nodiscard]] T &operator[](const std::size_t index) {
    return const_cast<T &>(std::as_const(*this)[index]);
  }

  [[nodiscard]] T &x() { return x_; }

  [[nodiscard]] T &r() { return x_; }

  [[nodiscard]] T &y() { return y_; }

  [[nodiscard]] T &g() { return y_; }

  [[nodiscard]] T &z() { return z_; }

  [[nodiscard]] T &b() { return z_; }

  vec3<T> &Set(const T x, const T y, const T z) {
    x_ = x;
    y_ = y;
    z_ = z;

    return *this;
  }

  vec3 &Normalize() {
    const T length = Length();
    x_ /= length;
    y_ /= length;
    z_ /= length;

    return *this;
  }

  [[nodiscard]] bool operator==(const vec3 &other) const noexcept {
    return x_ == other.x_ && y_ == other.y_ && z_ == other.z_;
  }

  vec3 operator-() const { return vec3(-x_, -y_, -z_); }

  vec3 operator-() { return vec3(-x_, -y_, -z_); }

  vec3 &operator++() {
    ++x_;
    ++y_;
    ++z_;

    return *this;
  }

  vec3 operator++(std::int32_t) {
    vec3 copy = *this;

    ++(*this);

    return copy;
  }

  vec3 &operator--() {
    --x_;
    --y_;
    --z_;

    return *this;
  }

  vec3 operator--(std::int32_t) {
    vec3 copy = *this;

    --(*this);

    return copy;
  }

  auto operator<=>(const vec3 &) const = default;

  friend vec3 operator+(const vec3 &lhs, const vec3 &rhs) {
    return vec3(lhs.x_ + rhs.x_, lhs.y_ + rhs.y_, lhs.z_ + rhs.z_);
  }

  friend vec3 operator-(const vec3 &lhs, const vec3 &rhs) {
    return vec3(lhs.x_ - rhs.x_, lhs.y_ - rhs.y_, lhs.z_ - rhs.z_);
  }

  friend vec3 operator*(const vec3 &lhs, const vec3 &rhs) {
    return vec3(lhs.x_ * rhs.x_, lhs.y_ * rhs.y_, lhs.z_ * rhs.z_);
  }

  friend vec3 operator*(const T &lhs, const vec3 &rhs) {
    return vec3(lhs * rhs.x_, lhs * rhs.y_, lhs * rhs.z_);
  }

  friend vec3 operator*(const vec3 &lhs, const T &rhs) {
    return vec3(lhs.x_ * rhs, lhs.y_ * rhs, lhs.z_ * rhs);
  }

  friend vec3 operator/(const vec3 &lhs, const vec3 &rhs) {
    return vec3(lhs.x_ / rhs.x_, lhs.y_ / rhs.y_, lhs.z_ / rhs.z_);
  }

  friend vec3 operator/(const vec3 &lhs, const T &rhs) {
    return vec3(lhs.x_ / rhs, lhs.y_ / rhs, lhs.z_ / rhs);
  }

  vec3 &operator+=(const vec3 &rhs) {
    x_ += rhs.x_;
    y_ += rhs.y_;
    z_ += rhs.z_;

    return *this;
  }

  vec3 &operator+=(const T &rhs) {
    x_ += rhs;
    y_ += rhs;
    z_ += rhs;

    return *this;
  }

  vec3 &operator-=(const vec3 &rhs) {
    x_ -= rhs.x_;
    y_ -= rhs.y_;
    z_ -= rhs.z_;

    return *this;
  }

  vec3 &operator-=(const T &rhs) {
    x_ -= rhs;
    y_ -= rhs;
    z_ -= rhs;

    return *this;
  }

  vec3 &operator*=(const vec3 &rhs) {
    x_ *= rhs.x_;
    y_ *= rhs.y_;
    z_ *= rhs.z_;

    return *this;
  }

  vec3 &operator*=(const T &rhs) {
    x_ *= rhs;
    y_ *= rhs;
    z_ *= rhs;

    return *this;
  }

  vec3 &operator/=(const vec3 &rhs) {
    x_ /= rhs.x_;
    y_ /= rhs.y_;
    z_ /= rhs.z_;

    return *this;
  }

  vec3 &operator/=(const T &rhs) {
    x_ /= rhs;
    y_ /= rhs;
    z_ /= rhs;

    return *this;
  }

  friend std::istream &operator>>(std::istream &stream, vec3 &rhs) {
    return stream >> rhs.x_ >> rhs.y_ >> rhs.z_;
  }

  friend std::wistream &operator>>(std::wistream &stream, vec3 &rhs) {
    return stream >> rhs.x_ >> rhs.y_ >> rhs.z_;
  }

  friend std::ostream &operator<<(std::ostream &stream, const vec3 &rhs) {
    return stream << rhs.x_ << " " << rhs.y_ << " " << rhs.z_;
  }

  friend std::wostream &operator<<(std::wostream &stream, const vec3 &rhs) {
    return stream << rhs.x_ << " " << rhs.y_ << " " << rhs.z_;
  }

  static const vec3 X_AXIS;
  static const vec3 Y_AXIS;
  static const vec3 Z_AXIS;

private:
  T x_;
  T y_;
  T z_;
};

template <typename T> const vec3<T> vec3<T>::X_AXIS(1, 0, 0);
template <typename T> const vec3<T> vec3<T>::Y_AXIS(0, 1, 0);
template <typename T> const vec3<T> vec3<T>::Z_AXIS(0, 0, 1);

using vec3f = vec3<float>;
using vec3i = vec3<std::int32_t>;
using vec3u = vec3<std::uint32_t>;
using vec3b = vec3<bool>;

} // namespace rigel::math

namespace std {

template <typename T> struct hash<rigel::math::vec3<T>> {
  [[nodiscard]] std::size_t operator()(const rigel::math::vec3<T> &vec) const noexcept {
    std::size_t hash = 17;

    hash = hash * 31 + hasher_(vec.x());
    hash = hash * 31 + hasher_(vec.y());
    hash = hash * 31 + hasher_(vec.z());

    return hash;
  }

  std::hash<T> hasher_;
};

} // namespace std
