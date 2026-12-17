#pragma once

// Libraries
#include "entity.hpp"
#include <vector>

namespace terminal::components {
    class Scene {
    private:
        std::vector<Entity*> entities_;

    public:
        /// Creates a new Scene
        /// - `path` -> File path to the Scene file
        Scene(const char* path);
        ~Scene();

        /// Updates the scene and it's components
        void Update();
        /// Draws the scene and it's components
        void Draw();
    };
}