#include <gtest/gtest.h>

#include <osg/ref_ptr>
#include <osgGA/GUIEventAdapter>
#include <osgViewer/Viewer>

#include "input/InputHandler.hpp"
#include "platform/osg/OsgInputHandler.hpp"

using game::input::Action;
using game::input::InputHandler;
using game::math::Vector3;
using game::platform::osg::OsgInputHandler;

namespace {

bool sendKey(
  OsgInputHandler& handler,
  osgViewer::Viewer& viewer,
  const osgGA::GUIEventAdapter::EventType eventType,
  const int key
) {
  osg::ref_ptr<osgGA::GUIEventAdapter> event = new osgGA::GUIEventAdapter;

  event->setEventType(eventType);
  event->setKey(key);

  return handler.handle(*event, viewer);
}

bool keyDown(
  OsgInputHandler& handler, osgViewer::Viewer& viewer, const int key
) {
  return sendKey(handler, viewer, osgGA::GUIEventAdapter::KEYDOWN, key);
}

bool keyUp(OsgInputHandler& handler, osgViewer::Viewer& viewer, const int key) {
  return sendKey(handler, viewer, osgGA::GUIEventAdapter::KEYUP, key);
}

bool sendMouse(
  OsgInputHandler& handler,
  osgViewer::Viewer& viewer,
  const osgGA::GUIEventAdapter::EventType eventType,
  const float x,
  const float y
) {
  osg::ref_ptr<osgGA::GUIEventAdapter> event = new osgGA::GUIEventAdapter;
  event->setEventType(eventType);
  event->setX(x);
  event->setY(y);
  return handler.handle(*event, viewer);
}

// Clicks to capture the mouse, then delivers the event caused by the pointer
// warp, which the handler ignores.
void captureMouse(OsgInputHandler& handler, osgViewer::Viewer& viewer) {
  osg::ref_ptr<osgGA::GUIEventAdapter> click = new osgGA::GUIEventAdapter;
  click->setEventType(osgGA::GUIEventAdapter::PUSH);
  click->setButton(osgGA::GUIEventAdapter::LEFT_MOUSE_BUTTON);
  handler.handle(*click, viewer);
  sendMouse(handler, viewer, osgGA::GUIEventAdapter::MOVE, 0.0f, 0.0f);
}

}  // namespace

TEST(OsgInputHandlerTest, WKeyProducesForwardMovement) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  EXPECT_TRUE(keyDown(osgInputHandler, viewer, 'w'));

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, ReleasingMovementKeyStopsMovement) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  EXPECT_TRUE(keyUp(osgInputHandler, viewer, 'w'));

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::zero());
}

TEST(OsgInputHandlerTest, MultipleMovementKeysAreCombined) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  keyDown(osgInputHandler, viewer, 'd');

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());

  EXPECT_EQ(state->movementDirection, Vector3(1.0f, 1.0f, 0.0f));
}

TEST(OsgInputHandlerTest, OpposingKeysCancelEachOther) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  keyDown(osgInputHandler, viewer, 's');

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::zero());

  keyUp(osgInputHandler, viewer, 's');

  const auto updatedState = inputHandler.getState(7);
  ASSERT_TRUE(updatedState.has_value());
  EXPECT_EQ(updatedState->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, SpaceKeyPressAndReleaseBecomeJumpAction) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;
  const int space = osgGA::GUIEventAdapter::KEY_Space;

  EXPECT_TRUE(keyDown(osgInputHandler, viewer, space));

  auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->activeActions.count(Action::Jump), 1U);

  EXPECT_TRUE(keyUp(osgInputHandler, viewer, space));

  state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->activeActions.count(Action::Jump), 0U);
}

TEST(OsgInputHandlerTest, UnmappedKeyIsNotConsumed) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  EXPECT_FALSE(keyDown(osgInputHandler, viewer, 'x'));
  EXPECT_FALSE(inputHandler.getState(7).has_value());
}

TEST(OsgInputHandlerTest, NonKeyboardEventIsNotConsumed) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  EXPECT_FALSE(
    sendKey(osgInputHandler, viewer, osgGA::GUIEventAdapter::PUSH, 'w')
  );
  EXPECT_FALSE(inputHandler.getState(7).has_value());
}

TEST(OsgInputHandlerTest, InputIsRoutedToConfiguredPlayer) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 19, nullptr, nullptr);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');

  EXPECT_FALSE(inputHandler.getState(7).has_value());

  const auto state = inputHandler.getState(19);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, RepeatedKeyDownDoesNotChangeMovementMagnitude) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  keyDown(osgInputHandler, viewer, 'w');

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, MouseIsIgnoredUntilCaptured) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr);
  osgViewer::Viewer viewer;

  EXPECT_FALSE(sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 0.5f, 0.5f
  ));
  EXPECT_FALSE(inputHandler.getState(7).has_value());
}

// Test events span [-1, 1], so the window centre is (0, 0) and every delta is
// measured from it.
TEST(OsgInputHandlerTest, MouseMovementProducesRelativeLookInput) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr, 0.01f);
  osgViewer::Viewer viewer;
  captureMouse(osgInputHandler, viewer);

  EXPECT_TRUE(sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::DRAG, 10.0f, 20.0f
  ));

  const auto lookInput = inputHandler.consumeLookInput(7);
  ASSERT_TRUE(lookInput.has_value());
  EXPECT_FLOAT_EQ(lookInput->yawDelta, -0.1f);
  EXPECT_FLOAT_EQ(lookInput->pitchDelta, -0.2f);
}

TEST(OsgInputHandlerTest, MouseMovementAccumulatesAcrossEvents) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, nullptr, nullptr, 0.01f);
  osgViewer::Viewer viewer;
  captureMouse(osgInputHandler, viewer);
  const auto move = osgGA::GUIEventAdapter::MOVE;

  sendMouse(osgInputHandler, viewer, move, 2.0f, 4.0f);
  sendMouse(osgInputHandler, viewer, move, 0.0f, 0.0f);  // Warp event.
  sendMouse(osgInputHandler, viewer, move, 5.0f, -3.0f);

  const auto lookInput = inputHandler.consumeLookInput(7);
  ASSERT_TRUE(lookInput.has_value());
  EXPECT_FLOAT_EQ(lookInput->yawDelta, -0.07f);
  EXPECT_FLOAT_EQ(lookInput->pitchDelta, -0.01f);
}

TEST(OsgInputHandlerTest, MouseLookIsRoutedToConfiguredPlayer) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 19, nullptr, nullptr, 0.01f);
  osgViewer::Viewer viewer;
  captureMouse(osgInputHandler, viewer);

  sendMouse(osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 5.0f, 5.0f);

  EXPECT_FALSE(inputHandler.getState(7).has_value());
  const auto lookInput = inputHandler.consumeLookInput(19);
  ASSERT_TRUE(lookInput.has_value());
  EXPECT_FLOAT_EQ(lookInput->yawDelta, -0.05f);
  EXPECT_FLOAT_EQ(lookInput->pitchDelta, -0.05f);
}
