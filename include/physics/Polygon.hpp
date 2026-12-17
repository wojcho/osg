#pragma once

#include <vector>

#include "math/Vector3.hpp"

namespace game::physics {

// A flat convex face. Vertices run counter-clockwise seen from the side the
// normal points to.
struct Polygon {
  std::vector<game::math::Vector3> vertices;
  game::math::Vector3 normal;
};

}  // namespace game::physics
