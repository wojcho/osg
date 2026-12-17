#pragma once

#include <vector>

#include "math/Vector3.hpp"
#include "physics/Aabb.hpp"
#include "physics/Brush.hpp"

namespace game::physics {

// A sweep stops this far (in metres) short of the surface it hits, so that the
// next sweep does not start inside it.
inline constexpr float SURFACE_EPSILON = 0.001f;

struct TraceResult {
  // Part of the path travelled before a hit, from 0 to 1. 1 means no hit.
  float fraction = 1.0f;
  // Hull origin where the sweep stopped.
  game::math::Vector3 endPosition;
  // Normal of the plane that was hit; zero if there was no hit. It may be a
  // bevel plane, when the hull hits an edge or corner.
  game::math::Vector3 normal;
  // The hull overlapped or touched a brush at the start.
  bool startSolid = false;
  // The whole path was inside a brush. fraction is then 0.
  bool allSolid = false;

  bool hit() const noexcept {
    return fraction < 1.0f;
  }
};

// Sweeps a box from start to end and reports the first contact. `hull` is
// relative to the position, so a player with its origin at the feet has
// mins.z == 0. A zero-sized hull traces a ray. A brush that the hull starts
// inside does not block it from moving out.
TraceResult traceBox(
  const std::vector<Brush>& brushes,
  const game::math::Vector3& start,
  const game::math::Vector3& end,
  const Aabb& hull
) noexcept;

}  // namespace game::physics
