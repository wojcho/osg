#include <gtest/gtest.h>

#include "math/Transform.hpp"

using game::math::Transform;
using game::math::Vector3;

TEST(TransformTest, DefaultConstructorCreatesIdentityTransform) {
  const Transform transform;

  EXPECT_EQ(transform.position, Vector3::zero());
  EXPECT_EQ(transform.rotation, Vector3::zero());
  EXPECT_EQ(transform.scale, Vector3(1.0f, 1.0f, 1.0f));
}

TEST(TransformTest, ConstructorSetsPosition) {
  const Vector3 position(1.0f, 2.0f, 3.0f);

  const Transform transform(
    position, Vector3::zero(), Vector3(1.0f, 1.0f, 1.0f)
  );

  EXPECT_EQ(transform.position, position);
}

TEST(TransformTest, ConstructorSetsRotation) {
  const Vector3 rotation(0.5f, 1.0f, 1.5f);

  const Transform transform(
    Vector3::zero(), rotation, Vector3(1.0f, 1.0f, 1.0f)
  );

  EXPECT_EQ(transform.rotation, rotation);
}

TEST(TransformTest, ConstructorSetsScale) {
  const Vector3 scale(2.0f, 3.0f, 4.0f);

  const Transform transform(Vector3::zero(), Vector3::zero(), scale);

  EXPECT_EQ(transform.scale, scale);
}

TEST(TransformTest, ConstructorSetsAllComponents) {
  const Transform transform(
    Vector3(1.0f, 2.0f, 3.0f), Vector3(0.1f, 0.2f, 0.3f),
    Vector3(2.0f, 2.0f, 2.0f)
  );

  EXPECT_EQ(transform.position, Vector3(1.0f, 2.0f, 3.0f));
  EXPECT_EQ(transform.rotation, Vector3(0.1f, 0.2f, 0.3f));
  EXPECT_EQ(transform.scale, Vector3(2.0f, 2.0f, 2.0f));
}

TEST(TransformTest, ComponentsCanBeModified) {
  Transform transform;

  transform.position = Vector3(1.0f, 2.0f, 3.0f);
  transform.rotation = Vector3(0.1f, 0.2f, 0.3f);
  transform.scale = Vector3(2.0f, 2.0f, 2.0f);

  EXPECT_EQ(transform.position, Vector3(1.0f, 2.0f, 3.0f));
  EXPECT_EQ(transform.rotation, Vector3(0.1f, 0.2f, 0.3f));
  EXPECT_EQ(transform.scale, Vector3(2.0f, 2.0f, 2.0f));
}
