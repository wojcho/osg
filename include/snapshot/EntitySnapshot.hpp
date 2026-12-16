#pragma once

#include "core/Entity.hpp"
#include "math/Transform.hpp"

namespace game::snapshot {

struct EntitySnapshot {
  virtual ~EntitySnapshot() = default;

  game::core::EntityId id;
  game::core::RevisionId revision;
  game::math::Transform transform;

  EntitySnapshot(
    game::core::EntityId entityId,
    game::core::RevisionId entityRevision,
    const game::math::Transform& entityTransform
  ) noexcept;
};

}  // namespace game::snapshot
