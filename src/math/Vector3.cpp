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

Vector3 Vector3::rotatedAroundX(const float radians) const noexcept {
  const float cosine = std::cos(radians);
  const float sine = std::sin(radians);

  return {
    x,
    y * cosine - z * sine,
    y * sine + z * cosine
  };
}

Vector3 Vector3::rotatedAroundY(const float radians) const noexcept {
  const float cosine = std::cos(radians);
  const float sine = std::sin(radians);

  return {
    x * cosine + z * sine,
    y,
    -x * sine + z * cosine
  };
}

Vector3 Vector3::rotatedAroundZ(const float radians) const noexcept {
  const float cosine = std::cos(radians);
  const float sine = std::sin(radians);

  return {
    x * cosine - y * sine,
    x * sine + y * cosine,
    z
  };
}

Vector3 Vector3::rotatedBy(
  const Vector3& pitchYawRollRadians
) const noexcept {
  // Apply roll around the local forward axis.
  Vector3 result = rotatedAroundY(pitchYawRollRadians.z);

  // Positive pitch is defined as looking down.
  // Standard positive rotation around X would look up,
  // so the pitch angle is negated.
  result = result.rotatedAroundX(-pitchYawRollRadians.x);

  // Apply yaw around the world up axis.
  // Positive yaw turns left in the engine's coordinate system.
  result = result.rotatedAroundZ(pitchYawRollRadians.y);

  return result;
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
