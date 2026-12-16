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
  game::math::Transform& getTransform() noexcept;

 private:
  friend class World;

  EntityId id = 0;
  game::math::Transform transform;
};

}  // namespace game::core
