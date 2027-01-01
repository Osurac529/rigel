#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <ostream>
#include <sstream>

#include "rigel/math/tags.hpp"

namespace rigel::math {

template <typename T> class vec2;
template <typename T> class vec3;
template <typename T> class vec4;
template <typename T> class mat3x3;
template <typename T> class quaternion;

// column major matrix
template <typename T> class mat4x4 {
public:
  mat4x4() noexcept { Identity(); }

  explicit mat4x4(const std::array<T, 16> &matrix) noexcept : matrix_(matrix) {}

  explicit mat4x4(
      const vec4<T> &column0,
      const vec4<T> &column1,
      const vec4<T> &column2,
      const vec4<T> &column3) noexcept {
    std::memcpy(matrix_.data() + 0, column0.data(), column0.BytesSize());
    std::memcpy(matrix_.data() + 4, column1.data(), column1.BytesSize());
    std::memcpy(matrix_.data() + 8, column2.data(), column2.BytesSize());
    std::memcpy(matrix_.data() + 12, column3.data(), column3.BytesSize());
  }

  // clang-format off
  explicit mat4x4(const T m00, const T m01, const T m02, const T m03,   // column 0
                  const T m10, const T m11, const T m12, const T m13,   // column 1
                  const T m20, const T m21, const T m22, const T m23,   // column 2
                  const T m30, const T m31, const T m32, const T m33) noexcept: // column 3
        matrix_{m00, m01, m02, m03,
                m10, m11, m12, m13,
                m20, m21, m22, m23,
                m30, m31, m32, m33}
    {}
  // clang-format on

  explicit mat4x4(const mat3x3<T> &matrix) noexcept
      : mat4x4(
            vec4<T>(matrix.column(0), 0),
            vec4<T>(matrix.column(1), 0),
            vec4<T>(matrix.column(2), 0),
            vec4<T>(0, 0, 0, 1)) {}

  explicit mat4x4(const quaternion<T> &quaternion) noexcept : mat4x4(mat3x3<T>{quaternion}) {}

  explicit mat4x4(
      const T vertical_field_of_view_radians,
      const T aspect_ratio,
      const T near_z,
      const T far_z) noexcept {
    const auto one_over_tanget = T(1) / std::tan(vertical_field_of_view_radians / T(2));
    const auto z_scale = far_z / (far_z - near_z);

    // clang-format off
    matrix_ = {
        one_over_tanget / aspect_ratio, 0,               0,                 0,
        0,                              one_over_tanget, 0,                 0,
        0,                              0,               z_scale,           1,
        0,                              0,               -near_z * z_scale, 0
    };
    // clang-format on
  }

  //
  // @param eye Position of the camera in world space.
  // @param target Position of the target, what the eye is looking at.
  // @param up Up direction normalized.
  //
  explicit mat4x4(
      const vec3<T> &eye,
      const vec3<T> &target,
      const vec3<T> &up = {0, 1, 0}) noexcept {
    const auto zaxis = (target - eye).Normalized();
    const auto xaxis = up.Cross(zaxis).Normalized();
    const auto yaxis = zaxis.Cross(xaxis);

    matrix_ = {
        xaxis.x(), yaxis.x(), zaxis.x(), 0, xaxis.y(),       yaxis.y(),       zaxis.y(),       0,
        xaxis.z(), yaxis.z(), zaxis.z(), 0, -xaxis.Dot(eye), -yaxis.Dot(eye), -zaxis.Dot(eye), 1};
  }

  explicit mat4x4([[maybe_unused]] const MakeXRotationT ignored, const T angle) noexcept
      : // clang-format off
    matrix_{1, 0,                0,               0, // column 0
            0, std::cos(angle),  std::sin(angle), 0, // column 1
            0, -std::sin(angle), std::cos(angle), 0, // column 2
            0, 0,                0,               1} // column 3
  // clang-format on
  {}

  explicit mat4x4([[maybe_unused]] const MakeYRotationT ignored, const T angle) noexcept
      : // clang-format off
    matrix_{std::cos(angle), 0, -std::sin(angle), 0, // column 0
            0,               1, 0,                0, // column 1
            std::sin(angle), 0, std::cos(angle),  0, // column 2
            0,               0, 0,                1} // column 3
  // clang-format on
  {}

  explicit mat4x4([[maybe_unused]] const MakeZRotationT ignored, const T angle) noexcept
      : // clang-format off
    matrix_{std::cos(angle),  std::sin(angle), 0, 0, // column 0
            -std::sin(angle), std::cos(angle), 0, 0, // column 1
            0,                0,               1, 0, // column 2
            0,                0,               0, 1} // column 3
  // clang-format on
  {}

  explicit mat4x4(const vec4<T> &translation) noexcept
      : mat4x4(vec4<T>(1, 0, 0, 0), vec4<T>(0, 1, 0, 0), vec4<T>(0, 0, 1, 0), translation) {}

  explicit mat4x4(const vec3<T> &scale) noexcept {
    matrix_.fill(0);
    matrix_[0] = scale.x();
    matrix_[5] = scale.y();
    matrix_[10] = scale.z();
    matrix_[15] = T(1);
  }

  [[nodiscard]] const T *data() const { return matrix_.data(); }

  [[nodiscard]] T *data() { return matrix_.data(); }

  [[nodiscard]] std::size_t size() const { return matrix_.size(); }

  [[nodiscard]] std::size_t BytesSize() const { return size() * sizeof(T); }

  template <typename U> [[nodiscard]] mat4x4<U> Cast() const {
    // clang-format off
    return mat4x4<U>(
        static_cast<U>(matrix_[0]),  static_cast<U>(matrix_[1]),  static_cast<U>(matrix_[2]),  static_cast<U>(matrix_[3]),
        static_cast<U>(matrix_[4]),  static_cast<U>(matrix_[5]),  static_cast<U>(matrix_[6]),  static_cast<U>(matrix_[7]),
        static_cast<U>(matrix_[8]),  static_cast<U>(matrix_[9]),  static_cast<U>(matrix_[10]), static_cast<U>(matrix_[11]),
        static_cast<U>(matrix_[12]), static_cast<U>(matrix_[13]), static_cast<U>(matrix_[14]), static_cast<U>(matrix_[15]));
    // clang-format on
  }

  [[nodiscard]] mat4x4 Transposed() const {
    // clang-format off
    return mat4x4(matrix_[0], matrix_[4], matrix_[8],  matrix_[12],
                  matrix_[1], matrix_[5], matrix_[9],  matrix_[13],
                  matrix_[2], matrix_[6], matrix_[10], matrix_[14],
                  matrix_[3], matrix_[7], matrix_[11], matrix_[15]);
    // clang-format on
  }

  mat4x4 &Transpose() {
    std::swap(matrix_[4], matrix_[1]);
    std::swap(matrix_[2], matrix_[8]);
    std::swap(matrix_[6], matrix_[9]);
    std::swap(matrix_[3], matrix_[12]);
    std::swap(matrix_[7], matrix_[13]);
    std::swap(matrix_[11], matrix_[14]);

    return *this;
  }

  [[nodiscard]] static const mat4x4 &GetSimilarityMatrix() {
    // clang-format off
    static const mat4x4 SIMILARITY_MATRIX(1, 0,  0, 0, 
                                          0, 1,  0, 0,
                                          0, 0, -1, 0,
                                          0, 0,  0, 1);
    // clang-format on

    return SIMILARITY_MATRIX;
  }

  [[nodiscard]] mat4x4 HandednessChanged() const {
    return GetSimilarityMatrix() * *this * GetSimilarityMatrix();
  }

  mat4x4 &HandednessChange() {
    *this = GetSimilarityMatrix() * *this * GetSimilarityMatrix();

    return *this;
  }

  [[nodiscard]] const T *operator[](const std::size_t column_index) const {
    return &matrix_[4ULL * column_index];
  }

  [[nodiscard]] vec4<T> row(const std::size_t row_index) const {
    return vec3<T>(
        matrix_[row_index], matrix_[row_index + 4], matrix_[row_index + 8],
        matrix_[row_index + 12]);
  }

  [[nodiscard]] vec4<T> column(const std::size_t column_index) const {
    return vec4<T>(
        matrix_.at(4ULL * column_index), matrix_.at(4ULL * column_index + 1),
        matrix_.at(4ULL * column_index + 2), matrix_.at(4ULL * column_index + 3));
  }

  void SetColumn(const std::size_t column_index, const vec4<T> &column) {
    std::memcpy(matrix_.data() + column_index * 4ULL, column.data(), column.BytesSize());
  }

  mat4x4 &Identity() {
    matrix_.fill(0);
    matrix_[0] = matrix_[5] = matrix_[10] = matrix_[15] = T(1);

    return *this;
  }

  friend mat4x4 operator*(const mat4x4 &lhs, const mat4x4 &rhs) {
    // clang-format off
    return mat4x4(lhs.matrix_[0] * rhs.matrix_[0] + lhs.matrix_[4] * rhs.matrix_[1] +  lhs.matrix_[8] * rhs.matrix_[2] + lhs.matrix_[12] * rhs.matrix_[3],
                  lhs.matrix_[1] * rhs.matrix_[0] + lhs.matrix_[5] * rhs.matrix_[1] +  lhs.matrix_[9] * rhs.matrix_[2] + lhs.matrix_[13] * rhs.matrix_[3],
                  lhs.matrix_[2] * rhs.matrix_[0] + lhs.matrix_[6] * rhs.matrix_[1] + lhs.matrix_[10] * rhs.matrix_[2] + lhs.matrix_[14] * rhs.matrix_[3],
                  lhs.matrix_[3] * rhs.matrix_[0] + lhs.matrix_[7] * rhs.matrix_[1] + lhs.matrix_[11] * rhs.matrix_[2] + lhs.matrix_[15] * rhs.matrix_[3],
     
                  lhs.matrix_[0] * rhs.matrix_[4] + lhs.matrix_[4] * rhs.matrix_[5] +  lhs.matrix_[8] * rhs.matrix_[6] + lhs.matrix_[12] * rhs.matrix_[7],
                  lhs.matrix_[1] * rhs.matrix_[4] + lhs.matrix_[5] * rhs.matrix_[5] +  lhs.matrix_[9] * rhs.matrix_[6] + lhs.matrix_[13] * rhs.matrix_[7],
                  lhs.matrix_[2] * rhs.matrix_[4] + lhs.matrix_[6] * rhs.matrix_[5] + lhs.matrix_[10] * rhs.matrix_[6] + lhs.matrix_[14] * rhs.matrix_[7],
                  lhs.matrix_[3] * rhs.matrix_[4] + lhs.matrix_[7] * rhs.matrix_[5] + lhs.matrix_[11] * rhs.matrix_[6] + lhs.matrix_[15] * rhs.matrix_[7],

                  lhs.matrix_[0] * rhs.matrix_[8] + lhs.matrix_[4] * rhs.matrix_[9] +  lhs.matrix_[8] * rhs.matrix_[10] + lhs.matrix_[12] * rhs.matrix_[11],
                  lhs.matrix_[1] * rhs.matrix_[8] + lhs.matrix_[5] * rhs.matrix_[9] +  lhs.matrix_[9] * rhs.matrix_[10] + lhs.matrix_[13] * rhs.matrix_[11],
                  lhs.matrix_[2] * rhs.matrix_[8] + lhs.matrix_[6] * rhs.matrix_[9] + lhs.matrix_[10] * rhs.matrix_[10] + lhs.matrix_[14] * rhs.matrix_[11],
                  lhs.matrix_[3] * rhs.matrix_[8] + lhs.matrix_[7] * rhs.matrix_[9] + lhs.matrix_[11] * rhs.matrix_[10] + lhs.matrix_[15] * rhs.matrix_[11],

                  lhs.matrix_[0] * rhs.matrix_[12] + lhs.matrix_[4] * rhs.matrix_[13] +  lhs.matrix_[8] * rhs.matrix_[14] + lhs.matrix_[12] * rhs.matrix_[15],
                  lhs.matrix_[1] * rhs.matrix_[12] + lhs.matrix_[5] * rhs.matrix_[13] +  lhs.matrix_[9] * rhs.matrix_[14] + lhs.matrix_[13] * rhs.matrix_[15],
                  lhs.matrix_[2] * rhs.matrix_[12] + lhs.matrix_[6] * rhs.matrix_[13] + lhs.matrix_[10] * rhs.matrix_[14] + lhs.matrix_[14] * rhs.matrix_[15],
                  lhs.matrix_[3] * rhs.matrix_[12] + lhs.matrix_[7] * rhs.matrix_[13] + lhs.matrix_[11] * rhs.matrix_[14] + lhs.matrix_[15] * rhs.matrix_[15]);
    // clang-format on
  }

  friend vec4<T> operator*(const mat4x4 &lhs, const vec4<T> &vector) {
    return vec4<T>{
        lhs.matrix_[0] * vector.x() + lhs.matrix_[4] * vector.y() + lhs.matrix_[8] * vector.z() +
            lhs.matrix_[12] * vector.w(),
        lhs.matrix_[1] * vector.x() + lhs.matrix_[5] * vector.y() + lhs.matrix_[9] * vector.z() +
            lhs.matrix_[13] * vector.w(),
        lhs.matrix_[2] * vector.x() + lhs.matrix_[6] * vector.y() + lhs.matrix_[10] * vector.z() +
            lhs.matrix_[14] * vector.w(),
        lhs.matrix_[3] * vector.x() + lhs.matrix_[7] * vector.y() + lhs.matrix_[11] * vector.z() +
            lhs.matrix_[15] * vector.w(),
    };
  }

  friend std::ostream &operator<<(std::ostream &stream, const mat4x4 &rhs) {
    std::streamsize width = 0;
    constexpr std::streamsize precision = 4;

    for (const auto value : rhs.matrix_) {
      std::ostringstream os;
      os << std::setprecision(precision) << std::fixed << value;
      width = std::max(width, os.str().length());
    }

    // clang-format off
    return stream << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[0] << ' ' 
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[4] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[8] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[12] << '\n'
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[1] << ' ' 
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[5] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[9] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[13] << '\n'
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[2] << ' ' 
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[6] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[10] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[14] << '\n'
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[3] << ' ' 
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[7] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[11] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[15];
    // clang-format on
  }

private:
  std::array<T, 16> matrix_;
};

using mat4x4f = mat4x4<float>;

} // namespace rigel::math
