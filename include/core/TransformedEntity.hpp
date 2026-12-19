#pragma once

#include "core/Entity.hpp"
#include "math/Transform.hpp"

namespace game::core {

// Entity with a world-space transform. Most interactive objects derive from
// this.
class TransformedEntity : public Entity {
 public:
  const game::math::Transform& getTransform() const noexcept;

  void setPosition(const game::math::Vector3& position) noexcept;
  void setRotation(const game::math::Vector3& rotation) noexcept;
  void setScale(const game::math::Vector3& scale) noexcept;

  std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const override;

 private:
  game::math::Transform transform;
};

}  // namespace game::core
