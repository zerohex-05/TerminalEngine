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
Entity::Entity(SkeletalEntityOpts opts) {
  skeletal_ = new graphics::Skeletal(opts.file_path.c_str());
  skeletal_->SetAnimation(opts.current_animation);
  animation_names_ = opts.animation_names;
}
Entity::~Entity() {
  if (model_) delete model_;
  if (skeletal_) delete skeletal_;
}

// Functions
void Entity::Animate(std::string name) {
  if (skeletal_ == nullptr) {
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "No Skeleton to animate");
    return;
  }
  unsigned index = 0;
  for (index = 0; index < animation_names_.size(); index++) {
    if (animation_names_[index] == name) break;
  }
  skeletal_->SetAnimation(index);
}
void Entity::Animate(unsigned id) {
  if (skeletal_ == nullptr) {
    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "No Skeleton to animate");
    return;
  }
  skeletal_->SetAnimation(id);
}
void Entity::Update() {
  if (model_) {
    model_->position_ = position_;
    model_->rotation_ = rotation_;
    model_->scale_ = scale_;
  }
  if (skeletal_) {
    skeletal_->position_ = position_;
    skeletal_->rotation_ = rotation_;
    skeletal_->scale_ = scale_;
    skeletal_->Update();
  }
}
void Entity::Draw() {
  if (model_) model_->Draw();
  if (skeletal_) skeletal_->Draw();
}
