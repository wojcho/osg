#include "core/Entity.hpp"

#include "math/Transform.hpp"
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
    id, revision, game::math::Transform()
  );
}

void Entity::markChanged() noexcept {
  ++revision;
}

}  // namespace game::core
