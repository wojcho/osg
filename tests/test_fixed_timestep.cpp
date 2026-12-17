#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include "simulation/FixedTimestep.hpp"

using game::simulation::FixedTimestep;

TEST(FixedTimestepTest, KeepsRemainderBetweenFrames) {
  FixedTimestep timestep(0.25, 1.0);

  EXPECT_EQ(timestep.advance(0.125), 0);
  EXPECT_EQ(timestep.advance(0.125), 1);
  EXPECT_EQ(timestep.advance(0.625), 2);
  EXPECT_EQ(timestep.advance(0.125), 1);
}

TEST(FixedTimestepTest, LimitsLongFrames) {
  FixedTimestep timestep(0.25, 0.5);

  EXPECT_EQ(timestep.advance(10.0), 2);
}

TEST(FixedTimestepTest, IgnoresInvalidElapsedTime) {
  FixedTimestep timestep(0.25, 1.0);

  EXPECT_EQ(timestep.advance(-1.0), 0);
  EXPECT_EQ(timestep.advance(std::numeric_limits<double>::quiet_NaN()), 0);
  EXPECT_EQ(timestep.advance(0.25), 1);
}

TEST(FixedTimestepTest, RejectsInvalidStep) {
  EXPECT_THROW(FixedTimestep(0.0), std::invalid_argument);
}
