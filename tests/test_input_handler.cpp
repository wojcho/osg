#include <gtest/gtest.h>

#include "input/InputCommand.hpp"
#include "input/InputHandler.hpp"
#include "input/LookInput.hpp"
#include "input/MovementInput.hpp"

using game::core::EntityId;
using game::input::Action;
using game::input::InputCommand;
using game::input::InputHandler;
using game::input::MovementInput;
using game::math::Vector3;

TEST(InputHandlerTest, DoesNotCreateStateUntilInputArrives) {
  const InputHandler inputHandler;

  EXPECT_FALSE(inputHandler.getState(1).has_value());
}

TEST(InputHandlerTest, PressedActionBecomesActiveForTargetPlayer) {
  InputHandler inputHandler;

  inputHandler.apply(InputCommand{42, Action::Jump, true});

  const auto state = inputHandler.getState(42);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->activeActions.count(Action::Jump), 1U);
}

TEST(InputHandlerTest, ReleasedActionBecomesInactive) {
  InputHandler inputHandler;

  inputHandler.apply(InputCommand{42, Action::Jump, true});
  inputHandler.apply(InputCommand{42, Action::Jump, false});

  const auto state = inputHandler.getState(42);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->activeActions.count(Action::Jump), 0U);
}

TEST(InputHandlerTest, MovementInputIsStoredForTargetPlayer) {
  InputHandler inputHandler;
  const Vector3 direction(0.0f, 1.0f, 0.0f);

  inputHandler.apply(MovementInput{42, direction});

  const auto state = inputHandler.getState(42);
  ASSERT_TRUE(state.has_value());
  EXPECT_EQ(state->movementDirection, direction);
}

TEST(InputHandlerTest, InputStatesAreIndependentBetweenPlayers) {
  InputHandler inputHandler;

  inputHandler.apply(InputCommand{1, Action::Jump, true});
  inputHandler.apply(MovementInput{2, Vector3(1.0f, 0.0f, 0.0f)});

  const auto firstPlayerState = inputHandler.getState(1);
  const auto secondPlayerState = inputHandler.getState(2);

  ASSERT_TRUE(firstPlayerState.has_value());
  ASSERT_TRUE(secondPlayerState.has_value());

  EXPECT_EQ(firstPlayerState->activeActions.count(Action::Jump), 1U);
  EXPECT_EQ(firstPlayerState->movementDirection, Vector3::zero());

  EXPECT_EQ(secondPlayerState->activeActions.count(Action::Jump), 0U);
  EXPECT_EQ(secondPlayerState->movementDirection, Vector3(1.0f, 0.0f, 0.0f));
}

TEST(InputHandlerTest, RemovingPlayerDiscardsItsInputState) {
  InputHandler inputHandler;

  inputHandler.apply(InputCommand{42, Action::Jump, true});
  inputHandler.removePlayer(42);

  EXPECT_FALSE(inputHandler.getState(42).has_value());
}

TEST(InputHandlerTest, IgnoresInvalidZeroPlayerId) {
  InputHandler inputHandler;

  inputHandler.apply(InputCommand{EntityId{0}, Action::Jump, true});
  inputHandler.apply(MovementInput{EntityId{0}, Vector3(0.0f, 1.0f, 0.0f)});

  EXPECT_FALSE(inputHandler.getState(0).has_value());
}

TEST(InputHandlerTest, LookInputAccumulatesUntilConsumed) {
  InputHandler inputHandler;

  inputHandler.apply(game::input::LookInput{42, 0.1f, -0.2f});
  inputHandler.apply(game::input::LookInput{42, 0.3f, 0.4f});

  const auto state = inputHandler.getState(42);
  ASSERT_TRUE(state.has_value());
  EXPECT_FLOAT_EQ(state->yawDelta, 0.4f);
  EXPECT_FLOAT_EQ(state->pitchDelta, 0.2f);

  const auto consumed = inputHandler.consumeLookInput(42);
  ASSERT_TRUE(consumed.has_value());
  EXPECT_EQ(consumed->targetPlayer, 42U);
  EXPECT_FLOAT_EQ(consumed->yawDelta, 0.4f);
  EXPECT_FLOAT_EQ(consumed->pitchDelta, 0.2f);

  const auto resetState = inputHandler.getState(42);
  ASSERT_TRUE(resetState.has_value());
  EXPECT_FLOAT_EQ(resetState->yawDelta, 0.0f);
  EXPECT_FLOAT_EQ(resetState->pitchDelta, 0.0f);
}

TEST(InputHandlerTest, ConsumingLookInputForUnknownPlayerReturnsNullopt) {
  InputHandler inputHandler;

  EXPECT_FALSE(inputHandler.consumeLookInput(42).has_value());
}

TEST(InputHandlerTest, LookInputIsIndependentBetweenPlayers) {
  InputHandler inputHandler;
  inputHandler.apply(game::input::LookInput{1, 0.1f, 0.2f});
  inputHandler.apply(game::input::LookInput{2, -0.3f, -0.4f});

  const auto first = inputHandler.consumeLookInput(1);
  const auto second = inputHandler.consumeLookInput(2);
  ASSERT_TRUE(first.has_value());
  ASSERT_TRUE(second.has_value());
  EXPECT_FLOAT_EQ(first->yawDelta, 0.1f);
  EXPECT_FLOAT_EQ(first->pitchDelta, 0.2f);
  EXPECT_FLOAT_EQ(second->yawDelta, -0.3f);
  EXPECT_FLOAT_EQ(second->pitchDelta, -0.4f);
}

TEST(InputHandlerTest, TapBetweenTicksIsReportedOnce) {
  game::input::InputHandler handler;
  const auto jump = game::input::Action::Jump;
  handler.apply(game::input::InputCommand{1, jump, true});
  handler.apply(game::input::InputCommand{1, jump, false});

  EXPECT_EQ(handler.consumeActions(1).count(jump), 1U);
  EXPECT_EQ(handler.consumeActions(1).count(jump), 0U);
}

TEST(InputHandlerTest, HeldActionIsReportedEveryTime) {
  game::input::InputHandler handler;
  const auto jump = game::input::Action::Jump;
  handler.apply(game::input::InputCommand{1, jump, true});

  EXPECT_EQ(handler.consumeActions(1).count(jump), 1U);
  EXPECT_EQ(handler.consumeActions(1).count(jump), 1U);
}
