#include "platform/osg/OsgGeometry.hpp"

#include <osg/Array>
#include <osg/PrimitiveSet>

namespace game::platform::osg {
namespace {

::osg::Vec4 faceColor(const game::math::Vector3& normal) {
  if (normal.z > 0.99f) {
    return {0.70f, 0.74f, 0.66f, 1.0f};  // Flat ground.
  }
  if (normal.z >= 0.7f) {
    return {0.35f, 0.60f, 0.35f, 1.0f};  // Walkable slope.
  }
  if (normal.z > 0.01f) {
    return {0.75f, 0.45f, 0.25f, 1.0f};  // Steep slope.
  }
  return {0.55f, 0.52f, 0.48f, 1.0f};  // Walls and ceilings.
}

}  // namespace

::osg::ref_ptr<::osg::Geometry> createFaceGeometry(
  const std::vector<game::physics::Polygon>& faces
) {
  ::osg::ref_ptr<::osg::Geometry> geometry = new ::osg::Geometry;
  ::osg::ref_ptr<::osg::Vec3Array> vertices = new ::osg::Vec3Array;
  ::osg::ref_ptr<::osg::Vec3Array> normals = new ::osg::Vec3Array;
  ::osg::ref_ptr<::osg::Vec4Array> colors = new ::osg::Vec4Array;

  for (const game::physics::Polygon& face : faces) {
    const auto first = static_cast<GLint>(vertices->size());
    for (const game::math::Vector3& vertex : face.vertices) {
      vertices->push_back({vertex.x, vertex.y, vertex.z});
      normals->push_back({face.normal.x, face.normal.y, face.normal.z});
      colors->push_back(faceColor(face.normal));
    }
    geometry->addPrimitiveSet(new ::osg::DrawArrays(
      GL_TRIANGLE_FAN, first, static_cast<GLsizei>(face.vertices.size())
    ));
  }

  geometry->setVertexArray(vertices);
  geometry->setNormalArray(normals, ::osg::Array::BIND_PER_VERTEX);
  geometry->setColorArray(colors, ::osg::Array::BIND_PER_VERTEX);
  return geometry;
}

}  // namespace game::platform::osg
