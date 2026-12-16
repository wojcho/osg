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
  osg::ref_ptr<osgGA::GUIEventAdapter> event =
    new osgGA::GUIEventAdapter;

  event->setEventType(eventType);
  event->setKey(key);

  return handler.handle(*event, viewer);
}

bool keyDown(
  OsgInputHandler& handler,
  osgViewer::Viewer& viewer,
  const int key
) {
  return sendKey(handler, viewer, osgGA::GUIEventAdapter::KEYDOWN, key);
}

bool keyUp(
  OsgInputHandler& handler,
  osgViewer::Viewer& viewer,
  const int key
) {
  return sendKey(handler, viewer, osgGA::GUIEventAdapter::KEYUP, key);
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

  EXPECT_EQ(
    state->movementDirection,
    Vector3(1.0f, 1.0f, 0.0f)
  );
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

  EXPECT_FALSE(sendKey(
    osgInputHandler,
    viewer,
    osgGA::GUIEventAdapter::PUSH,
    'w'
  ));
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
