#pragma once

#include <memory>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "core/Entity.hpp"
#include "physics/Brush.hpp"
#include "snapshot/EntitySnapshot.hpp"

namespace game::core {

// Reserved for the level geometry snapshot. Ordinary entities start at 1.
inline constexpr EntityId LEVEL_ENTITY_ID = 0;

using RevisionMap = std::unordered_map<EntityId, RevisionId>;

struct SnapshotChanges {
  std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>> updated;
  std::vector<EntityId> removed;
};

class World {
 public:
  World() = default;

  World(const World&) = delete;
  World& operator=(const World&) = delete;

  World(World&&) = delete;
  World& operator=(World&&) = delete;

  template <typename T = Entity, typename... Args>
  T& createEntity(Args&&... args);

  Entity* getEntity(EntityId id) noexcept;
  const Entity* getEntity(EntityId id) const noexcept;

  // Calls function(T&) for every entity of type T, in no particular order.
  // The function must not add or remove entities.
  template <typename T, typename Function>
  void forEach(Function&& function);

  bool removeEntity(EntityId id) noexcept;

  std::size_t getEntityCount() const noexcept;

  // Level geometry (world-space brushes). At most one level.
  // Throws std::logic_error if a level is already present.
  void setLevel(std::vector<game::physics::Brush> brushes);

  bool hasLevel() const noexcept;
  const std::vector<game::physics::Brush>& getBrushes() const;

  std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>
  getFullSnapshot() const;

  SnapshotChanges getChangesSince(const RevisionMap& knownRevisions) const;

 private:
  EntityId nextEntityId = 1;

  std::unordered_map<EntityId, std::unique_ptr<Entity>> entities;

  std::optional<std::vector<game::physics::Brush>> levelBrushes;
  RevisionId levelRevision = 0;
};

template <typename T, typename... Args>
T& World::createEntity(Args&&... args) {
  static_assert(std::is_base_of_v<Entity, T>, "T must derive from Entity");

  auto entity = std::make_unique<T>(std::forward<Args>(args)...);

  if (nextEntityId == 0) {
    throw std::overflow_error("Entity ID space exhausted");
  }

  entity->id = nextEntityId++;

  T& reference = *entity;

  entities.emplace(reference.getId(), std::move(entity));

  return reference;
}

template <typename T, typename Function>
void World::forEach(Function&& function) {
  for (auto& entry : entities) {
    if (auto* entity = dynamic_cast<T*>(entry.second.get())) {
      function(*entity);
    }
  }
}

}  // namespace game::core
