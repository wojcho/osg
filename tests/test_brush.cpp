#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "physics/Brush.hpp"

using game::math::Vector3;
using game::physics::Brush;
using game::physics::Plane;

namespace {

// The solid under z = y, between y = 0, z = 0 and x = -1..1.
std::vector<Plane> wedge() {
  return {
    {{1, 0, 0}, 1},  {{-1, 0, 0}, 1}, {{0, 1, 0}, 2},
    {{0, 0, -1}, 0}, {{0, -1, 1}, 0},
  };
}

}  // namespace

TEST(BrushTest, BoxHasSixPlanesAndExactBounds) {
  const Brush brush = Brush::box({1, 2, 3}, {2, 4, 6});

  EXPECT_EQ(brush.getPlanes().size(), 6U);
  EXPECT_EQ(brush.getBounds().mins, Vector3(0, 0, 0));
  EXPECT_EQ(brush.getBounds().maxs, Vector3(2, 4, 6));
}

TEST(BrushTest, BuildsWedgeAndAddsBevels) {
  const Brush brush(wedge());

  EXPECT_NEAR(brush.getBounds().maxs.z, 2.0f, 1e-4f);
  EXPECT_GT(brush.getPlanes().size(), wedge().size());
}

TEST(BrushTest, RejectsOpenSolid) {
  auto faces = wedge();
  faces.erase(faces.begin() + 3);  // Remove the floor.

  EXPECT_THROW(Brush{faces}, std::invalid_argument);
}

TEST(BrushTest, RejectsInvalidInput) {
  EXPECT_THROW(Brush{std::vector<Plane>{}}, std::invalid_argument);
  EXPECT_THROW(Brush::box({0, 0, 0}, {1, 1, 0}), std::invalid_argument);
  EXPECT_THROW(Brush::box({0, 0, 0}, {1, -1, 1}), std::invalid_argument);

  auto faces = wedge();
  faces[0].normal = {0, 0, 0};
  EXPECT_THROW(Brush{faces}, std::invalid_argument);
}

TEST(BrushTest, FacesWindAroundTheirNormals) {
  for (const Brush& brush :
       {Brush(wedge()), Brush::box({1, 2, 3}, {2, 4, 6}, {0.3f, 0.6f, 0.9f})}) {
    for (const auto& face : brush.getFaces()) {
      const auto& v = face.vertices;
      for (std::size_t i = 0; i < v.size(); ++i) {
        const Vector3 a = v[(i + 1) % v.size()] - v[i];
        const Vector3 b = v[(i + 2) % v.size()] - v[(i + 1) % v.size()];
        EXPECT_GT(a.cross(b).dot(face.normal), 0.0f);
      }
    }
  }
}

TEST(BrushTest, FacesExcludeBevelsAndUnusedPlanes) {
  EXPECT_EQ(Brush(wedge()).getFaces().size(), 5U);

  auto faces = wedge();
  faces.push_back(faces[0]);       // Repeated.
  faces.push_back({{1, 0, 0}, 5});  // Never touches the solid.
  EXPECT_EQ(Brush(faces).getFaces().size(), 5U);
}
