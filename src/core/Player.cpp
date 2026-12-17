#include "core/Player.hpp"

#include <algorithm>

#include "math/Constants.hpp"
#include "snapshot/PlayerSnapshot.hpp"

namespace game::core {
namespace {

constexpr float MAX_LOOK_PITCH = game::math::HALF_PI - 0.01f;

}  // namespace

void Player::move(const game::math::Vector3& inputDirection) noexcept {
  const game::math::Vector3 worldDirection =
    inputDirection.rotatedAroundZ(getTransform().rotation.y);
  setPosition(getTransform().position + worldDirection);
}

void Player::rotateLook(
  const float yawDelta, const float pitchDelta
) noexcept {
  game::math::Vector3 rotation = getTransform().rotation;
  rotation.y += yawDelta;
  setRotation(rotation);

  const float updatedPitch = std::clamp(
    lookPitch + pitchDelta, -MAX_LOOK_PITCH, MAX_LOOK_PITCH
  );
  if (lookPitch != updatedPitch) {
    lookPitch = updatedPitch;
    markChanged();
  }
}

float Player::getLookPitch() const noexcept {
  return lookPitch;
}

std::unique_ptr<game::snapshot::EntitySnapshot> Player::createSnapshot() const {
  return std::make_unique<game::snapshot::PlayerSnapshot>(
    getId(), getRevision(), getTransform(), lookPitch, EYE_HEIGHT
  );
}

}  // namespace game::core
