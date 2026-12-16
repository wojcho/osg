#pragma once

#include <unordered_set>

#include "input/Action.hpp"
#include "math/Vector3.hpp"

namespace game::input {

// Current input state consumed by the game simulation.
struct PlayerInputState {
  game::math::Vector3 movementDirection;
  std::unordered_set<Action> activeActions;
};

}  // namespace game::input
