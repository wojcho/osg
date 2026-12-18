#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "core/Box.hpp"
#include "core/TransformedEntity.hpp"
#include "core/World.hpp"
#include "snapshot/BoxSnapshot.hpp"

using game::core::Box;
using game::core::Entity;
using game::core::World;
using game::math::Vector3;

TEST(BoxTest, IsATransformedEntity) {
  EXPECT_TRUE((std::is_base_of_v<game::core::TransformedEntity, Box>));
}

TEST(BoxTest, UsesUnitDimensionsByDefault) {
  const Box box;

  EXPECT_EQ(box.getDimensions(), Vector3(1.0f, 1.0f, 1.0f));
}

TEST(BoxTest, ConstructorSetsDimensions) {
  const Box box(Vector3(2.0f, 3.0f, 4.0f));

  EXPECT_EQ(box.getDimensions(), Vector3(2.0f, 3.0f, 4.0f));
}

TEST(BoxTest, RejectsZeroOrNegativeDimensions) {
  EXPECT_THROW(Box(Vector3(0.0f, 1.0f, 1.0f)), std::invalid_argument);

  EXPECT_THROW(Box(Vector3(1.0f, -1.0f, 1.0f)), std::invalid_argument);
}

TEST(BoxTest, RejectsNonFiniteDimensions) {
  EXPECT_THROW(
    Box(Vector3(std::numeric_limits<float>::infinity(), 1.0f, 1.0f)),
    std::invalid_argument
  );
}

TEST(BoxTest, CanBeCreatedInWorld) {
  World world;

  Box& box = world.createEntity<Box>(Vector3(2.0f, 2.0f, 2.0f));

  EXPECT_NE(box.getId(), 0);
  EXPECT_EQ(world.getEntityCount(), 1);
  EXPECT_EQ(world.getEntity(box.getId()), &box);
}

TEST(BoxTest, SnapshotContainsDimensionsAndBaseState) {
  Box box(Vector3(2.0f, 3.0f, 4.0f));
  box.setPosition(Vector3(5.0f, 6.0f, 7.0f));

  const auto snapshot = box.createSnapshot();
  const auto* boxSnapshot =
    dynamic_cast<const game::snapshot::BoxSnapshot*>(snapshot.get());

  ASSERT_NE(boxSnapshot, nullptr);
  EXPECT_EQ(boxSnapshot->dimensions, Vector3(2.0f, 3.0f, 4.0f));
  EXPECT_EQ(boxSnapshot->transform.position, Vector3(5.0f, 6.0f, 7.0f));
  EXPECT_EQ(boxSnapshot->revision, box.getRevision());
}
