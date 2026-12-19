#include "simulation/Movement.hpp"

#include <algorithm>
#include <cmath>

#include "core/Player.hpp"
#include "physics/Trace.hpp"
#include "simulation/MovementConstants.hpp"

namespace game::simulation {
namespace {

using game::math::Vector3;
using game::physics::Aabb;
using game::physics::Brush;
using game::physics::traceBox;
using game::physics::TraceResult;

Vector3 clipVelocity(const Vector3& velocity, const Vector3& normal) noexcept {
  const float backoff = velocity.dot(normal);
  Vector3 result = velocity - normal * backoff;

  // Second pass so residual penetration into the plane is removed.
  const float adjust = result.dot(normal);
  if (adjust < 0.0f) {
    result -= normal * adjust;
  }

  return result;
}

bool isWalkable(const Vector3& normal) noexcept {
  return normal.z >= WALKABLE_NORMAL_Z;
}

// Probes a short distance downward. Updates onGround and optionally zeros or
// clips vertical velocity against the ground plane.
void groundCheck(
  const Vector3& position,
  MovementState& state,
  const std::vector<Brush>& brushes,
  const Aabb& hull
) noexcept {
  const Vector3 end(position.x, position.y, position.z - GROUND_TRACE_DISTANCE);
  const TraceResult trace = traceBox(brushes, position, end, hull);

  if (trace.hit() && isWalkable(trace.normal) && !trace.startSolid) {
    state.onGround = true;
    if (state.velocity.z < 0.0f) {
      state.velocity = clipVelocity(state.velocity, trace.normal);
    }
  } else {
    state.onGround = false;
  }
}

void applyFriction(MovementState& state, const float dt) noexcept {
  Vector3 horizontal(state.velocity.x, state.velocity.y, 0.0f);
  const float speed = horizontal.length();

  if (speed < 0.01f) {
    state.velocity.x = 0.0f;
    state.velocity.y = 0.0f;
    return;
  }

  float control = speed < STOP_SPEED ? STOP_SPEED : speed;
  float drop = control * FRICTION * dt;
  float newSpeed = std::max(speed - drop, 0.0f);

  if (newSpeed != speed) {
    newSpeed /= speed;
    state.velocity.x *= newSpeed;
    state.velocity.y *= newSpeed;
  }
}

// On the ground: set horizontal velocity toward the wish direction at
// MOVE_SPEED.
void applyGroundMove(
  MovementState& state, const Vector3& wishDirectionWorld, const float wishSpeed
) noexcept {
  if (!state.onGround) {
    return;
  }

  if (wishSpeed <= 0.0f || wishDirectionWorld.lengthSquared() <= 0.0f) {
    return;
  }

  const Vector3 wish =
    wishDirectionWorld.normalized() * std::min(wishSpeed, MOVE_SPEED);
  state.velocity.x = wish.x;
  state.velocity.y = wish.y;
}

// In the air
void applyAirAcceleration(
  MovementState& state,
  const Vector3& wishDirectionWorld,
  const float wishSpeed,
  const float dt
) noexcept {
  if (wishSpeed <= 0.0f || wishDirectionWorld.lengthSquared() <= 0.0f) {
    return;
  }

  // Limit the desired speed along the air movement direction.
  const float cappedWishSpeed = std::min(wishSpeed, AIR_ACCELERATION_CAP);

  // Project current velocity onto the desired movement direction.
  const float currentSpeed = state.velocity.dot(wishDirectionWorld);

  // How much additional velocity can be gained in this direction?
  const float speedToAdd = cappedWishSpeed - currentSpeed;

  if (speedToAdd <= 0.0f) {
    return;
  }

  // Limit acceleration to the remaining available speed.
  const float accelerationSpeed =
    std::min(speedToAdd, AIR_ACCELERATION * wishSpeed * dt);

  state.velocity += wishDirectionWorld * accelerationSpeed;
}

void slideMove(
  Vector3& position,
  MovementState& state,
  const float dt,
  const std::vector<Brush>& brushes,
  const Aabb& hull
) noexcept {
  Vector3 remaining = state.velocity * dt;

  for (int slide = 0; slide < MAX_COLLISION_SLIDES; ++slide) {
    if (remaining.lengthSquared() <= 0.0f) {
      break;
    }

    const Vector3 end = position + remaining;
    const TraceResult trace = traceBox(brushes, position, end, hull);

    position = trace.endPosition;

    if (!trace.hit()) {
      break;
    }

    state.velocity = clipVelocity(state.velocity, trace.normal);
    remaining = clipVelocity(remaining, trace.normal);
    remaining = remaining * (1.0f - trace.fraction);

    // Stop if velocity is now into the plane we just hit.
    if (state.velocity.dot(trace.normal) > 0.0f) {
      // Already clipped; continue with remaining time.
    }
  }
}

void stepSlideMove(
  Vector3& position,
  MovementState& state,
  const float dt,
  const std::vector<Brush>& brushes,
  const Aabb& hull
) noexcept {
  const Vector3 startPosition = position;

  // First attempt: ordinary collision sliding.
  Vector3 normalPosition = startPosition;
  MovementState normalState = state;

  slideMove(
    normalPosition, normalState, dt, brushes, hull
  );

  // Stepping is only allowed when grounded.
  // This also prevents stepping during a jump.
  if (!state.onGround || state.velocity.z > 0.0f) {
    position = normalPosition;
    state = normalState;
    return;
  }

  // Second attempt: move upward, slide, then move downward.
  Vector3 stepPosition = startPosition;
  MovementState stepState = state;

  const Vector3 stepUp(
    0.0f, 0.0f, STEP_HEIGHT
  );

  const TraceResult upTrace = traceBox(
    brushes,
    startPosition,
    startPosition + stepUp,
    hull
  );

  if (upTrace.startSolid) {
    position = normalPosition;
    state = normalState;
    return;
  }

  // Move to the highest unobstructed position.
  stepPosition = upTrace.endPosition;

  // Perform normal collision sliding from the elevated position.
  slideMove(
    stepPosition, stepState, dt, brushes, hull
  );

  // Find the floor beneath the stepped position.
  const Vector3 stepDown(
    0.0f,
    0.0f,
    STEP_HEIGHT + GROUND_TRACE_DISTANCE
  );

  const TraceResult downTrace = traceBox(
    brushes,
    stepPosition,
    stepPosition - stepDown,
    hull
  );

  // Only accept the step if we land on walkable ground.
  if (!downTrace.hit() ||
      downTrace.startSolid ||
      !isWalkable(downTrace.normal)) {
    position = normalPosition;
    state = normalState;
    return;
  }

  stepPosition = downTrace.endPosition;

  if (stepState.velocity.z < 0.0f) {
    stepState.velocity.z = 0.0f;
  }

  stepState.onGround = true;

  // Compare horizontal movement achieved by both attempts.
  const Vector3 normalDelta = normalPosition - startPosition;
  const Vector3 stepDelta = stepPosition - startPosition;

  const float normalDistanceSquared =
    normalDelta.x * normalDelta.x +
    normalDelta.y * normalDelta.y;

  const float stepDistanceSquared =
    stepDelta.x * stepDelta.x +
    stepDelta.y * stepDelta.y;

  if (stepDistanceSquared > normalDistanceSquared) {
    position = stepPosition;
    state = stepState;
  } else {
    position = normalPosition;
    state = normalState;
  }
}

void clampVelocity(MovementState& state) noexcept {
  const float speed = state.velocity.length();
  if (speed > MAX_VELOCITY) {
    state.velocity *= MAX_VELOCITY / speed;
  }
}

}  // namespace

Aabb playerHull() noexcept {
  const float half = game::core::Player::HULL_WIDTH * 0.5f;
  return Aabb{
    Vector3(-half, -half, 0.0f),
    Vector3(half, half, game::core::Player::HULL_HEIGHT)
  };
}

MovementStepResult stepMovement(
  const Vector3& position,
  const MovementState& previous,
  const Vector3& wishDirection,
  const float bodyYaw,
  const bool jumpPressed,
  const float dt,
  const std::vector<Brush>& brushes
) noexcept {
  if (!std::isfinite(dt) || dt <= 0.0f) {
    return {position, previous};
  }

  const Aabb hull = playerHull();
  MovementState state = previous;
  Vector3 currentPosition = position;

  groundCheck(currentPosition, state, brushes, hull);

  if (state.onGround && jumpPressed) {
    state.velocity.z = JUMP_SPEED;
    state.onGround = false;
  }

  if (!state.onGround) {
    state.velocity.z -= GRAVITY * dt;
  }

  // Horizontal wish in world space (yaw only).
  Vector3 wishWorld = wishDirection;
  wishWorld.z = 0.0f;
  const float wishSpeed = wishWorld.length();
  if (wishSpeed > 0.0f) {
    wishWorld = wishWorld.normalized().rotatedAroundZ(bodyYaw);
  } else {
    wishWorld = Vector3::zero();
  }

  if (state.onGround) {
    applyFriction(state, dt);
    applyGroundMove(state, wishWorld, wishSpeed > 0.0f ? MOVE_SPEED : 0.0f);
  } else {
    applyAirAcceleration(
      state, wishWorld, wishSpeed > 0.0f ? MOVE_SPEED : 0.0f, dt
    );
  }

  clampVelocity(state);
  stepSlideMove(currentPosition, state, dt, brushes, hull);

  // Re-check ground after moving so onGround reflects the new pose.
  groundCheck(currentPosition, state, brushes, hull);

  return {currentPosition, state};
}

}  // namespace game::simulation
