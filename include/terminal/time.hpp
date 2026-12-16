#pragma once

// Libraries
#include <cstdint>

namespace terminal {
  class Time {
  private:
    uint64_t prev_time_;

  public:
    /// Stores current Delta Time for program
    float delta_time_ = 0.0f;

    /// Creates a time handler
    Time();

    /// Updates the time handler
    void Update();
  };
}
