#include <gtest/gtest.h>

#include <osg/Array>

#include "physics/Brush.hpp"
#include "platform/osg/OsgGeometry.hpp"

TEST(OsgGeometryTest, BuildsOnePrimitivePerFace) {
  const auto brush = game::physics::Brush::box({0, 0, 0}, {1, 2, 3});

  const auto geometry =
    game::platform::osg::createFaceGeometry(brush.getFaces());

  EXPECT_EQ(geometry->getNumPrimitiveSets(), 6U);
  EXPECT_EQ(geometry->getVertexArray()->getNumElements(), 24U);
  EXPECT_EQ(geometry->getNormalArray()->getNumElements(), 24U);
}
