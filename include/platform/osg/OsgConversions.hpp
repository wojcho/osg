#pragma once

#include <osg/Quat>

#include "math/Vector3.hpp"

namespace game::platform::osg {

// Same rotation as Vector3::rotatedBy(). In OSG, a * b applies a first, so the
// order reads roll, pitch, yaw.
inline ::osg::Quat toOsgRotation(const game::math::Vector3& pitchYawRoll) {
  const ::osg::Quat roll(pitchYawRoll.z, ::osg::Vec3(0.0f, 1.0f, 0.0f));
  const ::osg::Quat pitch(-pitchYawRoll.x, ::osg::Vec3(1.0f, 0.0f, 0.0f));
  const ::osg::Quat yaw(pitchYawRoll.y, ::osg::Vec3(0.0f, 0.0f, 1.0f));
  return roll * pitch * yaw;
}

}  // namespace game::platform::osg
