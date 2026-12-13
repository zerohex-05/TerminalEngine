// Define once
#pragma once

// Libraries
#include <cstdint>

// Namespace
namespace Terminal {
  class Time {
  private:
    // Variables
    uint64_t prev_time;

  public:
    // Variables
    /// Stores current Delta Time for program
    float delta_time = 0.0f;

    // Constructors
    /// Creates a time handler
    Time();

    // Functions
    /// Updates the time handler
    void update();
  };
}
