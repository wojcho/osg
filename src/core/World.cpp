#include "core/World.hpp"

#include <algorithm>

namespace game::core {

Entity* World::getEntity(EntityId id) noexcept {
  const auto it = entities.find(id);

  if (it == entities.end()) {
    return nullptr;
  }

  return it->second.get();
}

const Entity* World::getEntity(EntityId id) const noexcept {
  const auto it = entities.find(id);

  if (it == entities.end()) {
    return nullptr;
  }

  return it->second.get();
}

bool World::removeEntity(EntityId id) noexcept {
  return entities.erase(id) > 0;
}

std::size_t World::getEntityCount() const noexcept {
  return entities.size();
}

std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>
World::getFullSnapshot() const {
  std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>> snapshots;
  snapshots.reserve(entities.size());

  for (const auto& entry : entities) {
    snapshots.push_back(entry.second->createSnapshot());
  }

  return snapshots;
}

SnapshotChanges World::getChangesSince(
  const RevisionMap& knownRevisions
) const {
  SnapshotChanges changes;
  changes.updated.reserve(entities.size());

  for (const auto& entry : entities) {
    const Entity& entity = *entry.second;
    const auto known = knownRevisions.find(entry.first);

    if (known == knownRevisions.end() ||
        known->second != entity.getRevision()) {
      changes.updated.push_back(entity.createSnapshot());
    }
  }

  for (const auto& known : knownRevisions) {
    if (entities.find(known.first) == entities.end()) {
      changes.removed.push_back(known.first);
    }
  }

  return changes;
}

}  // namespace game::core
