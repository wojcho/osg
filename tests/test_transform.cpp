#include <gtest/gtest.h>

#include "math/Transform.hpp"
#include "math/Constants.hpp"

using game::math::Transform;
using game::math::Vector3;
using game::math::HALF_PI;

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

TEST(TransformTest, TransformDirectionAppliesRotation) {
  Transform transform;

  transform.rotation = Vector3(0.0f, HALF_PI, 0.0f);

  const Vector3 result =
    transform.transformDirection(Vector3::forward());

  EXPECT_NEAR(result.x, -1.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.0f, 1e-6f);
  EXPECT_NEAR(result.z, 0.0f, 1e-6f);
}

TEST(TransformTest, TransformDirectionIgnoresPosition) {
  Transform transform;

  transform.position = Vector3(10.0f, 20.0f, 30.0f);

  const Vector3 direction(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(
    transform.transformDirection(direction),
    direction
  );
}

TEST(TransformTest, TransformDirectionIgnoresScale) {
  Transform transform;

  transform.scale = Vector3(2.0f, 3.0f, 4.0f);

  const Vector3 direction(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(
    transform.transformDirection(direction),
    direction
  );
}

TEST(TransformTest, InverseTransformDirectionReversesRotation) {
  Transform transform;

  transform.rotation = Vector3(0.3f, 0.7f, 0.2f);

  const Vector3 original(1.0f, 2.0f, 3.0f);

  const Vector3 worldDirection =
    transform.transformDirection(original);

  const Vector3 result =
    transform.inverseTransformDirection(worldDirection);

  EXPECT_NEAR(result.x, original.x, 1e-5f);
  EXPECT_NEAR(result.y, original.y, 1e-5f);
  EXPECT_NEAR(result.z, original.z, 1e-5f);
}

TEST(TransformTest, InverseTransformDirectionIgnoresPositionAndScale) {
  Transform transform;

  transform.position = Vector3(10.0f, 20.0f, 30.0f);
  transform.scale = Vector3(2.0f, 3.0f, 4.0f);

  const Vector3 direction(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(
    transform.inverseTransformDirection(direction),
    direction
  );
}

TEST(TransformTest, TransformDirectionPreservesLength) {
  Transform transform;

  transform.rotation = Vector3(0.5f, 1.0f, 0.25f);

  const Vector3 direction(2.0f, 3.0f, 4.0f);

  const Vector3 result =
    transform.transformDirection(direction);

  EXPECT_NEAR(result.length(), direction.length(), 1e-5f);
}
