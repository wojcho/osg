#pragma once

#include "snapshot/EntitySnapshot.hpp"

namespace game::snapshot {

struct PlayerSnapshot final : EntitySnapshot {
  using EntitySnapshot::EntitySnapshot;
};

}  // namespace game::snapshot
