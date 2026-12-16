#pragma once

#include "core/Entity.hpp"
#include "math/Vector3.hpp"

namespace game::input {

// Continuous movement intent for a particular player.
// The vector is expressed in the game's logical movement space, not in
// OSG coordinates or any other rendering-engine coordinate type.
struct MovementInput {
  game::core::EntityId targetPlayer;
  game::math::Vector3 direction;
};

}  // namespace game::input
