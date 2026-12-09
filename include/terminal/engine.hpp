// Define once
#pragma once

// Libraries
#include <iostream>
#include <functional>
#include <SDL3/SDL.h>

// Structures
typedef struct TerminalEngineStartupFlags {
    const char* window_title;
    uint32_t width, height;
} TerminalEngineStartupFlags;

// Classes
class TerminalEngine {
private:    // Variables
    SDL_Window* window;
    SDL_GLContext context;

public:
    // Variables
    /// Stores if the engine is currently runnind
    bool active;

    // Constructors
    /// Creates a new engine
    /// - `flags` -> All startup flags needed (ex: window title)
    TerminalEngine(TerminalEngineStartupFlags flags);
    /// Automatic deconstructor
    ~TerminalEngine();

    // Functions
    /// Starts the engine loop
    /// - `logic` -> Lamdba function, logic code
    /// - `render` -> Lambda function, render code
    void start(std::function<void()> logic, std::function<void()> render);
};