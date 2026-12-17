#pragma once

#include "core/Entity.hpp"

namespace game::core {

class Player : public Entity {
 public:
  Player() = default;

  // Moves in the horizontal plane using body yaw only.
  void move(const game::math::Vector3& inputDirection) noexcept;

  // Applies relative look angles in radians. Positive yaw turns left and
  // positive pitch looks down. Pitch is clamped to avoid camera singularities.
  void rotateLook(float yawDelta, float pitchDelta) noexcept;

  float getLookPitch() const noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;

 private:
  float lookPitch = 0.0f;
};

}  // namespace game::core
