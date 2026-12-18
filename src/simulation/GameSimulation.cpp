#include "simulation/GameSimulation.hpp"

#include <cmath>

#include "core/Player.hpp"
#include "input/Action.hpp"
#include "simulation/Movement.hpp"
#include "simulation/MovementConstants.hpp"

namespace game::simulation {

GameSimulation::GameSimulation(
  game::core::World& newWorld,
  game::input::InputHandler& newInputHandler
) noexcept
  : world(newWorld), inputHandler(newInputHandler) {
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

  if (!world.hasLevel()) {
    return;
  }

  const auto& brushes = world.getBrushes();

  world.forEach<game::core::Player>([this, dt, &brushes](
                                      game::core::Player& player
                                    ) {
    const auto actions = inputHandler.consumeActions(player.getId());
    const bool jumpPressed =
      actions.find(game::input::Action::Jump) != actions.end();

    const auto input = inputHandler.getState(player.getId());
    game::math::Vector3 wishDirection;
    if (input.has_value()) {
      wishDirection = input->movementDirection;
      wishDirection.z = 0.0f;
      const float len = wishDirection.length();
      if (len > 0.0f) {
        wishDirection = wishDirection / len;
      }
    }

    const MovementState previous{
      player.getVelocity(),
      player.isOnGround()
    };

    const MovementStepResult result = stepMovement(
      player.getTransform().position,
      previous,
      wishDirection,
      player.getTransform().rotation.y,
      jumpPressed,
      dt,
      brushes
    );

    player.setPosition(result.position);
    player.setVelocity(result.state.velocity);
    player.setOnGround(result.state.onGround);
  });
}

}  // namespace game::simulation
