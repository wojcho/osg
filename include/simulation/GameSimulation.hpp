#pragma once

#include "core/World.hpp"
#include "input/InputHandler.hpp"
#include "simulation/MovementConfig.hpp"

namespace game::simulation {

// Applies player input to the world. Independent of rendering, so it can run
// headless. The world and input handler must outlive the simulation.
class GameSimulation {
 public:
  GameSimulation(
    game::core::World& world,
    game::input::InputHandler& inputHandler,
    const MovementConfig& config = {}
  ) noexcept;

  // Applies accumulated mouse look. Call once per frame, before ticking.
  void applyLook();

  // Advances the game by one fixed step of dt seconds.
  void tick(float dt);

 private:
  game::core::World& world;
  game::input::InputHandler& inputHandler;
  MovementConfig config;
};

}  // namespace game::simulation
