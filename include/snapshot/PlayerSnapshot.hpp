#pragma once

#include "snapshot/EntitySnapshot.hpp"

namespace game::snapshot {

struct PlayerSnapshot final : EntitySnapshot {
  float lookPitch;
  float eyeHeight;  // Above the transform position.

  PlayerSnapshot(
    game::core::EntityId entityId,
    game::core::RevisionId entityRevision,
    const game::math::Transform& entityTransform,
    float playerLookPitch,
    float playerEyeHeight
  ) noexcept
    : EntitySnapshot(entityId, entityRevision, entityTransform),
      lookPitch(playerLookPitch),
      eyeHeight(playerEyeHeight) {
  }
};

}  // namespace game::snapshot
