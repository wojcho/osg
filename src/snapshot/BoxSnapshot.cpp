#include "snapshot/BoxSnapshot.hpp"

namespace game::snapshot {

BoxSnapshot::BoxSnapshot(
  const game::core::EntityId entityId,
  const game::core::RevisionId entityRevision,
  const game::math::Transform& entityTransform,
  const game::math::Vector3& boxDimensions
) noexcept
  : EntitySnapshot(entityId, entityRevision, entityTransform),
    dimensions(boxDimensions) {
}

}  // namespace game::snapshot
