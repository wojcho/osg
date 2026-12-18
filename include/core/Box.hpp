#pragma once

#include "core/TransformedEntity.hpp"

namespace game::core {

class Box : public TransformedEntity {
 public:
  explicit Box(
    const game::math::Vector3& dimensions =
      game::math::Vector3(1.0f, 1.0f, 1.0f)
  );

  const game::math::Vector3& getDimensions() const noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;

 private:
  // Full side lengths of the box in local space, not half-extents.
  //
  // For example, dimensions (2, 4, 6) describe a box with
  // side lengths 2, 4, and 6, centered around its local origin.
  //
  // The entity's Transform::scale can further scale these dimensions.
  game::math::Vector3 dimensions;
};

}  // namespace game::core
