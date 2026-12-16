#include "core/World.hpp"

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

}  // namespace game::core
