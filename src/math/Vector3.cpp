#include "math/Vector3.hpp"

#include <cmath>

#include "math/Constants.hpp"

namespace game::math {

Vector3::Vector3() noexcept : x(0.0f), y(0.0f), z(0.0f) {
}

Vector3::Vector3(float newX, float newY, float newZ) noexcept
  : x(newX), y(newY), z(newZ) {
}

Vector3 Vector3::operator+(const Vector3& other) const noexcept {
  return {x + other.x, y + other.y, z + other.z};
}

Vector3 Vector3::operator-(const Vector3& other) const noexcept {
  return {x - other.x, y - other.y, z - other.z};
}

Vector3 Vector3::operator*(const float scalar) const noexcept {
  return {x * scalar, y * scalar, z * scalar};
}

Vector3 Vector3::operator/(const float scalar) const {
  if (scalar == 0.0f) {
    return {INFINITY, INFINITY, INFINITY};
  }

  return {x / scalar, y / scalar, z / scalar};
}

Vector3& Vector3::operator+=(const Vector3& other) noexcept {
  x += other.x;
  y += other.y;
  z += other.z;
  return *this;
}

Vector3& Vector3::operator-=(const Vector3& other) noexcept {
  x -= other.x;
  y -= other.y;
  z -= other.z;
  return *this;
}

Vector3& Vector3::operator*=(const float scalar) noexcept {
  x *= scalar;
  y *= scalar;
  z *= scalar;
  return *this;
}

Vector3& Vector3::operator/=(const float scalar) {
  if (scalar == 0.0f) {
    *this = {INFINITY, INFINITY, INFINITY};
    return *this;
  }

  x /= scalar;
  y /= scalar;
  z /= scalar;
  return *this;
}

bool Vector3::operator==(const Vector3& other) const noexcept {
  return x == other.x && y == other.y && z == other.z;
}

bool Vector3::operator!=(const Vector3& other) const noexcept {
  return !(*this == other);
}

float Vector3::dot(const Vector3& other) const noexcept {
  return x * other.x + y * other.y + z * other.z;
}

Vector3 Vector3::cross(const Vector3& other) const noexcept {
  return {
    y * other.z - z * other.y, z * other.x - x * other.z,
    x * other.y - y * other.x
  };
}

float Vector3::lengthSquared() const noexcept {
  return dot(*this);
}

float Vector3::length() const noexcept {
  return std::sqrt(lengthSquared());
}

Vector3 Vector3::normalized() const noexcept {
  const float magnitude = length();

  if (magnitude <= EPSILON) {
    return zero();
  }

  return *this * (1.0f / magnitude);
}

Vector3 Vector3::zero() noexcept {
  return {0.0f, 0.0f, 0.0f};
}

Vector3 Vector3::up() noexcept {
  return {0.0f, 0.0f, 1.0f};
}

Vector3 Vector3::right() noexcept {
  return {1.0f, 0.0f, 0.0f};
}

Vector3 Vector3::forward() noexcept {
  return {0.0f, 1.0f, 0.0f};
}

Vector3 operator*(float scalar, const Vector3& vector) noexcept {
  return vector * scalar;
}

}  // namespace game::math
