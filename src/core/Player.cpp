#include "core/Player.hpp"

namespace game::core {

void Player::move(const game::math::Vector3& inputDirection) noexcept {
  const game::math::Vector3 worldDirection =
    getTransform().transformDirection(inputDirection);

  setPosition(getTransform().position + worldDirection);
}

}  // namespace game::core
