#include "core/Box.hpp"

#include <cmath>
#include <stdexcept>

#include "snapshot/BoxSnapshot.hpp"

namespace game::core {

Box::Box(const game::math::Vector3& newDimensions) : dimensions(newDimensions) {
  if (!std::isfinite(dimensions.x) || !std::isfinite(dimensions.y) ||
      !std::isfinite(dimensions.z) || dimensions.x <= 0.0f ||
      dimensions.y <= 0.0f || dimensions.z <= 0.0f) {
    throw std::invalid_argument("Box dimensions must be finite and positive");
  }
}

const game::math::Vector3& Box::getDimensions() const noexcept {
  return dimensions;
}

std::unique_ptr<game::snapshot::EntitySnapshot> Box::createSnapshot() const {
  return std::make_unique<game::snapshot::BoxSnapshot>(
    getId(), getRevision(), getTransform(), dimensions
  );
}

}  // namespace game::core
