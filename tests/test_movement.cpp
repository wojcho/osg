#include <gtest/gtest.h>

#include <cmath>
#include <vector>

#include "math/Constants.hpp"
#include "math/Vector3.hpp"
#include "physics/Brush.hpp"
#include "simulation/Movement.hpp"
#include "simulation/MovementConstants.hpp"

using game::math::Vector3;
using game::physics::Brush;
using game::simulation::MovementState;
using game::simulation::MovementStepResult;
using game::simulation::playerHull;
using game::simulation::stepMovement;
using game::simulation::GRAVITY;
using game::simulation::JUMP_SPEED;
using game::simulation::MOVE_SPEED;

namespace {

std::vector<Brush> flatFloor() {
  return {Brush::box({0, 0, -0.5f}, {40, 40, 1})};
}

std::vector<Brush> floorWithWall() {
  return {
    Brush::box({0, 0, -0.5f}, {40, 40, 1}),
    // Wall across +Y, face at y = 2.
    Brush::box({0, 3.0f, 1.5f}, {10, 2.0f, 3})
  };
}

}  // namespace

TEST(MovementTest, PlayerHullHasFeetAtOrigin) {
  const auto hull = playerHull();

  EXPECT_FLOAT_EQ(hull.mins.z, 0.0f);
  EXPECT_GT(hull.maxs.z, hull.mins.z);
  EXPECT_NEAR(hull.mins.x, -hull.maxs.x, 1e-5f);
  EXPECT_NEAR(hull.mins.y, -hull.maxs.y, 1e-5f);
}

TEST(MovementTest, ZeroDtLeavesStateUnchanged) {
  const Vector3 position(1, 2, 3);
  const MovementState state{Vector3(4, 5, 6), true};

  const auto result =
    stepMovement(position, state, Vector3::forward(), 0.0f, false, 0.0f, {});

  EXPECT_EQ(result.position, position);
  EXPECT_EQ(result.state.velocity, state.velocity);
  EXPECT_EQ(result.state.onGround, state.onGround);
}

TEST(MovementTest, FallsUnderGravityWhenAirborne) {
  const auto brushes = flatFloor();
  // Start high above the floor.
  const Vector3 start(0, 0, 10);
  const MovementState airborne{Vector3::zero(), false};

  const float dt = 0.1f;
  const auto result =
    stepMovement(start, airborne, Vector3::zero(), 0.0f, false, dt, brushes);

  EXPECT_FALSE(result.state.onGround);
  EXPECT_NEAR(result.state.velocity.z, -GRAVITY * dt, 1e-4f);
  EXPECT_LT(result.position.z, start.z);
}

TEST(MovementTest, LandsOnFloorAndStopsFalling) {
  const auto brushes = flatFloor();
  // Slightly above the floor, falling.
  Vector3 position(0, 0, 0.5f);
  MovementState state{Vector3(0, 0, -5.0f), false};

  // Several ticks to settle.
  for (int i = 0; i < 30; ++i) {
    const auto result = stepMovement(
      position, state, Vector3::zero(), 0.0f, false, 1.0f / 66.0f, brushes
    );
    position = result.position;
    state = result.state;
  }

  EXPECT_TRUE(state.onGround);
  // SURFACE_EPSILON keeps the hull slightly above the plane.
  EXPECT_NEAR(position.z, 0.0f, 0.08f);
  EXPECT_NEAR(state.velocity.z, 0.0f, 0.1f);
}

TEST(MovementTest, WalksForwardOnGround) {
  const auto brushes = flatFloor();
  Vector3 position(0, 0, 0.01f);
  MovementState state{Vector3::zero(), true};

  const float dt = 0.1f;
  const auto result = stepMovement(
    position, state, Vector3::forward(), 0.0f, false, dt, brushes
  );

  EXPECT_TRUE(result.state.onGround);
  EXPECT_NEAR(result.state.velocity.y, MOVE_SPEED, 0.15f);
  EXPECT_NEAR(result.state.velocity.x, 0.0f, 0.05f);
  EXPECT_GT(result.position.y, position.y);
}

TEST(MovementTest, MovementRespectsBodyYaw) {
  const auto brushes = flatFloor();
  Vector3 position(0, 0, 0.01f);
  MovementState state{Vector3::zero(), true};

  // Face -X (yaw = +pi/2) and walk "forward".
  const auto result = stepMovement(
    position, state, Vector3::forward(), game::math::HALF_PI, false, 0.1f,
    brushes
  );

  EXPECT_NEAR(result.state.velocity.x, -MOVE_SPEED, 0.15f);
  EXPECT_NEAR(result.state.velocity.y, 0.0f, 0.15f);
}

TEST(MovementTest, JumpGivesUpwardVelocityWhenGrounded) {
  const auto brushes = flatFloor();
  Vector3 position(0, 0, 0.01f);
  MovementState state{Vector3::zero(), true};

  const auto result = stepMovement(
    position, state, Vector3::zero(), 0.0f, true, 1.0f / 66.0f, brushes
  );

  EXPECT_FALSE(result.state.onGround);
  // Jump is applied then gravity for the same tick.
  const float expected = JUMP_SPEED - GRAVITY * (1.0f / 66.0f);
  EXPECT_NEAR(result.state.velocity.z, expected, 0.05f);
}

TEST(MovementTest, JumpDoesNothingWhenAirborne) {
  const auto brushes = flatFloor();
  Vector3 position(0, 0, 5.0f);
  MovementState state{Vector3::zero(), false};

  const auto result = stepMovement(
    position, state, Vector3::zero(), 0.0f, true, 1.0f / 66.0f, brushes
  );

  // Gravity still applied; no jump boost from air.
  EXPECT_LT(result.state.velocity.z, 0.0f);
}

TEST(MovementTest, StopsAgainstWall) {
  const auto brushes = floorWithWall();
  Vector3 position(0, 0, 0.01f);
  MovementState state{Vector3::zero(), true};

  // Walk toward the wall for long enough to hit it.
  for (int i = 0; i < 60; ++i) {
    const auto result = stepMovement(
      position, state, Vector3::forward(), 0.0f, false, 1.0f / 66.0f, brushes
    );
    position = result.position;
    state = result.state;
  }

  // Should not pass through the wall face at y ≈ 2.
  EXPECT_LT(position.y, 2.2f);
  EXPECT_TRUE(state.onGround);
}

TEST(MovementTest, FrictionSlowsHorizontalSpeedWithoutInput) {
  const auto brushes = flatFloor();
  Vector3 position(0, 0, 0.01f);
  MovementState state{Vector3(0, MOVE_SPEED, 0), true};

  const auto result = stepMovement(
    position, state, Vector3::zero(), 0.0f, false, 0.2f, brushes
  );

  const float horizontal = std::sqrt(
    result.state.velocity.x * result.state.velocity.x +
    result.state.velocity.y * result.state.velocity.y
  );
  EXPECT_LT(horizontal, MOVE_SPEED);
}
