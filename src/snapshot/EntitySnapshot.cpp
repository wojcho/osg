#include "snapshot/EntitySnapshot.hpp"

namespace game::snapshot {

EntitySnapshot::EntitySnapshot(
  const game::core::EntityId entityId,
  const game::core::RevisionId entityRevision,
  const game::math::Transform& entityTransform
) noexcept
  : id(entityId), revision(entityRevision), transform(entityTransform) {
}

}  // namespace game::snapshot
