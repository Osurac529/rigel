#pragma once

#include <cmath>
#include <cstdint>
#include <functional>
#include <istream>
#include <ostream>
#include <utility>

namespace rigel::math {

template <typename T> class vec2;
template <typename T> class vec3;
template <typename T> class vec4;
template <typename T> class mat4x4;
template <typename T> class mat3x3;

template <typename T> class quaternion {
public:
  explicit quaternion(const T x, const T y, const T z, const T w) noexcept
      : x_(x), y_(y), z_(z), w_(w) {}

  explicit quaternion(const vec3<T> &axis, const T angle_radians) noexcept {
    const T half_angle = angle_radians * T{0.5};
    const T sine = std::sin(half_angle);

    x_ = axis.x() * sine;
    y_ = axis.y() * sine;
    z_ = axis.z() * sine;
    w_ = std::cos(half_angle);
  }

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

  [[nodiscard]] T &operator[](const std::size_t index) {
    return const_cast<T &>(std::as_const(*this)[index]);
  }

  friend std::istream &operator>>(std::istream &stream, quaternion &rhs) {
    return stream >> rhs.x_ >> rhs.y_ >> rhs.z_ >> rhs.w_;
  }

  friend std::wistream &operator>>(std::wistream &stream, quaternion &rhs) {
    return stream >> rhs.x_ >> rhs.y_ >> rhs.z_ >> rhs.w_;
  }

  friend std::ostream &operator<<(std::ostream &stream, const quaternion &rhs) {
    return stream << rhs.x_ << " " << rhs.y_ << " " << rhs.z_ << " " << rhs.w_;
  }

  friend std::wostream &operator<<(std::wostream &stream, const quaternion &rhs) {
    return stream << rhs.x_ << " " << rhs.y_ << " " << rhs.z_ << " " << rhs.w_;
  }

private:
  T x_;
  T y_;
  T z_;
  T w_;
};

using quaternionf = quaternion<float>;

} // namespace rigel::math

namespace std {

template <typename T> struct hash<rigel::math::quaternion<T>> {
  [[nodiscard]] std::size_t
  operator()(const rigel::math::quaternion<T> &quaternion) const noexcept {
    std::size_t hash = 17;

    hash = hash * 31 + hasher_(quaternion.x());
    hash = hash * 31 + hasher_(quaternion.y());
    hash = hash * 31 + hasher_(quaternion.z());
    hash = hash * 31 + hasher_(quaternion.w());

    return hash;
  }

  std::hash<T> hasher_;
};

} // namespace std
