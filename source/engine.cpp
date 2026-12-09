// Header
#include <terminal/engine.hpp>

// Libraries
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

// Constructors
TerminalEngine::TerminalEngine(TerminalEngineStartupFlags flags) {
    SDL_Init(SDL_INIT_VIDEO);

    this->window = SDL_CreateWindow(
        flags.window_title, 
        flags.width, flags.height, 
        0 // SDL_WINDOW_OPENGL
    );

    if (window == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window %s\n", SDL_GetError());
        throw 1;
    }

    this->active = true;
}
TerminalEngine::~TerminalEngine() {
    SDL_DestroyWindow(this->window);
    SDL_Quit();
}

// Functions
void TerminalEngine::start(std::function<void()> logic, std::function<void()> render) {
    while (this->active) {
        // Clear screen

        // Poll update
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    this->active = false;
                    break;
                default:
                    break;
            }
        }

        // Logic update
        logic();

        // Render update
        render();

        // Swap buffers
    }
}