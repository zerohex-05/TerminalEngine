// Header
#include <terminal/components/character.hpp>
using namespace Terminal::Components;

// Libraries
#include <terminal/engine.hpp>
#include <terminal/components/entity.hpp>

// Constructors
Character::Character(SkeletalEntityOpts opts) : Entity(opts) {
    
}
Character::~Character() { }

// Functions
void Character::update() {
    // Move and Slide
    position += velocity * Engine::time.delta_time;
    Entity::update();
}
void Character::draw() {
    Entity::draw();
}