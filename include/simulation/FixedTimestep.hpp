#pragma once

namespace game::simulation {

// Turns variable frame times into a whole number of fixed simulation ticks.
class FixedTimestep {
 public:
  // Both arguments are in seconds and must be finite and positive. Frame times
  // above maxFrameTime are cut off, so a stall cannot cause a burst of ticks.
  explicit FixedTimestep(
    double step = 1.0 / 66.0, double maxFrameTime = 0.1
  );

  // Adds one frame's elapsed time and returns the number of ticks now due.
  int advance(double elapsed) noexcept;

  float getStep() const noexcept;

 private:
  double step;
  double maxFrameTime;
  double accumulated = 0.0;
};

}  // namespace game::simulation
