// Header
#include <terminal/time.hpp>

// Libraries
#include <SDL3/SDL.h>

// Namespace
using namespace Terminal;

// Constructors
Time::Time() {
  this->prev_time = SDL_GetTicks();
  this->update();
}

// Functions
void Time::update() {
  double current_time = SDL_GetTicks();
  this->delta_time = (current_time - this->prev_time) / 1000.0f;
  this->prev_time = current_time;
}
