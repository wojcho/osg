#include "platform/osg/OsgInputHandler.hpp"

#include "input/InputCommand.hpp"
#include "input/LookInput.hpp"
#include "input/MovementInput.hpp"

namespace game::platform::osg {

OsgInputHandler::OsgInputHandler(
  game::input::InputHandler& newInputHandler,
  const game::core::EntityId newTargetPlayer,
  const float newMouseSensitivity
)
  : inputHandler(newInputHandler),
    targetPlayer(newTargetPlayer),
    mouseSensitivity(newMouseSensitivity) {
}

bool OsgInputHandler::handle(
  const osgGA::GUIEventAdapter& event,
  osgGA::GUIActionAdapter& /*actionAdapter*/
) {
  const osgGA::GUIEventAdapter::EventType eventType = event.getEventType();

  if (eventType == osgGA::GUIEventAdapter::MOVE ||
      eventType == osgGA::GUIEventAdapter::DRAG) {
    return handleMouseMovement(event);
  }

  if (eventType != osgGA::GUIEventAdapter::KEYDOWN &&
      eventType != osgGA::GUIEventAdapter::KEYUP) {
    return false;
  }

  const bool pressed = eventType == osgGA::GUIEventAdapter::KEYDOWN;

  switch (getKeyBinding(event.getKey())) {
    case KeyBinding::Forward:
      if (forwardPressed != pressed) {
        forwardPressed = pressed;
        updateMovementInput();
      }
      return true;

    case KeyBinding::Backward:
      if (backwardPressed != pressed) {
        backwardPressed = pressed;
        updateMovementInput();
      }
      return true;

    case KeyBinding::Left:
      if (leftPressed != pressed) {
        leftPressed = pressed;
        updateMovementInput();
      }
      return true;

    case KeyBinding::Right:
      if (rightPressed != pressed) {
        rightPressed = pressed;
        updateMovementInput();
      }
      return true;

    case KeyBinding::Jump:
      inputHandler.apply(
        game::input::InputCommand{
          targetPlayer, game::input::Action::Jump, pressed
        }
      );
      return true;

    case KeyBinding::Unmapped:
      return false;
  }

  return false;
}

OsgInputHandler::KeyBinding OsgInputHandler::getKeyBinding(
  const int key
) noexcept {
  switch (key) {
    case 'w':
    case 'W':
      return KeyBinding::Forward;

    case 's':
    case 'S':
      return KeyBinding::Backward;

    case 'a':
    case 'A':
      return KeyBinding::Left;

    case 'd':
    case 'D':
      return KeyBinding::Right;

    case osgGA::GUIEventAdapter::KEY_Space:
      return KeyBinding::Jump;

    default:
      return KeyBinding::Unmapped;
  }
}

bool OsgInputHandler::handleMouseMovement(const osgGA::GUIEventAdapter& event) {
  const float mouseX = event.getX();
  const float mouseY = event.getY();

  if (!hasPreviousMousePosition) {
    previousMouseX = mouseX;
    previousMouseY = mouseY;
    hasPreviousMousePosition = true;
    return true;
  }

  const float deltaX = mouseX - previousMouseX;
  const float deltaY = mouseY - previousMouseY;
  previousMouseX = mouseX;
  previousMouseY = mouseY;

  if (deltaX != 0.0f || deltaY != 0.0f) {
    // OSG's window coordinates increase upward. The engine defines positive
    // yaw as left and positive pitch as down.
    inputHandler.apply(
      game::input::LookInput{
        targetPlayer, -deltaX * mouseSensitivity, -deltaY * mouseSensitivity
      }
    );
  }

  return true;
}

void OsgInputHandler::updateMovementInput() {
  game::math::Vector3 direction(
    static_cast<float>(rightPressed) - static_cast<float>(leftPressed),
    static_cast<float>(forwardPressed) - static_cast<float>(backwardPressed),
    0.0f
  );
  inputHandler.apply(game::input::MovementInput{targetPlayer, direction});
}

}  // namespace game::platform::osg
