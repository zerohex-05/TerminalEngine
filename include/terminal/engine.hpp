// Define once
#pragma once

// Modules
#include "terminal/time.hpp"
#include "vectors.hpp"
#include "input.hpp"

// Libraries
#include <functional>
#include <SDL3/SDL.h>

// Structures
typedef struct EngineStartupFlags {
    const char* window_title;
    uint32_t width, height;
} EngineStartupFlags;

// Classes
class Engine {
private:    // Variables
    SDL_Window* window;
    SDL_GLContext context;

public:
    // Variables
    /// Stores if the engine is currently runnind
    bool active;
    /// Stores all info relating to time
    static Terminal::Time time;
    /// Stores size of window
    static Terminal::Vector2 window_size;
    /// Stores the Input controller
    static Terminal::InputController input;

    // Constructors
    /// Creates a new engine
    /// - `flags` -> All startup flags needed (ex: window title)
    Engine(EngineStartupFlags flags);
    /// Automatic deconstructor
    ~Engine();

    // Functions
    /// Starts the engine loop
    /// - `logic` -> Lamdba function, logic code
    /// - `render` -> Lambda function, render code
    void start(std::function<void()> logic, std::function<void()> render);
};
