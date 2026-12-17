#pragma once

#include <memory>
#include <vector>

#include "core/Entity.hpp"
#include "snapshot/EntitySnapshot.hpp"

namespace game::render {

// Renderer-facing contract. Implementations receive immutable entity snapshots
// and never need access to live game entities or the World.
class Renderer {
 public:
  virtual ~Renderer() = default;

  virtual void synchronize(
    const std::vector<std::unique_ptr<game::snapshot::EntitySnapshot>>& updated,
    const std::vector<game::core::EntityId>& removed
  ) = 0;

  virtual void renderFrame() = 0;
  virtual bool isDone() const noexcept = 0;
};

}  // namespace game::render
