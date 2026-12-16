#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>

#include "math/Vector3.hpp"

using game::math::Vector3;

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
