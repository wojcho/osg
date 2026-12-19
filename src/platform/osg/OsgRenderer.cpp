#include "platform/osg/OsgRenderer.hpp"

#include <osg/Geode>
#include <osg/Geometry>
#include <osg/GraphicsContext>
#include <osg/Light>
#include <osg/LightSource>
#include <osg/LineWidth>
#include <osg/Matrix>
#include <osg/Quat>
#include <osg/Shape>
#include <osg/ShapeDrawable>
#include <osg/StateSet>

#include "core/Player.hpp"
#include "platform/osg/OsgConversions.hpp"
#include "platform/osg/OsgGeometry.hpp"
#include "platform/osg/OsgInputHandler.hpp"
#include "snapshot/BoxSnapshot.hpp"
#include "snapshot/PlayerSnapshot.hpp"
#include "snapshot/WorldspawnSnapshot.hpp"

namespace game::platform::osg {
namespace {

constexpr float LOOK_DIRECTION_LENGTH = 1.5f;
constexpr float LOOK_DIRECTION_ARROW_SIZE = 0.15f;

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
  // The capsule fills the player hull, whose origin is at the feet. OSG's
  // capsule height excludes the two hemispherical caps.
  constexpr float radius = game::core::Player::HULL_WIDTH * 0.5f;
  auto* shape = new ::osg::Capsule(
    ::osg::Vec3(0.0f, 0.0f, game::core::Player::HULL_HEIGHT * 0.5f), radius,
    game::core::Player::HULL_HEIGHT - 2.0f * radius
  );
  auto* drawable = new ::osg::ShapeDrawable(shape);

  // Other players are rendered normally. The followed player is hidden
  // separately using its scene node mask.
  drawable->setColor(::osg::Vec4(0.2f, 0.65f, 0.9f, 1.0f));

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

::osg::ref_ptr<::osg::LightSource> createSceneLight() {
  ::osg::ref_ptr<::osg::Light> light = new ::osg::Light;

  light->setLightNum(0);

  // Direction towards which the light rays travel.
  // Light position with w = 0 represents a directional light.
  light->setPosition(::osg::Vec4(-0.4f, -0.5f, 1.0f, 0.0f));

  light->setAmbient(::osg::Vec4(0.25f, 0.25f, 0.25f, 1.0f));

  light->setDiffuse(::osg::Vec4(0.85f, 0.85f, 0.85f, 1.0f));

  light->setSpecular(::osg::Vec4(0.2f, 0.2f, 0.2f, 1.0f));

  ::osg::ref_ptr<::osg::LightSource> lightSource = new ::osg::LightSource;

  lightSource->setLight(light);
  lightSource->setLocalStateSetModes(::osg::StateAttribute::ON);

  return lightSource;
}

}  // namespace

OsgRenderer::OsgRenderer() : sceneRoot(new ::osg::Group) {
  // Antialiasing
  auto displaySettings = ::osg::DisplaySettings::instance();
  displaySettings->setNumMultiSamples(2);

  // Add directional light to the scene
  sceneRoot->addChild(createSceneLight());

  viewer.setSceneData(sceneRoot);

  // Disable OSG's default Escape = viewer.done() behavior.
  viewer.setKeyEventSetsDone(0);

  viewer.setUpViewInWindow(windowedX, windowedY, windowedWidth, windowedHeight);

  viewer.getCamera()->setProjectionMatrixAsPerspective(
    90.0,  // Horizontal FOV in degrees (actually vertical FOV in OSG)
    static_cast<double>(windowedWidth) / windowedHeight,
    0.1,    // Near clipping plane
    1000.0  // Far clipping plane
  );

  graphicsWindow = dynamic_cast<osgViewer::GraphicsWindow*>(
    viewer.getCamera()->getGraphicsContext()
  );

  if (graphicsWindow.valid()) {
    graphicsWindow->useCursor(true);
  }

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
      // Level faces are already in world space, so that node stays identity.
      if (dynamic_cast<const game::snapshot::WorldspawnSnapshot*>(
            snapshot.get()
          ) == nullptr) {
        updateTransform(*transformNode, snapshot->transform);
      }

      sceneRoot->addChild(transformNode);
      entityNodes.emplace(snapshot->id, transformNode);
    } else if (dynamic_cast<const game::snapshot::WorldspawnSnapshot*>(
                 snapshot.get()
               ) == nullptr) {
      updateTransform(*nodeIt->second, snapshot->transform);
    }

    if (const auto* playerSnapshot =
          dynamic_cast<const game::snapshot::PlayerSnapshot*>(snapshot.get())) {
      auto directionIt = lookDirectionNodes.find(snapshot->id);

      if (directionIt == lookDirectionNodes.end()) {
        ::osg::ref_ptr<::osg::MatrixTransform> directionNode =
          new ::osg::MatrixTransform;

        directionNode->addChild(createLookDirection());
        sceneRoot->addChild(directionNode);

        directionIt =
          lookDirectionNodes.emplace(snapshot->id, directionNode).first;
      }

      updateLookDirection(*directionIt->second, *playerSnapshot);

      if (followTarget.has_value() && snapshot->id == *followTarget) {
        updateCamera(*playerSnapshot);
      }
    }
  }

  for (const game::core::EntityId id : removed) {
    if (followTarget.has_value() && id == *followTarget) {
      followTarget.reset();
    }

    const auto nodeIt = entityNodes.find(id);

    if (nodeIt != entityNodes.end()) {
      sceneRoot->removeChild(nodeIt->second);
      entityNodes.erase(nodeIt);
    }

    const auto directionIt = lookDirectionNodes.find(id);

    if (directionIt != lookDirectionNodes.end()) {
      sceneRoot->removeChild(directionIt->second);
      lookDirectionNodes.erase(directionIt);
    }
  }

  updateVisibility();
}

void OsgRenderer::addEventHandler(::osgGA::GUIEventHandler* handler) {
  if (handler != nullptr) {
    viewer.addEventHandler(handler);
  }
}

void OsgRenderer::attachInput(
  game::input::InputHandler& inputHandler, const game::core::EntityId player
) {
  addEventHandler(new OsgInputHandler(
    inputHandler, player,
    [this](const bool captured) {
      setMouseCaptured(captured);
    },
    [this]() {
      toggleFullscreen();
    }
  ));
}

void OsgRenderer::setMouseCaptured(const bool captured) {
  if (mouseCaptured == captured) {
    return;
  }

  mouseCaptured = captured;

  if (!graphicsWindow.valid()) {
    return;
  }

  // Hide the cursor while captured.
  graphicsWindow->useCursor(!captured);

  if (captured) {
    graphicsWindow->grabFocus();

    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    graphicsWindow->getWindowRectangle(x, y, width, height);

    graphicsWindow->requestWarpPointer(
      static_cast<float>(width) * 0.5f, static_cast<float>(height) * 0.5f
    );
  }
}

void OsgRenderer::toggleFullscreen() {
  setFullscreen(!fullscreen);
}

void OsgRenderer::setFullscreen(const bool enabled) {
  if (fullscreen == enabled || !graphicsWindow.valid()) {
    return;
  }

  auto* wsi = ::osg::GraphicsContext::getWindowingSystemInterface();

  if (wsi == nullptr) {
    return;
  }

  unsigned int screenWidth = 0;
  unsigned int screenHeight = 0;

  wsi->getScreenResolution(
    *graphicsWindow->getTraits(), screenWidth, screenHeight
  );

  if (screenWidth == 0 || screenHeight == 0) {
    return;
  }

  if (enabled) {
    // Remember the current window geometry.
    graphicsWindow->getWindowRectangle(
      windowedX, windowedY, windowedWidth, windowedHeight
    );

    graphicsWindow->setWindowDecoration(false);

    graphicsWindow->setWindowRectangle(
      0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight)
    );
  } else {
    // Restore the previous window geometry.
    graphicsWindow->setWindowRectangle(
      windowedX, windowedY, windowedWidth, windowedHeight
    );

    // Restore window decorations.
    graphicsWindow->setWindowDecoration(true);
  }

  fullscreen = enabled;

  graphicsWindow->grabFocus();
  graphicsWindow->raiseWindow();

  // Keep the cursor state consistent after changing window mode.
  graphicsWindow->useCursor(!mouseCaptured);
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

  if (const auto* level =
        dynamic_cast<const game::snapshot::WorldspawnSnapshot*>(&snapshot)) {
    ::osg::ref_ptr<::osg::Geode> geode = new ::osg::Geode;
    geode->addDrawable(createFaceGeometry(level->faces));
    return geode;
  }

  if (dynamic_cast<const game::snapshot::PlayerSnapshot*>(&snapshot) !=
      nullptr) {
    return createPlayer();
  }

  return createFallback();
}

::osg::ref_ptr<::osg::Node> OsgRenderer::createLookDirection() const {
  ::osg::ref_ptr<::osg::Geode> geode = new ::osg::Geode;
  ::osg::ref_ptr<::osg::Geometry> geometry = new ::osg::Geometry;

  ::osg::ref_ptr<::osg::Vec3Array> vertices = new ::osg::Vec3Array;

  // The engine's forward direction is +Y.
  vertices->push_back(::osg::Vec3(0.0f, 0.0f, 0.0f));
  vertices->push_back(::osg::Vec3(0.0f, LOOK_DIRECTION_LENGTH, 0.0f));

  // Arrowhead.
  vertices->push_back(::osg::Vec3(0.0f, LOOK_DIRECTION_LENGTH, 0.0f));
  vertices->push_back(
    ::osg::Vec3(
      -LOOK_DIRECTION_ARROW_SIZE,
      LOOK_DIRECTION_LENGTH - LOOK_DIRECTION_ARROW_SIZE, 0.0f
    )
  );

  vertices->push_back(::osg::Vec3(0.0f, LOOK_DIRECTION_LENGTH, 0.0f));
  vertices->push_back(
    ::osg::Vec3(
      LOOK_DIRECTION_ARROW_SIZE,
      LOOK_DIRECTION_LENGTH - LOOK_DIRECTION_ARROW_SIZE, 0.0f
    )
  );

  geometry->setVertexArray(vertices);
  geometry->addPrimitiveSet(
    new ::osg::DrawArrays(GL_LINES, 0, static_cast<GLsizei>(vertices->size()))
  );

  ::osg::ref_ptr<::osg::Vec4Array> colors = new ::osg::Vec4Array;
  colors->push_back(::osg::Vec4(1.0f, 0.85f, 0.1f, 1.0f));

  geometry->setColorArray(colors, ::osg::Array::BIND_OVERALL);

  geode->addDrawable(geometry);

  ::osg::StateSet* stateSet = geode->getOrCreateStateSet();
  stateSet->setMode(GL_LIGHTING, ::osg::StateAttribute::OFF);
  stateSet->setAttributeAndModes(
    new ::osg::LineWidth(3.0f), ::osg::StateAttribute::ON
  );

  return geode;
}

void OsgRenderer::updateTransform(
  ::osg::MatrixTransform& node, const game::math::Transform& transform
) const {
  node.setMatrix(
    ::osg::Matrix::scale(toOsg(transform.scale)) *
    ::osg::Matrix::rotate(toOsgRotation(transform.rotation)) *
    ::osg::Matrix::translate(toOsg(transform.position))
  );
}

void OsgRenderer::setFollowTarget(const game::core::EntityId entityId) {
  followTarget = entityId;
  updateVisibility();
}

void OsgRenderer::updateVisibility() {
  for (auto& [id, node] : entityNodes) {
    node->setNodeMask(
      followTarget.has_value() && id == *followTarget ? 0u : ~0u
    );
  }

  for (auto& [id, node] : lookDirectionNodes) {
    // The local player's view direction is already represented by the camera.
    // Avoid rendering an indicator directly in front of the first-person view.
    node->setNodeMask(
      followTarget.has_value() && id == *followTarget ? 0u : ~0u
    );
  }
}

void OsgRenderer::updateLookDirection(
  ::osg::MatrixTransform& node, const game::snapshot::PlayerSnapshot& snapshot
) const {
  const ::osg::Quat yaw(
    snapshot.transform.rotation.y, ::osg::Vec3(0.0f, 0.0f, 1.0f)
  );

  const ::osg::Quat pitch(-snapshot.lookPitch, ::osg::Vec3(1.0f, 0.0f, 0.0f));

  const ::osg::Quat lookRotation =
    pitch * yaw;  // Beware the quaternion multiplication order

  const ::osg::Vec3 eye = toOsg(snapshot.transform.position) +
                          ::osg::Vec3(0.0f, 0.0f, snapshot.eyeHeight);

  node.setMatrix(
    ::osg::Matrix::rotate(lookRotation) * ::osg::Matrix::translate(eye)
  );
}

void OsgRenderer::updateCamera(const game::snapshot::PlayerSnapshot& snapshot) {
  const ::osg::Vec3 eye = toOsg(snapshot.transform.position) +
                          ::osg::Vec3(0.0f, 0.0f, snapshot.eyeHeight);

  const ::osg::Quat yaw(
    snapshot.transform.rotation.y, ::osg::Vec3(0.0f, 0.0f, 1.0f)
  );

  const ::osg::Quat pitch(-snapshot.lookPitch, ::osg::Vec3(1.0f, 0.0f, 0.0f));

  const ::osg::Quat lookRotation =
    pitch * yaw;  // Beware the quaternion multiplication order

  const ::osg::Matrix rot = ::osg::Matrix::rotate(lookRotation);

  const ::osg::Vec3 forward = ::osg::Vec3(0.0f, 1.0f, 0.0f) * rot;
  const ::osg::Vec3 up = ::osg::Vec3(0.0f, 0.0f, 1.0f) * rot;

  viewer.getCamera()->setViewMatrixAsLookAt(eye, eye + forward, up);
}

}  // namespace game::platform::osg
