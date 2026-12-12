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
  private:
    // Types
    struct SubMesh { uint32_t offset, count; Texture* texture; };
    
    // Variables
    VertexArrayObject array;
    VertexBufferObject vbo;
    ElementBufferObject ebo;
    
    std::vector<SubMesh> submeshes;
    std::vector<Texture*> textures;
    GLuint model_uni;

  public:
    // Variables
    /// Position of model
    Vector3 position;
    /// Rotation of model
    Vector3 rotation;
    /// Scale of model
    Vector3 scale;

    // Constructors
    /// Creates a new Model
    Model(const char* path);
    ~Model();

    // Functions
    /// Draws models
    void draw();
  };
}
