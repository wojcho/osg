#include "physics/Trace.hpp"

#include <algorithm>
#include <cmath>

namespace game::physics {
namespace {

using game::math::Vector3;

// Clips the path of the box center against one brush, after the method used by
// Quake and Source. Keeps the earliest hit in result.
void clipToBrush(
  const Brush& brush,
  const Vector3& start,
  const Vector3& end,
  const Vector3& halfExtents,
  TraceResult& result
) noexcept {
  float enter = -1.0f;
  float leave = 1.0f;
  Vector3 enterNormal;
  bool startsOutside = false;
  bool endsOutside = false;

  for (const Plane& plane : brush.getPlanes()) {
    // Push the plane out by the box's reach towards it.
    const float reach = std::abs(plane.normal.x) * halfExtents.x +
                        std::abs(plane.normal.y) * halfExtents.y +
                        std::abs(plane.normal.z) * halfExtents.z;
    const float startDistance = plane.signedDistance(start) - reach;
    const float endDistance = plane.signedDistance(end) - reach;

    startsOutside = startsOutside || startDistance > 0.0f;
    endsOutside = endsOutside || endDistance > 0.0f;

    // In front of this plane and not approaching it: cannot hit the brush.
    if (startDistance > 0.0f &&
        (endDistance >= SURFACE_EPSILON || endDistance >= startDistance)) {
      return;
    }

    if (startDistance <= 0.0f && endDistance <= 0.0f) {
      continue;
    }

    if (startDistance > endDistance) {
      const float fraction = std::max(
        (startDistance - SURFACE_EPSILON) / (startDistance - endDistance), 0.0f
      );
      if (fraction > enter) {
        enter = fraction;
        enterNormal = plane.normal;
      }
    } else {
      const float fraction = std::min(
        (startDistance + SURFACE_EPSILON) / (startDistance - endDistance), 1.0f
      );
      leave = std::min(leave, fraction);
    }
  }

  if (!startsOutside) {
    result.startSolid = true;
    if (!endsOutside) {
      result.allSolid = true;
      result.fraction = 0.0f;
      result.normal = Vector3();
    }
    return;
  }

  if (enter >= 0.0f && enter < leave && enter < result.fraction) {
    result.fraction = enter;
    result.normal = enterNormal;
  }
}

}  // namespace

TraceResult traceBox(
  const std::vector<Brush>& brushes,
  const Vector3& start,
  const Vector3& end,
  const Aabb& hull
) noexcept {
  const Vector3 offset = hull.center();
  const Vector3 halfExtents = hull.halfExtents();
  const Vector3 from = start + offset;
  const Vector3 to = end + offset;

  // Everything the box passes through, to skip distant brushes cheaply.
  const Vector3 margin =
    halfExtents + Vector3(SURFACE_EPSILON, SURFACE_EPSILON, SURFACE_EPSILON);
  const Aabb swept{
    Vector3(
      std::min(from.x, to.x), std::min(from.y, to.y), std::min(from.z, to.z)
    ) -
      margin,
    Vector3(
      std::max(from.x, to.x), std::max(from.y, to.y), std::max(from.z, to.z)
    ) +
      margin
  };

  TraceResult result;
  for (const Brush& brush : brushes) {
    if (swept.overlaps(brush.getBounds())) {
      clipToBrush(brush, from, to, halfExtents, result);
    }
    if (result.allSolid) {
      break;
    }
  }

  result.endPosition = start + (end - start) * result.fraction;
  return result;
}

}  // namespace game::physics
