#include "core/Entity.hpp"

#include "snapshot/EntitySnapshot.hpp"

namespace game::core {

EntityId Entity::getId() const noexcept {
  return id;
}

RevisionId Entity::getRevision() const noexcept {
  return revision;
}

std::unique_ptr<game::snapshot::EntitySnapshot> Entity::createSnapshot() const {
  return std::make_unique<game::snapshot::EntitySnapshot>(
    id, revision, transform
  );
}

void Entity::markChanged() noexcept {
  ++revision;
}

const math::Transform& Entity::getTransform() const noexcept {
  return transform;
}

void Entity::setPosition(const game::math::Vector3& position) noexcept {
  if (transform.position != position) {
    transform.position = position;
    markChanged();
  }
}

void Entity::setRotation(const game::math::Vector3& rotation) noexcept {
  if (transform.rotation != rotation) {
    transform.rotation = rotation;
    markChanged();
  }
}

void Entity::setScale(const game::math::Vector3& scale) noexcept {
  if (transform.scale != scale) {
    transform.scale = scale;
    markChanged();
  }
}

}  // namespace game::core
