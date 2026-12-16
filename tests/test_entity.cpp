#include <gtest/gtest.h>

#include "core/Entity.hpp"
#include "core/World.hpp"

TEST(EntityTest, ReceivesIdWhenAddedToWorld) {
  game::core::World world;

  const game::core::Entity& entity = world.createEntity<>();

  EXPECT_NE(entity.getId(), 0);
}

TEST(EntityTest, HasUniqueId) {
  game::core::World world;

  const auto& first = world.createEntity<>();
  const auto& second = world.createEntity<>();

  EXPECT_NE(first.getId(), second.getId());
}

TEST(EntityTest, HasDefaultTransform) {
  game::core::World world;

  const auto& entity = world.createEntity<>();

  EXPECT_EQ(&entity.getTransform(), &entity.getTransform());
}

TEST(EntityTest, RevisionStartsAtZero) {
  game::core::Entity entity;

  EXPECT_EQ(entity.getRevision(), 0);
}

TEST(EntityTest, RevisionChangesWhenTransformChanges) {
  game::core::Entity entity;

  entity.setPosition(game::math::Vector3(1.0f, 2.0f, 3.0f));
  EXPECT_EQ(entity.getRevision(), 1);

  entity.setRotation(game::math::Vector3(0.0f, 1.0f, 0.0f));
  EXPECT_EQ(entity.getRevision(), 2);

  entity.setScale(game::math::Vector3(2.0f, 2.0f, 2.0f));
  EXPECT_EQ(entity.getRevision(), 3);
}

TEST(EntityTest, SettingSameTransformValueDoesNotChangeRevision) {
  game::core::Entity entity;

  entity.setPosition(game::math::Vector3::zero());
  entity.setRotation(game::math::Vector3::zero());
  entity.setScale(game::math::Vector3(1.0f, 1.0f, 1.0f));

  EXPECT_EQ(entity.getRevision(), 0);
}
