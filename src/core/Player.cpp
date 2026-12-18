#include "core/Player.hpp"

#include <algorithm>

#include "math/Constants.hpp"
#include "snapshot/PlayerSnapshot.hpp"

namespace game::core {
namespace {

constexpr float MAX_LOOK_PITCH = game::math::HALF_PI - 0.01f;

}  // namespace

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

const game::math::Vector3& Player::getVelocity() const noexcept {
  return velocity;
}

void Player::setVelocity(const game::math::Vector3& newVelocity) noexcept {
  if (velocity != newVelocity) {
    velocity = newVelocity;
    markChanged();
  }
}

bool Player::isOnGround() const noexcept {
  return onGround;
}

void Player::setOnGround(const bool grounded) noexcept {
  if (onGround != grounded) {
    onGround = grounded;
    markChanged();
  }
}

std::unique_ptr<game::snapshot::EntitySnapshot> Player::createSnapshot() const {
  return std::make_unique<game::snapshot::PlayerSnapshot>(
    getId(), getRevision(), getTransform(), lookPitch, EYE_HEIGHT
  );
}

}  // namespace game::core
