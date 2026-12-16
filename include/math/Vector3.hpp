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

  // Rotates the vector around an individual axis.
  // All angles are expressed in radians.
  // Uses the standard right-handed rotation convention.
  Vector3 rotatedAroundX(float radians) const noexcept;
  Vector3 rotatedAroundY(float radians) const noexcept;
  Vector3 rotatedAroundZ(float radians) const noexcept;

  // Applies engine-specific Euler rotation.
  //
  // rotation.x = pitch (positive down)
  // rotation.y = yaw   (positive left)
  // rotation.z = roll  (positive right side down)
  //
  // Rotation order: roll, pitch, yaw.
  // All angles are expressed in radians.
  Vector3 rotatedBy(
    const Vector3& pitchYawRollRadians
  ) const noexcept;

  static Vector3 zero() noexcept;
  static Vector3 up() noexcept;
  static Vector3 right() noexcept;
  static Vector3 forward() noexcept;
};

Vector3 operator*(float scalar, const Vector3& vector) noexcept;

}  // namespace game::math
