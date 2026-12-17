#include "physics/Aabb.hpp"

namespace game::physics {

game::math::Vector3 Aabb::center() const noexcept {
  return (mins + maxs) * 0.5f;
}

game::math::Vector3 Aabb::halfExtents() const noexcept {
  return (maxs - mins) * 0.5f;
}

bool Aabb::overlaps(const Aabb& other) const noexcept {
  return mins.x <= other.maxs.x && maxs.x >= other.mins.x &&
         mins.y <= other.maxs.y && maxs.y >= other.mins.y &&
         mins.z <= other.maxs.z && maxs.z >= other.mins.z;
}

}  // namespace game::physics
