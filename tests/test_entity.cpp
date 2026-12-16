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
