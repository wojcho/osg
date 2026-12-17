#include <algorithm>
#include <chrono>
#include <osg/ref_ptr>

#include "core/Box.hpp"
#include "core/Player.hpp"
#include "core/World.hpp"
#include "input/InputHandler.hpp"
#include "platform/osg/OsgInputHandler.hpp"
#include "platform/osg/OsgRenderer.hpp"

int main() {
  game::core::World world;

  auto& player = world.createEntity<game::core::Player>();
  player.setPosition(game::math::Vector3(0.0f, 0.0f, 0.9f));

  auto& box =
    world.createEntity<game::core::Box>(game::math::Vector3(2.0f, 2.0f, 1.0f));
  box.setPosition(game::math::Vector3(2.5f, 0.0f, 0.5f));

  game::input::InputHandler inputHandler;
  game::platform::osg::OsgRenderer renderer;

  ::osg::ref_ptr<game::platform::osg::OsgInputHandler>
    osgInputHandler =
      new game::platform::osg::OsgInputHandler(
        inputHandler,
        player.getId(),

        // Mouse capture callback.
        [&renderer](const bool captured) {
          renderer.setMouseCaptured(captured);
        },

        // Fullscreen callback.
        [&renderer]() {
          renderer.toggleFullscreen();
        }
      );

  renderer.addEventHandler(osgInputHandler);

  // renderer.setFollowTarget(player.getId());

  game::core::RevisionMap rendererRevisions;

  using Clock = std::chrono::steady_clock;
  auto previousFrameTime = Clock::now();
  constexpr float movementSpeed = 3.0f;  // World units per second.
  constexpr float maxFrameDelta = 0.1f;

  while (!renderer.isDone()) {
    const auto currentFrameTime = Clock::now();
    const std::chrono::duration<float> elapsed =
      currentFrameTime - previousFrameTime;
    previousFrameTime = currentFrameTime;
    const float deltaSeconds = std::min(elapsed.count(), maxFrameDelta);

    const auto lookInput = inputHandler.consumeLookInput(player.getId());
    if (lookInput.has_value()) {
      player.rotateLook(lookInput->yawDelta, lookInput->pitchDelta);
    }

    // Input directions are intent vectors. Normalize them here so diagonal
    // movement is not faster, then scale by speed and elapsed frame time.
    const auto playerInput = inputHandler.getState(player.getId());
    if (playerInput.has_value() &&
        playerInput->movementDirection.lengthSquared() > 0.0f) {
      const game::math::Vector3 movement =
        playerInput->movementDirection.normalized() *
        (movementSpeed * deltaSeconds);
      player.move(movement);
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
