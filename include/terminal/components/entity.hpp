#pragma once

// Libraries
#include "../vectors.hpp"
#include "../graphics/model.hpp"
#include "../graphics/skeletal.hpp"
#include <string>
#include <vector>

namespace terminal::components {
  typedef struct SkeletalEntityOpts {
    std::string file_path;
    unsigned current_animation;
    std::vector<std::string> animation_names;
  } SkeletalEntityOpts;

  class Entity {
  protected:
    graphics::Model* model_ = nullptr;
    graphics::Skeletal* skeletal_ = nullptr;

    std::vector<std::string> animation_names_;
    
  public:
    /// Holds the position of the entity
    Vector3 position_ = Vector3();
    /// Holds the rotation of the entity
    Vector3 rotation_ = Vector3();
    /// Holds the scale of the entity
    Vector3 scale_ = Vector3(1,1,1);

    /// Creates a new blank entity
    Entity();
    /// Creates a new entity with a Model (no anims)
    /// - `path` -> File path to the GLTF model file
    Entity(const char* path);
    /// Creates a new entity with a Skeletal Mesh (anims supported)
    /// - `opts` -> Options containing how to create the Skeletal with an Entity
    Entity(SkeletalEntityOpts opts);
    ~Entity();

    /// Switches the playing animation
    /// - `name` -> Animation's name
    void Animate(std::string name);
    /// Switches the playing animation
    /// - `id` -> Animation's index
    void Animate(unsigned id);
    /// Updates the entity and all components
    virtual void Update();
    /// Draws the entity and all components
    virtual void Draw();
  };
}
