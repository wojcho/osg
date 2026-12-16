#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>

#include "math/Vector3.hpp"
#include "math/Constants.hpp"

using game::math::Vector3;
using game::math::HALF_PI;

TEST(Vector3Test, DefaultConstructorCreatesZeroVector) {
  const Vector3 vector;

  EXPECT_FLOAT_EQ(vector.x, 0.0f);
  EXPECT_FLOAT_EQ(vector.y, 0.0f);
  EXPECT_FLOAT_EQ(vector.z, 0.0f);
}

TEST(Vector3Test, ConstructorSetsCoordinates) {
  const Vector3 vector(1.0f, 2.0f, 3.0f);

  EXPECT_FLOAT_EQ(vector.x, 1.0f);
  EXPECT_FLOAT_EQ(vector.y, 2.0f);
  EXPECT_FLOAT_EQ(vector.z, 3.0f);
}

TEST(Vector3Test, Addition) {
  const Vector3 result = Vector3(1.0f, 2.0f, 3.0f) + Vector3(4.0f, 5.0f, 6.0f);

  EXPECT_FLOAT_EQ(result.x, 5.0f);
  EXPECT_FLOAT_EQ(result.y, 7.0f);
  EXPECT_FLOAT_EQ(result.z, 9.0f);
}

TEST(Vector3Test, Subtraction) {
  const Vector3 result = Vector3(4.0f, 5.0f, 6.0f) - Vector3(1.0f, 2.0f, 3.0f);

  EXPECT_FLOAT_EQ(result.x, 3.0f);
  EXPECT_FLOAT_EQ(result.y, 3.0f);
  EXPECT_FLOAT_EQ(result.z, 3.0f);
}

TEST(Vector3Test, ScalarMultiplication) {
  const Vector3 result = Vector3(1.0f, 2.0f, 3.0f) * 2.0f;

  EXPECT_FLOAT_EQ(result.x, 2.0f);
  EXPECT_FLOAT_EQ(result.y, 4.0f);
  EXPECT_FLOAT_EQ(result.z, 6.0f);
}

TEST(Vector3Test, ScalarMultiplicationFromLeft) {
  const Vector3 result = 2.0f * Vector3(1.0f, 2.0f, 3.0f);

  EXPECT_FLOAT_EQ(result.x, 2.0f);
  EXPECT_FLOAT_EQ(result.y, 4.0f);
  EXPECT_FLOAT_EQ(result.z, 6.0f);
}

TEST(Vector3Test, ScalarDivision) {
  const Vector3 result = Vector3(2.0f, 4.0f, 6.0f) / 2.0f;

  EXPECT_FLOAT_EQ(result.x, 1.0f);
  EXPECT_FLOAT_EQ(result.y, 2.0f);
  EXPECT_FLOAT_EQ(result.z, 3.0f);
}

TEST(Vector3Test, DivisionByZeroSpecialValue) {
  EXPECT_EQ(
    Vector3(1.0f, 2.0f, 3.0f) / 0.0f, Vector3(INFINITY, INFINITY, INFINITY)
  );
}

TEST(Vector3Test, AdditionAssignment) {
  Vector3 vector(1.0f, 2.0f, 3.0f);
  vector += Vector3(4.0f, 5.0f, 6.0f);

  EXPECT_EQ(vector, Vector3(5.0f, 7.0f, 9.0f));
}

TEST(Vector3Test, SubtractionAssignment) {
  Vector3 vector(4.0f, 5.0f, 6.0f);
  vector -= Vector3(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(vector, Vector3(3.0f, 3.0f, 3.0f));
}

TEST(Vector3Test, MultiplicationAssignment) {
  Vector3 vector(1.0f, 2.0f, 3.0f);
  vector *= 2.0f;

  EXPECT_EQ(vector, Vector3(2.0f, 4.0f, 6.0f));
}

TEST(Vector3Test, DivisionAssignment) {
  Vector3 vector(2.0f, 4.0f, 6.0f);
  vector /= 2.0f;

  EXPECT_EQ(vector, Vector3(1.0f, 2.0f, 3.0f));
}

TEST(Vector3Test, DivisionAssignmentByZeroSpecialValue) {
  Vector3 vector(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(vector /= 0.0f, Vector3(INFINITY, INFINITY, INFINITY));
}

TEST(Vector3Test, Equality) {
  EXPECT_EQ(Vector3(1.0f, 2.0f, 3.0f), Vector3(1.0f, 2.0f, 3.0f));
}

TEST(Vector3Test, Inequality) {
  EXPECT_NE(Vector3(1.0f, 2.0f, 3.0f), Vector3(1.0f, 2.0f, 4.0f));
}

TEST(Vector3Test, DotProduct) {
  const float result = Vector3(1.0f, 2.0f, 3.0f).dot(Vector3(4.0f, 5.0f, 6.0f));

  EXPECT_FLOAT_EQ(result, 32.0f);
}

TEST(Vector3Test, CrossProduct) {
  const Vector3 result =
    Vector3(1.0f, 0.0f, 0.0f).cross(Vector3(0.0f, 1.0f, 0.0f));

  EXPECT_EQ(result, Vector3(0.0f, 0.0f, 1.0f));
}

TEST(Vector3Test, LengthSquared) {
  EXPECT_FLOAT_EQ(Vector3(2.0f, 3.0f, 6.0f).lengthSquared(), 49.0f);
}

TEST(Vector3Test, Length) {
  EXPECT_FLOAT_EQ(Vector3(2.0f, 3.0f, 6.0f).length(), 7.0f);
}

TEST(Vector3Test, Normalization) {
  const Vector3 result = Vector3(0.0f, 3.0f, 4.0f).normalized();

  EXPECT_NEAR(result.x, 0.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.6f, 1e-6f);
  EXPECT_NEAR(result.z, 0.8f, 1e-6f);
  EXPECT_NEAR(result.length(), 1.0f, 1e-6f);
}

TEST(Vector3Test, NormalizationOfZeroVectorReturnsZero) {
  EXPECT_EQ(Vector3::zero().normalized(), Vector3::zero());
}

TEST(Vector3Test, NormalizationOfVerySmallVectorReturnsZero) {
  EXPECT_EQ(Vector3(1e-8f, 0.0f, 0.0f).normalized(), Vector3::zero());
}

TEST(Vector3Test, StandardDirectionVectors) {
  EXPECT_EQ(Vector3::zero(), Vector3(0.0f, 0.0f, 0.0f));
  EXPECT_EQ(Vector3::up(), Vector3(0.0f, 0.0f, 1.0f));
  EXPECT_EQ(Vector3::right(), Vector3(1.0f, 0.0f, 0.0f));
  EXPECT_EQ(Vector3::forward(), Vector3(0.0f, 1.0f, 0.0f));
}

TEST(Vector3Test, RotationAroundXAxis) {
  const Vector3 result =
    Vector3(0.0f, 1.0f, 0.0f).rotatedAroundX(HALF_PI);

  EXPECT_NEAR(result.x, 0.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.0f, 1e-6f);
  EXPECT_NEAR(result.z, 1.0f, 1e-6f);
}

TEST(Vector3Test, RotationAroundYAxis) {
  const Vector3 result =
    Vector3(1.0f, 0.0f, 0.0f).rotatedAroundY(HALF_PI);

  EXPECT_NEAR(result.x, 0.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.0f, 1e-6f);
  EXPECT_NEAR(result.z, -1.0f, 1e-6f);
}

TEST(Vector3Test, RotationAroundZAxis) {
  const Vector3 result =
    Vector3(1.0f, 0.0f, 0.0f).rotatedAroundZ(HALF_PI);

  EXPECT_NEAR(result.x, 0.0f, 1e-6f);
  EXPECT_NEAR(result.y, 1.0f, 1e-6f);
  EXPECT_NEAR(result.z, 0.0f, 1e-6f);
}

TEST(Vector3Test, ZeroRotationDoesNotChangeVector) {
  const Vector3 vector(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(vector.rotatedAroundX(0.0f), vector);
  EXPECT_EQ(vector.rotatedAroundY(0.0f), vector);
  EXPECT_EQ(vector.rotatedAroundZ(0.0f), vector);
}

TEST(Vector3Test, RotationPreservesVectorLength) {
  const Vector3 vector(2.0f, 3.0f, 4.0f);

  const Vector3 result = vector.rotatedBy(
    Vector3(0.5f, 1.0f, 0.25f)
  );

  EXPECT_NEAR(result.length(), vector.length(), 1e-5f);
}

TEST(Vector3Test, EulerPitchPositivePointsForwardDownward) {
  const Vector3 forward = Vector3::forward();

  const Vector3 result = forward.rotatedBy(
    Vector3(HALF_PI, 0.0f, 0.0f)
  );

  EXPECT_NEAR(result.x, 0.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.0f, 1e-6f);
  EXPECT_NEAR(result.z, -1.0f, 1e-6f);
}

TEST(Vector3Test, EulerYawPositiveTurnsForwardLeft) {
  const Vector3 result = Vector3::forward().rotatedBy(
    Vector3(0.0f, HALF_PI, 0.0f)
  );

  EXPECT_NEAR(result.x, -1.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.0f, 1e-6f);
  EXPECT_NEAR(result.z, 0.0f, 1e-6f);
}

TEST(Vector3Test, EulerRollPositiveMovesRightDownward) {
  const Vector3 result = Vector3::right().rotatedBy(
    Vector3(0.0f, 0.0f, HALF_PI)
  );

  EXPECT_NEAR(result.x, 0.0f, 1e-6f);
  EXPECT_NEAR(result.y, 0.0f, 1e-6f);
  EXPECT_NEAR(result.z, -1.0f, 1e-6f);
}

TEST(Vector3Test, EulerZeroRotationDoesNotChangeVector) {
  const Vector3 vector(1.0f, 2.0f, 3.0f);

  EXPECT_EQ(
    vector.rotatedBy(Vector3::zero()),
    vector
  );
}

TEST(Vector3Test, EulerRotationMatchesDocumentedOrder) {
  const Vector3 vector(1.0f, 2.0f, 3.0f);
  const Vector3 rotation(0.3f, 0.7f, 0.2f);

  const Vector3 expected =
    vector.rotatedAroundY(rotation.z)
          .rotatedAroundX(-rotation.x)
          .rotatedAroundZ(rotation.y);

  const Vector3 result = vector.rotatedBy(rotation);

  EXPECT_NEAR(result.x, expected.x, 1e-6f);
  EXPECT_NEAR(result.y, expected.y, 1e-6f);
  EXPECT_NEAR(result.z, expected.z, 1e-6f);
}
