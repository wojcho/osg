#include <gtest/gtest.h>

#include "core/Player.hpp"
#include "math/Constants.hpp"
#include "simulation/GameSimulation.hpp"

using game::core::Player;
using game::core::World;
using game::input::InputHandler;
using game::math::Vector3;
using game::simulation::GameSimulation;

namespace {

struct Fixture {
  World world;
  InputHandler input;
  Player& player = world.createEntity<Player>();
  GameSimulation simulation{world, input, {2.0f}};
};

}  // namespace

TEST(GameSimulationTest, MovesPlayerByConfiguredSpeed) {
  Fixture f;
  f.input.apply({f.player.getId(), Vector3::forward()});

  f.simulation.tick(0.5f);

  EXPECT_EQ(f.player.getTransform().position, Vector3(0.0f, 1.0f, 0.0f));
}

TEST(GameSimulationTest, DiagonalMovementIsNotFaster) {
  Fixture f;
  f.input.apply({f.player.getId(), Vector3(1.0f, 1.0f, 0.0f)});

  f.simulation.tick(0.5f);

  EXPECT_NEAR(f.player.getTransform().position.length(), 1.0f, 1e-5f);
}

TEST(GameSimulationTest, AppliesLookOnce) {
  Fixture f;
  f.input.apply(
    game::input::LookInput{f.player.getId(), game::math::HALF_PI, 0.0f}
  );

  f.simulation.applyLook();
  f.simulation.applyLook();

  EXPECT_FLOAT_EQ(
    f.player.getTransform().rotation.y, game::math::HALF_PI
  );
}

TEST(GameSimulationTest, IdleTickDoesNotChangeRevision) {
  Fixture f;
  f.input.apply({f.player.getId(), Vector3::zero()});
  const auto revision = f.player.getRevision();

  f.simulation.tick(0.5f);

  EXPECT_EQ(f.player.getRevision(), revision);
}
