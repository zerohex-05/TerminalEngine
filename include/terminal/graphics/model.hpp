// Define once
#pragma once

// Modules
#include "texture.hpp"
#include "buffers.hpp"
#include "../vectors.hpp"

// Libraries
#include <GL/gl.h>

// Namespace
namespace Terminal::Graphics {
  class Model {
  protected:
    Model() = default;
    
    // Types
    struct SubMesh { uint32_t offset, count; Texture* texture; };
    
    // Variables
    VertexArrayObject array;
    VertexBufferObject vbo;
    ElementBufferObject ebo;
    
    std::vector<SubMesh> submeshes;
    std::vector<Texture*> textures;
    GLuint model_uni;
    GLuint skinned_uni;

  public:
    // Variables
    /// Position of model
    Vector3 position = Vector3();
    /// Rotation of model
    Vector3 rotation = Vector3();
    /// Scale of model
    Vector3 scale = Vector3(1,1,1);

    // Constructors
    /// Creates a new Model
    Model(const char* path);
    virtual ~Model();

    // Functions
    /// Draws models
    virtual void draw();
  };
}
