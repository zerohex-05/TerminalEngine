// Header
#include <terminal/components/entity.hpp>

// Namespace
using namespace Terminal::Components;

// Modules
#include <terminal/graphics/model.hpp>
#include <terminal/graphics/skeletal.hpp>

// Libraries
#include <SDL3/SDL_log.h>

// Constructors
Entity::Entity() { }
Entity::Entity(const char* path) {
  model = new Graphics::Model(path);
}
Entity::Entity(SkeletalEntityOpts opts) {
  skeletal = new Graphics::Skeletal(opts.file_path.c_str());
  skeletal->set_animation(opts.current_animation);
  animation_names = opts.animation_names;
}
Entity::~Entity() {
  if (model) delete model;
  if (skeletal) delete skeletal;
}

// Functions
void Entity::animate(std::string name) {
  if (skeletal == nullptr) {
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "No Skeleton to animate");
    return;
  }
  unsigned index = 0;
  for (index = 0; index < animation_names.size(); index++) {
    if (animation_names[index] == name) break;
  }
  skeletal->set_animation(index);
}
void Entity::animate(unsigned id) {
  if (skeletal == nullptr) {
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "No Skeleton to animate");
    return;
  }
  skeletal->set_animation(id);
}
void Entity::update() {
  if (model) {
    model->position = position;
    model->rotation = rotation;
    model->scale = scale;
  }
  if (skeletal) {
    skeletal->position = position;
    skeletal->rotation = rotation;
    skeletal->scale = scale;
    skeletal->update();
  }
}
void Entity::draw() {
  if (model) model->draw();
  if (skeletal) skeletal->draw();
}
