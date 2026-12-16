#include "input/InputHandler.hpp"

namespace game::input {

void InputHandler::apply(const InputCommand& command) {
  if (command.targetPlayer == 0) {
    return;
  }

  PlayerInputState& state = playerStates[command.targetPlayer];

  if (command.pressed) {
    state.activeActions.insert(command.action);
  } else {
    state.activeActions.erase(command.action);
  }
}

void InputHandler::apply(const MovementInput& movementInput) {
  if (movementInput.targetPlayer == 0) {
    return;
  }

  playerStates[movementInput.targetPlayer].movementDirection =
    movementInput.direction;
}

std::optional<PlayerInputState> InputHandler::getState(
  const game::core::EntityId playerId
) const {
  const auto it = playerStates.find(playerId);

  if (it == playerStates.end()) {
    return std::nullopt;
  }

  return it->second;
}

void InputHandler::removePlayer(
  const game::core::EntityId playerId
) noexcept {
  playerStates.erase(playerId);
}

}  // namespace game::input
