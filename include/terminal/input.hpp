// Define once
#pragma once

// Libraries
#include "vectors.hpp"
#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <SDL3/SDL_events.h>

namespace Terminal {
    namespace Input {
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
        // Variables
        Input::Layout layout;

        // Functions
        void handle_all(const bool* keys);

    public:
        // Variables
        std::unordered_map<std::string, Input::Action> binds;

        // Constructors
        /// Creates a new input handler
        /// - `layout` -> Specifies the layout to use
        InputController(Input::Layout layout);
        ~InputController();

        // Functions
        /// Reads new inputs
        void update();
    };
}