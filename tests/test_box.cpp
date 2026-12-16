#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "core/Box.hpp"
#include "core/World.hpp"

using game::core::Box;
using game::core::Entity;
using game::core::World;
using game::math::Vector3;

TEST(BoxTest, IsAnEntity) {
  EXPECT_TRUE((std::is_base_of_v<Entity, Box>));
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
  EXPECT_THROW(
    Box(Vector3(0.0f, 1.0f, 1.0f)),
    std::invalid_argument
  );

  EXPECT_THROW(
    Box(Vector3(1.0f, -1.0f, 1.0f)),
    std::invalid_argument
  );
}

TEST(BoxTest, RejectsNonFiniteDimensions) {
  EXPECT_THROW(
    Box(Vector3(
      std::numeric_limits<float>::infinity(),
      1.0f,
      1.0f
    )),
    std::invalid_argument
  );
}

TEST(BoxTest, CanBeCreatedInWorld) {
  World world;

  Box& box = world.createEntity<Box>(
    Vector3(2.0f, 2.0f, 2.0f)
  );

  EXPECT_NE(box.getId(), 0);
  EXPECT_EQ(world.getEntityCount(), 1);
  EXPECT_EQ(world.getEntity(box.getId()), &box);
}

