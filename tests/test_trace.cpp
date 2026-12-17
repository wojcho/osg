#include <gtest/gtest.h>

#include <cmath>
#include <random>
#include <vector>

#include "physics/Trace.hpp"

using game::math::Vector3;
using game::physics::Aabb;
using game::physics::Brush;
using game::physics::SURFACE_EPSILON;
using game::physics::traceBox;

namespace {

const Aabb CUBE{{-0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, 0.5f}};
const Aabb FEET{{-0.35f, -0.35f, 0.0f}, {0.35f, 0.35f, 1.8f}};
const Aabb POINT{};

// A 2 m cube at the origin.
std::vector<Brush> block() {
  return {Brush::box({0, 0, 0}, {2, 2, 2})};
}

// Separating axis test between an axis-aligned cube and a rotated box. Returns
// the widest gap; negative means they overlap. Independent of the trace code.
float separation(
  const Vector3& cubeCenter, const Vector3& size, const Vector3& rotation
) {
  const Vector3 world[] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
  const Vector3 local[] = {
    world[0].rotatedBy(rotation), world[1].rotatedBy(rotation),
    world[2].rotatedBy(rotation)
  };

  std::vector<Vector3> axes(world, world + 3);
  axes.insert(axes.end(), local, local + 3);
  for (const Vector3& a : world) {
    for (const Vector3& b : local) {
      axes.push_back(a.cross(b));
    }
  }

  float widest = -1e9f;
  for (const Vector3& candidate : axes) {
    if (candidate.length() < 1e-3f) {
      continue;
    }
    const Vector3 axis = candidate.normalized();
    const float cube = 0.5f * (std::abs(axis.x) + std::abs(axis.y) +
                               std::abs(axis.z));
    const float box = 0.5f * (size.x * std::abs(axis.dot(local[0])) +
                              size.y * std::abs(axis.dot(local[1])) +
                              size.z * std::abs(axis.dot(local[2])));
    widest = std::max(widest, std::abs(axis.dot(cubeCenter)) - cube - box);
  }
  return widest;
}

}  // namespace

TEST(TraceTest, StopsShortOfSurface) {
  const auto result = traceBox(block(), {-5, 0, 0}, {5, 0, 0}, CUBE);

  ASSERT_TRUE(result.hit());
  EXPECT_NEAR(result.endPosition.x, -1.5f - SURFACE_EPSILON, 1e-5f);
  EXPECT_EQ(result.normal, Vector3(-1, 0, 0));
  EXPECT_FALSE(result.startSolid);
}

TEST(TraceTest, MissReachesTheEnd) {
  const auto result = traceBox(block(), {-5, 3, 0}, {5, 3, 0}, CUBE);

  EXPECT_FALSE(result.hit());
  EXPECT_EQ(result.endPosition, Vector3(5, 3, 0));
  EXPECT_EQ(result.normal, Vector3());
}

TEST(TraceTest, DoesNotTunnelThroughThinWall) {
  const std::vector<Brush> wall{Brush::box({0, 0, 0}, {0.01f, 10, 10})};

  EXPECT_TRUE(traceBox(wall, {-100, 0, 0}, {100, 0, 0}, CUBE).hit());
}

TEST(TraceTest, ReportsNearestBrushInAnyOrder) {
  const Brush near = Brush::box({3, 0, 0}, {1, 1, 1});
  const Brush far = Brush::box({6, 0, 0}, {1, 1, 1});

  for (const auto& brushes :
       {std::vector<Brush>{near, far}, std::vector<Brush>{far, near}}) {
    const auto result = traceBox(brushes, {0, 0, 0}, {10, 0, 0}, POINT);
    EXPECT_NEAR(result.endPosition.x, 2.5f, 2 * SURFACE_EPSILON);
  }
}

TEST(TraceTest, FeetOriginHullLandsOnFloor) {
  const std::vector<Brush> floor{Brush::box({0, 0, -0.5f}, {10, 10, 1})};

  const auto result = traceBox(floor, {0, 0, 2}, {0, 0, -2}, FEET);

  EXPECT_NEAR(result.endPosition.z, SURFACE_EPSILON, 1e-5f);
  EXPECT_EQ(result.normal, Vector3::up());
}

TEST(TraceTest, RestingContactAllowsSlidingButNotSinking) {
  const std::vector<Brush> floor{Brush::box({0, 0, -0.5f}, {10, 10, 1})};
  const Vector3 rest =
    traceBox(floor, {0, 0, 1}, {0, 0, -1}, FEET).endPosition;

  EXPECT_FALSE(traceBox(floor, rest, rest + Vector3(2, 0, 0), FEET).hit());
  EXPECT_FALSE(traceBox(floor, rest, rest + Vector3(0, 0, 1), FEET).hit());

  const auto down = traceBox(floor, rest, rest - Vector3(0, 0, 1), FEET);
  EXPECT_FLOAT_EQ(down.fraction, 0.0f);
  EXPECT_FALSE(down.startSolid);
}

TEST(TraceTest, ReportsStartingInsideAndAllowsLeaving) {
  const auto result = traceBox(block(), {0, 0, 0}, {5, 0, 0}, CUBE);

  EXPECT_TRUE(result.startSolid);
  EXPECT_FALSE(result.allSolid);
  EXPECT_FALSE(result.hit());
}

TEST(TraceTest, ReportsAllSolid) {
  const auto result = traceBox(block(), {0, 0, 0}, {0.1f, 0, 0}, CUBE);

  EXPECT_TRUE(result.startSolid);
  EXPECT_TRUE(result.allSolid);
  EXPECT_FLOAT_EQ(result.fraction, 0.0f);
}

TEST(TraceTest, SlopeReturnsItsNormal) {
  const std::vector<Brush> slope{Brush(
    {{{1, 0, 0}, 1},
     {{-1, 0, 0}, 1},
     {{0, 1, 0}, 2},
     {{0, 0, -1}, 0},
     {{0, -1, 1}, 0}}
  )};

  const auto result = traceBox(slope, {0, 1, 5}, {0, 1, 0}, POINT);

  EXPECT_NEAR(result.endPosition.z, 1.0f, 2 * SURFACE_EPSILON);
  EXPECT_NEAR(result.normal.z, std::sqrt(0.5f), 1e-5f);
  EXPECT_NEAR(result.normal.y, -std::sqrt(0.5f), 1e-5f);
}

TEST(TraceTest, OverlapMatchesSeparatingAxisTest) {
  std::mt19937 random(1);
  std::uniform_real_distribution<float> angle(-3.1f, 3.1f);
  std::uniform_real_distribution<float> side(0.2f, 3.0f);
  std::uniform_real_distribution<float> place(-3.0f, 3.0f);

  int checked = 0;
  for (int i = 0; i < 200; ++i) {
    const Vector3 size(side(random), side(random), side(random));
    // Every other box turns about one axis only, the common case in maps.
    const Vector3 rotation =
      i % 2 == 0 ? Vector3(0, angle(random), 0)
                 : Vector3(angle(random), angle(random), angle(random));
    const std::vector<Brush> brushes{Brush::box({0, 0, 0}, size, rotation)};

    for (int j = 0; j < 200; ++j) {
      const Vector3 point(place(random), place(random), place(random));
      const float gap = separation(point, size, rotation);
      if (std::abs(gap) < 1e-3f) {
        continue;  // Too close to the surface to call.
      }
      ++checked;
      ASSERT_EQ(traceBox(brushes, point, point, CUBE).startSolid, gap < 0)
        << "box " << i << ", point " << j << ", gap " << gap;
    }
  }
  EXPECT_GT(checked, 30000);
}

TEST(TraceTest, SweepsNeverEndInsideABrush) {
  std::mt19937 random(2);
  std::uniform_real_distribution<float> angle(-3.1f, 3.1f);
  std::uniform_real_distribution<float> place(-6.0f, 6.0f);

  int hits = 0;
  for (int i = 0; i < 20000; ++i) {
    const std::vector<Brush> brushes{Brush::box(
      {0, 0, 0}, {3, 2, 1}, {angle(random), angle(random), angle(random)}
    )};
    const Vector3 start(place(random), place(random), place(random));
    const Vector3 end(place(random) / 4, place(random) / 4, 0);

    const auto result = traceBox(brushes, start, end, CUBE);
    if (result.startSolid) {
      continue;
    }
    hits += result.hit() ? 1 : 0;
    const Vector3 stop = result.endPosition;
    ASSERT_FALSE(traceBox(brushes, stop, stop, CUBE).startSolid) << i;
  }
  EXPECT_GT(hits, 1000);
}
