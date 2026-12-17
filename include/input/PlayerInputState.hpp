#pragma once

#include <unordered_set>

#include "input/Action.hpp"
#include "math/Vector3.hpp"

namespace game::input {

// Current input state consumed by the game simulation.
struct PlayerInputState {
  game::math::Vector3 movementDirection;
  float yawDelta = 0.0f;
  float pitchDelta = 0.0f;
  std::unordered_set<Action> activeActions;
  // Presses not yet seen by the simulation.
  std::unordered_set<Action> latchedActions;
};

}  // namespace game::input
