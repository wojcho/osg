#pragma once

namespace game::simulation {

// All movement tuning is set here. Units are metres and seconds.

// Horizontal walk speed on the ground.
inline constexpr float MOVE_SPEED = 3.0f;

// Safety clamp on velocity magnitude.
inline constexpr float MAX_VELOCITY = 50.0f;

// Downward acceleration when airborne.
inline constexpr float GRAVITY = 20.0f;

// Upward speed applied on jump.
inline constexpr float JUMP_SPEED = 7.5f;

// Ground friction coefficient (Quake-style).
inline constexpr float FRICTION = 6.0f;

// Speed below which horizontal velocity is cleared on the ground.
inline constexpr float STOP_SPEED = 1.0f;

// Minimum upward component of a surface normal to count as walkable ground
// (~45 degrees).
inline constexpr float WALKABLE_NORMAL_Z = 0.7f;

// How far below the feet to probe for ground, in metres.
inline constexpr float GROUND_TRACE_DISTANCE = 0.08f;

// Maximum number of collision slides per movement step.
inline constexpr int MAX_COLLISION_SLIDES = 4;

// Air acceleration coefficient.
inline constexpr float AIR_ACCELERATION = 2.5f;

// Maximum desired speed used by the air-acceleration projection.
inline constexpr float AIR_ACCELERATION_CAP = 3.0f;

// Maximum height of an obstacle the player can step onto.
inline constexpr float STEP_HEIGHT = 0.45f;

}  // namespace game::simulation
