#pragma once

// Libraries
#include "texture.hpp"
#include "buffers.hpp"
#include "../vectors.hpp"
#include <GL/gl.h>

namespace terminal::graphics {
  class Model {
  protected:
    Model() = default;
    
    struct SubMesh { uint32_t offset, count; Texture* texture; };

    VertexArrayObject array_;
    VertexBufferObject vbo_;
    ElementBufferObject ebo_;
    
    std::vector<SubMesh> sub_meshes_;
    std::vector<Texture*> textures_;
    GLuint model_uni_;
    GLuint skinned_uni_;

  public:
    /// Position of model
    Vector3 position_ = Vector3();
    /// Rotation of model
    Vector3 rotation_ = Vector3();
    /// Scale of model
    Vector3 scale_ = Vector3(1,1,1);

    // Constructors
    /// Creates a new Model
    Model(const char* path);
    virtual ~Model();

    // Functions
    /// Draws models
    virtual void Draw();
  };
}
