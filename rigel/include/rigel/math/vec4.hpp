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
template <typename T> class vec3;

// column vector
template <typename T> class vec4 {
public:
  static constexpr std::uint32_t num_components = 4;

  vec4() noexcept : vec4(0, 0, 0, 0) {}

  explicit vec4(const T x, const T y, const T z, const T w) noexcept : x_(x), y_(y), z_(z), w_(w) {}

  explicit vec4(const vec2<T> &xy, const vec2<T> &zw) noexcept
      : vec4(xy.x(), xy.y(), zw.x(), zw.y()) {}

  explicit vec4(const vec2<T> &xy, const T z, const T w) noexcept : vec4(xy.x(), xy.y(), z, w) {}

  explicit vec4(const T x, const T y, const vec2<T> &zw) noexcept : vec4(x, y, zw.x(), zw.y()) {}

  explicit vec4(const T x, const vec2<T> &yz, const T w) noexcept : vec4(x, yz.x(), yz.y(), w) {}

  explicit vec4(const vec3<T> &xyz, const T w) noexcept : vec4(xyz.x(), xyz.y(), xyz.z(), w) {}

  explicit vec4(const T x, const vec3<T> &yzw) noexcept : vec4(x, yzw.x(), yzw.y(), yzw.z()) {}

  explicit vec4(const std::vector<T> &data) noexcept : vec4(data[0], data[1], data[2], data[3]) {}

  [[nodiscard]] const T &operator[](const std::size_t index) const {
    switch (index) {
    case 0:
      return x_;
    case 1:
      return y_;
    case 2:
      return z_;
    case 3:
      return w_;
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

  [[nodiscard]] const T &w() const { return w_; }

  [[nodiscard]] const T &a() const { return w_; }

  [[nodiscard]] const T *data() const { return &x_; }

  [[nodiscard]] T *data() { return &x_; }

  [[nodiscard]] std::size_t size() const { return 4; }

  [[nodiscard]] std::size_t BytesSize() const { return size() * sizeof(T); }

  template <typename U> [[nodiscard]] vec4<U> Cast() const {
    return vec4<U>{static_cast<U>(x_), static_cast<U>(y_), static_cast<U>(z_), static_cast<U>(w_)};
  }

  [[nodiscard]] T LengthSquared() const { return x_ * x_ + y_ * y_ + z_ * z_ + w_ * w_; }

  [[nodiscard]] T Length() const { return std::sqrt(LengthSquared()); }

  [[nodiscard]] T Dot(const vec4 &vec) const {
    return x_ * vec.x_ + y_ * vec.y_ + z_ * vec.z_ + w_ * vec.w_;
  }

  [[nodiscard]] vec4 Normalized() const { return *this / Length(); }

  [[nodiscard]] vec3<T> Unhomogeneous() const { return vec3<T>{x_ / w_, y_ / w_, z_ / w_}; }

  [[nodiscard]] T &operator[](const std::size_t index) {
    return const_cast<T &>(std::as_const(*this)[index]);
  }

  [[nodiscard]] T &x() { return x_; }

  [[nodiscard]] T &r() { return x_; }

  [[nodiscard]] T &y() { return y_; }

  [[nodiscard]] T &g() { return y_; }

  [[nodiscard]] T &z() { return z_; }

  [[nodiscard]] T &b() { return z_; }

  [[nodiscard]] T &w() { return w_; }

  [[nodiscard]] T &a() { return w_; }

  vec4<T> &Set(const T x, const T y, const T z, const T w) {
    x_ = x;
    y_ = y;
    z_ = z;
    w_ = w;

    return *this;
  }

  vec4 &Normalize() {
    const T length = Length();
    x_ /= length;
    y_ /= length;
    z_ /= length;
    w_ /= length;

    return *this;
  }

  [[nodiscard]] bool operator==(const vec4 &other) const noexcept {
    return x_ == other.x_ && y_ == other.y_ && z_ == other.z_ && w_ == other.w_;
  }

  vec4 operator-() const { return vec4{-x_, -y_, -z_, -w_}; }

  vec4 operator-() { return vec4{-x_, -y_, -z_, -w_}; }

  vec4 &operator++() {
    ++x_;
    ++y_;
    ++z_;
    ++w_;

    return *this;
  }

  vec4 &operator++(std::int32_t) {
    ++x_;
    ++y_;
    ++z_;
    ++w_;

    return *this;
  }

  vec4 &operator--() {
    --x_;
    --y_;
    --z_;
    --w_;

    return *this;
  }

  vec4 &operator--(std::int32_t) {
    --x_;
    --y_;
    --z_;
    --w_;

    return *this;
  }

  auto operator<=>(const vec4 &) const = default;

  friend vec4 operator+(const vec4 &lhs, const vec4 &rhs) {
    return vec4{lhs.x_ + rhs.x_, lhs.y_ + rhs.y_, lhs.z_ + rhs.z_, lhs.w_ + rhs.w_};
  }

  friend vec4 operator-(const vec4 &lhs, const vec4 &rhs) {
    return vec4{lhs.x_ - rhs.x_, lhs.y_ - rhs.y_, lhs.z_ - rhs.z_, lhs.w_ - rhs.w_};
  }

  friend vec4 operator*(const vec4 &lhs, const vec4 &rhs) {
    return vec4{lhs.x_ * rhs.x_, lhs.y_ * rhs.y_, lhs.z_ * rhs.z_, lhs.w_ * rhs.w_};
  }

  friend vec4 operator*(const T &lhs, const vec4 &rhs) {
    return vec4{lhs * rhs.x_, lhs * rhs.y_, lhs * rhs.z_, lhs * rhs.w_};
  }

  friend vec4 operator*(const vec4 &lhs, const T &rhs) {
    return vec4{lhs.x_ * rhs, lhs.y_ * rhs, lhs.z_ * rhs, lhs.w_ * rhs};
  }

  friend vec4 operator/(const vec4 &lhs, const vec4 &rhs) {
    return vec4{lhs.x_ / rhs.x_, lhs.y_ / rhs.y_, lhs.z_ / rhs.z_, lhs.w_ / rhs.w_};
  }

  friend vec4 operator/(const vec4 &lhs, const T &rhs) {
    return vec4{lhs.x_ / rhs, lhs.y_ / rhs, lhs.z_ / rhs, lhs.w_ / rhs};
  }

  vec4 &operator+=(const vec4 &rhs) {
    x_ += rhs.x_;
    y_ += rhs.y_;
    z_ += rhs.z_;
    w_ += rhs.w_;

    return *this;
  }

  vec4 &operator+=(const T &rhs) {
    x_ += rhs;
    y_ += rhs;
    z_ += rhs;
    w_ += rhs;

    return *this;
  }

  vec4 &operator-=(const vec4 &rhs) {
    x_ -= rhs.x_;
    y_ -= rhs.y_;
    z_ -= rhs.z_;
    w_ -= rhs.w_;

    return *this;
  }

  vec4 &operator-=(const T &rhs) {
    x_ -= rhs;
    y_ -= rhs;
    z_ -= rhs;
    w_ -= rhs;

    return *this;
  }

  vec4 &operator*=(const vec4 &rhs) {
    x_ *= rhs.x_;
    y_ *= rhs.y_;
    z_ *= rhs.z_;
    w_ *= rhs.w_;

    return *this;
  }

  vec4 &operator*=(const T &rhs) {
    x_ *= rhs;
    y_ *= rhs;
    z_ += rhs;
    w_ += rhs;

    return *this;
  }

  vec4 &operator/=(const vec4 &rhs) {
    x_ /= rhs.x_;
    y_ /= rhs.y_;
    z_ /= rhs.z_;
    w_ /= rhs.w_;

    return *this;
  }

  vec4 &operator/=(const T &rhs) {
    x_ /= rhs;
    y_ /= rhs;
    z_ /= rhs;
    w_ /= rhs;

    return *this;
  }

  friend std::istream &operator>>(std::istream &stream, vec4 &rhs) {
    return stream >> rhs.x_ >> rhs.y_ >> rhs.z_ >> rhs.w_;
  }

  friend std::wistream &operator>>(std::wistream &stream, vec4 &rhs) {
    return stream >> rhs.x_ >> rhs.y_ >> rhs.z_ >> rhs.w_;
  }

  friend std::ostream &operator<<(std::ostream &stream, const vec4 &rhs) {
    return stream << rhs.x_ << " " << rhs.y_ << " " << rhs.z_ << " " << rhs.w_;
  }

  friend std::wostream &operator<<(std::wostream &stream, const vec4 &rhs) {
    return stream << rhs.x_ << " " << rhs.y_ << " " << rhs.z_ << " " << rhs.w_;
  }

private:
  T x_;
  T y_;
  T z_;
  T w_;
};

using vec4f = vec4<float>;
using vec4i = vec4<std::int32_t>;
using vec4u = vec4<std::uint32_t>;
using vec4b = vec4<bool>;

} // namespace rigel::math

namespace std {

template <typename T> struct hash<rigel::math::vec4<T>> {
  [[nodiscard]] std::size_t operator()(const rigel::math::vec4<T> &vec) const noexcept {
    std::size_t hash = 17;

    hash = hash * 31 + hasher_(vec.x());
    hash = hash * 31 + hasher_(vec.y());
    hash = hash * 31 + hasher_(vec.z());
    hash = hash * 31 + hasher_(vec.w());

    return hash;
  }

  std::hash<T> hasher_;
};

} // namespace std
