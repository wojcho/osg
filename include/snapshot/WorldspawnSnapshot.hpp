#pragma once

#include <utility>
#include <vector>

#include "physics/Polygon.hpp"
#include "snapshot/EntitySnapshot.hpp"

namespace game::snapshot {

struct WorldspawnSnapshot final : EntitySnapshot {
  std::vector<game::physics::Polygon> faces;  // In world space.

  WorldspawnSnapshot(
    game::core::EntityId entityId,
    game::core::RevisionId entityRevision,
    const game::math::Transform& entityTransform,
    std::vector<game::physics::Polygon> worldFaces
  ) noexcept
    : EntitySnapshot(entityId, entityRevision, entityTransform),
      faces(std::move(worldFaces)) {
  }
};

}  // namespace game::snapshot
