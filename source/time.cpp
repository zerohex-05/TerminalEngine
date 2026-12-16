// Header
#include <terminal/time.hpp>
using namespace terminal;

// Libraries
#include <SDL3/SDL.h>
#include <SDL3/SDL_timer.h>

// Constructors
Time::Time() {
  prev_time_ = SDL_GetPerformanceCounter();
  Update();
}

// Functions
void Time::Update() {
  const uint64_t now = SDL_GetPerformanceCounter();
  delta_time_ = static_cast<float>(
      static_cast<double>(now - prev_time_) /
      static_cast<double>(SDL_GetPerformanceFrequency())
  );
  prev_time_ = now;
}
