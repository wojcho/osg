#include "input/InputHandler.hpp"

namespace game::input {

void InputHandler::apply(const InputCommand& command) {
  if (command.targetPlayer == 0) {
    return;
  }

  PlayerInputState& state = playerStates[command.targetPlayer];

  if (command.pressed) {
    // Latch only the press edge, so key repeat does not count as a new press.
    if (state.activeActions.insert(command.action).second) {
      state.latchedActions.insert(command.action);
    }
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

void InputHandler::apply(const LookInput& lookInput) {
  if (lookInput.targetPlayer == 0) {
    return;
  }

  PlayerInputState& state = playerStates[lookInput.targetPlayer];
  state.yawDelta += lookInput.yawDelta;
  state.pitchDelta += lookInput.pitchDelta;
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

std::optional<LookInput> InputHandler::consumeLookInput(
  const game::core::EntityId playerId
) noexcept {
  const auto it = playerStates.find(playerId);
  if (it == playerStates.end()) {
    return std::nullopt;
  }

  PlayerInputState& state = it->second;
  const LookInput result{playerId, state.yawDelta, state.pitchDelta};
  state.yawDelta = 0.0f;
  state.pitchDelta = 0.0f;
  return result;
}

std::unordered_set<Action> InputHandler::consumeActions(
  const game::core::EntityId playerId
) {
  const auto it = playerStates.find(playerId);
  if (it == playerStates.end()) {
    return {};
  }

  PlayerInputState& state = it->second;
  std::unordered_set<Action> result = state.activeActions;
  result.insert(state.latchedActions.begin(), state.latchedActions.end());
  state.latchedActions.clear();
  return result;
}

void InputHandler::removePlayer(const game::core::EntityId playerId) noexcept {
  playerStates.erase(playerId);
}

}  // namespace game::input
