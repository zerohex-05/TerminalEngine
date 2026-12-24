// Header
#include <terminal/components/entity.hpp>
using namespace terminal::components;

// Libraries
#include <terminal/graphics/model.hpp>
#include <terminal/graphics/skeletal.hpp>
#include <SDL3/SDL_log.h>

// Constructors
Entity::Entity() { }
Entity::Entity(const char* path) {
  model_ = new graphics::Model(path);
}
Entity::~Entity() { }

// Functions
void Entity::Update() { }
void Entity::Draw() { }
