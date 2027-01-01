#pragma once

#include <algorithm>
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

  template <typename U> [[nodiscard]] quaternion<U> Cast() const {
    return quaternion<U>{
        static_cast<U>(x_), static_cast<U>(y_), static_cast<U>(z_), static_cast<U>(w_)};
  }

  [[nodiscard]] T LengthSquared() const { return x_ * x_ + y_ * y_ + z_ * z_ + w_ * w_; }

  [[nodiscard]] T Length() const { return std::sqrt(LengthSquared()); }

  [[nodiscard]] T Dot(const quaternion &other) const {
    return x_ * other.x_ + y_ * other.y_ + z_ * other.z_ + w_ * other.w_;
  }

  [[nodiscard]] quaternion Normalized() const {
    const T length = Length();
    return quaternion{x_ / length, y_ / length, z_ / length, w_ / length};
  }

  quaternion &Set(const T x, const T y, const T z, const T w) {
    x_ = x;
    y_ = y;
    z_ = z;
    w_ = w;

    return *this;
  }

  quaternion &Normalize() {
    const T length = Length();
    x_ /= length;
    y_ /= length;
    z_ /= length;
    w_ /= length;

    return *this;
  }

  [[nodiscard]] bool operator==(const quaternion &other) const noexcept {
    return x_ == other.x_ && y_ == other.y_ && z_ == other.z_ && w_ == other.w_;
  }

  [[nodiscard]] quaternion Slerp(quaternion other, const T alpha) const {
    T dot = Dot(other);

    // take the shortest path
    if (dot < 0) {
      other = -other;
      dot = -dot;
    }

    // when similar interpolate between
    if (dot > 0.9995) {
      return (*this + alpha * (other - *this)).Normalized();
    }

    // protect from transcendtal errors
    dot = std::clamp(dot, T{0}, T{1});

    const T theta_0 = std::acos(dot);
    const T theta = alpha * theta_0;
    const T sin_theta = std::sin(theta);
    const T sin_theta_0 = std::sin(theta_0);

    const T scale = std::cos(theta) - dot * sin_theta / sin_theta_0;
    const T scale_other = sin_theta / sin_theta_0;

    return scale * *this + scale_other * other;
  }

  quaternion operator-() const { return quaternion{-x_, -y_, -z_, -w_}; }

  quaternion operator-() { return quaternion{-x_, -y_, -z_, -w_}; }

  friend quaternion operator+(const quaternion &lhs, const quaternion &rhs) {
    return quaternion{lhs.x_ + rhs.x_, lhs.y_ + rhs.y_, lhs.z_ + rhs.z_, lhs.w_ + rhs.w_};
  }

  friend quaternion operator-(const quaternion &lhs, const quaternion &rhs) {
    return quaternion{lhs.x_ - rhs.x_, lhs.y_ - rhs.y_, lhs.z_ - rhs.z_, lhs.w_ - rhs.w_};
  }

  friend quaternion operator*(const quaternion &lhs, const quaternion &rhs) {
    // https://www.mathworks.com/help/aeroblks/quaternionmultiplication.html
    return quaternion{
        rhs.w_ * lhs.x_ + rhs.x_ * lhs.w_ - rhs.y_ * lhs.z_ + rhs.z_ * lhs.y_,
        rhs.w_ * lhs.y_ + rhs.x_ * lhs.z_ + rhs.y_ * lhs.w_ - rhs.z_ * lhs.x_,
        rhs.w_ * lhs.z_ - rhs.x_ * lhs.y_ + rhs.y_ * lhs.x_ + rhs.z_ * lhs.w_,
        rhs.w_ * lhs.w_ - rhs.x_ * lhs.x_ - rhs.y_ * lhs.y_ - rhs.z_ * lhs.z_};
  }

  friend quaternion operator*(const T &lhs, const quaternion &rhs) {
    return quaternion{lhs * rhs.x_, lhs * rhs.y_, lhs * rhs.z_, lhs * rhs.w_};
  }

  friend quaternion operator*(const quaternion &lhs, const T &rhs) {
    return quaternion{lhs.x_ * rhs, lhs.y_ * rhs, lhs.z_ * rhs, lhs.w_ * rhs};
  }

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
