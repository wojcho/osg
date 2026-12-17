#pragma once

#include "snapshot/EntitySnapshot.hpp"

namespace game::snapshot {

struct PlayerSnapshot final : EntitySnapshot {
  float lookPitch;

  PlayerSnapshot(
    game::core::EntityId entityId,
    game::core::RevisionId entityRevision,
    const game::math::Transform& entityTransform,
    float playerLookPitch
  ) noexcept
    : EntitySnapshot(entityId, entityRevision, entityTransform),
      lookPitch(playerLookPitch) {
  }
};

}  // namespace game::snapshot
