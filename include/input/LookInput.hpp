#pragma once

#include "core/Entity.hpp"

namespace game::input {

// Relative look movement for a particular player. Angles are in radians.
// Positive yaw turns left; positive pitch looks down, matching the engine's
// Euler-angle convention.
struct LookInput {
  game::core::EntityId targetPlayer;
  float yawDelta;
  float pitchDelta;
};

}  // namespace game::input
