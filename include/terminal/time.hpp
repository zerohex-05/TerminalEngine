// Define once
#pragma once

// Namespace
namespace Terminal {
  class Time {
  private:
    // Variables
    double prev_time;

  public:
    // Variables
    /// Stores current Delta Time for program
    float delta_time;

    // Constructors
    /// Creates a time handler
    Time();

    // Functions
    /// Updates the time handler
    void update();
  };
}
