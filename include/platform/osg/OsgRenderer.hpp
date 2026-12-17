#pragma once

#include <memory>
#include <unordered_map>
#include <vector>

#include <osg/Group>
#include <osg/MatrixTransform>
#include <osg/ref_ptr>
#include <osgViewer/Viewer>

#include "render/Renderer.hpp"

namespace game::platform::osg {

class OsgRenderer final : public game::render::Renderer {
 public:
  OsgRenderer();

  void synchronize(
    const std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>& updated,
    const std::vector<game::core::EntityId>& removed
  ) override;

  void renderFrame() override;
  bool isDone() const noexcept override;

 private:
  ::osg::ref_ptr<::osg::Node> createVisual(
    const game::snapshot::EntitySnapshot& snapshot
  ) const;

  void updateTransform(
    ::osg::MatrixTransform& node,
    const game::math::Transform& transform
  ) const;

  ::osg::ref_ptr<::osg::Group> sceneRoot;
  ::osgViewer::Viewer viewer;
  std::unordered_map<
    game::core::EntityId,
    ::osg::ref_ptr<::osg::MatrixTransform>
  > entityNodes;
};

}  // namespace game::platform::osg
