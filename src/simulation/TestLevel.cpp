#include "simulation/TestLevel.hpp"

#include <stdexcept>
#include <utility>
#include <vector>

#include "physics/Brush.hpp"

namespace game::simulation {
namespace {

using game::math::Vector3;
using game::physics::Brush;
using game::physics::Plane;

// A wedge on the floor, rising towards +Y from height 0 to `height`.
Brush ramp(
  const float minX, const float maxX, const float minY, const float maxY,
  const float height
) {
  const float length = maxY - minY;
  return Brush(std::vector<Plane>{
    {{1, 0, 0}, maxX},
    {{-1, 0, 0}, -minX},
    {{0, 1, 0}, maxY},
    {{0, 0, -1}, 0},
    {{0, -height, length}, -height * minY},
  });
}

}  // namespace

game::core::Worldspawn& loadTestLevel(game::core::World& world) {
  bool loaded = false;
  world.forEach<game::core::Worldspawn>([&](game::core::Worldspawn&) {
    loaded = true;
  });
  if (loaded) {
    throw std::logic_error("A level is already loaded");
  }

  std::vector<Brush> brushes{
    // Floor, 24 m square.
    Brush::box({0, 0, -0.5f}, {24, 24, 1}),
    // Walls.
    Brush::box({0, 12.25f, 1}, {25, 0.5f, 2}),
    Brush::box({0, -12.25f, 1}, {25, 0.5f, 2}),
    Brush::box({12.25f, 0, 1}, {0.5f, 24, 2}),
    Brush::box({-12.25f, 0, 1}, {0.5f, 24, 2}),
    // A walkable ramp (about 27 degrees) and one too steep to stand on (60).
    ramp(-6, -3, 2, 6, 2),
    ramp(-9.5f, -7.5f, 3, 4.5f, 2.6f),
    // A rotated pillar.
    Brush::box({-4, -4, 1}, {1, 1, 2}, {0, 0.6f, 0}),
  };

  // Stairs with 0.25 m steps.
  for (int i = 0; i < 4; ++i) {
    const float height = 0.25f * static_cast<float>(i + 1);
    const float y = 3.0f + 0.5f * static_cast<float>(i);
    brushes.push_back(
      Brush::box({3, y, height * 0.5f}, {2, 0.5f, height})
    );
  }

  return world.createEntity<game::core::Worldspawn>(std::move(brushes));
}

}  // namespace game::simulation
