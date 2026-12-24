#pragma once

// Libraries
#include "../vectors.hpp"
#include "entity.hpp"

namespace terminal::components {
    class Character : public Entity {
    public:
        /// Stores velocity in Vec3
        Vector3 velocity_;

        /// Creates an empty character
        Character();
        /// Creates a new character
        /// - `path` -> The path to the model file (glb)
        Character(const char* path);
        ~Character();

        // Functions
        /// Updates the character
        void Update() override;
        /// Draws the character
        void Draw() override;
    };
}
