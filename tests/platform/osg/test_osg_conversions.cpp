#include <gtest/gtest.h>

#include <osg/Vec3>

#include "platform/osg/OsgConversions.hpp"

using game::math::Vector3;

TEST(OsgConversionsTest, RotationMatchesEngineRotation) {
  const Vector3 rotation(0.4f, 1.1f, -0.7f);

  for (const Vector3& axis :
       {Vector3::right(), Vector3::forward(), Vector3::up()}) {
    const Vector3 expected = axis.rotatedBy(rotation);
    const ::osg::Vec3 actual = game::platform::osg::toOsgRotation(rotation) *
                               ::osg::Vec3(axis.x, axis.y, axis.z);

    EXPECT_NEAR(actual.x(), expected.x, 1e-5f);
    EXPECT_NEAR(actual.y(), expected.y, 1e-5f);
    EXPECT_NEAR(actual.z(), expected.z, 1e-5f);
  }
}
