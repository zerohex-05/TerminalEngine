#pragma once

// Libraries
#include "vectors.hpp"
#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <SDL3/SDL_events.h>

namespace terminal {
    namespace input {
        enum Layout { QWERTY, COLEMAK };    // Used for development ease
        enum ActionType { BUTTON, AXIS, AXIS2D };

        struct Action {
            ActionType type;

            std::optional<bool> pressed;
            std::optional<float> axis;
            std::optional<Vector2> axis2d;
        };
    }

    class InputController {
    private:
        input::Layout layout_;

        void handle_all(const bool* keys);

    public:
        // Variables
        std::unordered_map<std::string, input::Action> binds_;

        /// Creates a new input handler
        /// - `layout` -> Specifies the layout to use
        InputController(input::Layout layout);
        ~InputController();

        /// Reads new inputs
        void Update();
    };
}