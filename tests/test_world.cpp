#include <gtest/gtest.h>

#include "core/Box.hpp"
#include "core/Player.hpp"
#include "core/World.hpp"
#include "snapshot/BoxSnapshot.hpp"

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

TEST(WorldTest, FullSnapshotContainsEveryEntity) {
  game::core::World world;
  world.createEntity<>();
  world.createEntity<game::core::Player>();
  world.createEntity<game::core::Box>(game::math::Vector3(2.0f, 3.0f, 4.0f));

  const auto snapshots = world.getFullSnapshot();

  ASSERT_EQ(snapshots.size(), 3);
}

TEST(WorldTest, ChangesSinceEmptyRevisionMapReturnsAllEntities) {
  game::core::World world;
  world.createEntity<>();
  world.createEntity<game::core::Player>();

  const auto changes = world.getChangesSince({});

  EXPECT_EQ(changes.updated.size(), 2);
  EXPECT_TRUE(changes.removed.empty());
}

TEST(WorldTest, ChangesSinceReturnsOnlyEntitiesWithDifferentRevisions) {
  game::core::World world;
  auto& first = world.createEntity<>();
  auto& second = world.createEntity<>();

  game::core::RevisionMap knownRevisions{
    {first.getId(), first.getRevision()}, {second.getId(), second.getRevision()}
  };

  second.setPosition(game::math::Vector3(1.0f, 0.0f, 0.0f));

  const auto changes = world.getChangesSince(knownRevisions);

  ASSERT_EQ(changes.updated.size(), 1);
  EXPECT_EQ(changes.updated.front()->id, second.getId());
}

TEST(WorldTest, ChangesSinceReportsRemovedEntities) {
  game::core::World world;
  auto& entity = world.createEntity<>();
  const game::core::EntityId removedId = entity.getId();
  const game::core::RevisionMap knownRevisions{
    {removedId, entity.getRevision()}
  };

  world.removeEntity(removedId);

  const auto changes = world.getChangesSince(knownRevisions);

  EXPECT_TRUE(changes.updated.empty());
  ASSERT_EQ(changes.removed.size(), 1);
  EXPECT_EQ(changes.removed.front(), removedId);
}

TEST(WorldTest, ChangesSinceDoesNotConsumeChangesForOtherConsumers) {
  game::core::World world;
  auto& entity = world.createEntity<>();
  entity.setPosition(game::math::Vector3(1.0f, 0.0f, 0.0f));

  const game::core::RevisionMap consumerA;
  const game::core::RevisionMap consumerB;

  EXPECT_EQ(world.getChangesSince(consumerA).updated.size(), 1);
  EXPECT_EQ(world.getChangesSince(consumerB).updated.size(), 1);
}
