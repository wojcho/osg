#pragma once

#include "math/Vector3.hpp"

namespace game::physics {

// The set of points p with normal.dot(p) == distance. The normal points out of
// the solid, so normal.dot(p) <= distance is the solid side.
struct Plane {
  game::math::Vector3 normal;
  float distance = 0.0f;

  float signedDistance(const game::math::Vector3& point) const noexcept {
    return normal.dot(point) - distance;
  }
};

}  // namespace game::physics
