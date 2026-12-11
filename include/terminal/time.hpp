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
    float delta_time;

    // Constructors
    Time();

    // Functions
    void update();
  };
}
