#include <gtest/gtest.h>

#include <type_traits>

#include "core/Player.hpp"
#include "core/World.hpp"

TEST(PlayerTest, IsAnEntity) {
  EXPECT_TRUE((std::is_base_of_v<game::core::Entity, game::core::Player>));
}

TEST(PlayerTest, CanBeCreatedInWorld) {
  game::core::World world;

  game::core::Player& player = world.createEntity<game::core::Player>();

  EXPECT_NE(player.getId(), 0);
  EXPECT_EQ(world.getEntityCount(), 1);
}

TEST(PlayerTest, CanBeAccessedThroughEntityPointer) {
  game::core::World world;

  game::core::Player& player = world.createEntity<game::core::Player>();

  game::core::Entity* entity = world.getEntity(player.getId());

  ASSERT_NE(entity, nullptr);

  EXPECT_NE(dynamic_cast<game::core::Player*>(entity), nullptr);
}
