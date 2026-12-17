#include "simulation/FixedTimestep.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace game::simulation {

FixedTimestep::FixedTimestep(
  const double newStep, const double newMaxFrameTime
)
  : step(newStep), maxFrameTime(newMaxFrameTime) {
  if (!std::isfinite(step) || !std::isfinite(maxFrameTime) || step <= 0.0 ||
      maxFrameTime <= 0.0) {
    throw std::invalid_argument("Timestep values must be finite and positive");
  }
}

int FixedTimestep::advance(const double elapsed) noexcept {
  if (!std::isfinite(elapsed) || elapsed <= 0.0) {
    return 0;
  }

  accumulated += std::min(elapsed, maxFrameTime);

  int ticks = 0;
  while (accumulated >= step) {
    accumulated -= step;
    ++ticks;
  }
  return ticks;
}

float FixedTimestep::getStep() const noexcept {
  return static_cast<float>(step);
}

}  // namespace game::simulation
