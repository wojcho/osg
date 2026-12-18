#include "core/TransformedEntity.hpp"

#include "snapshot/EntitySnapshot.hpp"

namespace game::core {

const math::Transform& TransformedEntity::getTransform() const noexcept {
  return transform;
}

void TransformedEntity::setPosition(
  const game::math::Vector3& position
) noexcept {
  if (transform.position != position) {
    transform.position = position;
    markChanged();
  }
}

void TransformedEntity::setRotation(
  const game::math::Vector3& rotation
) noexcept {
  if (transform.rotation != rotation) {
    transform.rotation = rotation;
    markChanged();
  }
}

void TransformedEntity::setScale(const game::math::Vector3& scale) noexcept {
  if (transform.scale != scale) {
    transform.scale = scale;
    markChanged();
  }
}

std::unique_ptr<game::snapshot::EntitySnapshot>
TransformedEntity::createSnapshot() const {
  return std::make_unique<game::snapshot::EntitySnapshot>(
    getId(), getRevision(), transform
  );
}

}  // namespace game::core
