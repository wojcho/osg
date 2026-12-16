#pragma once

#include "math/Vector3.hpp"

namespace game::math {

struct Transform {
  Vector3 position;
  Vector3 rotation;
  Vector3 scale;

  Transform() noexcept;

  Transform(
    const Vector3& newPosition,
    const Vector3& newRotation,
    const Vector3& newScale
  ) noexcept;

  // Transforms a direction from local space into world space.
  //
  // Applies rotation only. Translation and scale are intentionally
  // excluded because this operation transforms directions, not positions.
  Vector3 transformDirection(const Vector3& localDirection) const noexcept;

  // Transforms a direction from world space into local space.
  //
  // Applies the inverse rotation. Translation and scale are excluded.
  Vector3 inverseTransformDirection(
    const Vector3& worldDirection
  ) const noexcept;
};

}  // namespace game::math
