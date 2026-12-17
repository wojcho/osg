#include "core/Box.hpp"
#include "core/Player.hpp"
#include "core/World.hpp"
#include "platform/osg/OsgRenderer.hpp"

int main() {
  game::core::World world;

  auto& player = world.createEntity<game::core::Player>();
  player.setPosition(game::math::Vector3(0.0f, 0.0f, 0.9f));

  auto& box =
    world.createEntity<game::core::Box>(game::math::Vector3(2.0f, 2.0f, 1.0f));
  box.setPosition(game::math::Vector3(2.5f, 0.0f, 0.5f));

  game::platform::osg::OsgRenderer renderer;
  game::core::RevisionMap rendererRevisions;

  while (!renderer.isDone()) {
    const game::core::SnapshotChanges changes =
      world.getChangesSince(rendererRevisions);

    renderer.synchronize(changes.updated, changes.removed);

    for (const auto& snapshot : changes.updated) {
      if (snapshot) {
        rendererRevisions[snapshot->id] = snapshot->revision;
      }
    }

    for (const game::core::EntityId id : changes.removed) {
      rendererRevisions.erase(id);
    }

    renderer.renderFrame();
  }

  return 0;
}
