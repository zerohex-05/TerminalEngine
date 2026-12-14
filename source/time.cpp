// Header
#include "SDL3/SDL_timer.h"
#include <terminal/time.hpp>

// Libraries
#include <SDL3/SDL.h>

// Namespace
using namespace Terminal;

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
