// Header
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <terminal/engine.hpp>

// Libraries
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_opengl.h>

// Variables
Terminal::Time Engine::time;
Terminal::Vector2 Engine::window_size;

// Constructors
Engine::Engine(EngineStartupFlags flags) {
    // Init SDL3
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

    this->window_size = Terminal::Vector2(flags.width, flags.height);
    this->window = SDL_CreateWindow(
        flags.window_title, 
        flags.width, flags.height, 
        SDL_WINDOW_OPENGL
    );

    if (window == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window %s\n", SDL_GetError());
        throw 1;
    }

    // Init OpenGL
    this->context = SDL_GL_CreateContext(this->window);
    if (this->window == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to create OpenGL Context %s\n", SDL_GetError());
        throw 1;
    }
    SDL_GL_MakeCurrent(window, this->context);
    if (!SDL_GL_SetSwapInterval(-1)) // Adaptive
        SDL_GL_SetSwapInterval(1); // Standard

    if (!gladLoadGLLoader([](const char* name) -> void* {
                              return reinterpret_cast<void*>(SDL_GL_GetProcAddress(name));
                          })) {
        SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to init GLAD");
        throw 1;
    }

    glEnable(GL_COLOR_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthFunc(GL_LESS);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glClearColor(0,0,0, 1);
    glViewport(0, 0, flags.width, flags.height);

    this->active = true;
}
Engine::~Engine() {
    SDL_GL_DestroyContext(this->context);
    SDL_DestroyWindow(this->window);
    SDL_Quit();
}

// Functions
void Engine::start(std::function<void()> logic, std::function<void()> render) {
    while (this->active) {
        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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
        this->time.update();
        logic();

        // Render update
        render();

        // Swap buffers
        SDL_GL_SwapWindow(window);
    }
}
