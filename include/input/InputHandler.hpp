#pragma once

#include <optional>
#include <unordered_map>

#include "core/Entity.hpp"
#include "input/InputCommand.hpp"
#include "input/LookInput.hpp"
#include "input/MovementInput.hpp"
#include "input/PlayerInputState.hpp"

namespace game::input {

// Device- and transport-independent input state for game players.
// Adapters (such as an OSG keyboard adapter or a network adapter) submit
// semantic input; this class does not know where that input originated.
class InputHandler {
 public:
  void apply(const InputCommand& command);
  void apply(const MovementInput& movementInput);
  void apply(const LookInput& lookInput);

  std::optional<PlayerInputState> getState(game::core::EntityId playerId) const;

  // Returns and clears the accumulated relative look input for one player.
  std::optional<LookInput> consumeLookInput(
    game::core::EntityId playerId
  ) noexcept;

  void removePlayer(game::core::EntityId playerId) noexcept;

 private:
  std::unordered_map<game::core::EntityId, PlayerInputState> playerStates;
};

}  // namespace game::input
