#pragma once

namespace game::math {

struct Vector3 {
  float x;
  float y;
  float z;

  Vector3() noexcept;
  Vector3(float newX, float newY, float newZ) noexcept;

  Vector3 operator+(const Vector3& other) const noexcept;
  Vector3 operator-(const Vector3& other) const noexcept;

  Vector3 operator*(float scalar) const noexcept;
  Vector3 operator/(float scalar) const;

  Vector3& operator+=(const Vector3& other) noexcept;
  Vector3& operator-=(const Vector3& other) noexcept;

  Vector3& operator*=(float scalar) noexcept;
  Vector3& operator/=(float scalar);

  bool operator==(const Vector3& other) const noexcept;
  bool operator!=(const Vector3& other) const noexcept;

  float dot(const Vector3& other) const noexcept;
  Vector3 cross(const Vector3& other) const noexcept;

  float lengthSquared() const noexcept;
  float length() const noexcept;

  Vector3 normalized() const noexcept;

  static Vector3 zero() noexcept;
  static Vector3 up() noexcept;
  static Vector3 right() noexcept;
  static Vector3 forward() noexcept;
};

Vector3 operator*(float scalar, const Vector3& vector) noexcept;

}  // namespace game::math
