// Define once
#pragma once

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

    Uint32 prev_time;

public:
    // Variables
    /// Stores if the engine is currently runnind
    bool active;

    /// Stores the DeltaTime of the engine
    static float delta_time;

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
