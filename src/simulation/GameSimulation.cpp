#include "simulation/GameSimulation.hpp"

#include <cmath>

#include "core/Player.hpp"

namespace game::simulation {

GameSimulation::GameSimulation(
  game::core::World& newWorld,
  game::input::InputHandler& newInputHandler,
  const MovementConfig& newConfig
) noexcept
  : world(newWorld), inputHandler(newInputHandler), config(newConfig) {
}

void GameSimulation::applyLook() {
  world.forEach<game::core::Player>([this](game::core::Player& player) {
    const auto look = inputHandler.consumeLookInput(player.getId());
    if (look.has_value()) {
      player.rotateLook(look->yawDelta, look->pitchDelta);
    }
  });
}

void GameSimulation::tick(const float dt) {
  if (!std::isfinite(dt) || dt <= 0.0f) {
    return;
  }

  world.forEach<game::core::Player>([this, dt](game::core::Player& player) {
    // Jumping arrives with the movement stage. Until then, drop presses so
    // they do not stay latched.
    inputHandler.consumeActions(player.getId());

    const auto input = inputHandler.getState(player.getId());
    if (!input.has_value()) {
      return;
    }

    // Normalized so diagonal movement is not faster.
    player.move(
      input->movementDirection.normalized() * (config.moveSpeed * dt)
    );
  });
}

}  // namespace game::simulation
