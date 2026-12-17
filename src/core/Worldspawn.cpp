#include "core/Worldspawn.hpp"

#include <utility>

#include "snapshot/WorldspawnSnapshot.hpp"

namespace game::core {

Worldspawn::Worldspawn(std::vector<game::physics::Brush> newBrushes)
  : brushes(std::move(newBrushes)) {
}

const std::vector<game::physics::Brush>&
Worldspawn::getBrushes() const noexcept {
  return brushes;
}

std::unique_ptr<game::snapshot::EntitySnapshot>
Worldspawn::createSnapshot() const {
  std::vector<game::physics::Polygon> faces;
  for (const game::physics::Brush& brush : brushes) {
    faces.insert(
      faces.end(), brush.getFaces().begin(), brush.getFaces().end()
    );
  }

  return std::make_unique<game::snapshot::WorldspawnSnapshot>(
    getId(), getRevision(), getTransform(), std::move(faces)
  );
}

}  // namespace game::core
