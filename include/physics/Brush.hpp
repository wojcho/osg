#pragma once

#include <vector>

#include "math/Vector3.hpp"
#include "physics/Aabb.hpp"
#include "physics/Plane.hpp"
#include "physics/Polygon.hpp"

namespace game::physics {

// An immutable closed convex solid.
class Brush {
 public:
  // Normals need not be unit length. Throws std::invalid_argument if the planes
  // do not enclose a finite volume or contain invalid values.
  explicit Brush(const std::vector<Plane>& faces);

  // A box of full side lengths `dimensions`, rotated about its center.
  // Rotation follows Vector3::rotatedBy().
  static Brush box(
    const game::math::Vector3& center,
    const game::math::Vector3& dimensions,
    const game::math::Vector3& rotation = game::math::Vector3()
  );

  // The faces followed by the bevel planes used for box sweeps.
  const std::vector<Plane>& getPlanes() const noexcept;

  // The visible surface, without bevels.
  const std::vector<Polygon>& getFaces() const noexcept;

  const Aabb& getBounds() const noexcept;

 private:
  void buildFaces(const std::vector<game::math::Vector3>& vertices);
  void addBevels(const std::vector<game::math::Vector3>& vertices);
  void addPlaneIfNew(const Plane& plane);

  std::vector<Plane> planes;
  std::vector<Polygon> polygons;
  Aabb bounds;
};

}  // namespace game::physics
