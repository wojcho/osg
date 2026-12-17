#pragma once

#include <vector>

#include "core/Entity.hpp"
#include "physics/Brush.hpp"

namespace game::core {

// Static level geometry. Brushes are fixed at creation and given in world
// space. The entity's transform is always the identity (default, position = Vector3::zero(), rotation = Vector3::zero(), scale = Vector3(1.0f, 1.0f, 1.0f)
// setters are no-ops so the transform cannot be changed (and is ignored by physics and rendering).
class Worldspawn : public Entity {
 public:
  explicit Worldspawn(std::vector<game::physics::Brush> brushes);

  const std::vector<game::physics::Brush>& getBrushes() const noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;

  void setPosition(const game::math::Vector3& position) noexcept override;
  void setRotation(const game::math::Vector3& rotation) noexcept override;
  void setScale(const game::math::Vector3& scale) noexcept override;

 private:
  std::vector<game::physics::Brush> brushes;
};

}  // namespace game::core
