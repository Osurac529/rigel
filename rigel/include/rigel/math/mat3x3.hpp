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
template <typename T> class mat4x4;
template <typename T> class quaternion;

// column major matrix
template <typename T> class mat3x3 {
public:
  mat3x3() noexcept { Identity(); }

  explicit mat3x3(const std::array<T, 9> &matrix) noexcept : matrix_(matrix) {}

  explicit mat3x3(const vec3<T> &column0, const vec3<T> &column1, const vec3<T> &column2) noexcept {
    std::memcpy(matrix_.data(), column0.data(), column0.BytesSize());
    std::memcpy(matrix_.data() + 3, column1.data(), column1.BytesSize());
    std::memcpy(matrix_.data() + 6, column2.data(), column2.BytesSize());
  }

  // clang-format off
  explicit mat3x3(const T m00, const T m01, const T m02,            // column 0
                  const T m10, const T m11, const T m12,            // column 1
                  const T m20, const T m21, const T m22) noexcept : // column 2
          matrix_{m00, m01, m02, 
                  m10, m11, m12,
                  m20, m21, m22}
    {}
  // clang-format on    

  explicit mat3x3(const mat4x4<T> &matrix) noexcept
      : mat3x3(vec3(matrix.column(0)), vec3(matrix.column(1)), vec3(matrix.column(2))) {}

  explicit mat3x3(const quaternion<T> &quaternion) noexcept{
    const T x_sq = quaternion.x() * quaternion.x();
    const T y_sq = quaternion.y() * quaternion.y();
    const T z_sq = quaternion.z() * quaternion.z();

    matrix_[0] = 1 - 2 * (y_sq + z_sq);
    matrix_[1] = 2 * (quaternion.x() * quaternion.y() + quaternion.w() * quaternion.z());
    matrix_[2] = 2 * (quaternion.x() * quaternion.z() - quaternion.w() * quaternion.y());

    matrix_[3] = 2 * (quaternion.x() * quaternion.y() - quaternion.w() * quaternion.z());
    matrix_[4] = 1 - 2 * (x_sq + z_sq);
    matrix_[5] = 2 * (quaternion.y() * quaternion.z() + quaternion.w() * quaternion.x());

    matrix_[6] = 2 * (quaternion.x() * quaternion.z() + quaternion.w() * quaternion.y());
    matrix_[7] = 2 * (quaternion.y() * quaternion.z() - quaternion.w() * quaternion.x());
    matrix_[8] = 1 - 2 * (x_sq + y_sq);
  }

  explicit mat3x3([[maybe_unused]] const MakeXRotationT ignored, const T angle_radians) noexcept
      : // clang-format off
    matrix_{1, 0,                        0,                       // column 0
            0, std::cos(angle_radians),  std::sin(angle_radians), // column 1
            0, -std::sin(angle_radians), std::cos(angle_radians)} // column 2
  // clang-format on
  {}

  explicit mat3x3([[maybe_unused]] const MakeYRotationT ignored, const T angle_radians) noexcept
      : // clang-format off
    matrix_{std::cos(angle_radians), 0, -std::sin(angle_radians), // column 0
            0,                       1, 0,                        // column 1
            std::sin(angle_radians), 0, std::cos(angle_radians)}  // column 2
  // clang-format on
  {}

  explicit mat3x3([[maybe_unused]] const MakeZRotationT ignored, const T angle_radians) noexcept
      : // clang-format off
    matrix_{std::cos(angle_radians),  std::sin(angle_radians), 0, // column 0
            -std::sin(angle_radians), std::cos(angle_radians), 0, // column 1
            0,                        0,                       1} // column 2
  // clang-format on
  {}

  explicit mat3x3(const vec3<T> &scale) noexcept {
    matrix_.fill(0);
    matrix_[0] = scale.x();
    matrix_[4] = scale.y();
    matrix_[8] = scale.z();
  }

  [[nodiscard]] const T *data() const { return matrix_.data(); }

  [[nodiscard]] T *data() { return matrix_.data(); }

  [[nodiscard]] std::size_t size() const { return matrix_.size(); }

  [[nodiscard]] std::size_t BytesSize() const { return size() * sizeof(T); }

  template <typename U> [[nodiscard]] mat3x3<U> Cast() const {
    // clang-format off
    return mat3x3<U>(
        static_cast<U>(matrix_[0]),  static_cast<U>(matrix_[1]),  static_cast<U>(matrix_[2]),  
        static_cast<U>(matrix_[3]),  static_cast<U>(matrix_[4]),  static_cast<U>(matrix_[5]),  
        static_cast<U>(matrix_[6]),  static_cast<U>(matrix_[7]),  static_cast<U>(matrix_[8]));
    // clang-format on
  }

  [[nodiscard]] mat3x3 Transposed() const {
    // clang-format off
    return mat3x3(matrix_[0], matrix_[1], matrix_[2], 
                  matrix_[3], matrix_[4], matrix_[5], 
                  matrix_[6], matrix_[7], matrix_[8]);
    // clang-format on
  }

  mat3x3 &Transpose() {
    std::swap(matrix_[3], matrix_[1]);
    std::swap(matrix_[2], matrix_[6]);
    std::swap(matrix_[5], matrix_[7]);

    return *this;
  }

  [[nodiscard]] static const mat3x3 &GetSimilarityMatrix() {
    // clang-format off
    static const mat3x3 SIMILARITY_MATRIX(1, 0,  0,
                                          0, 1,  0,
                                          0, 0, -1);
    // clang-format on

    return SIMILARITY_MATRIX;
  }

  [[nodiscard]] mat3x3 HandednessChanged() const {
    return GetSimilarityMatrix() * *this * GetSimilarityMatrix();
  }

  mat3x3 &HandednessChange() {
    *this = GetSimilarityMatrix() * *this * GetSimilarityMatrix();

    return *this;
  }

  [[nodiscard]] const T *operator[](const std::size_t column_index) const {
    return &matrix_[3ULL * column_index];
  }

  [[nodiscard]] vec3<T> row(const std::size_t row_index) const {
    return vec3<T>(matrix_[row_index], matrix_[row_index + 3], matrix_[row_index + 6]);
  }

  [[nodiscard]] vec3<T> column(const std::size_t column_index) const {
    return vec3<T>(
        matrix_.at(3ULL * column_index), matrix_.at(3ULL * column_index + 1),
        matrix_.at(3ULL * column_index + 2));
  }

  void SetColumn(const std::size_t column_index, const vec3<T> &column) {
    std::memcpy(matrix_.data() + column_index * 3ULL, column.data(), column.BytesSize());
  }

  mat3x3 &Identity() {
    matrix_.fill(0);
    matrix_[0] = matrix_[4] = matrix_[8] = T(1);

    return *this;
  }

  [[nodiscard]] T Determinant() const {
    return (matrix_[0] * matrix_[4] * matrix_[8] + matrix_[3] * matrix_[7] * matrix_[2] +
            matrix_[6] * matrix_[1] * matrix_[5]) -
           (matrix_[6] * matrix_[4] * matrix_[2] + matrix_[3] * matrix_[1] * matrix_[8] +
            matrix_[0] * matrix_[7] * matrix_[5]);
  }

  mat3x3 &Minors() {
    std::array new_matrix = {
        matrix_[4] * matrix_[8] - matrix_[7] * matrix_[5],
        matrix_[3] * matrix_[8] - matrix_[6] * matrix_[5],
        matrix_[3] * matrix_[7] - matrix_[6] * matrix_[4],
        matrix_[1] * matrix_[8] - matrix_[7] * matrix_[2],
        matrix_[0] * matrix_[8] - matrix_[6] * matrix_[2],
        matrix_[0] * matrix_[7] - matrix_[6] * matrix_[1],
        matrix_[1] * matrix_[5] - matrix_[4] * matrix_[2],
        matrix_[0] * matrix_[5] - matrix_[3] * matrix_[2],
        matrix_[0] * matrix_[4] - matrix_[3] * matrix_[1]};

    matrix_.swap(new_matrix);

    return *this;
  }

  [[nodiscard]] mat3x3 Minorsed() const {
    return mat3x3(
        matrix_[4] * matrix_[8] - matrix_[7] * matrix_[5],
        matrix_[3] * matrix_[8] - matrix_[6] * matrix_[5],
        matrix_[3] * matrix_[7] - matrix_[6] * matrix_[4],
        matrix_[1] * matrix_[8] - matrix_[7] * matrix_[2],
        matrix_[0] * matrix_[8] - matrix_[6] * matrix_[2],
        matrix_[0] * matrix_[7] - matrix_[6] * matrix_[1],
        matrix_[1] * matrix_[5] - matrix_[4] * matrix_[2],
        matrix_[0] * matrix_[5] - matrix_[3] * matrix_[2],
        matrix_[0] * matrix_[4] - matrix_[3] * matrix_[1]);
  }

  mat3x3 &Cofactor() {
    std::array new_matrix = {
        matrix_[4] * matrix_[8] - matrix_[7] * matrix_[5],
        matrix_[6] * matrix_[5] - matrix_[3] * matrix_[8],
        matrix_[3] * matrix_[7] - matrix_[6] * matrix_[4],
        matrix_[7] * matrix_[2] - matrix_[1] * matrix_[8],
        matrix_[0] * matrix_[8] - matrix_[6] * matrix_[2],
        matrix_[6] * matrix_[1] - matrix_[0] * matrix_[7],
        matrix_[1] * matrix_[5] - matrix_[4] * matrix_[2],
        matrix_[3] * matrix_[2] - matrix_[0] * matrix_[5],
        matrix_[0] * matrix_[4] - matrix_[3] * matrix_[1]};

    matrix_.swap(new_matrix);

    return *this;
  }

  [[nodiscard]] mat3x3 Cofactored() const {
    return mat3x3(
        matrix_[4] * matrix_[8] - matrix_[7] * matrix_[5],
        matrix_[6] * matrix_[5] - matrix_[3] * matrix_[8],
        matrix_[3] * matrix_[7] - matrix_[6] * matrix_[4],
        matrix_[7] * matrix_[2] - matrix_[1] * matrix_[8],
        matrix_[0] * matrix_[8] - matrix_[6] * matrix_[2],
        matrix_[6] * matrix_[1] - matrix_[0] * matrix_[7],
        matrix_[1] * matrix_[5] - matrix_[4] * matrix_[2],
        matrix_[3] * matrix_[2] - matrix_[0] * matrix_[5],
        matrix_[0] * matrix_[4] - matrix_[3] * matrix_[1]);
  }

  mat3x3 &Adjugate() {
    // https://www.ck12.org/flexi/cbse-math/transpose-of-a-matrix-symmetric-and-skew-symmetric-matrix/how-do-you-find-the-adjoint-of-a-3x3-matrix/
    Cofactor();

    Transpose();

    return *this;
  }

  [[nodiscard]] mat3x3 Adjugated() const { return Cofactored().Transposed(); }

  mat3x3 &Inverse() {
    const auto inverse_determinant = T(1) / Determinant();

    Adjugate();

    for (auto &element : matrix_) {
      element *= inverse_determinant;
    }

    return *this;
  }

  [[nodiscard]] mat3x3 Inversed() const { return (T(1) / Determinant()) * Adjugated(); }

  friend mat3x3 operator*(const T scale, const mat3x3 &rhs) {
    return mat3x3(
        rhs.matrix_[0] * scale, rhs.matrix_[1] * scale, rhs.matrix_[2] * scale,
        rhs.matrix_[3] * scale, rhs.matrix_[4] * scale, rhs.matrix_[5] * scale,
        rhs.matrix_[6] * scale, rhs.matrix_[7] * scale, rhs.matrix_[8] * scale);
  }

  friend mat3x3 operator*(const mat3x3 &lhs, const T scale) {
    return mat3x3(
        lhs.matrix_[0] * scale, lhs.matrix_[1] * scale, lhs.matrix_[2] * scale,
        lhs.matrix_[3] * scale, lhs.matrix_[4] * scale, lhs.matrix_[5] * scale,
        lhs.matrix_[6] * scale, lhs.matrix_[7] * scale, lhs.matrix_[8] * scale);
  }

  friend mat3x3 operator*(const mat3x3 &lhs, const mat3x3 &rhs) {
    // clang-format off
    return mat3x3(lhs.matrix_[0] * rhs.matrix_[0] + lhs.matrix_[3] * rhs.matrix_[1] + lhs.matrix_[6] * rhs.matrix_[2],
                  lhs.matrix_[1] * rhs.matrix_[0] + lhs.matrix_[4] * rhs.matrix_[1] + lhs.matrix_[7] * rhs.matrix_[2],
                  lhs.matrix_[2] * rhs.matrix_[0] + lhs.matrix_[5] * rhs.matrix_[1] + lhs.matrix_[8] * rhs.matrix_[2],
     
                  lhs.matrix_[0] * rhs.matrix_[3] + lhs.matrix_[3] * rhs.matrix_[4] + lhs.matrix_[6] * rhs.matrix_[5],
                  lhs.matrix_[1] * rhs.matrix_[3] + lhs.matrix_[4] * rhs.matrix_[4] + lhs.matrix_[7] * rhs.matrix_[5],
                  lhs.matrix_[2] * rhs.matrix_[3] + lhs.matrix_[5] * rhs.matrix_[4] + lhs.matrix_[8] * rhs.matrix_[5],

                  lhs.matrix_[0] * rhs.matrix_[6] + lhs.matrix_[3] * rhs.matrix_[7] + lhs.matrix_[6] * rhs.matrix_[8],
                  lhs.matrix_[1] * rhs.matrix_[6] + lhs.matrix_[4] * rhs.matrix_[7] + lhs.matrix_[7] * rhs.matrix_[8],
                  lhs.matrix_[2] * rhs.matrix_[6] + lhs.matrix_[5] * rhs.matrix_[7] + lhs.matrix_[8] * rhs.matrix_[8]);
    // clang-format on
  }

  mat3x3 &operator*=(const mat3x3 &rhs) {
    *this = *this * rhs;
    return *this;
  }

  friend vec3<T> operator*(const mat3x3 &lhs, const vec3<T> &vector) {
    return vec3<T>{
        lhs.matrix_[0] * vector.x() + lhs.matrix_[3] * vector.y() + lhs.matrix_[6] * vector.z(),
        lhs.matrix_[1] * vector.x() + lhs.matrix_[4] * vector.y() + lhs.matrix_[7] * vector.z(),
        lhs.matrix_[2] * vector.x() + lhs.matrix_[5] * vector.y() + lhs.matrix_[8] * vector.z()};
  }

  friend std::ostream &operator<<(std::ostream &stream, const mat3x3 &rhs) {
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
                  << rhs.matrix_[3] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[6] << '\n'
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[1] << ' ' 
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[4] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[7] << '\n'
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[2] << ' ' 
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[5] << ' '
                  << std::setprecision(precision) << std::setw(width) << std::fixed << std::right
                  << rhs.matrix_[8];
    // clang-format on
  }

private:
  std::array<T, 9> matrix_;
};

using mat3x3f = mat3x3<float>;

} // namespace rigel::math
