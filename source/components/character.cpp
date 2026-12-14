// Header
#include <terminal/components/character.hpp>
using namespace Terminal::Components;

// Modules
#include <terminal/components/entity.hpp>

// Libraries

// Constructors
Character::Character(SkeletalEntityOpts opts) : Entity(opts) {
    
}
Character::~Character() { }

// Functions
void Character::update() { 
    Entity::update();
}
void Character::draw() { 
    Entity::draw();
}