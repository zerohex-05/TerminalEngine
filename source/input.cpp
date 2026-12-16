// Header
#include <terminal/input.hpp>
using namespace Terminal;

// Libraries
#include <terminal/engine.hpp>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_keyboard.h>

// Constructors
InputController::InputController(Input::Layout layout) : layout(layout) { 
    // Setting up binds
    binds["movement"] = Input::Action {
        Input::ActionType::AXIS2D,
        std::nullopt,
        std::nullopt,
        Vector2()
    };
    binds["look"] = Input::Action {
        Input::ActionType::AXIS2D,
        std::nullopt,
        std::nullopt,
        Vector2()
    };
    binds["sprint"] = Input::Action {
        Input::ActionType::BUTTON,
        false,
        std::nullopt,
        std::nullopt
    };
    binds["interact"] = Input::Action {
        Input::ActionType::BUTTON,
        false,
        std::nullopt,
        std::nullopt
    };
}
InputController::~InputController() { }

// Functions
void InputController::handle_all(const bool* keys) {
    if (binds["movement"].axis2d != std::nullopt) {
        binds["movement"].axis2d->x = 0;
        binds["movement"].axis2d->y = 0;
        if (layout == Input::Layout::QWERTY) { if (keys[SDL_SCANCODE_S]) binds["movement"].axis2d->y -= 1; }
        else if (keys[SDL_SCANCODE_R]) binds["movement"].axis2d->y -= 1;
        if (keys[SDL_SCANCODE_W]) binds["movement"].axis2d->y += 1;
        if (keys[SDL_SCANCODE_A]) binds["movement"].axis2d->x -= 1;
        if (layout == Input::Layout::QWERTY) { if (keys[SDL_SCANCODE_D]) binds["movement"].axis2d->x += 1; }
        else if (keys[SDL_SCANCODE_S]) binds["movement"].axis2d->x += 1;
    }
    if (binds["sprint"].pressed != std::nullopt) {
        if (keys[SDL_SCANCODE_SPACE]) binds["sprint"].pressed = true;
        else binds["sprint"].pressed = false;
    }
}
void InputController::update() { 
    // Keyboard
    int num_keys = 0;
    const bool* keys = SDL_GetKeyboardState(&num_keys);
    if (num_keys) handle_all(keys);

    // Mouse
    if (binds["look"].axis2d != std::nullopt) {
        float relx, rely;
        SDL_MouseButtonFlags buttons = SDL_GetRelativeMouseState(&relx, &rely);
        binds["look"].axis2d->x = relx;
        binds["look"].axis2d->y = rely;
        if (binds["interact"].pressed != std::nullopt) {
            binds["interact"].pressed = buttons & SDL_BUTTON_LMASK;
        }
    }

    static float time_elap = 0.0f;
    time_elap += Engine::time.delta_time;
    if (time_elap > 0.5f) {
        time_elap = 0.0f;
        SDL_Log("Mouse x%f y%f. Interact (%i)", 
            binds["look"].axis2d->x, 
            binds["look"].axis2d->y,
            (int)*binds["interact"].pressed
        );
    }
}