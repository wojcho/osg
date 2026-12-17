#pragma once

#include <vector>

#include "core/Entity.hpp"
#include "physics/Brush.hpp"

namespace game::core {

// Static level geometry. Brushes are fixed at creation and given in world space: the entity's transform does not apply.
class Worldspawn : public Entity {
 public:
  explicit Worldspawn(std::vector<game::physics::Brush> brushes);

  const std::vector<game::physics::Brush>& getBrushes() const noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;

 private:
  std::vector<game::physics::Brush> brushes;
};

}  // namespace game::core
