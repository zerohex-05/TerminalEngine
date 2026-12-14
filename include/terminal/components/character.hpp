// Define once
#pragma once

// Modules
#include "../vectors.hpp"
#include "entity.hpp"

// Libraries

// Namespace
namespace Terminal::Components {
    class Character : public Entity {
    protected:
        // Variables

    public:
        // Variables
        Vector3 velocity;

        // Constructors
        Character(SkeletalEntityOpts opts);
        ~Character();

        // Functions
        void update() override;
        void draw() override;
    };
}