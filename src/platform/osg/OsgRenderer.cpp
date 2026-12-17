#include "platform/osg/OsgRenderer.hpp"

#include <osg/Geode>
#include <osg/Matrix>
#include <osg/Quat>
#include <osg/Shape>
#include <osg/ShapeDrawable>

#include "snapshot/BoxSnapshot.hpp"
#include "snapshot/PlayerSnapshot.hpp"

namespace game::platform::osg {
namespace {

::osg::Vec3 toOsg(const game::math::Vector3& value) {
  return {value.x, value.y, value.z};
}

::osg::ref_ptr<::osg::Geode> createBox(const game::math::Vector3& dimensions) {
  ::osg::ref_ptr<::osg::Geode> geode = new ::osg::Geode;
  auto* shape = new ::osg::Box(
    ::osg::Vec3(0.0f, 0.0f, 0.0f), dimensions.x, dimensions.y, dimensions.z
  );
  auto* drawable = new ::osg::ShapeDrawable(shape);
  drawable->setColor(::osg::Vec4(0.55f, 0.62f, 0.72f, 1.0f));
  geode->addDrawable(drawable);
  return geode;
}

::osg::ref_ptr<::osg::Geode> createPlayer() {
  ::osg::ref_ptr<::osg::Geode> geode = new ::osg::Geode;
  auto* shape = new ::osg::Capsule(::osg::Vec3(0.0f, 0.0f, 0.0f), 0.35f, 1.1f);
  auto* drawable = new ::osg::ShapeDrawable(shape);
  drawable->setColor(::osg::Vec4(0.2f, 0.65f, 0.9f, 0.0f));
  geode->addDrawable(drawable);
  return geode;
}

::osg::ref_ptr<::osg::Geode> createFallback() {
  ::osg::ref_ptr<::osg::Geode> geode = new ::osg::Geode;
  auto* drawable = new ::osg::ShapeDrawable(
    new ::osg::Sphere(::osg::Vec3(0.0f, 0.0f, 0.0f), 0.5f)
  );
  drawable->setColor(::osg::Vec4(0.8f, 0.8f, 0.8f, 1.0f));
  geode->addDrawable(drawable);
  return geode;
}

}  // namespace

OsgRenderer::OsgRenderer() : sceneRoot(new ::osg::Group) {
  viewer.setSceneData(sceneRoot);
  viewer.setUpViewInWindow(100, 100, 1280, 720);
  viewer.getCamera()->setViewMatrixAsLookAt(
    ::osg::Vec3(7.0f, -9.0f, 7.0f), ::osg::Vec3(0.0f, 0.0f, 0.0f),
    ::osg::Vec3(0.0f, 0.0f, 1.0f)
  );
}

void OsgRenderer::synchronize(
  const std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>& updated,
  const std::vector<game::core::EntityId>& removed
) {
  for (const auto& snapshot : updated) {
    if (!snapshot) {
      continue;
    }

    auto nodeIt = entityNodes.find(snapshot->id);
    if (nodeIt == entityNodes.end()) {
      ::osg::ref_ptr<::osg::MatrixTransform> transformNode =
        new ::osg::MatrixTransform;
      transformNode->addChild(createVisual(*snapshot));
      updateTransform(*transformNode, snapshot->transform);
      sceneRoot->addChild(transformNode);
      entityNodes.emplace(snapshot->id, transformNode);
    } else {
      updateTransform(*nodeIt->second, snapshot->transform);
    }

    // if (followTarget.has_value() && snapshot->id == *followTarget) {
    //   updateCamera(snapshot->transform);
    // }
  }

  for (const game::core::EntityId id : removed) {
    const auto nodeIt = entityNodes.find(id);
    if (nodeIt == entityNodes.end()) {
      continue;
    }

    sceneRoot->removeChild(nodeIt->second);
    entityNodes.erase(nodeIt);
  }
}

void OsgRenderer::addEventHandler(::osgGA::GUIEventHandler* handler) {
  if (handler != nullptr) {
    viewer.addEventHandler(handler);
  }
}

void OsgRenderer::renderFrame() {
  viewer.frame();
}

bool OsgRenderer::isDone() const noexcept {
  return viewer.done();
}

::osg::ref_ptr<::osg::Node> OsgRenderer::createVisual(
  const game::snapshot::EntitySnapshot& snapshot
) const {
  if (const auto* box =
        dynamic_cast<const game::snapshot::BoxSnapshot*>(&snapshot)) {
    return createBox(box->dimensions);
  }

  if (dynamic_cast<const game::snapshot::PlayerSnapshot*>(&snapshot) !=
      nullptr) {
    return createPlayer();
  }

  return createFallback();
}

void OsgRenderer::updateTransform(
  ::osg::MatrixTransform& node, const game::math::Transform& transform
) const {
  // Match Vector3::rotatedBy(): roll about Y, negative pitch about X,
  // then yaw about Z. OSG matrices use row-vector composition.
  const ::osg::Quat roll(transform.rotation.z, ::osg::Vec3(0.0f, 1.0f, 0.0f));
  const ::osg::Quat pitch(-transform.rotation.x, ::osg::Vec3(1.0f, 0.0f, 0.0f));
  const ::osg::Quat yaw(transform.rotation.y, ::osg::Vec3(0.0f, 0.0f, 1.0f));
  const ::osg::Quat rotation = yaw * pitch * roll;

  node.setMatrix(
    ::osg::Matrix::scale(toOsg(transform.scale)) *
    ::osg::Matrix::rotate(rotation) *
    ::osg::Matrix::translate(toOsg(transform.position))
  );
}

// void OsgRenderer::setFollowTarget(game::core::EntityId entityId) {
//   followTarget = entityId;
// }

// void OsgRenderer::updateCamera(const game::math::Transform& transform) {
//   constexpr float eyeHeight = 0.6f;

//   const ::osg::Vec3 position =
//     toOsg(transform.position) + ::osg::Vec3(0.0f, 0.0f, eyeHeight);

//   const ::osg::Quat roll(transform.rotation.z, ::osg::Vec3(0.0f, 1.0f,
//   0.0f)); const ::osg::Quat pitch(-transform.rotation.x, ::osg::Vec3(1.0f,
//   0.0f, 0.0f)); const ::osg::Quat yaw(transform.rotation.y, ::osg::Vec3(0.0f,
//   0.0f, 1.0f));

//   const ::osg::Quat rotation = yaw * pitch * roll;

//   // OSG camera looks along its local -Z axis.
//   const ::osg::Vec3 forward = rotation * ::osg::Vec3(0.0f, 1.0f, 0.0f);
//   const ::osg::Vec3 up = rotation * ::osg::Vec3(0.0f, 0.0f, 1.0f);

//   viewer.getCamera()->setViewMatrixAsLookAt(position, position + forward,
//   up);
// }

}  // namespace game::platform::osg
