#include <gtest/gtest.h>

#include "core/Player.hpp"
#include "core/World.hpp"
#include "physics/Aabb.hpp"
#include "physics/Brush.hpp"
#include "physics/Trace.hpp"
#include "simulation/TestLevel.hpp"
#include "snapshot/WorldspawnSnapshot.hpp"

using game::core::LEVEL_ENTITY_ID;
using game::core::Player;
using game::core::World;
using game::math::Vector3;
using game::physics::Aabb;
using game::physics::Brush;
using game::physics::traceBox;

namespace {

const Aabb HULL{
  {-Player::HULL_WIDTH / 2, -Player::HULL_WIDTH / 2, 0.0f},
  {Player::HULL_WIDTH / 2, Player::HULL_WIDTH / 2, Player::HULL_HEIGHT}
};

}  // namespace

TEST(LevelTest, SnapshotContainsEveryFace) {
  World world;
  world.setLevel(
    std::vector<Brush>{
      Brush::box({0, 0, 0}, {1, 1, 1}), Brush::box({3, 0, 0}, {1, 1, 1})
    }
  );

  const auto snapshots = world.getFullSnapshot();
  ASSERT_EQ(snapshots.size(), 1U);

  const auto* typed =
    dynamic_cast<game::snapshot::WorldspawnSnapshot*>(snapshots[0].get());

  ASSERT_NE(typed, nullptr);
  EXPECT_EQ(typed->id, LEVEL_ENTITY_ID);
  EXPECT_EQ(typed->faces.size(), 12U);
}

TEST(LevelTest, IsSentToTheRendererOnce) {
  World world;
  game::simulation::loadTestLevel(world);

  EXPECT_EQ(world.getChangesSince({}).updated.size(), 1U);
  EXPECT_TRUE(world.getChangesSince({{LEVEL_ENTITY_ID, 1}}).updated.empty());
}

TEST(TestLevelTest, CannotBeLoadedTwice) {
  World world;
  game::simulation::loadTestLevel(world);

  EXPECT_THROW(game::simulation::loadTestLevel(world), std::logic_error);
}

TEST(TestLevelTest, PlayerSpawnsAboveTheFloorInClearSpace) {
  World world;
  game::simulation::loadTestLevel(world);
  const auto& brushes = world.getBrushes();
  const Vector3 spawn(0, 0, 0.01f);

  EXPECT_FALSE(traceBox(brushes, spawn, spawn, HULL).startSolid);
  const auto down = traceBox(brushes, spawn, {0, 0, -1}, HULL);
  ASSERT_TRUE(down.hit());
  EXPECT_NEAR(down.endPosition.z, 0.0f, 0.002f);
}

TEST(TestLevelTest, WallsEncloseTheLevel) {
  World world;
  game::simulation::loadTestLevel(world);
  const auto& brushes = world.getBrushes();
  const Vector3 start(0, 0, 0.01f);

  for (const Vector3& far :
       {Vector3(50, 0, 0.01f), Vector3(-50, 0, 0.01f), Vector3(0, 50, 0.01f),
        Vector3(0, -50, 0.01f)}) {
    EXPECT_TRUE(traceBox(brushes, start, far, HULL).hit());
  }
}

TEST(TestLevelTest, HasWalkableAndSteepRamps) {
  World world;
  game::simulation::loadTestLevel(world);
  const auto& brushes = world.getBrushes();

  const auto gentle = traceBox(brushes, {-4.5f, 4, 5}, {-4.5f, 4, 0}, {});
  const auto steep =
    traceBox(brushes, {-8.5f, 3.75f, 5}, {-8.5f, 3.75f, 0}, {});

  EXPECT_GE(gentle.normal.z, 0.7f);
  EXPECT_GT(steep.normal.z, 0.0f);
  EXPECT_LT(steep.normal.z, 0.7f);
}
