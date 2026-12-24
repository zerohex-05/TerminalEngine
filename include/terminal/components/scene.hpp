#pragma once

// Libraries
#include "entity.hpp"
#include <vector>
#include <functional>

namespace terminal::components {
    class Scene {
    private:
        std::vector<Entity*> entities_;

    public:
        /// Creates a new Scene
        /// - `path` -> File path to the Scene file
        /// - `type_handle` -> Handles non-terminal types
        Scene(const char* path, std::function<Entity*(std::string name)> handle_entity);
        ~Scene();

        /// Updates the scene and it's components
        void Update();
        /// Draws the scene and it's components
        void Draw();
    };
}
