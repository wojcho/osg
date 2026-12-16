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

}  // namespace game::math
