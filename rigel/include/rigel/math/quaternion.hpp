#pragma once

#include <cmath>
#include <cstdint>
#include <functional>
#include <istream>
#include <ostream>
#include <vector>

namespace rigel::math {

template <typename T> class vec2;
template <typename T> class vec3;
template <typename T> class vec4;
template <typename T> class mat4x4;
template <typename T> class mat3x3;

template <typename T> class quaternion {
public:
  explicit quaternion(const T x, const T y, const T z, const T w) : x_(x), y_(y), z_(z), w_(w) {}

  const T &operator[](const std::size_t index) const { return (&x_)[index]; }

  const T &x() const { return x_; }

  const T &r() const { return x_; }

  const T &y() const { return y_; }

  const T &g() const { return y_; }

  const T &z() const { return z_; }

  const T &b() const { return z_; }

  const T &w() const { return w_; }

  const T &a() const { return w_; }

  const T *data() const { return &x_; }

  T *data() { return &x_; }

  std::size_t size() const { return 4; }

  std::size_t BytesSize() const { return size() * sizeof(T); }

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
  std::size_t operator()(const rigel::math::quaternion<T> &quaternion) const noexcept {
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
