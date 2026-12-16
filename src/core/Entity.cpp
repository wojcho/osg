#include "core/Entity.hpp"

namespace game::core {

EntityId Entity::getId() const noexcept {
  return id;
}

const math::Transform& Entity::getTransform() const noexcept {
  return transform;
}

void Entity::setPosition(const game::math::Vector3& position) noexcept {
  transform.position = position;
}

void Entity::setRotation(const game::math::Vector3& rotation) noexcept {
  transform.rotation = rotation;
}

void Entity::setScale(const game::math::Vector3& scale) noexcept {
  transform.scale = scale;
}

}  // namespace game::core
