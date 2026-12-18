#pragma once

#include <vector>

#include "math/Vector3.hpp"
#include "physics/Aabb.hpp"
#include "physics/Brush.hpp"

namespace game::simulation {

// Player movement state carried between ticks.
struct MovementState {
  game::math::Vector3 velocity;
  bool onGround = false;
};

// Result of one fixed-timestep movement integration.
struct MovementStepResult {
  game::math::Vector3 position;
  MovementState state;
};

// Axis-aligned player hull with origin at the feet.
game::physics::Aabb playerHull() noexcept;

// Advances movement by one fixed step of dt seconds.
//
// wishDirection is the horizontal movement intent in the player's local space
// (typically already normalized by the caller). bodyYaw is the body's yaw in
// radians. jumpPressed is true when a jump should be attempted this tick.
//
// Minimal behaviour: gravity, jump, ground friction, direct ground speed, and
// multi-slide collision against brushes. Air acceleration is deferred.
MovementStepResult stepMovement(
  const game::math::Vector3& position,
  const MovementState& state,
  const game::math::Vector3& wishDirection,
  float bodyYaw,
  bool jumpPressed,
  float dt,
  const std::vector<game::physics::Brush>& brushes
) noexcept;

}  // namespace game::simulation
