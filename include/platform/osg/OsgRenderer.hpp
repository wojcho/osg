#pragma once

#include <memory>
#include <optional>
#include <osg/Group>
#include <osg/MatrixTransform>
#include <osg/ref_ptr>
#include <osgGA/GUIEventHandler>
#include <osgViewer/GraphicsWindow>
#include <osgViewer/Viewer>
#include <unordered_map>
#include <vector>

#include "input/InputHandler.hpp"
#include "render/Renderer.hpp"

namespace game::snapshot {
struct PlayerSnapshot;
}

namespace game::platform::osg {

class OsgRenderer final : public game::render::Renderer {
 public:
  OsgRenderer();

  void synchronize(
    const std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>& updated,
    const std::vector<game::core::EntityId>& removed
  ) override;

  // Registers an OSG event handler with the window viewer.
  void addEventHandler(::osgGA::GUIEventHandler* handler);

  // Routes this window's keyboard and mouse to the given player. The input
  // handler and this renderer must outlive the event processing.
  void attachInput(
    game::input::InputHandler& inputHandler, game::core::EntityId player
  );

  // Makes the camera follow a player using its synchronized snapshot.
  // During following, the model of the entity is hidden.
  void setFollowTarget(game::core::EntityId entityId);

  // Window and cursor management.
  void setMouseCaptured(bool captured);
  void toggleFullscreen();
  void setFullscreen(bool fullscreen);

  void renderFrame() override;
  bool isDone() const noexcept override;

 private:
  ::osg::ref_ptr<::osg::Node> createVisual(
    const game::snapshot::EntitySnapshot& snapshot
  ) const;

  ::osg::ref_ptr<::osg::Node> createLookDirection() const;

  void updateTransform(
    ::osg::MatrixTransform& node, const game::math::Transform& transform
  ) const;

  void updateCamera(const game::snapshot::PlayerSnapshot& snapshot);

  void updateLookDirection(
    ::osg::MatrixTransform& node, const game::snapshot::PlayerSnapshot& snapshot
  ) const;

  void updateVisibility();

  ::osg::ref_ptr<::osg::Group> sceneRoot;
  ::osgViewer::Viewer viewer;

  ::osg::ref_ptr<osgViewer::GraphicsWindow> graphicsWindow;

  std::
    unordered_map<game::core::EntityId, ::osg::ref_ptr<::osg::MatrixTransform>>
      entityNodes;

  std::
    unordered_map<game::core::EntityId, ::osg::ref_ptr<::osg::MatrixTransform>>
      lookDirectionNodes;

  std::optional<game::core::EntityId> followTarget;

  bool mouseCaptured = false;
  bool fullscreen = false;

  int windowedX = 100;
  int windowedY = 100;
  int windowedWidth = 1280;
  int windowedHeight = 720;
};

}  // namespace game::platform::osg
