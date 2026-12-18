#pragma once

#include <cstdint>
#include <memory>

namespace game::snapshot {
struct EntitySnapshot;
}

namespace game::core {

using EntityId = std::uint64_t;
using RevisionId = std::uint64_t;

class World;

// Identity and change tracking only. Spatial state lives on TransformedEntity.
class Entity {
 public:
  virtual ~Entity() = default;

  EntityId getId() const noexcept;
  RevisionId getRevision() const noexcept;

  virtual std::unique_ptr<game::snapshot::EntitySnapshot>
  createSnapshot() const;

 protected:
  void markChanged() noexcept;

 private:
  friend class World;

  EntityId id = 0;
  RevisionId revision = 0;
};

}  // namespace game::core
