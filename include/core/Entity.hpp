#pragma once

#include <cstdint>

#include "math/Transform.hpp"

namespace game::core {

using EntityId = std::uint64_t;

class World;

class Entity {
 public:
  virtual ~Entity() = default;

  EntityId getId() const noexcept;

  const game::math::Transform& getTransform() const noexcept;

  void setPosition(const game::math::Vector3& position) noexcept;
  void setRotation(const game::math::Vector3& rotation) noexcept;
  void setScale(const game::math::Vector3& scale) noexcept;

 private:
  friend class World;

  EntityId id = 0;
  game::math::Transform transform;
};

}  // namespace game::core
