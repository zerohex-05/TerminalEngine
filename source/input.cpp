// Header
#include <terminal/input.hpp>
using namespace terminal;

// Libraries
#include <terminal/engine.hpp>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_keyboard.h>

// Constructors
InputController::InputController(input::Layout layout) : layout_(layout) { 
    // Setting up binds
    binds_["movement"] = input::Action {
        input::ActionType::AXIS2D,
        std::nullopt,
        std::nullopt,
        Vector2()
    };
    binds_["look"] = input::Action {
        input::ActionType::AXIS2D,
        std::nullopt,
        std::nullopt,
        Vector2()
    };
    binds_["sprint"] = input::Action {
        input::ActionType::BUTTON,
        false,
        std::nullopt,
        std::nullopt
    };
    binds_["interact"] = input::Action {
        input::ActionType::BUTTON,
        false,
        std::nullopt,
        std::nullopt
    };
}
InputController::~InputController() { }

// Functions
void InputController::handle_all(const bool* keys) {
    if (binds_["movement"].axis2d != std::nullopt) {
        binds_["movement"].axis2d->x = 0;
        binds_["movement"].axis2d->y = 0;
        if (layout_ == input::Layout::QWERTY) { if (keys[SDL_SCANCODE_S]) binds_["movement"].axis2d->y -= 1; }
        else if (keys[SDL_SCANCODE_R]) binds_["movement"].axis2d->y -= 1;
        if (keys[SDL_SCANCODE_W]) binds_["movement"].axis2d->y += 1;
        if (keys[SDL_SCANCODE_A]) binds_["movement"].axis2d->x -= 1;
        if (layout_ == input::Layout::QWERTY) { if (keys[SDL_SCANCODE_D]) binds_["movement"].axis2d->x += 1; }
        else if (keys[SDL_SCANCODE_S]) binds_["movement"].axis2d->x += 1;
    }
    if (binds_["sprint"].pressed != std::nullopt) {
        if (keys[SDL_SCANCODE_SPACE]) binds_["sprint"].pressed = true;
        else binds_["sprint"].pressed = false;
    }
}
void InputController::Update() { 
    // Keyboard
    int num_keys = 0;
    const bool* keys = SDL_GetKeyboardState(&num_keys);
    if (num_keys) handle_all(keys);

    // Mouse
    if (binds_["look"].axis2d != std::nullopt) {
        float relx, rely;
        SDL_MouseButtonFlags buttons = SDL_GetRelativeMouseState(&relx, &rely);
        binds_["look"].axis2d->x = relx;
        binds_["look"].axis2d->y = rely;
        if (binds_["interact"].pressed != std::nullopt) {
            binds_["interact"].pressed = buttons & SDL_BUTTON_LMASK;
        }
    }
}
