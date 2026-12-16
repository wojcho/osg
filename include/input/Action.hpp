#pragma once

#include <cstdint>

namespace game::input {

// Actions represent discrete, device-independent player intentions.
// Continuous movement is represented separately by MovementInput.
enum class Action : std::uint8_t {
  Jump
};

}  // namespace game::input
