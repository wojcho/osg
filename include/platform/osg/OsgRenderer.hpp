
#pragma once

#include <memory>
#include <optional>
#include <osg/Group>
#include <osg/MatrixTransform>
#include <osg/ref_ptr>
#include <osgGA/GUIEventHandler>
#include <osgViewer/Viewer>
#include <unordered_map>
#include <vector>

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

  // Makes the camera follow a player using its synchronized snapshot.
  // During following, the model of the entity is hidden.
  void setFollowTarget(game::core::EntityId entityId);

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
    ::osg::MatrixTransform& node,
    const game::snapshot::PlayerSnapshot& snapshot
  ) const;

  void updateVisibility();

  ::osg::ref_ptr<::osg::Group> sceneRoot;
  ::osgViewer::Viewer viewer;

  std::unordered_map<
    game::core::EntityId, ::osg::ref_ptr<::osg::MatrixTransform>
  > entityNodes;

  std::unordered_map<
    game::core::EntityId, ::osg::ref_ptr<::osg::MatrixTransform>
  > lookDirectionNodes;

  std::optional<game::core::EntityId> followTarget;
};

}  // namespace game::platform::osg
