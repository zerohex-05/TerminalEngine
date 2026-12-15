// Define once
#pragma once

// Modules
#include "../vectors.hpp"
#include "../graphics/model.hpp"
#include "../graphics/skeletal.hpp"

// Libraries
#include <string>
#include <vector>

// Namespace
namespace Terminal::Components {
  // Structures
  typedef struct SkeletalEntityOpts {
    std::string file_path;
    unsigned current_animation;
    std::vector<std::string> animation_names;
  } SkeletalEntityOpts;

  // Classes
  class Entity {
  protected:
    // Variables
    Graphics::Model* model = nullptr;
    Graphics::Skeletal* skeletal = nullptr;

    std::vector<std::string> animation_names;
    
  public:
    // Variables
    /// Holds the position of the entity
    Vector3 position = Vector3();
    /// Holds the rotation of the entity
    Vector3 rotation = Vector3();
    /// Holds the scale of the entity
    Vector3 scale = Vector3(1,1,1);

    // Constructors
    /// Creates a new blank entity
    Entity();
    /// Creates a new entity with a Model (no anims)
    /// - `path` -> File path to the GLTF model file
    Entity(const char* path);
    /// Creates a new entity with a Skeletal Mesh (anims supported)
    /// - `opts` -> Options containing how to create the Skeletal with an Entity
    Entity(SkeletalEntityOpts opts);
    ~Entity();

    // Functions
    /// Switches the playing animation
    /// - `name` -> Animation's name
    void animate(std::string name);
    /// Switches the playing animation
    /// - `id` -> Animation's index
    void animate(unsigned id);
    /// Updates the entity and all components
    virtual void update();
    /// Draws the entity and all components
    virtual void draw();
  };
}
