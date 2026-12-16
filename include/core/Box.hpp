#pragma once

#include "core/Entity.hpp"

namespace game::core {

class Box : public Entity {
 public:
  explicit Box(
    const game::math::Vector3& dimensions =
      game::math::Vector3(1.0f, 1.0f, 1.0f)
  );

  const game::math::Vector3& getDimensions() const noexcept;

 private:
  game::math::Vector3 dimensions;
};

}  // namespace game::core

