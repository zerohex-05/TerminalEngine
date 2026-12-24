#pragma once

// Libraries
#include "model.hpp"
#include <GL/gl.h>

namespace terminal::graphics {
  class Skeletal : public Model {
  public:
    /// Creates a new Skeletal Model
    /// * `path` -> Path to the skeletal model (GLTF)
    explicit Skeletal(const char* path);
    ~Skeletal() override;

    /// Updates the skeletal mesh
    void Update();
    /// Draws the model
    void Draw() override;
  };
}
