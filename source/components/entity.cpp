// Header
#include <terminal/components/entity.hpp>

// Namespace
using namespace Terminal::Components;

// Modules
#include <terminal/graphics/model.hpp>
#include <terminal/graphics/skeletal.hpp>

// Libraries

// Constructors
Entity::Entity() { }
Entity::Entity(const char* path) {
  this->model = new Graphics::Model(path);
}
Entity::Entity(SkeletalEntityOpts opts) {
  this->skeletal = new Graphics::Skeletal(opts.file_path.c_str());
  this->skeletal->animation(opts.current_animation);
  this->animation_names = opts.animation_names;
}
Entity::~Entity() {
  if (this->model) delete this->model;
  if (this->skeletal) delete this->skeletal;
}

// Functions
void Entity::set_anim(std::string name) {
  if (typeid(*this) != typeid(Entity)) return;
  if (this->skeletal == nullptr) return;
  unsigned index = 0;
  for (index = 0; index < this->animation_names.size(); index++) {
    if (this->animation_names[index] == name) break;
  }
  this->skeletal->animation(index);
}
void Entity::update() {
  if (this->model) {
    this->model->position = position;
    this->model->rotation = rotation;
    this->model->scale = scale;
  }
  if (this->skeletal) {
    this->skeletal->position = position;
    this->skeletal->rotation = rotation;
    this->skeletal->scale = scale;
    this->skeletal->update();
  }
}
void Entity::draw() {
  if (this->model) this->model->draw();
  if (this->skeletal) this->skeletal->draw();
}
