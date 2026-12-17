#pragma once

#include <cstdint>
#include <memory>

#include "math/Transform.hpp"

namespace game::snapshot {
struct EntitySnapshot;
}

namespace game::core {

using EntityId = std::uint64_t;
using RevisionId = std::uint64_t;

class World;

class Entity {
 public:
  virtual ~Entity() = default;

  EntityId getId() const noexcept;
  RevisionId getRevision() const noexcept;

  virtual std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const;

  const game::math::Transform& getTransform() const noexcept;

  virtual void setPosition(const game::math::Vector3& position) noexcept;
  virtual void setRotation(const game::math::Vector3& rotation) noexcept;
  virtual void setScale(const game::math::Vector3& scale) noexcept;

 protected:
  void markChanged() noexcept;

 private:
  friend class World;

  EntityId id = 0;
  RevisionId revision = 0;
  game::math::Transform transform;
};

}  // namespace game::core
