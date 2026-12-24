#pragma once

// Libraries
#include "../vectors.hpp"
#include "../graphics/model.hpp"
#include "../graphics/skeletal.hpp"
#include <string>
#include <vector>

namespace terminal::components {
  class Entity {
  protected:
    graphics::Model* model_ = nullptr;
    graphics::Skeletal* skeletal_ = nullptr;

    std::vector<std::string> animation_names_;
    
  public:
    /// Holds Entity Transform
    terminal::Transform transform_;

    /// Creates a new blank entity
    Entity();
    /// Creates a new entity with a Model
    /// - `path` -> The path to the model file (glb)
    Entity(const char* path);
    ~Entity();

    /// Updates the entity and all components
    virtual void Update();
    /// Draws the entity and all components
    virtual void Draw();
  };
}
