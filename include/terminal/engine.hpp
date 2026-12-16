#pragma once

// Libraries
#include "terminal/time.hpp"
#include "vectors.hpp"
#include "input.hpp"
#include <functional>
#include <SDL3/SDL.h>

// Structures
typedef struct EngineStartupFlags {
    const char* window_title;
    uint32_t width, height;
} EngineStartupFlags;

// Classes
class Engine {
private:
    SDL_Window* window_;
    SDL_GLContext context_;

public:
    /// Stores if the engine is currently runnind
    bool active_;
    /// Stores all info relating to time
    static terminal::Time time_;
    /// Stores size of window
    static terminal::Vector2 window_size_;
    /// Stores the Input controller
    static terminal::InputController input_;

    /// Creates a new engine
    /// - `flags` -> All startup flags needed (ex: window title)
    Engine(EngineStartupFlags flags);
    /// Automatic deconstructor
    ~Engine();

    /// Starts the engine loop
    /// - `logic` -> Lamdba function, logic code
    /// - `render` -> Lambda function, render code
    void Start(std::function<void()> logic, std::function<void()> render);
};
