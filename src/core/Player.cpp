#include "core/Player.hpp"

#include "snapshot/PlayerSnapshot.hpp"

namespace game::core {

void Player::move(const game::math::Vector3& inputDirection) noexcept {
  const game::math::Vector3 worldDirection =
    getTransform().transformDirection(inputDirection);

  setPosition(getTransform().position + worldDirection);
}

std::unique_ptr<game::snapshot::EntitySnapshot> Player::createSnapshot() const {
  return std::make_unique<game::snapshot::PlayerSnapshot>(
    getId(), getRevision(), getTransform()
  );
}

}  // namespace game::core
