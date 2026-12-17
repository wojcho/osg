#include <gtest/gtest.h>

#include <type_traits>

#include "core/Player.hpp"
#include "core/World.hpp"
#include "math/Constants.hpp"
#include "math/Vector3.hpp"
#include "snapshot/PlayerSnapshot.hpp"

using game::core::Entity;
using game::core::Player;
using game::core::World;
using game::math::HALF_PI;
using game::math::Vector3;

TEST(PlayerTest, IsAnEntity) {
  EXPECT_TRUE((std::is_base_of_v<Entity, Player>));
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

  Entity* entity = world.getEntity(player.getId());

  ASSERT_NE(entity, nullptr);

  EXPECT_NE(dynamic_cast<Player*>(entity), nullptr);
}

TEST(PlayerTest, MovesForwardWithoutRotation) {
  Player player;

  player.move(Vector3::forward());

  EXPECT_EQ(player.getTransform().position, Vector3(0.0f, 1.0f, 0.0f));
}

TEST(PlayerTest, MovesRightWithoutRotation) {
  Player player;

  player.move(Vector3::right());

  EXPECT_EQ(player.getTransform().position, Vector3(1.0f, 0.0f, 0.0f));
}

TEST(PlayerTest, MovesUpWithoutRotation) {
  Player player;

  player.move(Vector3::up());

  EXPECT_EQ(player.getTransform().position, Vector3(0.0f, 0.0f, 1.0f));
}

TEST(PlayerTest, MovementRespectsPlayerYaw) {
  Player player;

  player.setRotation(Vector3(0.0f, HALF_PI, 0.0f));

  player.move(Vector3::forward());

  EXPECT_NEAR(player.getTransform().position.x, -1.0f, 1e-6f);

  EXPECT_NEAR(player.getTransform().position.y, 0.0f, 1e-6f);

  EXPECT_NEAR(player.getTransform().position.z, 0.0f, 1e-6f);
}

TEST(PlayerTest, MovementIsUnaffectedByLookPitch) {
  Player player;

  player.rotateLook(0.0f, HALF_PI / 2.0f);
  player.move(Vector3::forward());

  EXPECT_NEAR(player.getTransform().position.x, 0.0f, 1e-6f);
  EXPECT_NEAR(player.getTransform().position.y, 1.0f, 1e-6f);
  EXPECT_NEAR(player.getTransform().position.z, 0.0f, 1e-6f);
}

TEST(PlayerTest, MovementUsesBodyYawButNotRoll) {
  Player player;
  player.setRotation(Vector3(0.0f, HALF_PI, HALF_PI));

  player.move(Vector3::forward());

  EXPECT_NEAR(player.getTransform().position.x, -1.0f, 1e-6f);
  EXPECT_NEAR(player.getTransform().position.y, 0.0f, 1e-6f);
  EXPECT_NEAR(player.getTransform().position.z, 0.0f, 1e-6f);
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

TEST(PlayerTest, MovementPreservesInputMagnitude) {
  Player player;

  player.move(Vector3(0.0f, 3.0f, 0.0f));

  EXPECT_EQ(player.getTransform().position, Vector3(0.0f, 3.0f, 0.0f));
}

TEST(PlayerTest, ZeroInputDoesNotChangePosition) {
  Player player;

  player.setPosition(Vector3(5.0f, 6.0f, 7.0f));

  player.move(Vector3::zero());

  EXPECT_EQ(player.getTransform().position, Vector3(5.0f, 6.0f, 7.0f));
}

TEST(PlayerTest, MovementAccumulates) {
  Player player;

  player.move(Vector3::forward());
  player.move(Vector3::forward());
  player.move(Vector3::right());

  EXPECT_EQ(player.getTransform().position, Vector3(1.0f, 2.0f, 0.0f));
}

TEST(PlayerTest, MovementDoesNotChangeRotation) {
  Player player;

  const Vector3 originalRotation(0.3f, 0.7f, 0.2f);

  player.setRotation(originalRotation);

  player.move(Vector3::forward());

  EXPECT_EQ(player.getTransform().rotation, originalRotation);
}

TEST(PlayerTest, MovementDoesNotChangeScale) {
  Player player;

  const Vector3 originalScale(2.0f, 3.0f, 4.0f);

  player.setScale(originalScale);

  player.move(Vector3::forward());

  EXPECT_EQ(player.getTransform().scale, originalScale);
}

TEST(PlayerTest, SnapshotUsesPlayerSpecificType) {
  Player player;
  player.setPosition(Vector3(1.0f, 2.0f, 3.0f));

  const auto snapshot = player.createSnapshot();
  const auto* playerSnapshot =
    dynamic_cast<const game::snapshot::PlayerSnapshot*>(snapshot.get());

  ASSERT_NE(playerSnapshot, nullptr);
  EXPECT_EQ(playerSnapshot->transform.position, Vector3(1.0f, 2.0f, 3.0f));
  EXPECT_EQ(playerSnapshot->revision, player.getRevision());
}
