#pragma once

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <utility>

#include "core/Entity.hpp"

namespace game::core {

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

  bool removeEntity(EntityId id) noexcept;

  std::size_t getEntityCount() const noexcept;

 private:
  EntityId nextEntityId = 1;

  std::unordered_map<EntityId, std::unique_ptr<Entity>> entities;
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

}  // namespace game::core
