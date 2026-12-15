// Header
#include <terminal/time.hpp>
using namespace Terminal;

// Libraries
#include <SDL3/SDL.h>
#include <SDL3/SDL_timer.h>

// Constructors
Time::Time() {
  prev_time = SDL_GetPerformanceCounter();
  update();
}

// Functions
void Time::update() {
  const uint64_t now = SDL_GetPerformanceCounter();
  delta_time = static_cast<float>(
      static_cast<double>(now - prev_time) /
      static_cast<double>(SDL_GetPerformanceFrequency())
  );
  prev_time = now;
}
