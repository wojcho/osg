#include "physics/Brush.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace game::physics {
namespace {

using game::math::Vector3;

// Geometric tolerance in metres.
constexpr float TOLERANCE = 1e-4f;
// Below this, directions are treated as parallel.
constexpr float PARALLEL = 1e-5f;

bool isFinite(const Vector3& v) {
  return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

bool isBehindAll(
  const std::vector<Plane>& planes, const Vector3& point
) {
  return std::all_of(planes.begin(), planes.end(), [&](const Plane& plane) {
    return plane.signedDistance(point) <= TOLERANCE;
  });
}

// Corners are the points where three faces meet inside all the others.
std::vector<Vector3> findVertices(const std::vector<Plane>& faces) {
  std::vector<Vector3> vertices;

  for (std::size_t i = 0; i < faces.size(); ++i) {
    for (std::size_t j = i + 1; j < faces.size(); ++j) {
      for (std::size_t k = j + 1; k < faces.size(); ++k) {
        const Vector3 jk = faces[j].normal.cross(faces[k].normal);
        const float determinant = faces[i].normal.dot(jk);
        if (std::abs(determinant) < PARALLEL) {
          continue;
        }

        const Vector3 point =
          (jk * faces[i].distance +
           faces[k].normal.cross(faces[i].normal) * faces[j].distance +
           faces[i].normal.cross(faces[j].normal) * faces[k].distance) *
          (1.0f / determinant);

        const bool known = std::any_of(
          vertices.begin(), vertices.end(), [&](const Vector3& vertex) {
            return (vertex - point).length() <= TOLERANCE;
          }
        );
        if (!known && isBehindAll(faces, point)) {
          vertices.push_back(point);
        }
      }
    }
  }

  return vertices;
}

// An open solid extends forever along some line where two faces meet.
bool isUnbounded(const std::vector<Plane>& faces) {
  for (const Plane& first : faces) {
    for (const Plane& second : faces) {
      const Vector3 direction = first.normal.cross(second.normal);
      if (direction.length() < PARALLEL) {
        continue;
      }

      const Vector3 unit = direction.normalized();
      const bool escapes =
        std::all_of(faces.begin(), faces.end(), [&](const Plane& face) {
          return face.normal.dot(unit) <= PARALLEL;
        });
      if (escapes) {
        return true;
      }
    }
  }

  return false;
}

}  // namespace

Brush::Brush(const std::vector<Plane>& faces) {
  for (const Plane& face : faces) {
    const float length = face.normal.length();
    if (!isFinite(face.normal) || !std::isfinite(face.distance) ||
        !std::isfinite(length) || length < PARALLEL) {
      throw std::invalid_argument("Brush plane is invalid");
    }
    planes.push_back({face.normal * (1.0f / length), face.distance / length});
  }

  const std::vector<Vector3> vertices = findVertices(planes);

  // A flat solid has every vertex on one of its planes.
  const bool flat =
    std::any_of(planes.begin(), planes.end(), [&](const Plane& plane) {
      return std::all_of(
        vertices.begin(), vertices.end(), [&](const Vector3& vertex) {
          return std::abs(plane.signedDistance(vertex)) <= TOLERANCE;
        }
      );
    });

  if (vertices.size() < 4 || flat || isUnbounded(planes)) {
    throw std::invalid_argument("Brush planes do not enclose a volume");
  }

  bounds = {vertices.front(), vertices.front()};
  for (const Vector3& v : vertices) {
    bounds.mins = {
      std::min(bounds.mins.x, v.x), std::min(bounds.mins.y, v.y),
      std::min(bounds.mins.z, v.z)
    };
    bounds.maxs = {
      std::max(bounds.maxs.x, v.x), std::max(bounds.maxs.y, v.y),
      std::max(bounds.maxs.z, v.z)
    };
  }

  buildFaces(vertices);  // Must run before bevels are added.
  addBevels(vertices);
}

Brush Brush::box(
  const Vector3& center, const Vector3& dimensions, const Vector3& rotation
) {
  const Vector3 axes[] = {
    Vector3::right().rotatedBy(rotation),
    Vector3::forward().rotatedBy(rotation), Vector3::up().rotatedBy(rotation)
  };
  const float sizes[] = {dimensions.x, dimensions.y, dimensions.z};

  std::vector<Plane> faces;
  for (std::size_t i = 0; i < 3; ++i) {
    const float half = sizes[i] * 0.5f;
    faces.push_back({axes[i], axes[i].dot(center) + half});
    faces.push_back({axes[i] * -1.0f, -axes[i].dot(center) + half});
  }

  return Brush(faces);
}

const std::vector<Plane>& Brush::getPlanes() const noexcept {
  return planes;
}

const std::vector<Polygon>& Brush::getFaces() const noexcept {
  return polygons;
}

const Aabb& Brush::getBounds() const noexcept {
  return bounds;
}

void Brush::buildFaces(const std::vector<Vector3>& vertices) {
  for (const Plane& plane : planes) {
    const bool repeated = std::any_of(
      polygons.begin(), polygons.end(), [&](const Polygon& face) {
        return face.normal.dot(plane.normal) > 1.0f - 1e-6f &&
               std::abs(plane.signedDistance(face.vertices.front())) <=
                 TOLERANCE;
      }
    );
    if (repeated) {
      continue;
    }

    Polygon face{{}, plane.normal};
    Vector3 center;
    for (const Vector3& vertex : vertices) {
      if (std::abs(plane.signedDistance(vertex)) <= TOLERANCE) {
        face.vertices.push_back(vertex);
        center += vertex;
      }
    }
    // A redundant plane touches the solid in at most an edge.
    if (face.vertices.size() < 3) {
      continue;
    }
    center = center * (1.0f / static_cast<float>(face.vertices.size()));

    // Order the corners by angle around the face center.
    const Vector3 u = (face.vertices.front() - center).normalized();
    const Vector3 v = plane.normal.cross(u);
    const auto angle = [&](const Vector3& point) {
      return std::atan2((point - center).dot(v), (point - center).dot(u));
    };
    std::sort(
      face.vertices.begin(), face.vertices.end(),
      [&](const Vector3& a, const Vector3& b) { return angle(a) < angle(b); }
    );

    polygons.push_back(std::move(face));
  }
}

// Sweeping a box against a brush is the same as sweeping a point against the
// brush grown by the box. That shape has faces the brush lacks: ones facing
// along the world axes, and ones along brush edges. Without them a box would
// collide with empty space near sharp corners.
void Brush::addBevels(const std::vector<Vector3>& vertices) {
  const Vector3 axes[] = {
    Vector3::right(), Vector3::forward(), Vector3::up()
  };

  addPlaneIfNew({axes[0], bounds.maxs.x});
  addPlaneIfNew({axes[0] * -1.0f, -bounds.mins.x});
  addPlaneIfNew({axes[1], bounds.maxs.y});
  addPlaneIfNew({axes[1] * -1.0f, -bounds.mins.y});
  addPlaneIfNew({axes[2], bounds.maxs.z});
  addPlaneIfNew({axes[2] * -1.0f, -bounds.mins.z});

  // Every pair of vertices is tried, which covers all edges. A pair that is
  // not an edge only yields a plane if it also touches the brush from outside.
  for (std::size_t i = 0; i < vertices.size(); ++i) {
    for (std::size_t j = i + 1; j < vertices.size(); ++j) {
      const Vector3 edge = (vertices[j] - vertices[i]).normalized();

      for (const Vector3& axis : axes) {
        const Vector3 cross = edge.cross(axis);
        if (cross.length() < 1e-3f) {
          continue;
        }

        for (const float sign : {1.0f, -1.0f}) {
          const Vector3 normal = cross.normalized() * sign;
          const Plane plane{normal, normal.dot(vertices[i])};
          const bool supporting = std::all_of(
            vertices.begin(), vertices.end(), [&](const Vector3& vertex) {
              return plane.signedDistance(vertex) <= TOLERANCE;
            }
          );
          if (supporting) {
            addPlaneIfNew(plane);
          }
        }
      }
    }
  }
}

void Brush::addPlaneIfNew(const Plane& plane) {
  const bool known =
    std::any_of(planes.begin(), planes.end(), [&](const Plane& other) {
      return other.normal.dot(plane.normal) > 1.0f - 1e-6f &&
             std::abs(other.distance - plane.distance) <= TOLERANCE;
    });
  if (!known) {
    planes.push_back(plane);
  }
}

}  // namespace game::physics
