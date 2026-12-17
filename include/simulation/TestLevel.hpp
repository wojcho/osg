#pragma once

#include "core/World.hpp"
#include "core/Worldspawn.hpp"

namespace game::simulation {

// Creates the worldspawn of a small level for trying out movement. The floor is
// at z = 0 and the player starts at the origin. Throws std::logic_error if the
// world already has a worldspawn.
game::core::Worldspawn& loadTestLevel(game::core::World& world);

}  // namespace game::simulation
