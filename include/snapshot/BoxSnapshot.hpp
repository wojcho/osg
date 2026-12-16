#pragma once

#include "math/Vector3.hpp"
#include "snapshot/EntitySnapshot.hpp"

namespace game::snapshot {

struct BoxSnapshot final : EntitySnapshot {
  BoxSnapshot(
    game::core::EntityId entityId,
    game::core::RevisionId entityRevision,
    const game::math::Transform& entityTransform,
    const game::math::Vector3& boxDimensions
  ) noexcept;

  game::math::Vector3 dimensions;
};

}  // namespace game::snapshot
