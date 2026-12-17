#pragma once

#include "math/Vector3.hpp"

namespace game::physics {

// Axis-aligned box. Also describes a moving hull, as offsets from its origin.
struct Aabb {
  game::math::Vector3 mins;
  game::math::Vector3 maxs;

  game::math::Vector3 center() const noexcept;
  game::math::Vector3 halfExtents() const noexcept;

  // Touching boxes count as overlapping.
  bool overlaps(const Aabb& other) const noexcept;
};

}  // namespace game::physics
