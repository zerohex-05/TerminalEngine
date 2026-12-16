// Header
#include <terminal/engine.hpp>

// Libraries
#include <terminal/input.hpp>
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_opengl.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_mouse.h>

// Variables
terminal::Time Engine::time_;
terminal::Vector2 Engine::window_size_;
terminal::InputController Engine::input_ = terminal::InputController(terminal::input::Layout::COLEMAK);

// Constructors
Engine::Engine(EngineStartupFlags flags) {
    // Init SDL3
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

    window_size_ = terminal::Vector2(flags.width, flags.height);
    window_ = SDL_CreateWindow(
        flags.window_title, 
        flags.width, flags.height, 
        SDL_WINDOW_OPENGL
    );

    if (window_ == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window %s\n", SDL_GetError());
        throw 1;
    } else {
        SDL_SetWindowRelativeMouseMode(window_, true);
    }

    // Init OpenGL
    context_ = SDL_GL_CreateContext(window_);
    if (window_ == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_GPU, "Failed to create OpenGL Context %s\n", SDL_GetError());
        throw 1;
    }
    SDL_GL_MakeCurrent(window_, context_);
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

    active_ = true;
}
Engine::~Engine() {
    SDL_GL_DestroyContext(context_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

// Functions
void Engine::Start(std::function<void()> logic, std::function<void()> render) {
    while (active_) {
        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Poll update
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    active_ = false;
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    if (event.button.button != SDL_BUTTON_LEFT) continue;
                    SDL_SetWindowRelativeMouseMode(window_, true);
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.key != SDLK_ESCAPE) continue;
                    SDL_SetWindowRelativeMouseMode(window_, false);
                    break;
                default:
                    break;
            }
        }

        // Logic update
        time_.Update();
        input_.Update();
        logic();

        // Render update
        render();

        // Swap buffers
        SDL_GL_SwapWindow(window_);
    }
}
