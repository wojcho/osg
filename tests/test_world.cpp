#include <gtest/gtest.h>

#include "core/Player.hpp"
#include "core/World.hpp"

TEST(WorldTest, StartsEmpty) {
  game::core::World world;

  EXPECT_EQ(world.getEntityCount(), 0);
}

TEST(WorldTest, CreatesMultipleEntities) {
  game::core::World world;

  world.createEntity<>();
  world.createEntity<game::core::Player>();
  world.createEntity<>();

  EXPECT_EQ(world.getEntityCount(), 3);
}

TEST(WorldTest, RetrievesEntityById) {
  game::core::World world;

  auto& entity = world.createEntity<>();

  game::core::Entity* result = world.getEntity(entity.getId());

  ASSERT_NE(result, nullptr);
  EXPECT_EQ(result, &entity);
}

TEST(WorldTest, ReturnsNullForUnknownId) {
  game::core::World world;

  EXPECT_EQ(world.getEntity(999), nullptr);
}

TEST(WorldTest, RemovesEntity) {
  game::core::World world;

  auto& entity = world.createEntity<>();
  const game::core::EntityId id = entity.getId();

  EXPECT_TRUE(world.removeEntity(id));
  EXPECT_EQ(world.getEntity(id), nullptr);
  EXPECT_EQ(world.getEntityCount(), 0);
}

TEST(WorldTest, CannotRemoveSameEntityTwice) {
  game::core::World world;

  auto& entity = world.createEntity<>();
  const game::core::EntityId id = entity.getId();

  EXPECT_TRUE(world.removeEntity(id));
  EXPECT_FALSE(world.removeEntity(id));
}

TEST(WorldTest, SupportsConstEntityLookup) {
  game::core::World world;

  auto& entity = world.createEntity<>();
  const game::core::World& constWorld = world;

  const game::core::Entity* result = constWorld.getEntity(entity.getId());

  ASSERT_NE(result, nullptr);
  EXPECT_EQ(result->getId(), entity.getId());
}

TEST(WorldTest, EntityAddressesRemainStable) {
  game::core::World world;

  auto& first = world.createEntity<>();
  game::core::Entity* originalAddress = &first;

  for (int i = 0; i < 100; ++i) {
    world.createEntity<>();
  }

  EXPECT_EQ(world.getEntity(first.getId()), originalAddress);
}
