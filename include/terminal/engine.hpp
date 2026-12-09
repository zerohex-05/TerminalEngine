// Define once
#pragma once

// Libraries
#include <SDL3/SDL.h>

// Structures
typedef struct TerminalEngineStartupFlags {
    const char* window_title;
    uint32_t width, height;
} TerminalEngineStartupFlags;

// Classes
class TerminalEngine {
private:
    // Variables
    SDL_Window* window;

public:
    // Variables
    bool active;

    // Constructors
    TerminalEngine(TerminalEngineStartupFlags flags);
    ~TerminalEngine();

    // Functions
    void start();
};