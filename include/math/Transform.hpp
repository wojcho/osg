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
};

}  // namespace game::math
