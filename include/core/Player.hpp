#pragma once

#include "core/Entity.hpp"

namespace game::core {

class Player : public Entity {
 public:
  Player() = default;

  // Moves the player by a direction expressed in local space.
  //
  // The input direction is transformed into world space using
  // the player's current rotation before being applied to position.
  //
  // The input vector's magnitude determines the movement distance.
  // No velocity, acceleration, physics, or time dependency is involved.
  void move(const game::math::Vector3& inputDirection) noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;
};

}  // namespace game::core
