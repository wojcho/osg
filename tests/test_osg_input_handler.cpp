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

}  // namespace

TEST(OsgInputHandlerTest, WKeyProducesForwardMovement) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  EXPECT_TRUE(keyDown(osgInputHandler, viewer, 'w'));

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, ReleasingMovementKeyStopsMovement) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  EXPECT_TRUE(keyUp(osgInputHandler, viewer, 'w'));

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::zero());
}

TEST(OsgInputHandlerTest, MultipleMovementKeysAreCombined) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  keyDown(osgInputHandler, viewer, 'd');

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());

  EXPECT_EQ(state->movementDirection, Vector3(1.0f, 1.0f, 0.0f));
}

TEST(OsgInputHandlerTest, OpposingKeysCancelEachOther) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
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
  OsgInputHandler osgInputHandler(inputHandler, 7);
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
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  EXPECT_FALSE(keyDown(osgInputHandler, viewer, 'x'));
  EXPECT_FALSE(inputHandler.getState(7).has_value());
}

TEST(OsgInputHandlerTest, NonKeyboardEventIsNotConsumed) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  EXPECT_FALSE(
    sendKey(osgInputHandler, viewer, osgGA::GUIEventAdapter::PUSH, 'w')
  );
  EXPECT_FALSE(inputHandler.getState(7).has_value());
}

TEST(OsgInputHandlerTest, InputIsRoutedToConfiguredPlayer) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 19);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');

  EXPECT_FALSE(inputHandler.getState(7).has_value());

  const auto state = inputHandler.getState(19);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, RepeatedKeyDownDoesNotChangeMovementMagnitude) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  keyDown(osgInputHandler, viewer, 'w');
  keyDown(osgInputHandler, viewer, 'w');

  const auto state = inputHandler.getState(7);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, Vector3::forward());
}

TEST(OsgInputHandlerTest, FirstMouseEventEstablishesBaselineOnly) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7);
  osgViewer::Viewer viewer;

  EXPECT_TRUE(sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 100.0f, 100.0f
  ));
  EXPECT_FALSE(inputHandler.getState(7).has_value());
}

TEST(OsgInputHandlerTest, MouseMovementProducesRelativeLookInput) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, 0.01f);
  osgViewer::Viewer viewer;

  sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 100.0f, 100.0f
  );
  EXPECT_TRUE(sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::DRAG, 110.0f, 120.0f
  ));

  const auto lookInput = inputHandler.consumeLookInput(7);
  ASSERT_TRUE(lookInput.has_value());
  EXPECT_FLOAT_EQ(lookInput->yawDelta, -0.1f);
  EXPECT_FLOAT_EQ(lookInput->pitchDelta, -0.2f);
}

TEST(OsgInputHandlerTest, MouseMovementAccumulatesAcrossEvents) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 7, 0.01f);
  osgViewer::Viewer viewer;

  sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 10.0f, 10.0f
  );
  sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 12.0f, 14.0f
  );
  sendMouse(
    osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 17.0f, 11.0f
  );

  const auto lookInput = inputHandler.consumeLookInput(7);
  ASSERT_TRUE(lookInput.has_value());
  EXPECT_FLOAT_EQ(lookInput->yawDelta, -0.07f);
  EXPECT_FLOAT_EQ(lookInput->pitchDelta, -0.01f);
}

TEST(OsgInputHandlerTest, MouseLookIsRoutedToConfiguredPlayer) {
  InputHandler inputHandler;
  OsgInputHandler osgInputHandler(inputHandler, 19, 0.01f);
  osgViewer::Viewer viewer;

  sendMouse(osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 0.0f, 0.0f);
  sendMouse(osgInputHandler, viewer, osgGA::GUIEventAdapter::MOVE, 5.0f, 5.0f);

  EXPECT_FALSE(inputHandler.getState(7).has_value());
  const auto lookInput = inputHandler.consumeLookInput(19);
  ASSERT_TRUE(lookInput.has_value());
  EXPECT_FLOAT_EQ(lookInput->yawDelta, -0.05f);
  EXPECT_FLOAT_EQ(lookInput->pitchDelta, -0.05f);
}
