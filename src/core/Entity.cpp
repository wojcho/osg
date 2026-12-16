#include "core/Entity.hpp"

namespace game::core {

EntityId Entity::getId() const noexcept {
  return id;
}

const math::Transform& Entity::getTransform() const noexcept {
  return transform;
}

math::Transform& Entity::getTransform() noexcept {
  return transform;
}

}  // namespace game::core
