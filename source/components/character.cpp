// Header
#include <terminal/components/character.hpp>
using namespace terminal::components;

// Libraries
#include <terminal/engine.hpp>
#include <terminal/components/entity.hpp>

// Constructors
Character::Character() { }
Character::Character(const char* path) : Entity(path) { }
Character::~Character() { }

// Functions
void Character::Update() {
    transform_.position += velocity_ * Engine::time_.delta_time_;
    Entity::Update();
}
void Character::Draw() {
    Entity::Draw();
}
