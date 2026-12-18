#pragma once

#include "core/TransformedEntity.hpp"

namespace game::core {

class Player : public TransformedEntity {
 public:
  // The player's position is at its feet. Dimensions are in metres.
  static constexpr float HULL_WIDTH = 0.7f;
  static constexpr float HULL_HEIGHT = 1.8f;
  static constexpr float EYE_HEIGHT = 1.5f;

  Player() = default;

  // Applies relative look angles in radians. Positive yaw turns left and
  // positive pitch looks down. Pitch is clamped to avoid camera singularities.
  void rotateLook(float yawDelta, float pitchDelta) noexcept;

  float getLookPitch() const noexcept;

  const game::math::Vector3& getVelocity() const noexcept;
  void setVelocity(const game::math::Vector3& newVelocity) noexcept;

  bool isOnGround() const noexcept;
  void setOnGround(bool grounded) noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;

 private:
  float lookPitch = 0.0f;
  game::math::Vector3 velocity;
  bool onGround = false;
};

}  // namespace game::core
