#include <gtest/gtest.h>

#include "core/Entity.hpp"
#include "core/TransformedEntity.hpp"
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

TEST(EntityTest, RevisionStartsAtZero) {
  game::core::Entity entity;

  EXPECT_EQ(entity.getRevision(), 0);
}

TEST(TransformedEntityTest, HasDefaultTransform) {
  game::core::World world;

  const auto& entity = world.createEntity<game::core::TransformedEntity>();

  EXPECT_EQ(
    entity.getTransform().position, game::math::Vector3::zero()
  );
  EXPECT_EQ(
    entity.getTransform().rotation, game::math::Vector3::zero()
  );
  EXPECT_EQ(
    entity.getTransform().scale, game::math::Vector3(1.0f, 1.0f, 1.0f)
  );
}

TEST(TransformedEntityTest, RevisionChangesWhenTransformChanges) {
  game::core::TransformedEntity entity;

  entity.setPosition(game::math::Vector3(1.0f, 2.0f, 3.0f));
  EXPECT_EQ(entity.getRevision(), 1);

  entity.setRotation(game::math::Vector3(0.0f, 1.0f, 0.0f));
  EXPECT_EQ(entity.getRevision(), 2);

  entity.setScale(game::math::Vector3(2.0f, 2.0f, 2.0f));
  EXPECT_EQ(entity.getRevision(), 3);
}

TEST(TransformedEntityTest, SettingSameTransformValueDoesNotChangeRevision) {
  game::core::TransformedEntity entity;

  entity.setPosition(game::math::Vector3::zero());
  entity.setRotation(game::math::Vector3::zero());
  entity.setScale(game::math::Vector3(1.0f, 1.0f, 1.0f));

  EXPECT_EQ(entity.getRevision(), 0);
}
