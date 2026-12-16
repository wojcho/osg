#include "math/Transform.hpp"

namespace game::math {

Transform::Transform() noexcept
  : position(Vector3::zero()),
    rotation(Vector3::zero()),
    scale(1.0f, 1.0f, 1.0f) {
}

Transform::Transform(
  const Vector3& newPosition,
  const Vector3& newRotation,
  const Vector3& newScale
) noexcept
  : position(newPosition), rotation(newRotation), scale(newScale) {
}

Vector3 Transform::transformDirection(
  const Vector3& localDirection
) const noexcept {
  return localDirection.rotatedBy(rotation);
}

Vector3 Transform::inverseTransformDirection(
  const Vector3& worldDirection
) const noexcept {
  // Reverse the Euler rotation order and negate each angle.
  Vector3 result = worldDirection.rotatedAroundZ(-rotation.y);
  result = result.rotatedAroundX(rotation.x);
  result = result.rotatedAroundY(-rotation.z);

  return result;
}

}  // namespace game::math
