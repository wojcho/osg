
#pragma once

#include <functional>
#include <osgGA/GUIEventHandler>

#include "core/Entity.hpp"
#include "input/InputHandler.hpp"

namespace game::platform::osg {

class OsgInputHandler : public osgGA::GUIEventHandler {
 public:
  using MouseCaptureCallback = std::function<void(bool)>;
  using FullscreenCallback = std::function<void()>;

  OsgInputHandler(
    game::input::InputHandler& inputHandler,
    game::core::EntityId targetPlayer,
    MouseCaptureCallback mouseCaptureCallback,
    FullscreenCallback fullscreenCallback,
    float mouseSensitivity = 0.0025f
  );

  bool handle(
    const osgGA::GUIEventAdapter& event,
    osgGA::GUIActionAdapter& actionAdapter
  ) override;

 private:
  enum class KeyBinding {
    Forward,
    Backward,
    Left,
    Right,
    Jump,
    Unmapped
  };

  static KeyBinding getKeyBinding(int key) noexcept;

  void updateMovementInput();

  bool handleMouseMovement(
    const osgGA::GUIEventAdapter& event,
    osgGA::GUIActionAdapter& actionAdapter
  );

  void setMouseCaptured(bool captured);

  void resetMousePosition();

  game::input::InputHandler& inputHandler;
  game::core::EntityId targetPlayer;

  MouseCaptureCallback mouseCaptureCallback;
  FullscreenCallback fullscreenCallback;

  // WASD

  bool forwardPressed = false;
  bool backwardPressed = false;
  bool leftPressed = false;
  bool rightPressed = false;

  // Mouse

  bool mouseCaptured = false;

  bool hasPreviousMousePosition = false;
  bool ignoreWarpEvent = false;

  float previousMouseX = 0.0f;
  float previousMouseY = 0.0f;

  float mouseSensitivity;
};

}  // namespace game::platform::osg
