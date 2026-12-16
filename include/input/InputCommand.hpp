#pragma once

#include "core/Entity.hpp"
#include "input/Action.hpp"

namespace game::input {

// A transition of a discrete action for a particular player.
// `pressed == false` represents the corresponding release.
struct InputCommand {
  game::core::EntityId targetPlayer;
  Action action;
  bool pressed;
};

}  // namespace game::input
