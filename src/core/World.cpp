#include "core/World.hpp"

#include <utility>

#include "snapshot/WorldspawnSnapshot.hpp"

namespace game::core {
namespace {

std::unique_ptr<game::snapshot::EntitySnapshot> makeLevelSnapshot(
  const std::vector<game::physics::Brush>& brushes, const RevisionId revision
) {
  std::vector<game::physics::Polygon> faces;
  for (const game::physics::Brush& brush : brushes) {
    faces.insert(
      faces.end(), brush.getFaces().begin(), brush.getFaces().end()
    );
  }

  return std::make_unique<game::snapshot::WorldspawnSnapshot>(
    LEVEL_ENTITY_ID, revision, game::math::Transform(), std::move(faces)
  );
}

}  // namespace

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

void World::setLevel(std::vector<game::physics::Brush> brushes) {
  if (levelBrushes.has_value()) {
    throw std::logic_error("A level is already loaded");
  }

  levelBrushes = std::move(brushes);
  levelRevision = 1;
}

bool World::hasLevel() const noexcept {
  return levelBrushes.has_value();
}

const std::vector<game::physics::Brush>& World::getBrushes() const {
  if (!levelBrushes.has_value()) {
    throw std::logic_error("No level is loaded");
  }

  return *levelBrushes;
}

std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>
World::getFullSnapshot() const {
  std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>> snapshots;
  snapshots.reserve(entities.size() + (levelBrushes.has_value() ? 1U : 0U));

  if (levelBrushes.has_value()) {
    snapshots.push_back(makeLevelSnapshot(*levelBrushes, levelRevision));
  }

  for (const auto& entry : entities) {
    snapshots.push_back(entry.second->createSnapshot());
  }

  return snapshots;
}

SnapshotChanges World::getChangesSince(
  const RevisionMap& knownRevisions
) const {
  SnapshotChanges changes;
  changes.updated.reserve(
    entities.size() + (levelBrushes.has_value() ? 1U : 0U)
  );

  if (levelBrushes.has_value()) {
    const auto known = knownRevisions.find(LEVEL_ENTITY_ID);
    if (known == knownRevisions.end() || known->second != levelRevision) {
      changes.updated.push_back(
        makeLevelSnapshot(*levelBrushes, levelRevision)
      );
    }
  } else if (knownRevisions.find(LEVEL_ENTITY_ID) != knownRevisions.end()) {
    changes.removed.push_back(LEVEL_ENTITY_ID);
  }

  for (const auto& entry : entities) {
    const Entity& entity = *entry.second;
    const auto known = knownRevisions.find(entry.first);

    if (known == knownRevisions.end() ||
        known->second != entity.getRevision()) {
      changes.updated.push_back(entity.createSnapshot());
    }
  }

  for (const auto& known : knownRevisions) {
    if (known.first == LEVEL_ENTITY_ID) {
      continue;
    }
    if (entities.find(known.first) == entities.end()) {
      changes.removed.push_back(known.first);
    }
  }

  return changes;
}

}  // namespace game::core
