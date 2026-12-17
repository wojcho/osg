#pragma once

#include <osg/Geometry>
#include <osg/ref_ptr>
#include <vector>

#include "physics/Polygon.hpp"

namespace game::platform::osg {

// Flat-shaded geometry for level faces. Walkable and steep surfaces get
// different colours.
::osg::ref_ptr<::osg::Geometry> createFaceGeometry(
  const std::vector<game::physics::Polygon>& faces
);

}  // namespace game::platform::osg
