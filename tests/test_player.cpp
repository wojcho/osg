#include <gtest/gtest.h>

#include <type_traits>

#include "core/Player.hpp"
#include "core/TransformedEntity.hpp"
#include "core/World.hpp"
#include "math/Constants.hpp"
#include "math/Vector3.hpp"
#include "snapshot/PlayerSnapshot.hpp"

using game::core::Player;
using game::core::TransformedEntity;
using game::core::World;
using game::math::HALF_PI;
using game::math::Vector3;

TEST(PlayerTest, IsATransformedEntity) {
  EXPECT_TRUE((std::is_base_of_v<TransformedEntity, Player>));
}

TEST(PlayerTest, CanBeCreatedInWorld) {
  World world;

  Player& player = world.createEntity<Player>();

  EXPECT_NE(player.getId(), 0);
  EXPECT_EQ(world.getEntityCount(), 1);
}

TEST(PlayerTest, CanBeAccessedThroughEntityPointer) {
  World world;

  Player& player = world.createEntity<Player>();

  auto* entity = world.getEntity(player.getId());

  ASSERT_NE(entity, nullptr);

  EXPECT_NE(dynamic_cast<Player*>(entity), nullptr);
}

TEST(PlayerTest, RotateLookChangesYawAndPitchIndependently) {
  Player player;

  player.rotateLook(0.25f, -0.5f);

  EXPECT_FLOAT_EQ(player.getTransform().rotation.y, 0.25f);
  EXPECT_FLOAT_EQ(player.getLookPitch(), -0.5f);
  EXPECT_FLOAT_EQ(player.getTransform().rotation.x, 0.0f);
}

TEST(PlayerTest, LookPitchIsClamped) {
  Player player;

  player.rotateLook(0.0f, 100.0f);
  EXPECT_LT(player.getLookPitch(), HALF_PI);
  EXPECT_GT(player.getLookPitch(), 0.0f);

  player.rotateLook(0.0f, -200.0f);
  EXPECT_GT(player.getLookPitch(), -HALF_PI);
  EXPECT_LT(player.getLookPitch(), 0.0f);
}

TEST(PlayerTest, LookRotationChangesSnapshotRevisionAndPitch) {
  Player player;
  const auto previousRevision = player.getRevision();

  player.rotateLook(0.0f, 0.3f);

  EXPECT_GT(player.getRevision(), previousRevision);
  const auto snapshot = player.createSnapshot();
  const auto* playerSnapshot =
    dynamic_cast<const game::snapshot::PlayerSnapshot*>(snapshot.get());
  ASSERT_NE(playerSnapshot, nullptr);
  EXPECT_FLOAT_EQ(playerSnapshot->lookPitch, 0.3f);
}

TEST(PlayerTest, VelocityAndOnGroundDefaultToRest) {
  Player player;

  EXPECT_EQ(player.getVelocity(), Vector3::zero());
  EXPECT_FALSE(player.isOnGround());
}

TEST(PlayerTest, VelocityChangeMarksRevision) {
  Player player;
  const auto previous = player.getRevision();

  player.setVelocity(Vector3(1.0f, 0.0f, 0.0f));

  EXPECT_GT(player.getRevision(), previous);
  EXPECT_EQ(player.getVelocity(), Vector3(1.0f, 0.0f, 0.0f));
}

TEST(PlayerTest, SnapshotUsesPlayerSpecificType) {
  Player player;
  player.setPosition(Vector3(1.0f, 2.0f, 3.0f));

  const auto snapshot = player.createSnapshot();
  const auto* playerSnapshot =
    dynamic_cast<const game::snapshot::PlayerSnapshot*>(snapshot.get());

  ASSERT_NE(playerSnapshot, nullptr);
  EXPECT_EQ(playerSnapshot->transform.position, Vector3(1.0f, 2.0f, 3.0f));
  EXPECT_FLOAT_EQ(playerSnapshot->eyeHeight, Player::EYE_HEIGHT);
}
