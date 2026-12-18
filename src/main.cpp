#include <chrono>

#include "core/Box.hpp"
#include "core/Player.hpp"
#include "core/World.hpp"
#include "input/InputHandler.hpp"
#include "platform/osg/OsgRenderer.hpp"
#include "simulation/FixedTimestep.hpp"
#include "simulation/GameSimulation.hpp"
#include "simulation/TestLevel.hpp"

int main() {
  game::core::World world;
  game::simulation::loadTestLevel(world);

  auto& player = world.createEntity<game::core::Player>();
  player.setPosition(game::math::Vector3(0.0f, 0.0f, 4.0f));

  auto& box =
    world.createEntity<game::core::Box>(game::math::Vector3(2.0f, 2.0f, 1.0f));
  box.setPosition(game::math::Vector3(2.5f, 0.0f, 0.5f));

  game::input::InputHandler inputHandler;
  game::simulation::GameSimulation simulation(world, inputHandler);
  game::simulation::FixedTimestep timestep;

  game::platform::osg::OsgRenderer renderer;
  renderer.attachInput(inputHandler, player.getId());

  renderer.setFollowTarget(player.getId());

  game::core::RevisionMap rendererRevisions;

  using Clock = std::chrono::steady_clock;
  auto previousFrameTime = Clock::now();

  while (!renderer.isDone()) {
    const auto currentFrameTime = Clock::now();
    const std::chrono::duration<double> elapsed =
      currentFrameTime - previousFrameTime;
    previousFrameTime = currentFrameTime;

    simulation.applyLook();
    for (int ticks = timestep.advance(elapsed.count()); ticks > 0; --ticks) {
      simulation.tick(timestep.getStep());
    }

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
