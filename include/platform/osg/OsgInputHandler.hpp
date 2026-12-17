#pragma once

#include <osgGA/GUIEventHandler>

#include "core/Entity.hpp"
#include "input/InputHandler.hpp"

namespace game::platform::osg {

// Translates OSG keyboard and mouse events into device-independent input.
// The referenced InputHandler must outlive this event handler.
class OsgInputHandler : public osgGA::GUIEventHandler {
 public:
  OsgInputHandler(
    game::input::InputHandler& inputHandler,
    game::core::EntityId targetPlayer,
    float mouseSensitivity = 0.0025f
  );

  bool handle(
    const osgGA::GUIEventAdapter& event, osgGA::GUIActionAdapter& actionAdapter
  ) override;

 private:
  enum class KeyBinding { Forward, Backward, Left, Right, Jump, Unmapped };

  static KeyBinding getKeyBinding(int key) noexcept;

  void updateMovementInput();
  bool handleMouseMovement(const osgGA::GUIEventAdapter& event);

  game::input::InputHandler& inputHandler;
  game::core::EntityId targetPlayer;

  bool forwardPressed = false;
  bool backwardPressed = false;
  bool leftPressed = false;
  bool rightPressed = false;

  float mouseSensitivity;
  bool hasPreviousMousePosition = false;
  float previousMouseX = 0.0f;
  float previousMouseY = 0.0f;
};

}  // namespace game::platform::osg
