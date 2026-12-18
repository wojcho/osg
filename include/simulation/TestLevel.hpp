#pragma once

#include "core/World.hpp"

namespace game::simulation {

// Loads a small level for trying out movement into the world. The floor is at
// z = 0 and the player starts at the origin. Throws std::logic_error if the
// world already has a level.
void loadTestLevel(game::core::World& world);

}  // namespace game::simulation
